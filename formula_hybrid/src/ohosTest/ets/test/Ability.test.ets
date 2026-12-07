import { hilog } from '@kit.PerformanceAnalysisKit';
import { describe, beforeAll, afterAll, it, expect } from '@ohos/hypium';
import { latexStringToImage, latexStringToImageWithError, LatexMathColorFormat } from '../../../main/ets/components/MainPage'
import { formulaCacheStats, getFormulaCacheInfo } from '../../../main/ets/components/FormulaCache'

const FG: number = 0x00000000
const BG: number = 0xFFFFFF

// 引擎对宽松非法输入（''、'\left(x' 等）会照常渲染并缓存；从候选中取首个确定性
// 解析失败（resultCode 1~4）的输入，供失败路径用例使用
async function firstFailingInput(): Promise<string> {
  const candidates: Array<string> = ['\\undefinedmacroxyz', 'x^{y', '\\frac', '\\right)', '\\begin{unknownenv}q\\end{unknownenv}']
  for (const c of candidates) {
    const r = await latexStringToImageWithError(c, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
    if (r.resultCode >= 1 && r.resultCode <= 4) {
      return c
    }
  }
  throw new Error('no deterministic-parse-failure candidate found')
}

// 运行时探测并调用 ArrayBuffer.prototype.transfer（ES2024）：detach 传入的 buffer。
// 类型库未声明 / 运行时不支持时返回 false——动态访问避免对未声明符号的静态引用。
// ArkTS 禁用 unknown 断言与 Function.call：经 Object 两段断言为 Record 后以
// index 方法调用触发（该调用形式天然以 holder 为 this，无需 call）
function tryDetach(buffer: ArrayBuffer): boolean {
  try {
    const holder = buffer as Object as Record<string, (newLen?: number) => ArrayBuffer>
    holder['transfer']()
    return buffer.byteLength === 0
  } catch (e) {
    return false
  }
}

// 缓存专项（白盒）：真实渲染需在设备/模拟器上执行；stats 为进程累计值，断言取前后差量
export default function abilityTest() {
  describe('FormulaCacheTest', () => {
    beforeAll(() => {
      hilog.info(0x0000, 'testTag', 'formula cache suite begin');
    })
    afterAll(() => {
      const info = getFormulaCacheInfo()
      hilog.info(0x0000, 'testTag',
        'cache final: v1=%{public}d entries/%{public}d bytes, v2=%{public}d entries/%{public}d bytes',
        info.v1Entries, info.v1Bytes, info.v2Entries, info.v2Bytes);
    })

    // 同参数第二次调用命中缓存，返回字节一致
    it('cacheHitReturnsIdenticalBytes', 0, async () => {
      const formula = 'x=\\frac{-b\\pm\\sqrt{b^2-4ac}}{2a}'
      const first = await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(first.byteLength > 0).assertTrue()
      const hitsBefore = formulaCacheStats.hits
      const second = await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(second.byteLength).assertEqual(first.byteLength)
      expect(formulaCacheStats.hits).assertEqual(hitsBefore + 1)
    })

    // 并发同 key：5 个请求只渲染 1 次（miss+1），其余 4 个共享在途 promise（deduped+4）
    it('concurrentSameKeyDeduplicated', 0, async () => {
      const formula = 'E=mc^2+\\int_0^1f(x)\\,dx'
      const missesBefore = formulaCacheStats.misses
      const dedupedBefore = formulaCacheStats.deduped
      const tasks: Array<Promise<ArrayBuffer>> = [0, 1, 2, 3, 4].map(
        (): Promise<ArrayBuffer> => latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888))
      const results = await Promise.all(tasks)
      expect(results[0].byteLength > 0).assertTrue()
      for (let i = 1; i < results.length; i++) {
        expect(results[i].byteLength).assertEqual(results[0].byteLength)
      }
      expect(formulaCacheStats.misses).assertEqual(missesBefore + 1)
      expect(formulaCacheStats.deduped).assertEqual(dedupedBefore + 4)
    })

    // 参数不同（字号 14 vs 15）是独立条目，不产生命中
    it('differentParamsAreSeparateEntries', 0, async () => {
      const formula = 'a^2+b^2=c^2'
      const hitsBefore = formulaCacheStats.hits
      await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      await latexStringToImage(formula, 15, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(formulaCacheStats.hits).assertEqual(hitsBefore)
    })

    // v1 空结果不缓存的路径无法用公式输入触发：当前引擎对一切 LaTeX 字符串（含未知命令、
    // 未闭合花括号）均宽容渲染为非空位图（parse 从不返回 null），v1 空结果仅出现在引擎级
    // 异常（init 失败/OOM）等不可构造场景；该防御分支由代码审查保证，不做端到端断言。
    // v1/v2 解析语义差异：v1 parse 宽容渲染（C++ LaTeX_parse），v2 parseWithError 严格报错
    // （C++ LaTeX_parse_with_error 返回 null + 错误码），二者对同一输入可给出不同结果。

    // v2 确定性解析错误入缓存：第二次命中，错误码与信息一致（不硬编码具体码，断言落在 1~4）
    it('deterministicErrorCached', 0, async () => {
      const bad = await firstFailingInput()
      const r1 = await latexStringToImageWithError(bad, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(r1.resultCode >= 1).assertTrue()
      expect(r1.resultCode <= 4).assertTrue()
      const hitsBefore = formulaCacheStats.hits
      const r2 = await latexStringToImageWithError(bad, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(r2.resultCode).assertEqual(r1.resultCode)
      expect(r2.errorMessage).assertEqual(r1.errorMessage)
      expect(formulaCacheStats.hits).assertEqual(hitsBefore + 1)
    })

    // 预算口径：条目记账含位图 + key + 开销，且不超过上限
    it('budgetAccountingStaysWithinCap', 0, async () => {
      const formula = '\\sum_{i=1}^{n}i=\\frac{n(n+1)}{2}'
      const infoBefore = getFormulaCacheInfo()
      await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      const infoAfter = getFormulaCacheInfo()
      expect(infoAfter.v1Entries).assertEqual(infoBefore.v1Entries + 1)
      expect(infoAfter.v1Bytes).assertLessOrEqual(infoAfter.maxBytes)
      expect(infoAfter.v1Entries).assertLessOrEqual(infoAfter.maxEntries)
    })

    // 自愈守卫：全共享方案下返回值即缓存主本，transfer 它（模拟契约违约）会使主本 detach；
    // 下次同参数调用应自愈（逐出 + 重渲染，计 miss 不计 hit），且自愈后恢复正常命中。
    // 该用例同时覆盖 v1/v2 共用的守卫机制（以 v1 路径触发）
    it('selfHealsAfterTransfer', 0, async () => {
      const formula = 'a_1^2+a_2^2=a_3^2'
      const first = await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(first.byteLength > 0).assertTrue()
      const detached = tryDetach(first)
      if (!detached) {
        // 运行时不支持 transfer：守卫无法端到端触发，退化为回归冒烟（渲染路径仍被覆盖）
        hilog.info(0x0000, 'testTag', 'ArrayBuffer.transfer unsupported, self-heal case skipped');
        return
      }
      const hitsBefore = formulaCacheStats.hits
      const missesBefore = formulaCacheStats.misses
      const second = await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(second.byteLength > 0).assertTrue()
      expect(formulaCacheStats.hits).assertEqual(hitsBefore)
      expect(formulaCacheStats.misses).assertEqual(missesBefore + 1)
      // 自愈后再次调用恢复正常命中，新主本字节与重渲染结果一致
      const third = await latexStringToImage(formula, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(third.byteLength).assertEqual(second.byteLength)
      expect(formulaCacheStats.hits).assertEqual(hitsBefore + 1)
    })

    // 抗扫描：热公式转正进主区后，一次性冷公式 burst 只在观察区自我冲刷，不逐出热条目
    it('coldBurstDoesNotEvictHotEntry', 0, async () => {
      const hot = 'x^2+y^2=r^2'
      await latexStringToImage(hot, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      await latexStringToImage(hot, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888) // 第二次访问 → 转正进主区
      // 600 个互不相同的冷公式（超过 500 条上限），各自仅访问一次
      for (let i = 0; i < 600; i++) {
        await latexStringToImage(`c_{${i}}=1`, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      }
      const hitsBefore = formulaCacheStats.hits
      const again = await latexStringToImage(hot, 14, FG, BG, LatexMathColorFormat.COLOR_FORMAT_BGRA_8888)
      expect(again.byteLength > 0).assertTrue()
      expect(formulaCacheStats.hits).assertEqual(hitsBefore + 1) // 热公式仍在主区，命中而非重渲染
    })
  })
}
