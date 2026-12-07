/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2026. All rights reserved.
 *
 * 公式渲染结果缓存（模块内部实现，不进入 Index.ets 公共导出面）。
 *
 * - 渲染对入参确定性成立，缓存无 TTL，进程内生命周期；
 * - 共享契约：渲染原件即缓存主本，所有调用路径（命中 / 首次渲染 / 在途去重）返回的都是
 *   主本本身，零拷贝零分配（拷贝策略在紧凑循环场景基准 ×10000 会造成 GB 级分配速率
 *   压垮 GC，故全程共享）；调用方请只读使用（createPixelMap 等消费），不得修改内容或
 *   对其执行 transfer / 作为 postMessage 的 transfer 参数——会使主本失效，影响后续
 *   同参数调用；如需修改或跨线程传递，请先自行拷贝（slice(0)）。
 *   契约同步维护于 MainPage JSDoc 与 doc/feature_api.md；
 * - 自愈守卫：命中时校验主本完整性（v1 要求 byteLength>0；v2 仅校验成功条目——错误
 *   条目本就是空图），被 transfer 破坏的主本会被逐出并重渲染，本次计为 miss；
 * - 在途去重：并发同 key 请求共享同一次渲染的 promise；
 * - 失败策略：v1 空结果（失败路径）不缓存；v2 仅缓存成功与确定性解析错误
 *   （除 UnknownError(99) 外的结果码），UnknownError(99) 视为瞬时故障绕过缓存、保持可重试；
 * - 抗扫描（2Q 简化）：新条目先进观察区（probation，FIFO），被第二次访问才转正进主区
 *   （protected，LRU）；一次性大量不同公式的 burst 只在观察区自我冲刷，不逐出主区热条目。
 *   两区各自独立配额（主区 3/4、观察区 1/4，合计 16MB / 500 条，v1/v2 独立计），
 *   条数与字节互不侵犯；单条超本区配额直接放弃；
 *   entry 记账 = 位图字节 + key（UTF-16）+ 固定开销。
 */

import { TeXParseResult, TeXResultCode } from './MainPage'

const CACHE_MAX_BYTES = 16 * 1024 * 1024
const CACHE_MAX_ENTRIES = 500
// 2Q 分区配额：主区 3/4、观察区 1/4，两区互不侵犯（冷 burst 不逐热条目）
const PROTECTED_MAX_ENTRIES = 375
const PROBATION_MAX_ENTRIES = 125
const PROTECTED_MAX_BYTES = 12 * 1024 * 1024
const PROBATION_MAX_BYTES = 4 * 1024 * 1024
const ENTRY_OVERHEAD_BYTES = 100

interface CacheEntry {
  bytes: number
}

interface BufferEntry extends CacheEntry {
  buffer: ArrayBuffer
}

interface ResultEntry extends CacheEntry {
  imageBytes: ArrayBuffer
  formula: string
  resultCode: TeXResultCode
  errorMessage: string
}

export interface FormulaCacheStats {
  hits: number
  misses: number
  deduped: number
}

export interface FormulaCacheInfo {
  v1Entries: number
  v1Bytes: number
  v2Entries: number
  v2Bytes: number
  maxBytes: number
  maxEntries: number
}

// 白盒观测（仅同工程 ohosTest 使用；累计值，测试时取前后差量）
export const formulaCacheStats: FormulaCacheStats = { hits: 0, misses: 0, deduped: 0 }

function entryBytes(bufferBytes: number, key: string): number {
  return bufferBytes + key.length * 2 + ENTRY_OVERHEAD_BYTES
}

// 2Q 简化：probation（观察区）+ protected（主区），共享总预算。
// Map 迭代序 = 插入序：get 内 delete+set 完成 LRU 提升，均摊 O(1)。
// 新条目进 probation；probation 命中即转正进 protected；
// 逐出优先 protected 最旧（腾预算），probation 满时逐 probation 最旧——两区互不侵犯热条目。
class FormulaLru<T extends CacheEntry> {
  private probation: Map<string, T> = new Map<string, T>()
  private protectedMap: Map<string, T> = new Map<string, T>()
  private probationBytes: number = 0
  private protectedBytes: number = 0

