#include "latex_validator.h"

#include "common.h"

#include <cwchar>
#include <vector>

using namespace std;
using namespace tex;

// LaTeX 公式语法校验。校验规则与 TeX 一致：校验器报错的输入，TeX 也会报错。
// 输入是公式片段，对应 TeX 里 $...$ 内部的内容。规则如下。
//
// 一、取参数（只涉及必选参数）
//   1. 参数个数查参数表 ARGS。
//   2. 读取每个必选参数之前先跳过空格。
//   3. 下一个记号是 { 时，整个配平的花括号组是参数。可以是空组；\{ 和 \} 各算一个记号，不参与配平。
//   4. 否则只取一个记号作为参数，一个字符或一个控制序列都是一个记号。
//      作为参数的命令与外层命令能否组合不检查，交给引擎；但命令自身按同一套规则处理：
//      \left、\right、\begin、\end 的配对状态，以及它自己的参数，都和在参数表外面时一样。
//   5. 参数位置上是单独的 } 时报错。例外：\pmod、\pod 的参数组里直接出现的单参数命令（如 \pmod{\dot}）
//      在 } 前缺自己的参数时，TeX 把展开后的 ) 当成它的参数，不报错。
//   6. 必选参数没取到，输入就结束了，报错。例外：\pmod、\mod、\pod 单独出现在末尾时不报错；
//      作为参数出现的命令（\pmod\dot 里的 \dot）在末尾缺自己的参数时也不报错。
//   7. 不检查参数里的空行。
//   8. % 到行尾是注释，跳过（环境名、array 的列格式、alignedat 的 n 里也一样，注释连同换行一起消失）。
//      报错位置仍按原始输入计算。
//
// 二、可选参数 [..]
//   1. 取到第一个不在花括号组里的 ] 为止。
//   2. 直到输入结束都没有 ] 时报错。
//   3. 不检查内容。
//
// 三、执行阶段检查的项目（此外的执行阶段错误不检查，交给引擎）
//   - 上下标挂到前一个原子上。前一个原子已经有同类上标或下标时报错，' 等同于 ^ 上标。
//     字符、独立的花括号组（空组也算）、参数表里的命令、\left...\right、\begin{...} 都开始新的原子。
//     作为上下标参数的花括号组不是新的原子：组里可以再写上下标，组闭合后恢复组外的状态。
//   - ^、_ 后面没有内容，或者后面紧跟 ^（_ 之后）、_（^ 之后）、}、& 时报错。
//     ^ 后面紧跟另一个 ^ 时不报错，第二个 ^ 是上标的内容，例如 x^^2、x^2^^3。
//   - 不配对的 } 报错；公式结束时没有闭合的 { 报错。
//   - & 只能出现在数组和对齐环境里，写在花括号组里也报错。未知环境里的 & 不检查。
//   - \left 后面没有 \right、\right 前面没有 \left 时报错。
//   - \left、\right 后面必须是定界符，名单见 DELIM_CMDS 和 isDelimChar。
//   - \begin{a} 必须与同一名字的 \end{a} 配对。
//   - 环境里的列数不能超过该环境的上限，上限见 ENVS；array 由列格式参数决定，alignedat、alignat 是 2n。
//   - array 列格式里 *{k} 展开的总列数达到 STAR_COLS_LIMIT 时报错（E16）。
//   - 空字符串报错。TeX 对空公式不报错，这是唯一与 TeX 不同的一项。
//
// 四、不检查、交给引擎的内容
//   - 不在参数表里的命令的参数，包括用 \newcommand 定义的宏。
//   - mhchem 的 \ce{...} 花括号里的内容。
//   - \verb、\verb* 定界符之间的内容：原文排版，不检查里面的写法，花括号也不配对。
//   - 前面没有 \begin{a} 的 \end{a}。
//   - 不在环境表里的环境在公式结束时没有等到 \end{a}（名字对不上的 \end{a} 仍然报错）。
//   - \underaccent、\accentset 的第 1 个参数是花括号组时，组里的内容。
//
// 五、报错信息。都抛出 ex_parse，消息后面附上出错位置。
//   E1   \x: argument not found              必选参数没取到，输入就结束了；或者参数的花括号组没有闭合
//   E2   \x: argument has an extra }         参数位置上是单独的 }
//   E3   \x: optional argument not closed    可选参数没有闭合
//   E4   Unmatched opening brace '{'        公式结束时组未闭合
//   E5   Unmatched closing brace '}'        不配对的 }
//   E6   Double superscript、Double subscript
//   E7   Subscript/superscript has no content
//   E8   '&' only available in array mode
//   E9   \left has no matching \right
//   E10  \right without matching \left
//   E11  \left invalid delimiter、\right invalid delimiter
//   E12  \begin{a} has no matching \end{a}
//   E13  \begin{a}: too many columns
//   E14  Empty LaTeX formula
//   E15  \verb has no closing delimiter      \verb 的定界符（紧跟的单个字符）没有闭合，
//                                            或者内容里有换行。TeX 报 \verb ended by end of line
//   E16  \begin{array}: column format too large  列格式里 *{k} 展开的总列数达到阈值。
//                                            引擎逐层重复字符串展开，嵌套相乘会耗尽内存；
//                                            这种输入 TeX 也无法完成（实测 10^4 列可排出，≥10^5 列挂死或报错）
//
// 实现上只扫描一遍输入，不使用递归；花括号和环境的嵌套状态放在堆上的栈里，不占调用栈。

