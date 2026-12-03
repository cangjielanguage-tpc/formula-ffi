package formula_hybrid

import formula.*
import ohos.ark_interop.*
import ohos.base.AppLog
import std.sync.Mutex

let LATEX_REENTRANT_MUTEX: Mutex = Mutex()

// 桥接层留白参数兜底：直调方未传或传入非数值时使用默认值。
// 默认留白与 #71 Graphic2D 默认构造保持一致（top=2, right=2, bottom=1, left=0），
// 修改默认留白时需同步 MainPage.ets 包装层默认值与 public_latex.cj 六参重载。
func paddingArg(callInfo: JSCallInfo, index: Int64, defaultValue: Float64): Float64 {
    if (callInfo.count > index) {
        let value = callInfo[index]
        if (value.isNumber()) {
            return value.toNumber()
        }
    }
    return defaultValue
}

func latexStringToImage(runtime: JSContext, callInfo: JSCallInfo): JSValue {
    let value0 = callInfo[0].toString(runtime)
    let value1 = callInfo[1].toNumber()
    let value2 = callInfo[2].toNumber()
    let value3 = callInfo[3].toNumber()
    let value4 = callInfo[4].toNumber()
    let value5 = callInfo[5].toString(runtime)
    let top = paddingArg(callInfo, 6, 2.0)
    let right = paddingArg(callInfo, 7, 2.0)
    let bottom = paddingArg(callInfo, 8, 1.0)
    let left = paddingArg(callInfo, 9, 0.0)
    let promise = runtime.promiseCapability()
    spawn {
        try {
            synchronized(LATEX_REENTRANT_MUTEX) {
                let result = latexStringToImage(value0, value1, UInt32(value2), UInt32(value3), Int64(value4), value5, top, right, bottom, left)
                runtime.postJSTask {
                    newScope(runtime) {
                        promise.resolve(runtime.arrayBuffer(result).toJSValue())
                    }
                }
            }
        } catch (e: Exception) {
            AppLog.error("${e.printStackTrace()}")
            runtime.postJSTask {
                =>
                    newScope(runtime) {
                        promise.reject(e.printStackTrace().toJSValue(runtime))
                    }
            }
        }
    }
    promise.toJSValue()
}


class LatexResultData {
    public var imageBytes: Array<Byte> = Array<Byte>()
    public var formula: String = ""
    public var resultCode: Int32 = 0
    public var errorMessage: String = ""
}

func latexStringToImageWithError(runtime: JSContext, callInfo: JSCallInfo): JSValue {
    let value0 = callInfo[0].toString(runtime)
    let value1 = callInfo[1].toNumber()
    let value2 = callInfo[2].toNumber()
    let value3 = callInfo[3].toNumber()
    let value4 = callInfo[4].toNumber()
    let value5 = callInfo[5].toString(runtime)
    let top = paddingArg(callInfo, 6, 2.0)
    let right = paddingArg(callInfo, 7, 2.0)
    let bottom = paddingArg(callInfo, 8, 1.0)
    let left = paddingArg(callInfo, 9, 0.0)
    let promise = runtime.promiseCapability()
    spawn {
        try {
            let data = LatexResultData()
            synchronized(LATEX_REENTRANT_MUTEX) {
                let result = latexStringToImageWithError(value0, value1, UInt32(value2), UInt32(value3), Int64(value4), value5, top, right, bottom, left)
                data.imageBytes = result.imageBytes
                data.formula = result.formula
                data.resultCode = result.resultCode.toInt()
                data.errorMessage = result.errorMessage
            }
            let resultCodeNum: Float64 = Float64(data.resultCode)
            runtime.postJSTask {
                newScope(runtime) {
                    let obj = runtime.object()
                    obj["imageBytes"] = runtime.arrayBuffer(data.imageBytes).toJSValue()
                    obj["formula"] = runtime.string(data.formula).toJSValue()
                    obj["resultCode"] = runtime.number(resultCodeNum).toJSValue()
                    obj["errorMessage"] = runtime.string(data.errorMessage).toJSValue()
                    promise.resolve(obj.toJSValue())
                }
            }
        } catch (e: Exception) {
            AppLog.error("${e.printStackTrace()}")
            runtime.postJSTask {
                =>
                    newScope(runtime) {
                        promise.reject(e.printStackTrace().toJSValue(runtime))
                    }
            }
        }
    }
    promise.toJSValue()
}

let EXPORT_MODULE = JSModule.registerModule {
    runtime, exports => 
        exports["latexStringToImage"] = runtime.function(latexStringToImage).toJSValue()
        exports["latexStringToImageWithError"] = runtime.function(latexStringToImageWithError).toJSValue()
}
