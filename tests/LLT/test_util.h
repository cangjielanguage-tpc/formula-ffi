#ifndef TEST_UTIL_H_INCLUDED
#define TEST_UTIL_H_INCLUDED

#include "common.h"
#include "latex_validator.h"

#include <cstdio>
#include <string>

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

// 测试用到的辅助函数：运行校验器、转换字符串、打印每条输入的预期和实际结果。

// 标准输出的副本。doctest 运行测试时会把标准输出重定向到它自己内部，
// 测试里写到标准输出的内容只会出现在失败断言的下面。
// main 函数在 doctest 开始运行之前调用 openReportOut() 留下这份副本，打印结果时写到这份副本上。
inline std::FILE*& reportOut() {
    static std::FILE* out = nullptr;
    return out;
}

// 留下标准输出的副本
inline void openReportOut() {
#ifdef _WIN32
    reportOut() = _fdopen(_dup(1), "w");
#else
    reportOut() = fdopen(dup(1), "w");
#endif
}

// 运行校验器并返回结果：接受时返回空串，拒绝时返回异常消息
inline std::string validatorResult(const wchar_t* latex) {
    using namespace tex;
    try {
        validateLatexFormula(latex);
        return "";
    } catch (const ex_parse& e) {
        return e.what();
    }
}

// 宽字符串转成窄字符串（UTF-8 编码），换行显示成 \n
inline std::string narrow(const std::wstring& s) {
    std::string r;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned int cp = (unsigned int)s[i];   // 码点
        // Windows 上的宽字符串里，超出 16 位范围的码点是一对代理项，合成一个码点
        if (sizeof(wchar_t) == 2 && cp >= 0xD800 && cp <= 0xDBFF && i + 1 < s.size()) {
            const unsigned int low = (unsigned int)s[i + 1];
            if (low >= 0xDC00 && low <= 0xDFFF) {
                cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
                i++;
            }
        }
        if (cp == L'\n') {
            r += "\\n";
        } else if (cp < 0x80) {
            r += (char)cp;
        } else if (cp < 0x800) {
            r += (char)(0xC0 | (cp >> 6));
            r += (char)(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            r += (char)(0xE0 | (cp >> 12));
            r += (char)(0x80 | ((cp >> 6) & 0x3F));
            r += (char)(0x80 | (cp & 0x3F));
        } else {
            r += (char)(0xF0 | (cp >> 18));
            r += (char)(0x80 | ((cp >> 12) & 0x3F));
            r += (char)(0x80 | ((cp >> 6) & 0x3F));
            r += (char)(0x80 | (cp & 0x3F));
        }
    }
    return r;
}

// 窄字符串转成宽字符串。源码按 UTF-8 编码，公式里的非 ASCII 字符也按 UTF-8 解码。
// Windows 上 wchar_t 是 16 位的，超出这个范围的码点写成代理对
inline std::wstring toWide(const char* s) {
    std::wstring r;
    for (size_t i = 0; s[i] != 0;) {
        unsigned char c = (unsigned char)s[i];
        unsigned int cp;   // 码点
        int n;             // 这个字符在 UTF-8 里占的字节数
        if (c < 0x80) {
            cp = c;
            n = 1;
        } else if ((c & 0xE0) == 0xC0) {
            cp = c & 0x1F;
            n = 2;
        } else if ((c & 0xF0) == 0xE0) {
            cp = c & 0x0F;
            n = 3;
        } else {
            cp = c & 0x07;
            n = 4;
        }
        for (int k = 1; k < n; k++) cp = (cp << 6) | ((unsigned char)s[i + k] & 0x3F);
        i += n;
        if (n < 4 || sizeof(wchar_t) > 2) {
            r += (wchar_t)cp;
        } else {
            // 代理对
            cp -= 0x10000;
            r += (wchar_t)(0xD800 + (cp >> 10));
            r += (wchar_t)(0xDC00 + (cp & 0x3FF));
        }
    }
    return r;
}

// 打印一条输入的预期和实际结果。item 说明检查的是哪一项，pass 表示实际结果与预期一致
inline void report(const char* item, const std::wstring& latex, const std::string& expected,
                   const std::string& actual, bool pass) {
    // 先把 doctest 已有的输出写出去，保证打印顺序与执行顺序一致
    std::fflush(stdout);
    std::fprintf(reportOut(), "[%s] %s | 输入：%s | 预期：%s | 实际：%s\n", pass ? "通过" : "失败", item,
                 narrow(latex).c_str(), expected.c_str(), actual.c_str());
    std::fflush(reportOut());
}

// 打印用例的名称。doctest 只在用例失败时才输出用例名称，通过的用例靠这一行区分
inline void reportCase(const char* name) {
    std::fflush(stdout);
    std::fprintf(reportOut(), "\n== 用例：%s\n", name);
    std::fflush(reportOut());
}

#endif  // TEST_UTIL_H_INCLUDED