namespace {

const size_t NONE = wstring::npos;

// 参数表：命令取参数的顺序。M 表示必选参数，O 表示可选参数，* 表示可选的星号。
struct ArgInfo {
    const wchar_t* name;
    const char* sig;
    unsigned flags;
};

// 标志位的取值。FLAG_NONE 表示没有特殊处理，其它标志各自对应一种例外
const unsigned FLAG_NONE = 0;
// 第 1 个必选参数是花括号组时，不检查组里的内容（\underaccent、\accentset）
const unsigned FLAG_SKIP_FIRST = 1;
// 单独出现在输入末尾时，缺少必选参数不报错（\pmod、\mod、\pod）
const unsigned FLAG_OMIT_AT_END = 2;
// 参数组里直接出现的命令在组末尾缺自己最后一个必选参数时 TeX 不报错
// （\pmod、\pod 把参数原样传给另一个宏：\pmod{\dot}、\pmod{\sqrt} TeX 接受；\mod{\dot}、\pmod{\frac} TeX 报错）
const unsigned FLAG_LENIENT_ARG = 4;

const ArgInfo ARGS[] = {
    {L"frac", "MM", FLAG_NONE},
    {L"dfrac", "MM", FLAG_NONE},
    {L"tfrac", "MM", FLAG_NONE},
    {L"binom", "MM", FLAG_NONE},
    {L"dbinom", "MM", FLAG_NONE},
    {L"tbinom", "MM", FLAG_NONE},
    {L"cfrac", "OMM", FLAG_NONE},
    {L"genfrac", "MMMMMM", FLAG_NONE},
    {L"sqrt", "OM", FLAG_NONE},
    {L"xleftarrow", "OM", FLAG_NONE},
    {L"xrightarrow", "OM", FLAG_NONE},
    {L"stackrel", "MM", FLAG_NONE},
    {L"stackbin", "MM", FLAG_NONE},
    {L"colorbox", "MM", FLAG_NONE},
    {L"fcolorbox", "MMM", FLAG_NONE},
    {L"accentset", "MM", FLAG_SKIP_FIRST},
    {L"underaccent", "MM", FLAG_SKIP_FIRST},
    {L"cancel", "M", FLAG_NONE},
    {L"bcancel", "M", FLAG_NONE},
    {L"xcancel", "M", FLAG_NONE},
    {L"mathscr", "M", FLAG_NONE},
    {L"mathds", "M", FLAG_NONE},
    {L"shadowbox", "M", FLAG_NONE},
    {L"ovalbox", "M", FLAG_NONE},
    {L"doublebox", "M", FLAG_NONE},
    {L"undertilde", "M", FLAG_NONE},
    {L"Braket", "M", FLAG_NONE},
    {L"Set", "M", FLAG_NONE},
    {L"Bra", "M", FLAG_NONE},
    {L"Ket", "M", FLAG_NONE},
    {L"overset", "MM", FLAG_NONE},
    {L"underset", "MM", FLAG_NONE},
    {L"sideset", "MMM", FLAG_NONE},
    {L"prescript", "MMM", FLAG_NONE},
    {L"rule", "OMM", FLAG_NONE},
    {L"rotatebox", "OMM", FLAG_NONE},
    {L"scalebox", "MOM", FLAG_NONE},
    {L"resizebox", "*MMM", FLAG_NONE},
    {L"raisebox", "MOOM", FLAG_NONE},
    {L"parbox", "OOOMM", FLAG_NONE},
    {L"makebox", "OOM", FLAG_NONE},
    {L"framebox", "OOM", FLAG_NONE},
    {L"reflectbox", "M", FLAG_NONE},
    {L"fbox", "M", FLAG_NONE},
    {L"boxed", "M", FLAG_NONE},
    {L"smash", "OM", FLAG_NONE},
    {L"hat", "M", FLAG_NONE},
    {L"tilde", "M", FLAG_NONE},
    {L"acute", "M", FLAG_NONE},
    {L"grave", "M", FLAG_NONE},
    {L"ddot", "M", FLAG_NONE},
    {L"dot", "M", FLAG_NONE},
    {L"bar", "M", FLAG_NONE},
    {L"breve", "M", FLAG_NONE},
    {L"check", "M", FLAG_NONE},
    {L"vec", "M", FLAG_NONE},
    {L"mathring", "M", FLAG_NONE},
    {L"widehat", "M", FLAG_NONE},
    {L"widetilde", "M", FLAG_NONE},
    {L"dddot", "M", FLAG_NONE},
    {L"ddddot", "M", FLAG_NONE},
    {L"d", "M", FLAG_NONE},
    {L"b", "M", FLAG_NONE},
    {L"overline", "M", FLAG_NONE},
    {L"underline", "M", FLAG_NONE},
    {L"overbrace", "M", FLAG_NONE},
    {L"underbrace", "M", FLAG_NONE},
    {L"overrightarrow", "M", FLAG_NONE},
    {L"overleftarrow", "M", FLAG_NONE},
    {L"overleftrightarrow", "M", FLAG_NONE},
    {L"underrightarrow", "M", FLAG_NONE},
    {L"underleftarrow", "M", FLAG_NONE},
    {L"underleftrightarrow", "M", FLAG_NONE},
    {L"text", "M", FLAG_NONE},
    {L"mbox", "M", FLAG_NONE},
    {L"textit", "M", FLAG_NONE},
    {L"textbf", "M", FLAG_NONE},
    {L"textsf", "M", FLAG_NONE},
    {L"texttt", "M", FLAG_NONE},
    {L"textrm", "M", FLAG_NONE},
    {L"textsc", "M", FLAG_NONE},
    {L"textcircled", "M", FLAG_NONE},
    {L"textsuperscript", "M", FLAG_NONE},
    {L"textsubscript", "M", FLAG_NONE},
    {L"mathbf", "M", FLAG_NONE},
    {L"mathit", "M", FLAG_NONE},
    {L"mathrm", "M", FLAG_NONE},
    {L"mathsf", "M", FLAG_NONE},
    {L"mathtt", "M", FLAG_NONE},
    {L"mathbb", "M", FLAG_NONE},
    {L"mathcal", "M", FLAG_NONE},
    {L"mathfrak", "M", FLAG_NONE},
    {L"boldsymbol", "M", FLAG_NONE},
    {L"bold", "M", FLAG_NONE},
    {L"frak", "M", FLAG_NONE},
    {L"Bbb", "M", FLAG_NONE},
    {L"oldstylenums", "M", FLAG_NONE},
    {L"mathop", "M", FLAG_NONE},
    {L"mathbin", "M", FLAG_NONE},
    {L"mathrel", "M", FLAG_NONE},
    {L"mathopen", "M", FLAG_NONE},
    {L"mathclose", "M", FLAG_NONE},
    {L"mathpunct", "M", FLAG_NONE},
    {L"mathord", "M", FLAG_NONE},
    {L"mathinner", "M", FLAG_NONE},
    {L"operatorname", "M", FLAG_NONE},
    {L"phantom", "M", FLAG_NONE},
    {L"hphantom", "M", FLAG_NONE},
    {L"vphantom", "M", FLAG_NONE},
    {L"llap", "M", FLAG_NONE},
    {L"rlap", "M", FLAG_NONE},
    {L"clap", "M", FLAG_NONE},
    {L"mathllap", "M", FLAG_NONE},
    {L"mathrlap", "M", FLAG_NONE},
    {L"mathclap", "M", FLAG_NONE},
    {L"substack", "M", FLAG_NONE},
    {L"pmod", "M", FLAG_OMIT_AT_END | FLAG_LENIENT_ARG},
    {L"mod", "M", FLAG_OMIT_AT_END},
    {L"pod", "M", FLAG_OMIT_AT_END | FLAG_LENIENT_ARG},
};

// \left、\right 后面允许的定界符命令
const wchar_t* const DELIM_CMDS[] = {
    L"langle",   L"rangle",   L"lbrace",    L"rbrace",   L"lfloor",   L"rfloor",
    L"lceil",    L"rceil",    L"vert",      L"Vert",     L"lvert",    L"rvert",
    L"lVert",    L"rVert",    L"lgroup",    L"rgroup",   L"lmoustache", L"rmoustache",
    L"arrowvert", L"Arrowvert", L"bracevert", L"ulcorner", L"urcorner", L"llcorner",
    L"lrcorner", L"uparrow",  L"downarrow", L"updownarrow", L"Uparrow", L"Downarrow",
    L"Updownarrow", L"backslash", L"lbrack", L"rbrack",
};

// 环境表：各环境的列数上限。limit 为 -1 表示没有上限。
struct EnvInfo {
    const wchar_t* name;
    int limit;
};

const EnvInfo ENVS[] = {
    {L"matrix", 10},        {L"pmatrix", 10},    {L"bmatrix", 10},    {L"Bmatrix", 10},
    {L"vmatrix", 10},       {L"Vmatrix", 10},    {L"smallmatrix", -1}, {L"cases", 2},
    {L"gathered", 1},       {L"gather", 1},      {L"multline", 1},   {L"split", 2},
    {L"aligned", -1},       {L"align", -1},      {L"flalign", -1},
};

// 不在 ENVS 里的环境，不检查列数
const int ENV_UNKNOWN = -1;
// 列格式里 *{k}{..} 嵌套相乘的倍数上限。列数上限只用来和一行里 & 的个数比较，超过这个数等于没有上限
const int COLS_CAP = 1 << 20;
// 列格式里 *{k} 展开的总列数阈值。引擎逐层重复字符串展开，嵌套相乘没有总预算，会耗尽内存。
// TeX Live 实测：10^4 列可以排出，≥10^5 列挂死或报错，取 10^5 留 10 倍余量；
// 拒绝的都是 TeX 也无法完成的输入，不会误拒 TeX 能实际排出的公式
const int STAR_COLS_LIMIT = 100000;
// 上限由列格式参数决定
const int ENV_ARRAY = -2;
// 上限是 2n，n 取自 \begin{alignedat}{n}
const int ENV_ALIGNEDAT = -3;
// 输入里 [start, end) 是否与 name 相同
bool sameName(const wstring& s, size_t start, size_t end, const wchar_t* name) {
    const size_t len = end - start;
    size_t i = 0;
    while (i < len && name[i] != 0 && name[i] == s[start + i]) i++;
    return i == len && name[i] == 0;
}

bool isLetter(wchar_t c) {
    return c < 128 && ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z'));
}

bool isDigit(wchar_t c) {
    return c >= L'0' && c <= L'9';
}

// \left、\right 后面允许的定界符字符
bool isDelimChar(wchar_t c) {
    return c == L'(' || c == L')' || c == L'[' || c == L']' || c == L'.' || c == L'|' ||
           c == L'<' || c == L'>' || c == L'/';
}

bool isDelimCmd(const wstring& s, size_t start, size_t end) {
    for (const wchar_t* d : DELIM_CMDS)
        if (sameName(s, start, end, d)) return true;
    return false;
}

const ArgInfo* findArgInfo(const wstring& s, size_t start, size_t end) {
    for (const ArgInfo& a : ARGS)
        if (sameName(s, start, end, a.name)) return &a;
    return nullptr;
}

// 环境在 ENVS 里的下标；array 和 alignedat 返回 ENV_ARRAY、ENV_ALIGNEDAT，其它返回 ENV_UNKNOWN
int findEnv(const wstring& name) {
    if (name == L"array") return ENV_ARRAY;
    if (name == L"alignedat" || name == L"alignat") return ENV_ALIGNEDAT;
    const size_t count = sizeof(ENVS) / sizeof(ENVS[0]);
    for (size_t i = 0; i < count; i++)
        if (name == ENVS[i].name) return (int)i;
    return ENV_UNKNOWN;
}
struct Validator {
    // 没有闭合的花括号组。argCmdPos 不是 NONE 时，这个组是某个命令的必选参数。
    struct Brace {
        size_t pos;        // { 的位置
        size_t argCmdPos;  // 以这个组为参数的命令的起始位置
        int leftCount;     // 进入这个组之前的 \left 计数
        size_t leftPos;    // 进入这个组之前，第一个没有配对的 \left 的位置
        int cols;          // 进入这个组之前，当前行里 & 的个数
        bool keep;         // 这个组是 ^ 或 _ 的参数，或者是作为 ^ 或 _ 参数的命令的参数
        bool savedSup;     // 进入这个组之前的上标状态，组闭合后恢复（见文件开头的“执行阶段检查的项目”）
        bool savedSub;     // 进入这个组之前的下标状态
        // 这个组是必选参数时，组闭合后继续读取该命令后面的参数
        const ArgInfo* contArg;  // 命令的参数表项
        size_t contCmd;          // 命令的起始位置
        int contIdx;             // 下一个参数在参数表项里的位置
        bool contFromArg;        // 续帧是否来自参数位置上的命令（见 ArgFrame::fromArg）
        // 压入这个组时帧栈里已有的帧数。这些帧的命令在等这个组闭合（组的后面才是它们剩下的参数），
        // 组闭合之前 readArgsLoop 不能处理它们，否则会把组里的记号当成外层命令的参数
        size_t frameFloor;
    };

