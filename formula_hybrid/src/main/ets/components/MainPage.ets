import { requireCJLib } from "libark_interop_loader.so";
import { cachedBuffer, cachedResult, formulaCacheKey } from './FormulaCache'

export declare interface CustomLib {
  // 留白参数可选：包装层总是显式传值，可选项仅为兼容绕过包装层直调的旧 6 参调用方，
  // 桥接层（interop.cj）对缺省参数按默认留白（top=2, right=2, bottom=1, left=0）兜底
  latexStringToImage(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: number, resPath: string, top?: number, right?: number, bottom?: number, left?: number): Promise<ArrayBuffer>
  latexStringToImageWithError(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: number, resPath: string, top?: number, right?: number, bottom?: number, left?: number): Promise<TeXParseResult>
}

// 内存优化：把仓颉 so 的加载从模块求值时机推迟到真正调用公式转换时，
// 避免只要加载 markdown_arkui 就把 liblatex.so / libformula.mhchem.so 拉进内存。
let cachedLib: CustomLib | null = null

function lib(): CustomLib {
  if (cachedLib === null) {
    cachedLib = requireCJLib("libformula_hybrid.so") as CustomLib
  }
  return cachedLib
}

/**
 * 图片格式枚举
 */
export enum LatexMathColorFormat {
  COLOR_FORMAT_RGB_565, // RGB_565
  COLOR_FORMAT_BGRA_8888 // BGRA_8888
}

/**
 * TeX解析结果码枚举
 */
export enum TeXResultCode {
  Success = 0,
  SyntaxError = 1,
  InvalidMatrixError = 2,
  InvalidDelimiterError = 3,
  TeXError = 4,
  UnknownError = 99
}

/**
 * TeX解析结果
 */
export interface TeXParseResult {
  imageBytes: ArrayBuffer
  formula: string
  resultCode: TeXResultCode
  errorMessage: string
}

interface PixelPadding {
  top: number
  right: number
  bottom: number
  left: number
}

function paddingLength(value: Length): number {
  if (typeof value === 'number') {
    return checkPadding(vp2px(value))
  }
  if (typeof value === 'string') {
    const match = /^([0-9]+(?:\.[0-9]+)?)(px|vp|fp|lpx|%)?$/.exec(value.trim())
    if (match === null) {
      throw new Error('Invalid padding length: ' + value)
    }
    const size = Number(match[1])
    switch (match[2]) {
      case 'px': return checkPadding(size)
      case 'fp': return checkPadding(fp2px(size))
      case 'lpx': return checkPadding(lpx2px(size))
      case '%': return -size / 100
      default: return checkPadding(vp2px(size))
    }
  }
  return checkPadding(getContext().resourceManager.getNumber(value.id))
}

function checkPadding(value: number): number {
  if (!Number.isFinite(value) || value < 0 || value > 8192) {
    throw new Error('Padding must be between 0 and 8192 px')
  }
  return value
}

function pixelPadding(value: Padding | Length): PixelPadding {
  if (typeof value === 'object' && (value as Resource).id === undefined) {
    const sides = value as Padding
    return {
      top: sides.top === undefined ? 0 : paddingLength(sides.top),
      right: sides.right === undefined ? 0 : paddingLength(sides.right),
      bottom: sides.bottom === undefined ? 0 : paddingLength(sides.bottom),
      left: sides.left === undefined ? 0 : paddingLength(sides.left)
    }
  }
  const all = paddingLength(value as Length)
  return { top: all, right: all, bottom: all, left: all }
}

/**
 * 数学公式文本转换图片数组数据
 *
 * @param latexMathTextString 数学公式文本
 * @param latexMathTextSize 文本大小
 * @param latexMathTextColor 文本颜色
 * @param latexMathBackGroupColor 背景色
 * @param latexMathColorFormat 图片格式
 * @param resPath 字体资源路径
 * @param padding 留白；Length 作用于四边，Padding 按指定方向生效。默认顶部 2vp、右侧 2vp、底部 1vp
 * @returns 图片数组数据；同参数重复调用命中进程内 LRU 结果缓存（16MB/500 条），返回字节与重新渲染一致。
 *          返回值为缓存共享主本：只读使用（createPixelMap、Image 等消费），不得修改内容或对其执行
 *          transfer / 作为 postMessage 的 transfer 参数（会使主本失效，影响后续同参数调用）；
 *          如需修改或跨线程传递，请先自行拷贝（slice(0)）。主本被破坏后缓存自愈重渲染
 */
export function latexStringToImage(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: LatexMathColorFormat, resPath: string = "/data/storage/el1/bundle/entry/resources/resfile/res", padding: Padding | Length = { top: 2, right: 2, bottom: 1 }): Promise<ArrayBuffer> {
  let colorFormat = 5
  if (latexMathColorFormat == LatexMathColorFormat.COLOR_FORMAT_RGB_565) {
    colorFormat = 2
  } else {
    colorFormat = 5
  }
  const sides = pixelPadding(padding)
  return cachedBuffer(
    formulaCacheKey('v1', latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, colorFormat, resPath, sides.top, sides.right, sides.bottom, sides.left),
    (): Promise<ArrayBuffer> => lib().latexStringToImage(latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, colorFormat, resPath, sides.top, sides.right, sides.bottom, sides.left))
}

/**
 * 数学公式文本转换图片数组数据（带错误信息）
 * 当公式解析失败时，返回详细的错误信息
 *
 * @param latexMathTextString 数学公式文本
 * @param latexMathTextSize 文本大小
 * @param latexMathTextColor 文本颜色
 * @param latexMathBackGroupColor 背景色
 * @param latexMathColorFormat 图片格式
 * @param resPath 字体资源路径
 * @param padding 留白；Length 作用于四边，Padding 按指定方向生效。默认顶部 2vp、右侧 2vp、底部 1vp
 * @returns TeXParseResult 解析结果，通过 resultCode 判断成功/失败；成功与确定性解析错误入缓存，UnknownError 不缓存。
 *          结果中的 imageBytes 为缓存共享主本：只读使用，不得修改或 transfer（契约同 latexStringToImage）；
 *          如需修改或跨线程传递，请先自行拷贝（slice(0)）
 */
export function latexStringToImageWithError(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: LatexMathColorFormat, resPath: string = "/data/storage/el1/bundle/entry/resources/resfile/res", padding: Padding | Length = { top: 2, right: 2, bottom: 1 }): Promise<TeXParseResult> {
  let colorFormat = 5
  if (latexMathColorFormat == LatexMathColorFormat.COLOR_FORMAT_RGB_565) {
    colorFormat = 2
  } else {
    colorFormat = 5
  }
  const sides = pixelPadding(padding)
  return cachedResult(
    formulaCacheKey('v2', latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, colorFormat, resPath, sides.top, sides.right, sides.bottom, sides.left),
    (): Promise<TeXParseResult> => lib().latexStringToImageWithError(latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, colorFormat, resPath, sides.top, sides.right, sides.bottom, sides.left))
}
