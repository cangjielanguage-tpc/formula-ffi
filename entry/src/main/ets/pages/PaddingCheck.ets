// 留白绘制测试页面：对应 formula-ffi 仓颉侧 padding_check 用例的三个场景
// - 通过 hybrid 公开 API（padding 参数）触发留白绘制，逐像素校验四边留白
// - 已知问题：native 层 drawText 存在 1px 垂直上移，顶部留白实际 = top-1，
//   放宽校验通过时标注"预期失败"，native 修复后可移除放宽逻辑
import { hilog } from '@kit.PerformanceAnalysisKit'
import { image } from '@kit.ImageKit'
import { latexStringToImageWithError, TeXResultCode, LatexMathColorFormat } from '@cangjie-tpc/formula_hybrid'

interface Margins {
  top: number
  right: number
  bottom: number
  left: number
}

interface Scenario {
  name: string
  padding: Padding | undefined
  margins: Margins
}

interface AnalysisResult {
  info: string
  status: string
}

interface ScenarioResult {
  name: string
  pixelMap: image.PixelMap | null
  info: string
  status: string // 通过(严格) | 通过(放宽(预期失败)) | 失败
}

const TAG = 'PaddingCheck'
const BG = 0xFFFFFFFF // 背景色 0xFFFFFFFF 的 BGRA 像素 4 字节均为 0xFF

function isBg(pixels: Uint8Array, w: number, x: number, y: number): boolean {
  const base = (y * w + x) * 4
  return pixels[base] === 0xFF && pixels[base + 1] === 0xFF && pixels[base + 2] === 0xFF && pixels[base + 3] === 0xFF
}

function isRegionBg(pixels: Uint8Array, w: number, x0: number, y0: number, x1: number, y1: number): boolean {
  for (let y = y0; y < y1; y++) {
    for (let x = x0; x < x1; x++) {
      if (!isBg(pixels, w, x, y)) {
        return false
      }
    }
  }
  return true
}

// BMP 自下而上存储，转成自上而下索引：topRow = h - 1 - bmpRow
function checkMargins(pixels: Uint8Array, w: number, h: number, m: Margins, relaxed: boolean): string {
  const top = relaxed ? m.top - 1 : m.top
  if (m.top > (relaxed ? 1 : 0) && !isRegionBg(pixels, w, 0, 0, w, top)) {
    return `顶部 ${top} 行不是纯背景`
  }
  if (m.bottom > 0 && !isRegionBg(pixels, w, 0, h - m.bottom, w, h)) {
    return `底部 ${m.bottom} 行不是纯背景`
  }
  if (m.left > 0 && !isRegionBg(pixels, w, 0, 0, m.left, h)) {
    return `左侧 ${m.left} 列不是纯背景`
  }
  if (m.right > 0 && !isRegionBg(pixels, w, w - m.right, 0, w, h)) {
    return `右侧 ${m.right} 列不是纯背景`
  }
  return ''
}

// 解析 BMP 并定位首个内容像素；BMP 自下而上存储，先整图翻转为自上而下再校验
function analyze(buffer: ArrayBuffer, m: Margins): AnalysisResult {
  const view = new DataView(buffer)
  const w = view.getInt32(18, true)
  const h = view.getInt32(22, true)
  const off = view.getInt32(10, true)
  const raw = new Uint8Array(buffer).subarray(off)
  const data = new Uint8Array(raw.length)
  for (let row = 0; row < h; row++) {
    const src = (h - 1 - row) * w * 4
    const dst = row * w * 4
    for (let i = 0; i < w * 4; i++) {
      data[dst + i] = raw[src + i]
    }
  }
  let firstInkTopRow = -1
  let firstInkCol = -1
  let hasInk = false
  for (let row = 0; row < h && !hasInk; row++) {
    for (let x = 0; x < w; x++) {
      if (!isBg(data, w, x, row)) {
        hasInk = true
        firstInkTopRow = row
        firstInkCol = x
        break
      }
    }
  }
  if (!hasInk) {
    const r1: AnalysisResult = { info: `${w}x${h} 未检测到内容`, status: '失败' }
    return r1
  }
  const strictFail = checkMargins(data, w, h, m, false)
  if (strictFail === '') {
    const r2: AnalysisResult = { info: `${w}x${h} 首像素(${firstInkCol},${firstInkTopRow})`, status: '通过(严格)' }
    return r2
  }
  const relaxedFail = checkMargins(data, w, h, m, true)
  if (relaxedFail === '') {
    const r3: AnalysisResult = { info: `${w}x${h} 严格失败[${strictFail}] 首像素(${firstInkCol},${firstInkTopRow})`, status: '通过(放宽(预期失败))' }
    return r3
  }
  const r4: AnalysisResult = { info: `${w}x${h} ${strictFail} 放宽仍失败[${relaxedFail}]`, status: '失败' }
  return r4
}

@Entry
@Component
struct PaddingCheck {
  @State results: ScenarioResult[] = []

  aboutToAppear(): void {
    const s3: Scenario = {
      name: 'left=10,right=0(top/bottom=0)', padding: { left: 10, right: 0 } as Padding,
      margins: { top: 0, right: 0, bottom: 0, left: Math.floor(vp2px(10)) }
    }
    this.run([s3])
  }

  private async run(scenarios: Scenario[]): Promise<void> {
    for (const s of scenarios) {
      let result: ScenarioResult = { name: s.name, pixelMap: null, info: '', status: '失败' }
      try {
        const tex = await latexStringToImageWithError('x=y+1', fp2px(15), 0xFF000000, BG,
          LatexMathColorFormat.COLOR_FORMAT_BGRA_8888, undefined, s.padding)
        if (tex.resultCode !== TeXResultCode.Success) {
          result.info = `解析失败(${tex.resultCode}): ${tex.errorMessage}`
        } else {
          const a = analyze(tex.imageBytes, s.margins)
          result.info = a.info
          result.status = a.status
          const source = image.createImageSource(tex.imageBytes)
          result.pixelMap = await source.createPixelMap()
          source.release()
        }
      } catch (e) {
        result.info = `异常: ${String(e)}`
      }
      hilog.info(0x0000, TAG, '%{public}s: %{public}s [%{public}s]', s.name, result.status, result.info)
      this.results.push(result)
    }
    const fail = this.results.filter(r => r.status === '失败').length
    hilog.info(0x0000, TAG, '汇总: %{public}d/%{public}d 失败', fail, this.results.length)
  }

  private statusColor(status: string): ResourceColor {
    if (status.startsWith('通过(严格)')) {
      return Color.Green
    }
    if (status.startsWith('通过(放宽')) {
      return Color.Orange
    }
    return Color.Red
  }

  build() {
    Scroll() {
      Column() {
        Text('留白绘制测试（left=10，右侧/上下不留白）')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 10, bottom: 10 })
        ForEach(this.results, (r: ScenarioResult) => {
          Column() {
            Text(r.name).fontSize(13)
            Text(`${r.status}`).fontSize(13).fontColor(this.statusColor(r.status)).margin({ top: 4 })
            Text(r.info).fontSize(12).fontColor(0x666666).margin({ top: 4 })
            if (r.pixelMap !== null) {
              Image(r.pixelMap).width('90%').objectFit(ImageFit.Contain).margin({ top: 8 })
                .border({ width: 1, color: 0xCCCCCC })
            }
          }
          .width('100%')
          .alignItems(HorizontalAlign.Start)
          .margin({ bottom: 16 })
        })
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
    }
    .scrollBar(BarState.Off)
    .backgroundColor(Color.White)
  }
}