    // 没有结束的环境
    struct Env {
        size_t pos;         // \begin 的位置
        wstring name;       // 环境名（去掉 % 注释后的内容）；不是花括号组时为空
        size_t braceDepth;  // 进入环境时花括号的嵌套层数
        int limit;          // 进入环境之前的列数上限
        int cols;           // 进入环境之前，当前行里 & 的个数
        int leftCount;      // 进入环境之前的 \left 计数
    };

    // 待读取参数的命令：参数表里的命令，参数还没读完。
    // 参数位置上又是命令时，内层命令先处理，外层命令剩下的参数压在这里，处理完再继续读。
    // 用这个栈代替函数的递归调用，嵌套层数再深也不占调用栈
    struct ArgFrame {
        size_t cmdPos;       // 命令的起始位置（反斜杠）
        const ArgInfo* a;    // 参数表项
        bool keep;           // 处理期间是否保留上下标状态
        int idx;             // 下一个要读的参数在参数表项里的位置
        // 这个命令是作为另一个命令的必选参数出现的（\pmod\dot 里的 \dot）。
        // TeX 读参数时不执行命令，它在输入末尾缺自己的参数时 TeX 不一定报错，不能在这里拒绝
        bool fromArg;
    };

    const wstring& s;
    const size_t n;
    size_t p;
    vector<Brace> braces;
    vector<Env> envs;
    vector<ArgFrame> frames;