  get size(): number {
    return this.probation.size + this.protectedMap.size
  }

  get bytes(): number {
    return this.probationBytes + this.protectedBytes
  }

  get(key: string): T | undefined {
    const p = this.probation.get(key)
    if (p !== undefined) {
      // 观察区命中 → 转正进主区（第二次访问证明非一次性冷条目）
      this.probation.delete(key)
      this.probationBytes -= p.bytes
      this.insertProtected(key, p)
      return p
    }
    const m = this.protectedMap.get(key)
    if (m !== undefined) {
      this.protectedMap.delete(key)
      this.protectedMap.set(key, m)
    }
    return m
  }

  put(key: string, entry: T): void {
    // 单条超出观察区配额：直接放弃（不清空现有条目）
    if (entry.bytes > PROBATION_MAX_BYTES) {
      return
    }
    // 同 key 已存在（重渲染/自愈路径）：先移除旧条目并回扣记账
    const oldP = this.probation.get(key)
    if (oldP !== undefined) {
      this.probation.delete(key)
      this.probationBytes -= oldP.bytes
    }
    const oldM = this.protectedMap.get(key)
    if (oldM !== undefined) {
      this.protectedMap.delete(key)
      this.protectedBytes -= oldM.bytes
    }
    // 新条目进观察区；观察区满（条数/字节）则逐观察区最旧（FIFO），不碰主区
    while (this.probation.size + 1 > PROBATION_MAX_ENTRIES
      || this.probationBytes + entry.bytes > PROBATION_MAX_BYTES) {
      if (!this.evictProbation()) {
        break
      }
    }
    this.probation.set(key, entry)
    this.probationBytes += entry.bytes
  }

  // 转正进主区：主区满则逐主区最旧（LRU）
  private insertProtected(key: string, entry: T): void {
    while (this.protectedMap.size + 1 > PROTECTED_MAX_ENTRIES
      || this.protectedBytes + entry.bytes > PROTECTED_MAX_BYTES) {
      if (!this.evictProtected()) {
        break
      }
    }
    this.protectedMap.set(key, entry)
    this.protectedBytes += entry.bytes
  }

  private evictProbation(): boolean {
    for (const oldestKey of this.probation.keys()) {
      const oldest = this.probation.get(oldestKey)
      this.probation.delete(oldestKey)
      if (oldest !== undefined) {
        this.probationBytes -= oldest.bytes
      }
      return true
    }
    return false
  }

  private evictProtected(): boolean {
    for (const oldestKey of this.protectedMap.keys()) {
      const oldest = this.protectedMap.get(oldestKey)
      this.protectedMap.delete(oldestKey)
      if (oldest !== undefined) {
        this.protectedBytes -= oldest.bytes
      }
      return true
    }
    return false
  }

  // 定向逐出（自愈守卫用）：移除指定条目并回扣记账
  delete(key: string): void {
    const p = this.probation.get(key)
    if (p !== undefined) {
      this.probation.delete(key)
      this.probationBytes -= p.bytes
      return
    }
    const m = this.protectedMap.get(key)
    if (m !== undefined) {
      this.protectedMap.delete(key)
      this.protectedBytes -= m.bytes
    }
  }
}

export function formulaCacheKey(api: string, latex: string, latexSize: number, foreground: number,
  background: number, colorFormat: number, resPath: string,
  paddingTop: number, paddingRight: number, paddingBottom: number, paddingLeft: number): string {
  // latex 长度前缀消除分隔符碰撞：内容按定长截取，其余字段不含分隔符
  return `${api}|${latex.length}#${latex}|${latexSize}|${foreground}|${background}|${colorFormat}` +
    `|${paddingTop.toFixed(2)}#${paddingRight.toFixed(2)}#${paddingBottom.toFixed(2)}#${paddingLeft.toFixed(2)}|${resPath}`
}

