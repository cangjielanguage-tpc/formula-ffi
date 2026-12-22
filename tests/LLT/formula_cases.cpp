#include "doctest/doctest.h"

#include "common.h"
#include "latex.h"
#include "latex_validator.h"
#include "test_data.h"
#include "test_util.h"

#include <string>

using namespace tex;

// 一个公式一个用例，用例名称就是公式本身。
// 公式和期望结果写在 test_data.h 里，这里定义每一行数据怎样变成用例：
//   FORMULA_ACCEPT(公式, engine)          校验器接受；engine 为 true 时引擎也要能解析，
//                                         为 false 时预期引擎解析失败
//   FORMULA_REJECT(公式, 错误信息, 出错位置) 校验器拒绝，并且异常消息与预期完全一致
// 每条断言前都打印预期和实际结果。

namespace {

// 初始化引擎。LaTeX::init 重复调用时直接返回，所以每个用例开头都可以调用
void ensureInit() {
    LaTeX::init("res");
}

// 用引擎解析公式。解析成功时返回空串，失败时返回异常信息。
// 引擎不认识某个命令时，只有 isPartial 为 false 才会报错，
// 否则把这个命令当成普通文字显示，所以这里与 LaTeX::parseWithError 一样传 false
std::string engineError(const std::wstring& latex) {
    try {
        TeXRender* render = LaTeX::parse(latex, 300, 20.f, 2.f, 0, false);
        delete render;
        return "";
    } catch (const std::exception& e) {
        return e.what();
    } catch (...) {
        return "unknown exception";
    }
}

// 校验器接受的输入：校验器必须接受，引擎的解析结果必须与 engine 一致
void checkAccepted(const char* latex, bool shouldParse) {
    const std::wstring w = toWide(latex);
    reportCase(latex);
    const std::string accepted = validatorResult(w.c_str());
    report("校验器", w, "接受", accepted.empty() ? "接受" : accepted, accepted.empty());
    CHECK(accepted.empty());

    ensureInit();
    const std::string error = engineError(w);
    const std::string expected = shouldParse ? "解析成功" : "解析失败";
    const std::string actual = error.empty() ? "解析成功" : "解析失败：" + error;
    report("引擎", w, expected, actual, error.empty() == shouldParse);
    CHECK(error.empty() == shouldParse);
}

// 校验器拒绝的输入：异常消息必须与预期完全一致
void checkRejected(const char* latex, const char* message, size_t position) {
    const std::wstring w = toWide(latex);
    reportCase(latex);
    // 报错消息的格式是“错误信息 at position 位置”
    const std::string expected = std::string(message) + " at position " + std::to_string(position);
    const std::string actual = validatorResult(w.c_str());
    report("校验器", w, expected, actual.empty() ? "接受" : actual, actual == expected);
    CHECK(actual == expected);
}

// 校验器对输入必须只抛出 ex_parse
void checkThrowsExParse(const char* latex) {
    const std::wstring w = toWide(latex);
    std::string actual;
    try {
        validateLatexFormula(w);
        actual = "没有报错";
    } catch (const ex_parse&) {
        actual = "ex_parse";
    } catch (const std::exception& e) {
        actual = std::string("其它异常：") + e.what();
    } catch (...) {
        actual = "未知异常";
    }
    report("校验器", w, "ex_parse", actual, actual == "ex_parse");
    CHECK(actual == "ex_parse");
}

}  // namespace

// test_data.h 的每一行在这里展开成一个用例
#define FORMULA_ACCEPT(latex, engine) TEST_CASE(latex) { checkAccepted(latex, engine); }
#define FORMULA_REJECT(latex, message, position) \
    TEST_CASE(latex) { checkRejected(latex, message, position); }
FORMULA_ACCEPTED_CASES(FORMULA_ACCEPT)
FORMULA_REJECTED_CASES(FORMULA_REJECT)
#undef FORMULA_REJECT
#undef FORMULA_ACCEPT

TEST_CASE("空公式被拒绝") {
    // 空公式是唯一与 TeX 不同的一项：TeX 对空公式不报错
    // 空公式的报错消息不带出错位置
    reportCase("空公式被拒绝");
    const std::string actual = validatorResult(L"");
    report("校验器", L"", "Empty LaTeX formula", actual.empty() ? "接受" : actual,
           actual == "Empty LaTeX formula");
    CHECK(actual == "Empty LaTeX formula");
}

TEST_CASE("校验器只抛出 ex_parse") {
    reportCase("校验器只抛出 ex_parse");
    checkThrowsExParse("x^2^3");
    checkThrowsExParse("\\frac{a}");
}