    int limit;       // 当前环境的列数上限，负数表示没有上限
    int cols;        // 当前行里 & 的个数，列数是 cols + 1
    int leftCount;   // 当前花括号层级里没有配对的 \left 个数
    size_t leftPos;  // 当前层级第一个没有配对的 \left 的位置
    bool supCaret;         // 已经有 ^ 上标
    bool sub;             // 已经有下标
    // 接下来的一个记号是 ^ 或 _ 的参数：处理它之后保留上下标状态。
    // 参数是花括号组时保留到组闭合，是命令时保留到命令的参数读取完
    bool scriptArgNext;

    explicit Validator(const wstring& latex)
        : s(latex), n(latex.size()), p(0), limit(ENV_UNKNOWN), cols(0), leftCount(0), leftPos(0),
          supCaret(false), sub(false), scriptArgNext(false) {}

    [[noreturn]] void fail(const string& msg, size_t pos) const {
        throw ex_parse(msg + " at position " + to_string(pos));
    }

    // 输入里的一段。命令名和环境名都是 ASCII 字符
    string text(size_t start, size_t end) const {
        string r;
        for (size_t i = start; i < end; i++) r += (char)s[i];
        return r;
    }

    string narrow(const wstring& w) const {
        string r;
        for (wchar_t c : w) r += (char)c;
        return r;
    }

    // 以 pos 为起始位置的命令名，不含反斜杠
    string cmdName(size_t pos) const {
        size_t q = pos + 1;
        while (q < n && isLetter(s[q])) q++;
        return text(pos + 1, q);
    }

    // 跳过空白和 % 注释
    void skipBlank() {
        while (p < n) {
            wchar_t c = s[p];
            if (c == L'%')
                while (p < n && s[p] != L'\n') p++;
            else if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n' || c == L'\f' || c == L'\v')
                p++;
            else
                break;
        }
    }

    // 清除上下标状态
    void resetScript() {
        supCaret = false;
        sub = false;
    }

    // 把当前位置的 { 压栈并越过它。contArg 不是空指针时，组闭合后继续读取命令后面的参数。
    // keep 为 true 表示这个组是上下标的参数：组里的上下标状态从空白开始，组闭合后恢复进入之前的状态。
    // 其它组是一个新的原子，进入时清除上下标状态
    void pushBrace(size_t argCmdPos, bool keep, const ArgInfo* contArg = nullptr, size_t contCmd = 0,
                   int contIdx = 0) {
        Brace b = {p, argCmdPos, leftCount, leftPos, cols, keep, supCaret, sub, contArg, contCmd, contIdx, false, 0};
        braces.push_back(b);
        resetScript();
        p++;
    }

    // 关闭当前位置的 } 并越过它
    void closeBrace() {
        if (braces.empty()) fail("Unmatched closing brace '}'", p);  // E5
        const Brace b = braces.back();
        braces.pop_back();
        p++;
        // 这个组里打开的 \left 没有在组里关闭
        if (leftCount > b.leftCount) fail("\\left has no matching \\right", leftPos);  // E9
        leftCount = b.leftCount;
        leftPos = b.leftPos;
        cols = b.cols;
        // 作为上下标参数的组闭合后，这个组挂在前一个原子上，恢复组外的状态。
        // 其它的组是一个新的原子，组闭合后清除上下标状态
        if (b.keep) {
            supCaret = b.savedSup;
            sub = b.savedSub;
        } else {
            resetScript();
        }
        // 这个组是一个必选参数，继续读取同一个命令后面的参数
        if (b.contArg != nullptr) {
            frames.push_back(ArgFrame{b.contCmd, b.contArg, b.keep, b.contIdx, b.contFromArg});
            readArgsLoop();
        }
    }

