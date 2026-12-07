### formula

```ets
/*
* 通过文本参数生成 LaTeX 公式图片数组数据
*
* 参数 - latexMathTextString LaTeX 公式文本内容
* 参数 - latexMathTextSize LaTeX 公式文字大小 - 单位px
* 参数 - latexMathTextColor LaTeX 公式文字颜色
* 参数 - latexMathBackGroupColor LaTeX 公式背景颜色
* 参数 - latexMathColorFormat LaTeX 公式图片格式
* 参数 - resPath 字体资源路径。 默认"/data/storage/el1/bundle/entry/resources/resfile/res"
* 参数 - padding 可选留白。默认上 2vp、右 2vp、下 1vp、左 0；数字按 vp 计算
*
* 返回值 - Promise<ArrayBuffer> 图片数组数据
*/
latexStringToImage(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: LatexMathColorFormat, resPath?: string, padding?: Padding | Length): Promise<ArrayBuffer>

/**
 * 图片格式枚举
 */
enum LatexMathColorFormat {
  COLOR_FORMAT_RGB_565, // RGB_565
  COLOR_FORMAT_BGRA_8888 // BGRA_8888
}

/**
 * TeX解析结果码枚举
 */
enum TeXResultCode {
  Success = 0,              // 解析成功
  SyntaxError = 1,          // 语法错误
  InvalidMatrixError = 2,   // 无效矩阵错误
  InvalidDelimiterError = 3, // 无效分隔符错误
  TeXError = 4,             // TeX错误
  UnknownError = 99         // 未知错误
}

/**
 * TeX解析结果接口
 */
interface TeXParseResult {
  imageBytes: ArrayBuffer   // 图片字节数组（成功时有效）
  formula: string           // 原始公式文本
  resultCode: TeXResultCode // 结果码（Success表示成功）
  errorMessage: string      // 错误信息
}

/*
* 通过文本参数生成 LaTeX 公式图片数组数据（带错误信息）
* 当公式解析失败时，返回详细的错误信息，包括结果码和错误描述
*
* 参数 - latexMathTextString LaTeX 公式文本内容
* 参数 - latexMathTextSize LaTeX 公式文字大小 - 单位px
* 参数 - latexMathTextColor LaTeX 公式文字颜色
* 参数 - latexMathBackGroupColor LaTeX 公式背景颜色
* 参数 - latexMathColorFormat LaTeX 公式图片格式
* 参数 - resPath 字体资源路径。 默认"/data/storage/el1/bundle/entry/resources/resfile/res"
* 参数 - padding 可选留白。默认上 2vp、右 2vp、下 1vp、左 0；数字按 vp 计算
*
* 返回值 - Promise<TeXParseResult> 解析结果对象
*          - 成功时：resultCode=Success, imageBytes包含图片数据
*          - 失败时：resultCode为错误码, imageBytes为空, errorMessage包含错误详情
*/
latexStringToImageWithError(latexMathTextString: string, latexMathTextSize: number, latexMathTextColor: number, latexMathBackGroupColor: number, latexMathColorFormat: LatexMathColorFormat, resPath?: string, padding?: Padding | Length): Promise<TeXParseResult>
```

### 缓存行为说明

同参数重复调用命中进程内 LRU 结果缓存（容量 16MB / 500 条，两个 API 独立计数），返回字节与重新渲染一致；并发同参数请求共享同一次渲染结果。

- 缓存准入：`latexStringToImage` 仅缓存非空渲染结果；`latexStringToImageWithError` 缓存成功与确定性解析错误（除 UnknownError(99) 外的结果码），UnknownError 视为瞬时故障不缓存、保持可重试
- 共享契约：返回的 ArrayBuffer（含 TeXParseResult.imageBytes）为缓存共享主本，请只读使用（createPixelMap、Image 组件等消费）；不得修改其内容或对其执行 transfer / 作为 postMessage 的 transfer 参数——会使主本失效，影响后续所有同参数调用。如需修改或跨线程传递，请先自行拷贝（slice(0)）
- 自愈：主本被 transfer 破坏后，下次同参数调用自动逐出并重新渲染，功能不受影响

### 结果码说明

| 结果码 | 名称 | 说明 | 示例场景 |
|--------|------|------|----------|
| 0 | Success | 解析成功 | 正常的LaTeX公式 |
| 1 | SyntaxError | 语法错误 | 缺少参数、括号不匹配、命令拼写错误等 |
| 2 | InvalidMatrixError | 无效矩阵错误 | 矩阵列数不一致、矩阵格式错误等 |
| 3 | InvalidDelimiterError | 无效分隔符错误 | left/right不匹配、分隔符使用错误等 |
| 4 | TeXError | TeX错误 | 未定义的命令、不支持的LaTeX特性等 |
| 99 | UnknownError | 未知错误 | 其他未分类的错误 |

### 使用示例

```typescript
import { latexStringToImageWithError, TeXResultCode, LatexMathColorFormat } from '@cangjie-tpc/formula_hybrid';

// 示例1: 正常公式解析
async function parseNormalFormula() {
  const result = await latexStringToImageWithError(
    "\\frac{a}{b}",
    20,
    0xFF000000,
    0xFFFFFFFF,
    LatexMathColorFormat.COLOR_FORMAT_BGRA_8888
  );
  
  if (result.resultCode === TeXResultCode.Success) {
    console.log("解析成功");
    // 使用 result.imageBytes 创建图片
  } else {
    console.log("解析失败:", result.errorMessage);
  }
}

// 示例2: 异常公式处理
async function parseErrorFormula() {
  const result = await latexStringToImageWithError(
    "\\frac{a}{",  // 缺少右括号
    20,
    0xFF000000,
    0xFFFFFFFF,
    LatexMathColorFormat.COLOR_FORMAT_BGRA_8888
  );
  
  if (result.resultCode !== TeXResultCode.Success) {
    console.log("结果码:", result.resultCode); // TeXResultCode.SyntaxError
    console.log("错误信息:", result.errorMessage);
    console.log("原始公式:", result.formula);
  }
}

// 示例3: 根据结果码进行不同处理
async function handleFormulaWithResultCode(formula: string) {
  const result = await latexStringToImageWithError(
    formula,
    20,
    0xFF000000,
    0xFFFFFFFF,
    LatexMathColorFormat.COLOR_FORMAT_BGRA_8888
  );
  
  switch (result.resultCode) {
    case TeXResultCode.Success:
      console.log("公式解析成功");
      break;
    case TeXResultCode.SyntaxError:
      console.log("语法错误，请检查公式格式");
      break;
    case TeXResultCode.InvalidMatrixError:
      console.log("矩阵格式错误，请检查矩阵定义");
      break;
    case TeXResultCode.InvalidDelimiterError:
      console.log("分隔符错误，请检查left/right配对");
      break;
    case TeXResultCode.TeXError:
      console.log("TeX错误，可能使用了不支持的命令");
      break;
    case TeXResultCode.UnknownError:
      console.log("未知错误:", result.errorMessage);
      break;
  }
  
  return result;
}
```
