package formula_hybrid

import formula.*
import ohos.base.AppLog

public class TeXParseResult {
    public let imageBytes: Array<Byte>
    public let formula: String
    public let resultCode: TeXResultCode
    public let errorMessage: String

    private init(imageBytes: Array<Byte>, formula: String, resultCode: TeXResultCode, errorMessage: String) {
        this.imageBytes = imageBytes
        this.formula = formula
        this.resultCode = resultCode
        this.errorMessage = errorMessage
    }

    public func isSuccess(): Bool {
        resultCode == TeXResultCode.Success
    }

    public static func ok(imageBytes: Array<Byte>): TeXParseResult {
        TeXParseResult(imageBytes, "", TeXResultCode.Success, "")
    }

    public static func fail(formula: String, resultCode: TeXResultCode, errorMessage: String): TeXParseResult {
        TeXParseResult(Array<Byte>(), formula, resultCode, errorMessage)
    }
}

public func latexStringToImage(latexMathTextString: String, latexMathTextSize: Float64, latexMathTextColor: UInt32, latexMathBackGroupColor: UInt32, latexMathColorFormat: Int64, resPath: String): Array<Byte> {
    return latexStringToImage(latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, latexMathColorFormat, resPath, 2.0, 2.0, 1.0, 0.0)
}

public func latexStringToImage(latexMathTextString: String, latexMathTextSize: Float64,latexMathTextColor: UInt32, latexMathBackGroupColor: UInt32, latexMathColorFormat: Int64, resPath: String, top: Float64, right: Float64, bottom: Float64, left: Float64): Array<Byte> {
    var latexOpt: ?LaTeX = None
    var rOpt: ?Render = None
    var g2Opt: ?Graphic2D = None
    try {
        let latex = LaTeX(resPath)
        latexOpt = latex
        let latexMathTextNewString = latexStrCallback(latexMathTextString)
        let r = latex.parse(latexMathTextNewString, getLatexmathWidth(latexMathTextNewString), Float32(latexMathTextSize), Float32(10.0), latexMathTextColor)
        rOpt = r
        let width = r.getWidth()
        let paddingTop = resolvePadding(top, width)
        let paddingLeft = resolvePadding(left, width)
        let g2 = Graphic2D(r, latexMathColorFormatEnum(latexMathColorFormat),
            paddingTop, resolvePadding(right, width), resolvePadding(bottom, width), paddingLeft)
        g2Opt = g2
        r.draw(g2, latexMathBackGroupColor, Int32(paddingLeft), Int32(paddingTop))
        return r.toBitmap(g2)
    } catch (e: Exception) {
        // 非WithError 版无错误码返回通道，至少记录日志避免静默失败
        AppLog.error("latexStringToImage failed: ${e.printStackTrace()}")
        return Array<Byte>()
    } finally {
        if (let Some(g2) <- g2Opt) {
            g2.release()
        }
        if (let Some(r) <- rOpt) {
            r.finalize()
        }
        if (let Some(latex) <- latexOpt) {
            latex.release()
        }
    }
}

public func latexStringToImageWithError(latexMathTextString: String, latexMathTextSize: Float64, latexMathTextColor: UInt32, latexMathBackGroupColor: UInt32, latexMathColorFormat: Int64, resPath: String): TeXParseResult {
    return latexStringToImageWithError(latexMathTextString, latexMathTextSize, latexMathTextColor, latexMathBackGroupColor, latexMathColorFormat, resPath, 2.0, 2.0, 1.0, 0.0)
}

public func latexStringToImageWithError(latexMathTextString: String, latexMathTextSize: Float64, latexMathTextColor: UInt32, latexMathBackGroupColor: UInt32, latexMathColorFormat: Int64, resPath: String, top: Float64, right: Float64, bottom: Float64, left: Float64): TeXParseResult {
    var latexOpt: ?LaTeX = None
    var rOpt: ?Render = None
    var g2Opt: ?Graphic2D = None
    try {
        let latex = LaTeX(resPath)
        latexOpt = latex
        let latexMathTextNewString = latexStrCallback(latexMathTextString)
        let r = latex.parseWithError(latexMathTextNewString, getLatexmathWidth(latexMathTextNewString), Float32(latexMathTextSize), Float32(10.0), latexMathTextColor)
        rOpt = r
        let width = r.getWidth()
        let paddingTop = resolvePadding(top, width)
        let paddingLeft = resolvePadding(left, width)
        let g2 = Graphic2D(r, latexMathColorFormatEnum(latexMathColorFormat),
            paddingTop, resolvePadding(right, width), resolvePadding(bottom, width), paddingLeft)
        g2Opt = g2
        r.draw(g2, latexMathBackGroupColor, Int32(paddingLeft), Int32(paddingTop))
        let arr = r.toBitmap(g2)
        return TeXParseResult.ok(arr)
    } catch (e: TeXParseException) {
        return TeXParseResult.fail(e.formula, e.resultCode, e.message)
    } catch (e: Exception) {
        return TeXParseResult.fail(latexMathTextString, TeXResultCode.UnknownError, e.message)
    } finally {
        if (let Some(g2) <- g2Opt) {
            g2.release()
        }
        if (let Some(r) <- rOpt) {
            r.finalize()
        }
        if (let Some(latex) <- latexOpt) {
            latex.release()
        }
    }
}

func resolvePadding(value: Float64, width: UInt32): UInt32 {
    let pixels = if (value < 0.0) { -value * Float64(width) } else { value }
    if (!(pixels >= 0.0 && pixels <= 8192.0)) {
        throw Exception("padding must be between 0 and 8192 px")
    }
    // 截断取整，与 #71 Graphic2D UInt32 直传路径的浮点转换语义保持一致，
    // 避免同一浮点留白经 ArkTS 包装层与仓颉直调两条路径产生 1px 差异
    UInt32(pixels)
}

func getLatexmathWidth(strLatexMath: String): Int32 {
    if (strLatexMath.contains("aligned") || strLatexMath.contains("align") || strLatexMath.contains("flalign") || strLatexMath.contains("gather") || strLatexMath.contains("multline") || strLatexMath.contains("eqnarray") || strLatexMath.contains("equation")) {
        Int32(10)
    } else {
        Int32(2000)
    }
}

func latexMathColorFormatEnum(latexMathColorFormat: Int64): ColorFormat {
    return match (latexMathColorFormat) {
        case 2 => ColorFormat.COLOR_FORMAT_RGB_565
        case 5 => ColorFormat.COLOR_FORMAT_BGRA_8888
        case _ => ColorFormat.COLOR_FORMAT_BGRA_8888
    }
}

func latexStrCallback(strLatexMath: String): String {
    var dataNew = strLatexMath.replace("aligned*", "aligned*")
    dataNew = dataNew.replace("align*", "align*")
    dataNew = dataNew.replace("flalign*", "flalign*")
    dataNew = dataNew.replace("gather*", "gather*")
    dataNew = dataNew.replace("multline*", "multline*")
    dataNew = dataNew.replace("eqnarray*", "eqnarray*")
    return dataNew
}