    void handleAmp() {
        // & 只能直接出现在环境的单元里，写在花括号组里 TeX 也报错
        if (envs.empty() || braces.size() > envs.back().braceDepth)
            fail("'&' only available in array mode", p);  // E8
        // 当前列数是 cols + 1，& 之后再增加一列
        if (limit >= 0 && cols + 2 > limit)  // E13
            fail("\\begin{" + narrow(envs.back().name) + "}: too many columns", p);
        cols++;
        // 新的一列是一个新的单元，上一个单元格的上下标状态不留到下一列
        resetScript();
    }
    void handleScript(wchar_t c) {
        const size_t op = p;
        if (c == L'\'') {
            // 撇号等同于上标。连续的撇号可以叠加，只有前面已经是 ^ 上标时才报错
            if (supCaret) fail("Double superscript", op);  // E6
            // 撇号处在 ^ 或 _ 参数的位置时，参数到此取完，标志不能留给下一个原子
            scriptArgNext = false;
            p++;
            return;
        }
        p++;
        skipBlank();
        // 后面没有内容，或者后面紧跟 } 或 &，TeX 报 Missing { inserted
        if (p >= n || s[p] == L'}' || s[p] == L'&' || s[p] == (c == L'^' ? L'_' : L'^'))
            fail("Subscript/superscript has no content", op);  // E7
        // ^ 后面紧跟另一个 ^ 时 TeX 不报错：第二个 ^ 是上标的内容，不是新的上标，例如 x^^2、x^2^^3
        if (c == L'^' && s[p] == L'^') {
            p++;
            return;
        }
        if (c == L'^') {
            if (supCaret) fail("Double superscript", op);  // E6
            supCaret = true;
        } else {
            if (sub) fail("Double subscript", op);  // E6
            sub = true;
        }
        // 接下来的记号是 ^ 或 _ 的参数，处理它之后保留上下标状态
        if (s[p] == L'\\' && p + 1 < n && !isLetter(s[p + 1])) return;  // 控制符号按普通原子处理
        scriptArgNext = true;
    }

    // 可选参数 [..]：取到第一个不在花括号组里的 ] 为止，不检查内容
    void readOptional(size_t cmdPos) {
        skipBlank();
        if (p >= n || s[p] != L'[') return;
        const size_t open = p;
        p++;
        int depth = 0;
        while (p < n) {
            wchar_t c = s[p];
            if (c == L'\\') {
                p += 2;  // 控制符号，或控制序列的前两个字符
            } else if (c == L'%') {
                skipBlank();
            } else {
                if (c == L'{')
                    depth++;
                else if (c == L'}') {
                    if (depth > 0) depth--;
                } else if (c == L']' && depth == 0) {
                    p++;
                    return;
                }
                p++;
            }
        }
        fail("\\" + cmdName(cmdPos) + ": optional argument not closed", open);  // E3
    }

    // 读取一个必选参数。返回值：
    //   0 已取到，继续读这个命令后面的参数
    //   1 这个参数是花括号组，等组闭合后再读后面的参数；或者输入在参数取完前结束
    //   2 取到的是一个命令，cmdPos 带回它的位置，由调用方按状态机处理这个命令
    int readMandatory(const ArgFrame& f, size_t& cmdPos) {
        skipBlank();
        if (p >= n) {
            // 例外 1：\pmod、\mod、\pod 单独出现在末尾时 TeX 不报错
            if (f.a->flags & FLAG_OMIT_AT_END) return 1;
            // 例外 2：参数位置上的命令（\pmod\dot 里的 \dot）在末尾缺自己的参数时，
            // TeX 只把它当成一个记号交给外层命令，不一定报错（\pmod\dot TeX 接受），交给引擎；
            // 外层命令自己缺参数仍然由外层帧报错
            if (f.fromArg) return 0;
            fail("\\" + cmdName(f.cmdPos) + ": argument not found", n);  // E1
        }
        wchar_t c = s[p];
        if (c == L'{') {
            // 整个组是这个参数，命令后面的参数等组闭合后再读取
            pushBrace(f.cmdPos, f.keep, f.a, f.cmdPos, f.idx + 1);
            braces.back().contFromArg = f.fromArg;
            return 1;
        }
        if (c == L'}') {
            // \pmod{\dot}：\pmod、\pod 把参数原样放进 (…)，例如 \pmod#1{\pod{{\operator@font mod}\mkern6mu#1}}，
            // 参数组里直接出现的命令缺自己最后一个参数时，TeX 把 ) 当成它的参数，不报错，交给引擎。
            // 这个组在外面第几层都一样（\frac{\pmod{\dot}}{b} TeX 也接受）。
            // 命令自己后面还有参数（\pmod{\frac}）、或者组里还嵌套着别的组（\pmod{{\dot}}，\dot 后面紧跟 }）时 TeX 报错
            if (f.a->sig[f.idx + 1] == 0 && !braces.empty() && braces.back().contArg != nullptr &&
                (braces.back().contArg->flags & FLAG_LENIENT_ARG))
                return 0;
            fail("\\" + cmdName(f.cmdPos) + ": argument has an extra }", p);  // E2
        }
        // 单个记号作为参数。这个记号是命令时，它与外层命令能否组合不检查，交给引擎
        if (c == L'\\' && p + 1 < n && isLetter(s[p + 1])) {
            // \underaccent、\accentset 的第 1 个参数是被传送的重音命令（accents 宏包的写法），
            // 它不取自己的参数，只跳过命令名，后面的花括号组是外层命令的下一个参数
            if (f.idx == 0 && (f.a->flags & FLAG_SKIP_FIRST)) {
                p++;
                while (p < n && isLetter(s[p])) p++;
                return 0;
            }
            cmdPos = p;
            p++;
            return 2;
        }
        p += (c == L'\\' && p + 1 < n) ? 2 : 1;
        return 0;
    }