const v1Lru = new FormulaLru<BufferEntry>()
const v1Pending = new Map<string, Promise<ArrayBuffer>>()
const v2Lru = new FormulaLru<ResultEntry>()
const v2Pending = new Map<string, Promise<TeXParseResult>>()

// latexStringToImage 的缓存包装：返回共享主本（契约见文件头）；空结果（失败路径）不入缓存
export function cachedBuffer(key: string, task: () => Promise<ArrayBuffer>): Promise<ArrayBuffer> {
  const hit = v1Lru.get(key)
  if (hit !== undefined && hit.buffer.byteLength > 0) {
    formulaCacheStats.hits++
    return Promise.resolve(hit.buffer)
  }
  if (hit !== undefined) {
    // 主本被 transfer 破坏（空结果本就不入缓存，缓存中出现零长主本只可能是 detach）：
    // 自愈——逐出后落穿到重渲染，本次计为 miss
    v1Lru.delete(key)
  }
  const inflight = v1Pending.get(key)
  if (inflight !== undefined) {
    formulaCacheStats.deduped++
    return inflight
  }
  formulaCacheStats.misses++
  // settle 的结算值（渲染原件）即缓存主本：入缓存后对内对外共享同一份引用
  const settle = task().then((buf: ArrayBuffer): ArrayBuffer => {
    v1Pending.delete(key)
    if (buf.byteLength > 0) {
      const entry: BufferEntry = { buffer: buf, bytes: entryBytes(buf.byteLength, key) }
      v1Lru.put(key, entry)
    }
    return buf
  }, (err: Error): ArrayBuffer => {
    v1Pending.delete(key)
    throw err
  })
  v1Pending.set(key, settle)
  return settle
}

// latexStringToImageWithError 的缓存包装：成功与确定性解析错误（除 UnknownError 外）入缓存
export function cachedResult(key: string, task: () => Promise<TeXParseResult>): Promise<TeXParseResult> {
  const hit = v2Lru.get(key)
  if (hit !== undefined
    && (hit.resultCode !== TeXResultCode.Success || hit.imageBytes.byteLength > 0)) {
    formulaCacheStats.hits++
    const result: TeXParseResult = {
      imageBytes: hit.imageBytes,
      formula: hit.formula,
      resultCode: hit.resultCode,
      errorMessage: hit.errorMessage
    }
    return Promise.resolve(result)
  }
  if (hit !== undefined) {
    // 成功条目主本被 transfer 破坏（错误条目本就是空图，无数据可破坏）：
    // 自愈——逐出后落穿到重渲染，本次计为 miss
    v2Lru.delete(key)
  }
  const inflight = v2Pending.get(key)
  if (inflight !== undefined) {
    formulaCacheStats.deduped++
    return inflight
  }
  formulaCacheStats.misses++
  const settle = task().then((r: TeXParseResult): TeXParseResult => {
    v2Pending.delete(key)
    // 除 UnknownError 外的结果码（当前即 0~4）均为确定性结果，入缓存
    if (r.resultCode !== TeXResultCode.UnknownError) {
      const entry: ResultEntry = {
        imageBytes: r.imageBytes,
        formula: r.formula,
        resultCode: r.resultCode,
        errorMessage: r.errorMessage,
        bytes: entryBytes(r.imageBytes.byteLength, key)
      }
      v2Lru.put(key, entry)
    }
    return r
  }, (err: Error): TeXParseResult => {
    v2Pending.delete(key)
    throw err
  })
  v2Pending.set(key, settle)
  return settle
}

export function getFormulaCacheInfo(): FormulaCacheInfo {
  const info: FormulaCacheInfo = {
    v1Entries: v1Lru.size,
    v1Bytes: v1Lru.bytes,
    v2Entries: v2Lru.size,
    v2Bytes: v2Lru.bytes,
    maxBytes: CACHE_MAX_BYTES,
    maxEntries: CACHE_MAX_ENTRIES
  }
  return info
}