    // 读取帧栈里各命令的参数，直到栈空或者有参数要等花括号组闭合。
    // 参数位置上又是命令时，先把当前命令剩下的参数留在栈里，转去处理那个命令（它可能再压入新的帧），
    // 处理完回到栈顶继续读。整个过程中只有循环，没有函数的递归调用。
    // 返回时要么栈空，要么栈里还剩的帧都在等当前最内层花括号组闭合，由 closeBrace 续读。
    // 组扫描期间主循环遇到新命令时也会调到这里，只能处理这个组压入之后新加的帧（见 Brace::frameFloor）
    size_t frameFloor() const { return braces.empty() ? 0 : braces.back().frameFloor; }

    void readArgsLoop() {
        while (frames.size() > frameFloor()) {
            ArgFrame& f = frames.back();
            const char t = f.a->sig[f.idx];
            if (t == 0) {  // 这个命令的参数读完了
                frames.pop_back();
                continue;
            }
            if (t == 'O') {
                readOptional(f.cmdPos);
                f.idx++;
                continue;
            }
            if (t == '*') {
                skipBlank();
                if (p < n && s[p] == L'*') p++;
                f.idx++;
                continue;
            }
            size_t cmdPos = 0;
            const size_t braceDepth = braces.size();
            const int r = readMandatory(f, cmdPos);
            if (r == 1) {
                // 参数是花括号组：组里的内容要由主循环扫描，组闭合时 closeBrace 再把这个命令
                // 剩下的参数重新压栈。外层命令的帧留在栈里等这个组闭合，组闭合之前不处理它们。
                // 参数允许省略且输入已结束时没有压组，这里只把当前命令的帧去掉
                frames.pop_back();
                if (braces.size() > braceDepth) braces.back().frameFloor = frames.size();
                return;
            }
            if (r == 0) {
                f.idx++;
                continue;
            }
            // 参数是单个记号的命令：先记下这个命令的 keep，当前命令的这项参数已经取到
            const bool keep = f.keep;
            f.idx++;
            // dispatchControl 会往 frames 里压入新的帧，之前取得的引用 f 从这里起不能再使用
            if (f.a->sig[f.idx] == 0) frames.pop_back();
            dispatchControl(cmdPos, keep, true);
        }
    }
    // 读取 \left 或 \right 后面的定界符
    void readDelimiter(bool isLeft) {
        skipBlank();
        const string who = isLeft ? "\\left" : "\\right";
        if (p >= n) fail(who + " invalid delimiter", p);  // E11
        wchar_t c = s[p];
        if (c != L'\\') {
            if (!isDelimChar(c)) fail(who + " invalid delimiter", p);  // E11
            p++;
            return;
        }
        if (p + 1 >= n) fail(who + " invalid delimiter", p);  // E11
        if (isLetter(s[p + 1])) {
            size_t q = p + 1;
            while (q < n && isLetter(s[q])) q++;
            if (!isDelimCmd(s, p + 1, q)) fail(who + " invalid delimiter", p);  // E11
            p = q;
            return;
        }
        // 控制符号 \{ \} \|
        wchar_t d = s[p + 1];
        if (d != L'{' && d != L'}' && d != L'|') fail(who + " invalid delimiter", p);  // E11
        p += 2;
    }

    // 读取 \begin 或 \end 的参数，即环境名（去掉 % 注释）。返回 false 表示环境名不是花括号组，无法识别
    bool readEnvName(size_t cmdPos, wstring& name) {
        skipBlank();
        const string who = "\\" + cmdName(cmdPos);
        if (p >= n) fail(who + ": argument not found", n);  // E1
        if (s[p] == L'{') {
            const size_t open = p;
            p++;
            while (p < n && s[p] != L'}') {
                if (s[p] == L'%') {
                    // 注释连同换行一起消失
                    while (p < n && s[p] != L'\n') p++;
                    if (p < n) p++;
                } else {
                    name += s[p];
                    p++;
                }
            }
            if (p >= n) fail(who + ": argument not found", open);  // E1
            p++;
            return true;
        }
        // 不带花括号的单个记号，按未知环境处理
        if (s[p] == L'\\' && p + 1 < n && isLetter(s[p + 1])) {
            p++;
            while (p < n && isLetter(s[p])) p++;
        } else {
            p += (s[p] == L'\\' && p + 1 < n) ? 2u : 1u;
        }
        return false;
    }

    // array 的列数上限等于列格式参数里的列数，例如 {cc|c} 是 3，{*{2}{c}} 是 2。
    // cmdPos 是 \begin 的位置，*{k} 展开的总列数过大时报错用
    int arrayLimit(size_t cmdPos) {
        skipBlank();
        if (p >= n || s[p] != L'{') return ENV_UNKNOWN;
        p++;
        int depth = 1;     // 花括号层数，包括列格式自己的花括号
        int columns = 0;
        int starCols = 0;  // *{k} 展开出来的总列数，只统计倍数大于 1 的列记号
        int pending = 1;   // *{k}{..} 里的 k，作用于紧随其后的花括号组
        int colDepth = 1;  // 列说明所在的层数；*{k}{..} 里那一层也算
        bool afterStar = false;
        vector<int> mult;  // mult.back() 是当前花括号层级的倍数
        mult.push_back(1);
        while (p < n) {
            wchar_t c = s[p];
            if (c == L'%') {
                while (p < n && s[p] != L'\n') p++;
                continue;
            }
            if (c == L'\\') {
                p += 2;
                continue;
            }
            if (c == L'{') {
                // 倍数只用来和列数比较，乘积封顶在 COLS_CAP，避免 *{999}{*{999}{...}} 层层相乘溢出
                mult.push_back(mult.back() > COLS_CAP / pending ? COLS_CAP : mult.back() * pending);
                pending = 1;
                depth++;
                if (afterStar) colDepth = depth;
                afterStar = false;
            } else if (c == L'}') {
                if (depth == 1) {
                    p++;
                    return columns > 0 ? columns : ENV_UNKNOWN;
                }
                depth--;
                if (mult.size() > 1) mult.pop_back();
                if (depth < colDepth) colDepth = depth;
            } else if (c == L'*') {
                // 越过 {k}，k 是其中的整数
                pending = 1;
                afterStar = true;
                if (p + 1 < n && s[p + 1] == L'{') {
                    size_t q = p + 2;
                    int k = 0;
                    // 引擎单层 *{k} 的上限是 10000，k 大于 10000 时引擎自己报错；
                    // 累计到 10000 以上就不再乘，位数再多也不会溢出
                    while (q < n && s[q] != L'}') {
                        if (s[q] == L'%') {
                            while (q < n && s[q] != L'\n') q++;
                            if (q < n) q++;
                            continue;
                        }
                        if (isDigit(s[q]) && k <= 10000) k = k * 10 + (int)(s[q] - L'0');
                        q++;
                    }
                    if (q < n && k > 0 && k <= 10000) {
                        pending = k;
                        p = q;
                    }
                }
            } else if (depth == colDepth &&
                       (c == L'c' || c == L'l' || c == L'r' ||
                        ((c == L'p' || c == L'm' || c == L'b') && p + 1 < n && s[p + 1] == L'{'))) {
                // c l r 各是一列；p{..} m{..} b{..} 带一个宽度参数，也是一列。
                // *{k} 后面不跟花括号组时，倍数作用于紧随的单个列记号（*{2}c 等于 cc）
                int m = mult.back();
                if (afterStar) {
                    m = m > COLS_CAP / pending ? COLS_CAP : m * pending;
                    pending = 1;
                    afterStar = false;
                }
                // m > 1 只可能来自 *{k} 展开。累计展开的总列数，达到阈值时
                // 引擎展开会耗尽内存，TeX 也无法完成，直接拒绝
                if (m > 1) {
                    starCols = starCols > COLS_CAP - m ? COLS_CAP : starCols + m;
                    if (starCols >= STAR_COLS_LIMIT)
                        fail("\\begin{array}: column format too large", cmdPos);  // E16
                }
                columns = columns > COLS_CAP - m ? COLS_CAP : columns + m;
            }
            p++;
        }
        // 列格式没有闭合，按没有上限处理，交给引擎
        return ENV_UNKNOWN;
    }

    // alignedat、alignat 的列数上限是 2n，n 取自 {n}
    int alignedatLimit() {
        skipBlank();
        if (p >= n) return ENV_UNKNOWN;
        int k = 0;
        bool found = false;
        if (s[p] == L'{') {
            size_t q = p + 1;
            while (q < n && s[q] != L'}') {
                // 只关心 k 是否小于 1000，累计到 1000 以上就不再乘，位数再多也不会溢出
                if (s[q] == L'%') {
                    while (q < n && s[q] != L'\n') q++;
                    if (q < n) q++;
                    continue;
                }
                if (isDigit(s[q])) {
                    if (k < 1000) k = k * 10 + (int)(s[q] - L'0');
                    found = true;
                }
                q++;
            }
            if (q < n) p = q + 1;
        } else if (isDigit(s[p])) {
            k = (int)(s[p] - L'0');
            found = true;
            p++;
        }
        return (found && k < 1000) ? 2 * k : ENV_UNKNOWN;
    }
    void handleBegin(size_t cmdPos) {
        wstring name;
        const bool named = readEnvName(cmdPos, name);
        int newLimit = ENV_UNKNOWN;
        if (named) {
            const int kind = findEnv(name);
            if (kind == ENV_ARRAY)
                newLimit = arrayLimit(cmdPos);
            else if (kind == ENV_ALIGNEDAT)
                newLimit = alignedatLimit();
            else if (kind >= 0)
                newLimit = ENVS[kind].limit;
        }
        Env e = {cmdPos, name, braces.size(), limit, cols, leftCount};
        envs.push_back(e);
        limit = newLimit;
        cols = 0;
        resetScript();
    }

    void handleEnd(size_t cmdPos) {
        wstring name;
        const bool named = readEnvName(cmdPos, name);
        if (envs.empty()) return;  // 前面没有 \begin，交给引擎
        const Env e = envs.back();
        // 环境名与环境开始时不一致
        if (!(named && !e.name.empty() && name == e.name)) {
            const string nm = narrow(e.name);
            fail("\\begin{" + nm + "} has no matching \\end{" + nm + "}", e.pos);  // E12
        }
        if (leftCount > e.leftCount) fail("\\left has no matching \\right", leftPos);  // E9
        envs.pop_back();
        limit = e.limit;
        cols = e.cols;
        resetScript();
    }

    // 越过当前位置的花括号组（含两侧的花括号），不检查组里的内容。当前位置必须是 {
    void skipGroup() {
        int depth = 0;
        while (p < n) {
            wchar_t c = s[p];
            if (c == L'\\') {
                p += 2;  // 控制符号，或控制序列的前两个字符
            } else if (c == L'%') {
                skipBlank();
            } else {
                if (c == L'{') depth++;
                else if (c == L'}' && --depth == 0) {
                    p++;
                    return;
                }
                p++;
            }
        }
    }

    void handleControl() {
        const size_t start = p;
        // 接下来的记号是 ^ 或 _ 的参数时，处理它之后保留上下标状态
        const bool keep = scriptArgNext;
        scriptArgNext = false;
        p++;
        dispatchControl(start, keep);
        // 命令的参数（包括参数位置上又是命令时压入的内层命令的参数）在这里读取
        readArgsLoop();
    }

    // 处理一个控制命令：p 指在反斜杠后面的字符上，start 是反斜杠的位置。
    // keep 为 true 表示这个命令处在 ^ 或 _ 参数的位置，处理之后保留上下标状态
    void dispatchControl(size_t start, bool keep, bool fromArg = false) {
        if (p >= n) return;  // 输入以反斜杠结尾，交给引擎
        if (!isLetter(s[p])) {
            // 控制符号，例如 \{ \| \\ \,
            if (s[p] == L'\\') cols = 0;  // \\ 换行，列数从新的一行重新计
            p++;
            resetScript();
            return;
        }
        while (p < n && isLetter(s[p])) p++;
        const size_t nameStart = start + 1;
        const size_t nameEnd = p;
        // \cr、\crcr 是 TeX 的换行原语，在对齐环境里和 \\ 一样换行，列数从新的一行重新计
        if (sameName(s, nameStart, nameEnd, L"cr") || sameName(s, nameStart, nameEnd, L"crcr"))
            cols = 0;
        if (sameName(s, nameStart, nameEnd, L"left")) {
            readDelimiter(true);
            if (leftCount == 0) leftPos = start;
            leftCount++;
            resetScript();
        } else if (sameName(s, nameStart, nameEnd, L"right")) {
            readDelimiter(false);
            if (leftCount == 0) fail("\\right without matching \\left", start);  // E10
            leftCount--;
            resetScript();
        } else if (sameName(s, nameStart, nameEnd, L"begin")) {
            handleBegin(start);
        } else if (sameName(s, nameStart, nameEnd, L"end")) {
            handleEnd(start);
        } else if (sameName(s, nameStart, nameEnd, L"ce")) {
            // mhchem 的 \ce{...}：花括号里的内容不是普通公式的写法，不检查，整体交给引擎
            skipBlank();
            if (p < n && s[p] == L'{') {
                skipGroup();
                resetScript();
            }
        } else if (sameName(s, nameStart, nameEnd, L"verb")) {
            // \verb、\verb* 用紧跟的单个字符做定界符，定界符之间是原文：不检查里面的写法，花括号也不配对。
            // 没有定界符、到输入结束都没有闭合、或者内容里有换行时，TeX 报 \verb ended by end of line
            skipBlank();
            if (p < n && s[p] == L'*') p++;
            skipBlank();
            if (p >= n || s[p] == L'\n' || s[p] == L'\r') fail("\\verb has no closing delimiter", p);  // E15
            const wchar_t delim = s[p++];
            while (p < n && s[p] != delim && s[p] != L'\n' && s[p] != L'\r') p++;
            if (p >= n || s[p] != delim) fail("\\verb has no closing delimiter", p);  // E15
            p++;
            if (!keep) resetScript();
        } else {
            const ArgInfo* a = findArgInfo(s, nameStart, nameEnd);
            // \underaccent、\accentset 的第 1 个参数是被传送的重音命令，不取自己的参数：
            // 是花括号组时不检查组里的内容（下面的分支）；是单个命令时只跳过命令名（readMandatory）
            if (a != nullptr && (a->flags & FLAG_SKIP_FIRST)) {
                skipBlank();
                if (p < n && s[p] == L'{') {
                    skipGroup();
                    frames.push_back(ArgFrame{start, a, keep, 1, fromArg});
                    if (!keep) resetScript();
                    return;
                }
            }
            // 参数交给 readArgsLoop 读取：参数位置上又是命令时，处理的顺序由帧栈保证
            if (a != nullptr) frames.push_back(ArgFrame{start, a, keep, 0, fromArg});
            if (!keep) resetScript();
        }
    }
    void run() {
        while (p < n) {
            wchar_t c = s[p];
            if (c == L'\\') {
                handleControl();
                continue;
            }
            if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n' || c == L'\f' || c == L'\v' ||
                c == L'%') {
                skipBlank();
                continue;
            }
            switch (c) {
                case L'{': {
                    // 作为 ^ 或 _ 参数的组，闭合之后保留上下标状态
                    const bool keep = scriptArgNext;
                    scriptArgNext = false;
                    pushBrace(NONE, keep);
                    braces.back().frameFloor = frames.size();
                    break;
                }
                case L'}':
                    closeBrace();
                    break;
                case L'&':
                    handleAmp();
                    p++;
                    break;
                case L'^':
                case L'_':
                case L'\'':
                    handleScript(c);
                    break;
                default:
                    // 这个字符是 ^ 或 _ 的参数时不重置上下标状态
                    if (scriptArgNext) scriptArgNext = false;
                    else resetScript();
                    p++;
            }
        }
        if (!braces.empty()) {
            // 先找没有闭合的必选参数组，从最内层找起，与 TeX 报告的最内层命令一致
            for (size_t i = braces.size(); i-- > 0;) {
                const Brace& b = braces[i];
                if (b.argCmdPos != NONE)  // E1
                    fail("\\" + cmdName(b.argCmdPos) + ": argument not found", b.pos);
            }
            fail("Unmatched opening brace '{'", braces[0].pos);  // E4
        }
        if (leftCount > 0) fail("\\left has no matching \\right", leftPos);  // E9
        for (const Env& e : envs) {
            // 只报告表里的环境，其它环境交给引擎
            if (!e.name.empty() && findEnv(e.name) != ENV_UNKNOWN) {
                const string name = narrow(e.name);
                fail("\\begin{" + name + "} has no matching \\end{" + name + "}", e.pos);  // E12
            }
        }
    }
};

}  // namespace

namespace tex {

void validateLatexFormula(const wstring& latex) {
    if (latex.empty()) throw ex_parse("Empty LaTeX formula");  // E14
    Validator v(latex);
    v.run();
}

}  // namespace tex
