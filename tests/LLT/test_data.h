// 测试数据：输入的 LaTeX 公式和期望结果。
//
// 接受还是拒绝的结论，都是把公式放进 $...$ 用 TeX Live 实际编译核对过的：
//   - 校验器拒绝的输入，TeX 都无法完成（报错，或挂死无法排出）。
//   - TeX 接受的输入，校验器都不拒绝。TeX 报错而校验器不检查的输入，标在“不检查”的分组里。
//
// 出错位置是出错字符在输入里的下标，从 0 开始，换行符占一个位置。
//
// 每一行是一条输入，每条输入是一个用例，用例名称就是公式本身。
// FORMULA_ACCEPT(公式, engine) 是校验器应当接受的输入：
//   engine 为 true 时引擎也要能解析；为 false 表示引擎目前解析不了
// FORMULA_REJECT(公式, 错误信息, 出错位置) 是校验器应当拒绝的输入。
//
// 公式都是 ASCII 字符，用窄字符串书写，运行时再转成宽字符串。
// 反斜杠多的公式用原始字符串字面量 R"(...)" 书写，反斜杠不需要转义。
#pragma once

// clang-format off
#define FORMULA_ACCEPTED_CASES(F) \
    /* 参数表里的每个命令：参数齐全的写法和只写必选参数的写法 */ \
    FORMULA_ACCEPT(R"(\frac{a}{a})", true) \
    FORMULA_ACCEPT(R"(\dfrac{a}{a})", true) \
    FORMULA_ACCEPT(R"(\tfrac{a}{a})", true) \
    FORMULA_ACCEPT(R"(\binom{a}{a})", true) \
    FORMULA_ACCEPT(R"(\dbinom{a}{a})", true) \
    FORMULA_ACCEPT(R"(\tbinom{a}{a})", true) \
    FORMULA_ACCEPT(R"(\cfrac[a]{a}{a})", true) \
    FORMULA_ACCEPT(R"(\cfrac{a}{a})", true) \
    FORMULA_ACCEPT(R"(\genfrac{\{}{\}}{0pt}{}{a}{b})", true) \
    FORMULA_ACCEPT(R"(\sqrt[a]{a})", true) \
    FORMULA_ACCEPT(R"(\sqrt{a})", true) \
    FORMULA_ACCEPT(R"(\xleftarrow[a]{a})", true) \
    FORMULA_ACCEPT(R"(\xleftarrow{a})", true) \
    FORMULA_ACCEPT(R"(\xrightarrow[a]{a})", true) \
    FORMULA_ACCEPT(R"(\xrightarrow{a})", true) \
    FORMULA_ACCEPT(R"(\stackrel{a}{a})", true) \
    FORMULA_ACCEPT(R"(\stackbin{a}{a})", true) \
    FORMULA_ACCEPT(R"(\colorbox{red}{a})", true) \
    FORMULA_ACCEPT(R"(\fcolorbox{red}{blue}{a})", true) \
    FORMULA_ACCEPT(R"(\accentset{+}{a})", true) \
    FORMULA_ACCEPT(R"(\underaccent{+}{a})", true) \
    FORMULA_ACCEPT(R"(\cancel{a})", true) \
    FORMULA_ACCEPT(R"(\bcancel{a})", true) \
    FORMULA_ACCEPT(R"(\xcancel{a})", true) \
    FORMULA_ACCEPT(R"(\mathscr{a})", true) \
    FORMULA_ACCEPT(R"(\mathds{a})", true) \
    FORMULA_ACCEPT(R"(\shadowbox{a})", true) \
    FORMULA_ACCEPT(R"(\ovalbox{a})", true) \
    FORMULA_ACCEPT(R"(\doublebox{a})", true) \
    FORMULA_ACCEPT(R"(\undertilde{a})", true) \
    FORMULA_ACCEPT(R"(\Braket{a})", true) \
    FORMULA_ACCEPT(R"(\Set{a})", true) \
    FORMULA_ACCEPT(R"(\Bra{a})", true) \
    FORMULA_ACCEPT(R"(\Ket{a})", true) \
    FORMULA_ACCEPT(R"(\overset{a}{a})", true) \
    FORMULA_ACCEPT(R"(\underset{a}{a})", true) \
    FORMULA_ACCEPT(R"(\sideset{_a^b}{'}{\sum})", true) \
    FORMULA_ACCEPT(R"(\prescript{a}{a}{a})", true) \
    FORMULA_ACCEPT(R"(\rotatebox[origin=c]{30}{a})", true) \
    FORMULA_ACCEPT(R"(\rotatebox{30}{a})", true) \
    FORMULA_ACCEPT(R"(\scalebox{2}[1]{a})", true) \
    FORMULA_ACCEPT(R"(\scalebox{2}{a})", true) \
    FORMULA_ACCEPT(R"(\raisebox{1pt}{a})", true) \
    FORMULA_ACCEPT(R"(\parbox[t][1ex][c]{1cm}{a})", false) \
    FORMULA_ACCEPT(R"(\makebox{a})", false) \
    FORMULA_ACCEPT(R"(\framebox[1cm][l]{a})", false) \
    FORMULA_ACCEPT(R"(\framebox{a})", false) \
    FORMULA_ACCEPT(R"(\reflectbox{a})", true) \
    FORMULA_ACCEPT(R"(\fbox{a})", true) \
    FORMULA_ACCEPT(R"(\boxed{a})", true) \
    FORMULA_ACCEPT(R"(\smash[a]{a})", true) \
    FORMULA_ACCEPT(R"(\smash{a})", true) \
    FORMULA_ACCEPT(R"(\hat{a})", true) \
    FORMULA_ACCEPT(R"(\tilde{a})", true) \
    FORMULA_ACCEPT(R"(\acute{a})", true) \
    FORMULA_ACCEPT(R"(\grave{a})", true) \
    FORMULA_ACCEPT(R"(\ddot{a})", true) \
    FORMULA_ACCEPT(R"(\dot{a})", true) \
    FORMULA_ACCEPT(R"(\bar{a})", true) \
    FORMULA_ACCEPT(R"(\breve{a})", true) \
    FORMULA_ACCEPT(R"(\check{a})", true) \
    FORMULA_ACCEPT(R"(\vec{a})", true) \
    FORMULA_ACCEPT(R"(\mathring{a})", true) \
    FORMULA_ACCEPT(R"(\widehat{a})", true) \
    FORMULA_ACCEPT(R"(\widetilde{a})", true) \
    FORMULA_ACCEPT(R"(\dddot{a})", true) \
    FORMULA_ACCEPT(R"(\ddddot{a})", true) \
    FORMULA_ACCEPT(R"(\d{a})", true) \
    FORMULA_ACCEPT(R"(\b{a})", true) \
    FORMULA_ACCEPT(R"(\overline{a})", true) \
    FORMULA_ACCEPT(R"(\underline{a})", true) \
    FORMULA_ACCEPT(R"(\overbrace{a})", true) \
    FORMULA_ACCEPT(R"(\underbrace{a})", true) \
    FORMULA_ACCEPT(R"(\overrightarrow{a})", true) \
    FORMULA_ACCEPT(R"(\overleftarrow{a})", true) \
    FORMULA_ACCEPT(R"(\overleftrightarrow{a})", true) \
    FORMULA_ACCEPT(R"(\underrightarrow{a})", true) \
    FORMULA_ACCEPT(R"(\underleftarrow{a})", true) \
    FORMULA_ACCEPT(R"(\underleftrightarrow{a})", true) \
    FORMULA_ACCEPT(R"(\text{a})", true) \
    FORMULA_ACCEPT(R"(\mbox{a})", true) \
    FORMULA_ACCEPT(R"(\textit{a})", true) \
    FORMULA_ACCEPT(R"(\textbf{a})", true) \
    FORMULA_ACCEPT(R"(\textsf{a})", true) \
    FORMULA_ACCEPT(R"(\texttt{a})", true) \
    FORMULA_ACCEPT(R"(\textrm{a})", true) \
    FORMULA_ACCEPT(R"(\textsc{a})", true) \
    FORMULA_ACCEPT(R"(\textcircled{a})", true) \
    FORMULA_ACCEPT(R"(\textsuperscript{a})", true) \
    FORMULA_ACCEPT(R"(\textsubscript{a})", true) \
    FORMULA_ACCEPT(R"(\mathbf{a})", true) \
    FORMULA_ACCEPT(R"(\mathit{a})", true) \
    FORMULA_ACCEPT(R"(\mathrm{a})", true) \
    FORMULA_ACCEPT(R"(\mathsf{a})", true) \
    FORMULA_ACCEPT(R"(\mathtt{a})", true) \
    FORMULA_ACCEPT(R"(\mathbb{a})", true) \
    FORMULA_ACCEPT(R"(\mathcal{a})", true) \
    FORMULA_ACCEPT(R"(\mathfrak{a})", true) \
    FORMULA_ACCEPT(R"(\boldsymbol{a})", true) \
    FORMULA_ACCEPT(R"(\bold{a})", true) \
    FORMULA_ACCEPT(R"(\frak{a})", true) \
    FORMULA_ACCEPT(R"(\Bbb{a})", true) \
    FORMULA_ACCEPT(R"(\oldstylenums{a})", true) \
    FORMULA_ACCEPT(R"(\mathop{a})", true) \
    FORMULA_ACCEPT(R"(\mathbin{a})", true) \
    FORMULA_ACCEPT(R"(\mathrel{a})", true) \
    FORMULA_ACCEPT(R"(\mathopen{a})", true) \
    FORMULA_ACCEPT(R"(\mathclose{a})", true) \
    FORMULA_ACCEPT(R"(\mathpunct{a})", true) \
    FORMULA_ACCEPT(R"(\mathord{a})", true) \
    FORMULA_ACCEPT(R"(\mathinner{a})", true) \
    FORMULA_ACCEPT(R"(\operatorname{a})", true) \
    FORMULA_ACCEPT(R"(\phantom{a})", true) \
    FORMULA_ACCEPT(R"(\hphantom{a})", true) \
    FORMULA_ACCEPT(R"(\vphantom{a})", true) \
    FORMULA_ACCEPT(R"(\llap{a})", true) \
    FORMULA_ACCEPT(R"(\rlap{a})", true) \
    FORMULA_ACCEPT(R"(\clap{a})", true) \
    FORMULA_ACCEPT(R"(\mathllap{a})", true) \
    FORMULA_ACCEPT(R"(\mathrlap{a})", true) \
    FORMULA_ACCEPT(R"(\mathclap{a})", true) \
    FORMULA_ACCEPT(R"(\substack{a})", true) \
    FORMULA_ACCEPT(R"(\pmod{a})", true) \
    FORMULA_ACCEPT(R"(\mod{a})", true) \
    FORMULA_ACCEPT(R"(\pod{a})", true) \
    /* 补充：取参数的细节、可选参数、花括号、列数上限、特殊输入 */ \
    FORMULA_ACCEPT(R"(\frac{}{})", true) \
    FORMULA_ACCEPT(R"(\frac{{a}{b}}{c})", true) \
    FORMULA_ACCEPT(R"(\frac{\{a\}}{b})", true) \
    FORMULA_ACCEPT(R"(\frac\{a)", true) \
    FORMULA_ACCEPT("\\frac{a%}\nb}{c}", true) \
    FORMULA_ACCEPT("\\frac{a\nb}{c}", true) \
    FORMULA_ACCEPT("\\frac{a\n\nb}{c}", true) \
    FORMULA_ACCEPT(R"(\frac{a} {b})", true) \
    FORMULA_ACCEPT(R"(\hat  {a})", true) \
    FORMULA_ACCEPT(R"(\text{50\%})", true) \
    FORMULA_ACCEPT(R"(\hat\%a)", true) \
    FORMULA_ACCEPT(R"(\sqrt[{a[b]}]{c})", true) \
    FORMULA_ACCEPT(R"(\sqrt[a[b]{c})", true) \
    FORMULA_ACCEPT("\\sqrt[a%\nb]{c}", true) \
    FORMULA_ACCEPT(R"(\sqrt[]{c})", true) \
    FORMULA_ACCEPT("\\sqrt[\n3]{8}", true) \
    FORMULA_ACCEPT("a%}\nb", true) \
    FORMULA_ACCEPT("a%{\nb", true) \
    FORMULA_ACCEPT("{a%\n}", true) \
    FORMULA_ACCEPT(R"(\left({a}\right))", true) \
    FORMULA_ACCEPT(R"(\{a)", true) \
    FORMULA_ACCEPT(R"(\})", true) \
    FORMULA_ACCEPT(R"({}{})", true) \
    FORMULA_ACCEPT(R"(\hat{{a}})", true) \
    FORMULA_ACCEPT(R"(\begin{cases}a&b\\c&d\end{cases})", true) \
    FORMULA_ACCEPT(R"(\begin{align}a&b&c&d&e&f\end{align})", true) \
    FORMULA_ACCEPT(R"({\begin{matrix}a&b\end{matrix}})", true) \
    FORMULA_ACCEPT(R"(\begin{alignedat}{1}a&b\end{alignedat})", true) \
    FORMULA_ACCEPT(R"(\begin{flalign}a&=b&c&=d\end{flalign})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{cc}a&b\\c&d\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}\begin{cases}a&b\end{cases}\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{Matrix}a\end{Matrix})", false) \
    FORMULA_ACCEPT(R"(\end{matrix})", false) \
    FORMULA_ACCEPT(R"(\left (a\right))", true) \
    FORMULA_ACCEPT("\\left\n(a\\right)", true) \
    FORMULA_ACCEPT(R"(\left(\left(a\right)\right))", true) \
    FORMULA_ACCEPT("\\left(%\n a\\right)", true) \
    FORMULA_ACCEPT(R"(\left(a\right)))", true) \
    FORMULA_ACCEPT(R"(\left\rangle a\right\langle)", true) \
    FORMULA_ACCEPT(R"(_2)", true) \
    FORMULA_ACCEPT("x^ %\n2", true) \
    FORMULA_ACCEPT(R"(x^2_3)", true) \
    FORMULA_ACCEPT(R"(x_2^3)", true) \
    FORMULA_ACCEPT(R"(x''''')", true) \
    FORMULA_ACCEPT(R"(x^{}_{})", true) \
    FORMULA_ACCEPT(R"(x^{a_{b_{c}}})", true) \
    FORMULA_ACCEPT(R"(x^	ext{a})", true) \
    FORMULA_ACCEPT(R"(\left(a\right)_b^c)", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}a\end{matrix}_b^c)", true) \
    FORMULA_ACCEPT(R"(x{''}^2)", true) \
    FORMULA_ACCEPT(R"(x')", true) \
    FORMULA_ACCEPT(R"(\text{中文})", true) \
    FORMULA_ACCEPT(R"(中文)", true) \
    FORMULA_ACCEPT(R"(α^2)", true) \
    FORMULA_ACCEPT("x\n\n^2", true) \
    FORMULA_ACCEPT("x \
\n^2", true) \
    FORMULA_ACCEPT(R"(a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+a+b+c)", true) \
    FORMULA_ACCEPT(R"({{{{{{{{{{{{{{{{{{{{{{{{{{{{{{a}}}}}}}}}}}}}}}}}}}}}}}}}}}}}})", true) \
    FORMULA_ACCEPT(R"(x^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a^{a}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}})", true) \
    FORMULA_ACCEPT(R"(\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{\frac{a}{c}}}}}}}}}}}}}}}}}}}}}}}}}}}}}})", true) \
    FORMULA_ACCEPT(R"(\left(\left(\left(\left(\left(\left(\left(\left(\left(\left(x\right)\right)\right)\right)\right)\right)\right)\right)\right)\right))", true) \
    FORMULA_ACCEPT("\\frac{a}{b}\n+\\frac{c}{d}", true) \
    FORMULA_ACCEPT(R"(\)", true) \
    FORMULA_ACCEPT(R"([a](b))", true) \
    FORMULA_ACCEPT(R"(\text{a{b}c})", true) \
    FORMULA_ACCEPT(R"(a\\b)", true) \
    /*---- 上下标 ---- */ \
    /*撇号之后可以再写 ^ 上标；上下标的参数组里可以再写上下标 */ \
    FORMULA_ACCEPT(R"(x'_a)", true) \
    FORMULA_ACCEPT(R"(x''^2)", true) \
    FORMULA_ACCEPT(R"(x'^2)", true) \
    FORMULA_ACCEPT(R"(x^{a^b})", true) \
    FORMULA_ACCEPT(R"(x_{i_j})", true) \
    FORMULA_ACCEPT(R"(x^2{}^3)", true) \
    FORMULA_ACCEPT(R"(x^2{^3})", true) \
    FORMULA_ACCEPT(R"(x^2{'})", true) \
    FORMULA_ACCEPT(R"(x^2\quad^3)", true) \
    FORMULA_ACCEPT(R"(^2)", true) \
    /*^ 后面紧跟另一个 ^ 时，第二个 ^ 是上标的内容。 */ \
    /*引擎把第二个 ^ 当成普通字符，报 Unknown character，所以标为 false */ \
    FORMULA_ACCEPT(R"(x^^2)", false) \
    FORMULA_ACCEPT(R"(x^2^^3)", false) \
    FORMULA_ACCEPT(R"(x^ ^2)", false) \
    FORMULA_ACCEPT(R"(x^2^ ^3)", false) \
    /*参数表里的命令产生新的原子，其后可以再写上下标 */ \
    FORMULA_ACCEPT(R"(x^a\hat b^c)", true) \
    FORMULA_ACCEPT(R"(x^a\frac{b}{c}^d)", true) \
    FORMULA_ACCEPT(R"(x^a\sqrt{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\boxed{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\overset{b}{c}^d)", true) \
    FORMULA_ACCEPT(R"(x^a\colorbox{red}{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\raisebox{1pt}{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\llap{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\mathbin{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\boldsymbol{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\d{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\rule[1pt]{2pt}{3pt}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\text{b}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\left(b\right)^c)", true) \
    FORMULA_ACCEPT(R"(x^a\begin{matrix}b\end{matrix}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\pmod{b}^c)", true) \
    FORMULA_ACCEPT(R"({x^a}^c)", true) \
    FORMULA_ACCEPT(R"({x^2{^3}})", true) \
    /*命令后面的撇号 */ \
    FORMULA_ACCEPT(R"(x^a\hat b')", true) \
    FORMULA_ACCEPT(R"(x^a\hat{b}')", true) \
    FORMULA_ACCEPT(R"(x^a\text{b}')", true) \
    FORMULA_ACCEPT(R"(x_a')", true) \
    FORMULA_ACCEPT(R"(x^\prime)", true) \
    FORMULA_ACCEPT(R"(x^{\prime})", true) \
    /*间距命令、样式切换命令和空组不改变前面原子的上下标状态，其后的上下标挂在新原子上 */ \
    FORMULA_ACCEPT(R"(x^a\,^c)", true) \
    FORMULA_ACCEPT(R"(x^a\hspace{1pt}^c)", true) \
    FORMULA_ACCEPT(R"(x^a\displaystyle^c)", true) \
    FORMULA_ACCEPT(R"(x^a{}^c)", true) \
    /*---- 花括号 ---- */ \
    FORMULA_ACCEPT(R"({a{b}c})", true) \
    FORMULA_ACCEPT(R"(\{a\})", true) \
    /*---- 注释。% 到行尾是注释，注释连同换行一起跳过 ---- */ \
    FORMULA_ACCEPT(R"(a%b)", true) \
    FORMULA_ACCEPT("\\frac{1}%c\n{2}", true) \
    FORMULA_ACCEPT("{a%\nb}", true) \
    /*---- 空白 ---- */ \
    FORMULA_ACCEPT(R"(x ^ 2)", true) \
    FORMULA_ACCEPT(R"(x^ 2)", true) \
    FORMULA_ACCEPT(R"(\frac {a} {b})", true) \
    FORMULA_ACCEPT(R"(\sqrt [3]8)", true) \
    /*只有空白的输入不是空公式 */ \
    FORMULA_ACCEPT("   ", true) \
    /*---- 必选参数 ---- */ \
    /*一个字符或一个控制序列是一个记号，可以作为参数 */ \
    FORMULA_ACCEPT(R"(\frac12)", true) \
    FORMULA_ACCEPT(R"(\frac123)", true) \
    FORMULA_ACCEPT(R"(\frac\alpha\beta)", true) \
    FORMULA_ACCEPT(R"(\sqrt\frac{a}{b})", true) \
    FORMULA_ACCEPT(R"(\boxed\sqrt{a})", true) \
    FORMULA_ACCEPT(R"(\accentset{\vee}{=})", true) \
    FORMULA_ACCEPT(R"(\accentset\hat{x})", false) \
    FORMULA_ACCEPT(R"(\underaccent\dot{x})", true) \
    FORMULA_ACCEPT(R"(\underaccent{\dot}{a})", true) \
    FORMULA_ACCEPT(R"(\stackrel[a]{b}{c})", true) \
    /*单独出现在末尾时，结尾的 $ 被当作参数，TeX 不报错 */ \
    FORMULA_ACCEPT(R"(\pmod)", true) \
    FORMULA_ACCEPT(R"(\mod)", true) \
    FORMULA_ACCEPT(R"(\pod)", true) \
    /*---- 可选参数 ---- */ \
    FORMULA_ACCEPT(R"(\sqrt[3]{8})", true) \
    FORMULA_ACCEPT(R"(\sqrt[{3}]{8})", true) \
    /*] 在花括号组里不闭合可选参数；引擎解析不了，标为 false */ \
    FORMULA_ACCEPT(R"(\sqrt[{]}]{c})", false) \
    /*可选参数里的控制符号 \% */ \
    FORMULA_ACCEPT(R"(\sqrt[\%]{a})", true) \
    FORMULA_ACCEPT(R"(\cfrac[a]{b}{c})", true) \
    FORMULA_ACCEPT(R"(\rule[1pt]{2pt}{3pt})", true) \
    FORMULA_ACCEPT(R"(\rule{2pt}{3pt})", true) \
    FORMULA_ACCEPT(R"(\scalebox{2}[x]{a})", true) \
    FORMULA_ACCEPT(R"(\raisebox{1pt}[2pt][3pt]{a})", true) \
    FORMULA_ACCEPT(R"(\raisebox{1pt}[2pt]{a})", true) \
    FORMULA_ACCEPT(R"(\parbox[t]{1cm}{a})", false) \
    FORMULA_ACCEPT(R"(\parbox{1cm}{a})", false) \
    FORMULA_ACCEPT(R"(\makebox[1cm][l]{a})", false) \
    FORMULA_ACCEPT(R"(\resizebox{1cm}{!}{a})", true) \
    FORMULA_ACCEPT(R"(\resizebox*{1cm}{!}{a})", true) \
    FORMULA_ACCEPT(R"(\smash[b]{a})", true) \
    FORMULA_ACCEPT(R"(\xleftarrow[a]{b})", true) \
    /*---- \left、\right 后面的定界符 ---- */ \
    FORMULA_ACCEPT(R"(\left\langle x \right\rangle)", true) \
    FORMULA_ACCEPT(R"(\left. x \right.)", true) \
    FORMULA_ACCEPT(R"(\left\{x\right\})", true) \
    FORMULA_ACCEPT(R"(\left\|x\right\|)", true) \
    FORMULA_ACCEPT(R"(\left\lbrack x\right\rbrack)", true) \
    FORMULA_ACCEPT(R"(\left\arrowvert x\right\arrowvert)", true) \
    FORMULA_ACCEPT(R"(\left\bracevert x\right.)", true) \
    FORMULA_ACCEPT(R"(\left\lmoustache x\right\rmoustache)", true) \
    FORMULA_ACCEPT(R"(\left\lgroup x\right\rgroup)", true) \
    FORMULA_ACCEPT(R"(\left< x \right>)", true) \
    FORMULA_ACCEPT(R"(\left/ x\right\backslash)", true) \
    FORMULA_ACCEPT(R"(\left\downarrow x\right\updownarrow)", true) \
    FORMULA_ACCEPT(R"(\left\uparrow x\right\Downarrow)", true) \
    FORMULA_ACCEPT(R"(\left\llcorner x\right\lrcorner)", true) \
    FORMULA_ACCEPT(R"(\left\lfloor x\right\rfloor)", true) \
    FORMULA_ACCEPT(R"(\left\lceil x\right\rceil)", true) \
    FORMULA_ACCEPT(R"(\left\vert x\right\vert)", true) \
    FORMULA_ACCEPT(R"(\left\Vert x\right\Vert)", true) \
    FORMULA_ACCEPT(R"(\left\lvert x\right\rvert)", true) \
    FORMULA_ACCEPT(R"(\left\lVert x\right\rVert)", true) \
    FORMULA_ACCEPT(R"(\left\Arrowvert x\right\Arrowvert)", true) \
    FORMULA_ACCEPT(R"(\left\ulcorner x\right\urcorner)", true) \
    FORMULA_ACCEPT(R"(\left\Uparrow x\right\Updownarrow)", true) \
    FORMULA_ACCEPT(R"(\left\lbrace x\right\rbrace)", true) \
    /*定界符字符 [ ] | */ \
    FORMULA_ACCEPT(R"(\left[x\right])", true) \
    FORMULA_ACCEPT(R"(\left|x\right|)", true) \
    /*嵌套：内层 \left...\right 先配对，外层在后面配对 */ \
    FORMULA_ACCEPT(R"(\left(x\left(y\right)z\right))", true) \
    /*---- 环境里的 & 和列数 ---- */ \
    /*不要求各行的列数一致 */ \
    FORMULA_ACCEPT(R"(\begin{matrix}a&b\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}a&b\\c\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}a&b\\c&d\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{cases}a&b\end{cases})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{3}{c}}a&b&c\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{2}{p{1cm}}}a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{cc|p{1cm}}a&b&c\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{alignedat}{2}a&b&c&d\end{alignedat})", true) \
    FORMULA_ACCEPT(R"(\begin{aligned}a&=b\\c&=d\end{aligned})", true) \
    FORMULA_ACCEPT(R"(\begin{align}a&=b\end{align})", true) \
    /*smallmatrix 没有列数上限 */ \
    FORMULA_ACCEPT(R"(\begin{smallmatrix}a&b&c&d&e&f&g&h&i&j&k&l\end{smallmatrix})", true) \
    /*bmatrix、Bmatrix、vmatrix、Vmatrix */ \
    FORMULA_ACCEPT(R"(\begin{bmatrix}a&b\end{bmatrix})", true) \
    FORMULA_ACCEPT(R"(\begin{Bmatrix}a&b\end{Bmatrix})", true) \
    FORMULA_ACCEPT(R"(\begin{vmatrix}a&b\end{vmatrix})", true) \
    FORMULA_ACCEPT(R"(\begin{Vmatrix}a&b\end{Vmatrix})", true) \
    /*恰好达到列数上限：matrix 10 列、split 2 列、gathered/gather/multline 1 列 */ \
    FORMULA_ACCEPT(R"(\begin{matrix}a&a&a&a&a&a&a&a&a&a\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{split}a&b\end{split})", true) \
    FORMULA_ACCEPT(R"(\begin{gathered}a\end{gathered})", true) \
    FORMULA_ACCEPT(R"(\begin{gather}a\end{gather})", true) \
    FORMULA_ACCEPT(R"(\begin{multline}a\end{multline})", true) \
    /*alignat 接受侧；alignedat 的 n 写成单个数字不带花括号 */ \
    FORMULA_ACCEPT(R"(\begin{alignat}{2}a&b&c&d\end{alignat})", true) \
    FORMULA_ACCEPT(R"(\begin{alignedat}2a&b&c&d\end{alignedat})", true) \
    /*嵌套环境保存、恢复外层的列数 */ \
    FORMULA_ACCEPT(R"(\begin{matrix}a&\begin{cases}b&c\end{cases}&d\end{matrix})", true) \
    /*array 列格式：m{}/b{} 宽度列、嵌套 *{k}、@{} 不计列 */ \
    FORMULA_ACCEPT(R"(\begin{array}{m{1cm}b{2cm}}a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{2}{*{2}{c}}}a&b&c&d\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{c@{}c}a&b\end{array})", true) \
    /*alignedat 的 n≥1000 时不检查列数，TeX 接受，引擎报错，标为 false */ \
    FORMULA_ACCEPT(R"(\begin{alignedat}{1000}a&b\end{alignedat})", false) \
    /*\cr、\crcr 是换行原语，和 \\ 一样重置列数。引擎不识别 \crcr，标为 false */ \
    FORMULA_ACCEPT(R"(\begin{cases}a&b\cr c&d\end{cases})", true) \
    FORMULA_ACCEPT(R"(\begin{cases}a&b\crcr c&d\end{cases})", false) \
    /*---- 补充：中缀分式 \over \atop \above \choose \brack \brace ---- */ \
    /*中缀命令把前后内容组合成分式或带定界符的组，校验器不检查，TeX 接受 */ \
    FORMULA_ACCEPT(R"(a\over b)", true) \
    FORMULA_ACCEPT(R"({a\over b})", true) \
    /*\over b 分子为空，TeX 接受，引擎报分数不能为空，标为 false */ \
    FORMULA_ACCEPT(R"(\over b)", false) \
    FORMULA_ACCEPT(R"(a\over)", true) \
    FORMULA_ACCEPT(R"({a\over b}\over c)", true) \
    FORMULA_ACCEPT(R"(a\over b^c)", true) \
    FORMULA_ACCEPT(R"(a\over\frac{b}{c})", true) \
    FORMULA_ACCEPT(R"(\left(a\over b\right))", true) \
    FORMULA_ACCEPT(R"(a\atop b)", true) \
    FORMULA_ACCEPT(R"({a\atop b})", true) \
    FORMULA_ACCEPT(R"(a\above 1pt b)", true) \
    FORMULA_ACCEPT(R"({a\above 1pt b})", true) \
    FORMULA_ACCEPT(R"(a\above 0pt b)", true) \
    FORMULA_ACCEPT(R"(a\choose b)", true) \
    FORMULA_ACCEPT(R"({a\choose b})", true) \
    FORMULA_ACCEPT(R"(a\brack b)", true) \
    FORMULA_ACCEPT(R"(a\brace b)", true) \
    /*---- \middle 和 \big \Big \bigg \Bigg 定界符 ---- */ \
    FORMULA_ACCEPT(R"(\left(a\middle|b\right))", true) \
    FORMULA_ACCEPT(R"(\left(a\middle\vert b\right))", true) \
    FORMULA_ACCEPT(R"(\left(a\middle|b\middle|c\right))", true) \
    FORMULA_ACCEPT(R"(\left(a\middle|b\right)^2)", true) \
    FORMULA_ACCEPT(R"(\big(a\big))", true) \
    FORMULA_ACCEPT(R"(\Big[a\Big])", true) \
    FORMULA_ACCEPT(R"(\bigg\langle a\bigg\rangle)", true) \
    FORMULA_ACCEPT(R"(\Bigg\{a\Bigg\})", true) \
    FORMULA_ACCEPT(R"(\big|a\big|)", true) \
    FORMULA_ACCEPT(R"(\big\vert a\big\vert)", true) \
    FORMULA_ACCEPT(R"(\big.)", true) \
    FORMULA_ACCEPT(R"(\big(a\Big))", true) \
    FORMULA_ACCEPT(R"(\big\{a\big\})", true) \
    /*---- 宏定义 \newcommand \def \renewcommand ---- */ \
    FORMULA_ACCEPT(R"(\newcommand{\fooA}{a}\fooA)", true) \
    FORMULA_ACCEPT(R"(\newcommand\fooB{a}\fooB)", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooC}[1]{#1}\fooC{a})", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooD}[1][x]{#1}\fooD)", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooE}{a})", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooG}{a}\fooG^2)", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooH}{a}x^\fooH)", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooI}{\frac{a}{b}}\fooI)", true) \
    FORMULA_ACCEPT(R"(\def\xA{a}\xA)", true) \
    FORMULA_ACCEPT(R"(\def\xB#1{#1}\xB{a})", true) \
    FORMULA_ACCEPT(R"(\def\xD{a}\xD^2)", true) \
    FORMULA_ACCEPT(R"(\newcommand{\fooJ}{a}\renewcommand{\fooJ}{b}\fooJ)", true) \
    /*\renewcommand 重定义已有命令，TeX 接受；引擎要求先用 \newcommand 定义，标为 false */ \
    FORMULA_ACCEPT(R"(\renewcommand{\alpha}{b}\alpha)", false) \
    /*---- 表格线 \hline；引擎未实现的 \cline \label \mathchoice \mathpalette ---- */ \
    FORMULA_ACCEPT(R"(\begin{array}{cc}a&b\\\hline c&d\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{cc}\hline a&b\\\hline c&d\\\hline\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}a\\\hline b\end{matrix})", true) \
    /*\cline \label \mathchoice \mathpalette TeX 接受，引擎没有实现，标为 false */ \
    FORMULA_ACCEPT(R"(\begin{array}{cc}a&b\\\cline{1-2}c&d\end{array})", false) \
    FORMULA_ACCEPT(R"(\label{eq:a})", false) \
    FORMULA_ACCEPT(R"(x\label{eq:b}^2)", false) \
    FORMULA_ACCEPT(R"(\mathchoice{a}{b}{c}{d})", false) \
    FORMULA_ACCEPT(R"(\mathchoice{a}{b}{c}{d}^2)", false) \
    FORMULA_ACCEPT(R"(\def\mpA#1#2{#1#2}\mathpalette\mpA{a})", false) \
    /*---- 编号命令 \notag \nonumber ---- */ \
    FORMULA_ACCEPT(R"(\notag)", true) \
    FORMULA_ACCEPT(R"(\nonumber)", true) \
    /*---- 制表符按空白处理 ---- */ \
    FORMULA_ACCEPT("a\tb", true) \
    FORMULA_ACCEPT("a\t+\tb", true) \
    FORMULA_ACCEPT("\\frac\t{a}{b}", true) \
    FORMULA_ACCEPT("\\begin{matrix}a&\tb\\end{matrix}", true) \
    FORMULA_ACCEPT("x\t^2", true) \
    /*回车按空白处理 */ \
    FORMULA_ACCEPT("x^\r2", true) \
    /*---- 超出 16 位的 Unicode 码点 ---- */ \
    /*pdflatex 不支持这些码点，用 xelatex 加 unicode-math 核对，TeX 接受，引擎能解析 */ \
    FORMULA_ACCEPT(R"(𝕒)", true) \
    FORMULA_ACCEPT(R"(𝕒^2)", true) \
    FORMULA_ACCEPT(R"(\text{𝕒})", true) \
    FORMULA_ACCEPT(R"(𠀀)", true) \
    FORMULA_ACCEPT(R"(\frac{𝕒}{b})", true) \
    /*---- \verb：定界符之间是原文，里面的写法不检查；引擎没有实现 \verb，标为 false ---- */ \
    FORMULA_ACCEPT(R"(\verb|}|)", false) \
    FORMULA_ACCEPT(R"(\verb*|}|)", false) \
    FORMULA_ACCEPT(R"(\verb||)", false) \
    FORMULA_ACCEPT(R"(\verb|a{b}c|)", false) \
    FORMULA_ACCEPT(R"(\verb |x|)", false) \
    FORMULA_ACCEPT(R"(x^2\verb|}|^3)", false) \
    FORMULA_ACCEPT(R"(x^\verb|}|)", false) \
    /*======== 不检查、交给引擎的输入 ======== */ \
    /*下面这些输入 TeX 报错，校验器不检查。 */ \
    /*---- 上下标后面不是单个记号或花括号组 ---- */ \
    FORMULA_ACCEPT(R"(x^\sqrt{a})", true) \
    FORMULA_ACCEPT(R"(x^\left(a\right))", true) \
    FORMULA_ACCEPT(R"(x^\,)", true) \
    /*---- 展开后没有内容的命令不开始新的原子 ---- */ \
    FORMULA_ACCEPT(R"(x^a\relax^c)", false) \
    /*---- 不带花括号的命令作为参数时，两个命令能否组合 ---- */ \
    FORMULA_ACCEPT(R"(\hat\tilde{x})", true) \
    FORMULA_ACCEPT(R"(\hat\hat{a})", true) \
    /*---- mhchem 的 \ce：花括号里的内容不检查。引擎没有实现 \ce，所以标为 false ---- */ \
    FORMULA_ACCEPT(R"(\ce{a})", false) \
    FORMULA_ACCEPT(R"(\ce{^{227}_{90}Th})", false) \
    FORMULA_ACCEPT(R"(\ce{H_{2}_{4}O})", false) \
    FORMULA_ACCEPT(R"(x^\ce{a})", false) \
    FORMULA_ACCEPT(R"(\ce{a&b})", false) \
    FORMULA_ACCEPT(R"(\ce{[a&b]})", false) \
    FORMULA_ACCEPT(R"(\ce)", false) \
    FORMULA_ACCEPT(R"(\ce{a)", false) \
    /*\ce x TeX 接受，校验器不检查 \ce 的参数，引擎不识别 \ce */ \
    FORMULA_ACCEPT(R"(\ce x)", false) \
    /*---- \underaccent、\accentset 第 1 个花括号组里的内容不检查 ---- */ \
    FORMULA_ACCEPT(R"(\underaccent{a^b^c}{d})", true) \
    FORMULA_ACCEPT(R"(\underaccent{a&b}{c})", false) \
    FORMULA_ACCEPT(R"(\accentset{&}{a})", false) \
    /*---- 控制符号作上标参数不保留上下标状态，其后的 ^ 不报双上标 ---- */ \
    FORMULA_ACCEPT(R"(x^\%^2)", true) \
    /*---- 可选参数里深度 0 的 } 被忽略 ---- */ \
    FORMULA_ACCEPT(R"(\sqrt[a}b]{c})", false) \
    /*---- \begin 不带花括号按未知环境 ---- */ \
    FORMULA_ACCEPT(R"(\begin matrix)", false) \
    /*---- array 列格式、alignat 参数无法识别时不检查列数 ---- */ \
    FORMULA_ACCEPT(R"(\begin{array}cc a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{}a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{0}{c}}a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{alignat}{x}a&b\end{alignat})", false) \
    /*array 列格式 *{1000}{c} 展开 1000 列，TeX 可以排出（实测），引擎也能解析 */ \
    FORMULA_ACCEPT(R"(\begin{array}{*{1000}{c}}a&b\end{array})", true) \
    /*嵌套 *{k} 展开 10^4 列：TeX 可以排出（实测），引擎也能解析；这是接受边界，≥10^5 列见拒绝分组 */ \
    FORMULA_ACCEPT(R"(\begin{array}{*{10}{*{10}{*{10}{*{10}{c}}}}}a\end{array})", true) \
    /*列数位数超出 int 范围：TeX 报 Number too big，引擎也报错，校验器不检查；解析时只判断列数是否达到上限，位数再多也不溢出 */ \
    FORMULA_ACCEPT(R"(\begin{alignedat}{99999999999999999999}a&b\end{alignedat})", false) \
    FORMULA_ACCEPT(R"(\begin{array}{*{99999999999999999999}{c}}a&b\end{array})", false) \
    /* *{k} 后面不跟花括号组时，倍数作用于紧随的单个列记号 */ \
    FORMULA_ACCEPT(R"(\begin{array}{*{2}c}a&b\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{3}c}a&b&c\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{2}c}a\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{c*{2}l}a&b&c\end{array})", true) \
    FORMULA_ACCEPT(R"(\begin{array}{*{2}{c}c}a&b&c\end{array})", true) \
    /* 环境名、列格式、alignedat 的 n 里的 % 注释和 TeX 一样去掉 */ \
    FORMULA_ACCEPT("\\begin{matrix%}\n}a\\end{matrix}", false) \
    FORMULA_ACCEPT("\\begin{ma%}\ntrix}a\\end{matrix}", false) \
    FORMULA_ACCEPT("\\begin{%\nmatrix}a\\end{matrix}", false) \
    FORMULA_ACCEPT("\\begin{array}{c%}\n}a\\end{array}", true) \
    FORMULA_ACCEPT("\\begin{alignedat}{1%}\n}a&b\\end{alignedat}", false) \
    FORMULA_ACCEPT("\\begin{matrix}a\\end{matrix%}\n}", false) \
    FORMULA_ACCEPT("\\begin{array}{cc% comment\n}a&b\\end{array}", true) \
    FORMULA_ACCEPT("\\begin{alignedat}{1% comment\n}a&b\\end{alignedat}", true) \
    FORMULA_ACCEPT("\\begin{array}{*{2%}\n}c}a&b\\end{array}", true) \
    FORMULA_ACCEPT("\\begin{alignedat}{1%}\n2}a&b&c&d\\end{alignedat}", false) \
    FORMULA_ACCEPT("\\begin{array}{*{2}c% comment\n}a&b\\end{array}", true) \
    FORMULA_ACCEPT("\\begin{alignedat}{2%}\n}a&=b&c&=d\\end{alignedat}", false) \
    FORMULA_ACCEPT(R"(\pmod{\pmod})", true) \
    /*---- \sideset 的上下标参数：TeX 报 Limit controls must follow a math operator ---- */ \
    FORMULA_ACCEPT(R"(x^2\sideset{a}{a}{a}^3)", true) \
    FORMULA_ACCEPT(R"(x^2\sideset{a}{a}{a}_3)", true) \
    /*---- FF、VT 控制字符：TeX 数学模式里报错，字符不检查 ---- */ \
    FORMULA_ACCEPT("x^\f2", true) \
    FORMULA_ACCEPT("x^\v2", true) \
    FORMULA_ACCEPT("a\fb", true) \
    FORMULA_ACCEPT("a\vb", true) \
    /*---- 未知环境里的 &，以及前面没有 \begin 的 \end。 */ \
    /*引擎不认识未知的环境，也不认识单独的 \end，所以标为 false ---- */ \
    FORMULA_ACCEPT(R"(\begin{a}x&y\end{a})", false) \
    FORMULA_ACCEPT(R"(\end{a})", false) \
    /*---- 上下标后面是单个记号的命令 ---- */ \
    FORMULA_ACCEPT(R"(x^\alpha)", true) \
    /*---- 参数位置是控制序列：命令按同一套状态机处理，\left/\right、\begin/\end 的配对状态和它自己的参数都生效 ---- */ \
    /*TeX 接受的写法 */ \
    FORMULA_ACCEPT(R"(\hat\alpha^2)", true) \
    /*TeX 报 Missing delimiter、Missing { inserted 等错误，引擎接受：参数位置的命令与外层命令的组合不检查 */ \
    FORMULA_ACCEPT(R"(\sqrt\left(a\right))", true) \
    FORMULA_ACCEPT(R"(\hat\left(a\right))", true) \
    FORMULA_ACCEPT(R"(\frac{a}\left(b\right))", true) \
    FORMULA_ACCEPT(R"(\frac\left(a\right){b})", true) \
    FORMULA_ACCEPT(R"(\frac\sqrt{a}{b})", true) \
    FORMULA_ACCEPT(R"(\frac\frac{a}{b}{c})", true) \
    FORMULA_ACCEPT(R"(\frac\begin{matrix}a&b\end{matrix}{c})", true) \
    FORMULA_ACCEPT(R"(x^\sqrt\left(a\right))", true) \
    /*参数位置的命令，自己的必选参数是空组或短组：内层命令的参数读完之前，外层命令不从组里取参数 */ \
    FORMULA_ACCEPT(R"(\frac\sqrt{}{b})", true) \
    FORMULA_ACCEPT(R"(\frac\frac{}{b}{c})", true) \
    FORMULA_ACCEPT(R"(\fcolorbox\sqrt{a}{red}{x})", true) \
    FORMULA_ACCEPT(R"(\frac\sqrt[3]{}{b})", true) \
    /*参数组里出现命令时，外层命令的帧要等这个组闭合，不从组里取参数（TeX 不展开参数位置的命令，这些输入 TeX 报错；引擎接受） */ \
    FORMULA_ACCEPT(R"(\frac\sqrt{\hat{}}{c})", true) \
    FORMULA_ACCEPT(R"(\frac\sqrt{\hat{x}}{c})", true) \
    FORMULA_ACCEPT(R"(\frac\sqrt{\frac{\hat{}}{b}}{c})", true) \
    FORMULA_ACCEPT(R"(\frac\sqrt{\left(x\right)}{c})", true) \
    /*参数位置的命令在输入末尾缺自己的参数：TeX 读参数时不执行命令，不一定报错（\pmod\dot TeX 接受；
      \hat\frac{a} TeX 报错、引擎接受），校验器不在这里拒绝，外层命令自己缺参数才报错 */ \
    FORMULA_ACCEPT(R"(\pmod\dot)", true) \
    FORMULA_ACCEPT(R"(\hat\dot)", true) \
    FORMULA_ACCEPT(R"(\hat\frac{a})", true) \
    /*\pmod、\pod 的参数组里直接出现的命令缺自己最后一个参数时 TeX 接受 */ \
    FORMULA_ACCEPT(R"(\pmod{\dot})", true) \
    FORMULA_ACCEPT(R"(\pod{\dot})", true) \
    FORMULA_ACCEPT(R"(\pmod{\sqrt})", true) \
    FORMULA_ACCEPT(R"(\pmod{\sqrt[3]})", true) \
    FORMULA_ACCEPT(R"(\pmod{a\dot})", true) \
    /*\pmod、\pod 的参数组嵌在别的组里时也一样 */ \
    FORMULA_ACCEPT(R"(\frac{\pmod{\dot}}{b})", true) \
    FORMULA_ACCEPT(R"({\pmod{\dot}})", true) \
    FORMULA_ACCEPT(R"(\frac{\pod{\sqrt}}{b})", true) \
    /*TeX 和引擎都报错：\verb、\ce 不能这样用作参数，校验器不检查 */ \
    FORMULA_ACCEPT(R"(\hat\verb|x|)", false) \
    FORMULA_ACCEPT(R"(\hat\ce{CO2})", false) \
    /*---- 单元边界清除上下标状态 ---- */ \
    /*TeX 接受：& 开始新的一列，上一列的上下标状态不留到下一列 */ \
    FORMULA_ACCEPT(R"(\begin{matrix}x^2&^3\end{matrix})", true) \
    FORMULA_ACCEPT(R"(\begin{matrix}x_2&_3\end{matrix})", true) \
    /*TeX 报 Missing { inserted，引擎接受：撇号结束上下标的参数，标志不留给下一个原子 */ \
    FORMULA_ACCEPT(R"(x_'y_2)", true) \
    /*---- 中缀分式：同一组里出现两个中缀命令，TeX 报 Ambiguous ---- */ \
    FORMULA_ACCEPT(R"(a\over b\over c)", true) \
    FORMULA_ACCEPT(R"(\frac{a\over b}{c})", true) \
    FORMULA_ACCEPT(R"(a\atop b\atop c)", true) \
    FORMULA_ACCEPT(R"(a\choose b\choose c)", true) \
    /*\above 后面不是合法长度，TeX 报 Missing number。a\above b 引擎接受，a\above 引擎报单位无效 */ \
    FORMULA_ACCEPT(R"(a\above{1pt}b)", true) \
    FORMULA_ACCEPT(R"(a\above b)", true) \
    FORMULA_ACCEPT(R"(a\above)", false) \
    /*---- \middle 不在 \left...\right 里，或后面不是定界符 ---- */ \
    FORMULA_ACCEPT(R"(\middle|)", true) \
    FORMULA_ACCEPT(R"(\left(a\middle x\right))", true) \
    FORMULA_ACCEPT(R"(\middle)", true) \
    /*---- \big 后面不是定界符 ---- */ \
    FORMULA_ACCEPT(R"(\big x)", true) \
    FORMULA_ACCEPT(R"(\big)", true) \
    /*---- 宏定义不完整，或重定义未定义的命令 ---- */ \
    FORMULA_ACCEPT(R"(\newcommand)", false) \
    FORMULA_ACCEPT(R"(\newcommand{\fooF})", true) \
    FORMULA_ACCEPT(R"(\def)", false) \
    FORMULA_ACCEPT(R"(\def\xC)", false) \
    FORMULA_ACCEPT(R"(\renewcommand{\fooK}{a})", false) \
    FORMULA_ACCEPT(R"(\renewcommand)", false) \
    /*---- \hline \cline 不在表格环境里，或 \cline 参数不对 ---- */ \
    FORMULA_ACCEPT(R"(a\hline b)", false) \
    FORMULA_ACCEPT(R"(\hline)", false) \
    FORMULA_ACCEPT(R"(\cline{1-2})", false) \
    FORMULA_ACCEPT(R"(\begin{array}{cc}a&b\\\cline{1-3}c&d\end{array})", false) \
    FORMULA_ACCEPT(R"(\cline)", false) \
    FORMULA_ACCEPT(R"(\begin{array}{cc}a&b\\\cline{a}c&d\end{array})", false) \
    /*---- \tag 只能在编号环境里，行内数学模式报错 ---- */ \
    FORMULA_ACCEPT(R"(\tag{a})", true) \
    FORMULA_ACCEPT(R"(\begin{align}a\tag{1}\end{align})", true) \
    FORMULA_ACCEPT(R"(\tag)", true) \
    FORMULA_ACCEPT(R"(\tag{a}x)", true) \
    FORMULA_ACCEPT(R"(\tag*{a})", true) \
    FORMULA_ACCEPT(R"(\begin{align}a\notag\end{align})", true) \
    /*---- \label \mathchoice \mathpalette 参数不全 ---- */ \
    FORMULA_ACCEPT(R"(\label)", false) \
    FORMULA_ACCEPT(R"(\mathchoice{a}{b}{c})", false) \
    FORMULA_ACCEPT(R"(\mathchoice)", false) \
    FORMULA_ACCEPT(R"(\mathpalette)", false) \
    FORMULA_ACCEPT(R"(\mathpalette\mpB{a})", false) \
    /*---- equation 环境：TeX 不允许在行内数学模式里用，校验器当未知环境不检查 ---- */ \
    FORMULA_ACCEPT(R"(\begin{equation}a=b\end{equation})", true) \
    FORMULA_ACCEPT(R"(\begin{equation}a&b\end{equation})", true) \
    FORMULA_ACCEPT(R"(\begin{equation}a\end{equation}^2)", true) \
    FORMULA_ACCEPT(R"(\begin{equation}\begin{matrix}a\end{matrix}\end{equation})", true) \
    FORMULA_ACCEPT(R"(\begin{equation}a&b&c&d\end{equation})", true) \
    FORMULA_ACCEPT(R"(\begin{equation}a\\b\end{equation})", true) \
    /*未闭合，引擎报错，标为 false */ \
    FORMULA_ACCEPT(R"(\begin{equation}a)", false)

#define FORMULA_REJECTED_CASES(F) \
    /* 参数表里的每个命令：缺少必选参数，或者参数位置上是单独的 } */ \
    FORMULA_REJECT(R"(\dfrac{a})", "\\dfrac: argument not found", 9) \
    FORMULA_REJECT(R"(\dfrac})", "\\dfrac: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\tfrac{a})", "\\tfrac: argument not found", 9) \
    FORMULA_REJECT(R"(\tfrac})", "\\tfrac: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\binom{a})", "\\binom: argument not found", 9) \
    FORMULA_REJECT(R"(\binom})", "\\binom: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\dbinom{a})", "\\dbinom: argument not found", 10) \
    FORMULA_REJECT(R"(\dbinom})", "\\dbinom: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\tbinom{a})", "\\tbinom: argument not found", 10) \
    FORMULA_REJECT(R"(\tbinom})", "\\tbinom: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\cfrac{a})", "\\cfrac: argument not found", 9) \
    FORMULA_REJECT(R"(\cfrac})", "\\cfrac: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\cfrac[a]{a})", "\\cfrac: argument not found", 12) \
    FORMULA_REJECT(R"(\genfrac{\{}{\}}{0pt}{}{a})", "\\genfrac: argument not found", 26) \
    FORMULA_REJECT(R"(\genfrac})", "\\genfrac: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\sqrt)", "\\sqrt: argument not found", 5) \
    FORMULA_REJECT(R"(\sqrt})", "\\sqrt: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\sqrt[a])", "\\sqrt: argument not found", 8) \
    FORMULA_REJECT(R"(\xleftarrow)", "\\xleftarrow: argument not found", 11) \
    FORMULA_REJECT(R"(\xleftarrow})", "\\xleftarrow: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\xleftarrow[a])", "\\xleftarrow: argument not found", 14) \
    FORMULA_REJECT(R"(\xrightarrow)", "\\xrightarrow: argument not found", 12) \
    FORMULA_REJECT(R"(\xrightarrow})", "\\xrightarrow: argument has an extra }", 12) \
    FORMULA_REJECT(R"(\xrightarrow[a])", "\\xrightarrow: argument not found", 15) \
    FORMULA_REJECT(R"(\stackrel{a})", "\\stackrel: argument not found", 12) \
    FORMULA_REJECT(R"(\stackrel})", "\\stackrel: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\stackbin{a})", "\\stackbin: argument not found", 12) \
    FORMULA_REJECT(R"(\stackbin})", "\\stackbin: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\colorbox{red})", "\\colorbox: argument not found", 14) \
    FORMULA_REJECT(R"(\colorbox})", "\\colorbox: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\fcolorbox{red}{blue})", "\\fcolorbox: argument not found", 21) \
    FORMULA_REJECT(R"(\fcolorbox})", "\\fcolorbox: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\accentset{+})", "\\accentset: argument not found", 13) \
    FORMULA_REJECT(R"(\accentset})", "\\accentset: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\underaccent{+})", "\\underaccent: argument not found", 15) \
    FORMULA_REJECT(R"(\underaccent})", "\\underaccent: argument has an extra }", 12) \
    FORMULA_REJECT(R"(\cancel)", "\\cancel: argument not found", 7) \
    FORMULA_REJECT(R"(\cancel})", "\\cancel: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\bcancel)", "\\bcancel: argument not found", 8) \
    FORMULA_REJECT(R"(\bcancel})", "\\bcancel: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\xcancel)", "\\xcancel: argument not found", 8) \
    FORMULA_REJECT(R"(\xcancel})", "\\xcancel: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathscr)", "\\mathscr: argument not found", 8) \
    FORMULA_REJECT(R"(\mathscr})", "\\mathscr: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathds)", "\\mathds: argument not found", 7) \
    FORMULA_REJECT(R"(\mathds})", "\\mathds: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\shadowbox)", "\\shadowbox: argument not found", 10) \
    FORMULA_REJECT(R"(\shadowbox})", "\\shadowbox: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\ovalbox)", "\\ovalbox: argument not found", 8) \
    FORMULA_REJECT(R"(\ovalbox})", "\\ovalbox: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\doublebox)", "\\doublebox: argument not found", 10) \
    FORMULA_REJECT(R"(\doublebox})", "\\doublebox: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\undertilde)", "\\undertilde: argument not found", 11) \
    FORMULA_REJECT(R"(\undertilde})", "\\undertilde: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\Braket)", "\\Braket: argument not found", 7) \
    FORMULA_REJECT(R"(\Braket})", "\\Braket: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\Set)", "\\Set: argument not found", 4) \
    FORMULA_REJECT(R"(\Set})", "\\Set: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\Bra)", "\\Bra: argument not found", 4) \
    FORMULA_REJECT(R"(\Bra})", "\\Bra: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\Ket)", "\\Ket: argument not found", 4) \
    FORMULA_REJECT(R"(\Ket})", "\\Ket: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\overset{a})", "\\overset: argument not found", 11) \
    FORMULA_REJECT(R"(\overset})", "\\overset: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\underset{a})", "\\underset: argument not found", 12) \
    FORMULA_REJECT(R"(\underset})", "\\underset: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\sideset{_a^b}{'})", "\\sideset: argument not found", 17) \
    FORMULA_REJECT(R"(\sideset})", "\\sideset: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\prescript{a}{a})", "\\prescript: argument not found", 16) \
    FORMULA_REJECT(R"(\prescript})", "\\prescript: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\rule{2pt})", "\\rule: argument not found", 10) \
    FORMULA_REJECT(R"(\rule})", "\\rule: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\rule[1pt]{a})", "\\rule: argument not found", 13) \
    FORMULA_REJECT(R"(\rotatebox{30})", "\\rotatebox: argument not found", 14) \
    FORMULA_REJECT(R"(\rotatebox})", "\\rotatebox: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\rotatebox[origin=c]{a})", "\\rotatebox: argument not found", 23) \
    FORMULA_REJECT(R"(\scalebox{2})", "\\scalebox: argument not found", 12) \
    FORMULA_REJECT(R"(\scalebox})", "\\scalebox: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\resizebox{1cm}{!})", "\\resizebox: argument not found", 18) \
    FORMULA_REJECT(R"(\resizebox})", "\\resizebox: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\resizebox*{a}{a})", "\\resizebox: argument not found", 17) \
    FORMULA_REJECT(R"(\raisebox{1pt})", "\\raisebox: argument not found", 14) \
    FORMULA_REJECT(R"(\raisebox})", "\\raisebox: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\parbox{1cm})", "\\parbox: argument not found", 12) \
    FORMULA_REJECT(R"(\parbox})", "\\parbox: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\parbox[t]{a})", "\\parbox: argument not found", 13) \
    FORMULA_REJECT(R"(\makebox)", "\\makebox: argument not found", 8) \
    FORMULA_REJECT(R"(\makebox})", "\\makebox: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\makebox[1cm])", "\\makebox: argument not found", 13) \
    FORMULA_REJECT(R"(\framebox)", "\\framebox: argument not found", 9) \
    FORMULA_REJECT(R"(\framebox})", "\\framebox: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\framebox[1cm])", "\\framebox: argument not found", 14) \
    FORMULA_REJECT(R"(\reflectbox)", "\\reflectbox: argument not found", 11) \
    FORMULA_REJECT(R"(\reflectbox})", "\\reflectbox: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\fbox)", "\\fbox: argument not found", 5) \
    FORMULA_REJECT(R"(\fbox})", "\\fbox: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\boxed)", "\\boxed: argument not found", 6) \
    FORMULA_REJECT(R"(\boxed})", "\\boxed: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\smash)", "\\smash: argument not found", 6) \
    FORMULA_REJECT(R"(\smash})", "\\smash: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\smash[a])", "\\smash: argument not found", 9) \
    FORMULA_REJECT(R"(\hat)", "\\hat: argument not found", 4) \
    FORMULA_REJECT(R"(\hat})", "\\hat: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\tilde)", "\\tilde: argument not found", 6) \
    FORMULA_REJECT(R"(\tilde})", "\\tilde: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\acute)", "\\acute: argument not found", 6) \
    FORMULA_REJECT(R"(\acute})", "\\acute: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\grave)", "\\grave: argument not found", 6) \
    FORMULA_REJECT(R"(\grave})", "\\grave: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\ddot)", "\\ddot: argument not found", 5) \
    FORMULA_REJECT(R"(\ddot})", "\\ddot: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\dot)", "\\dot: argument not found", 4) \
    FORMULA_REJECT(R"(\dot})", "\\dot: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\bar)", "\\bar: argument not found", 4) \
    FORMULA_REJECT(R"(\bar})", "\\bar: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\breve)", "\\breve: argument not found", 6) \
    FORMULA_REJECT(R"(\breve})", "\\breve: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\check)", "\\check: argument not found", 6) \
    FORMULA_REJECT(R"(\check})", "\\check: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\vec)", "\\vec: argument not found", 4) \
    FORMULA_REJECT(R"(\vec})", "\\vec: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\mathring)", "\\mathring: argument not found", 9) \
    FORMULA_REJECT(R"(\mathring})", "\\mathring: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\widehat)", "\\widehat: argument not found", 8) \
    FORMULA_REJECT(R"(\widehat})", "\\widehat: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\widetilde)", "\\widetilde: argument not found", 10) \
    FORMULA_REJECT(R"(\widetilde})", "\\widetilde: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\dddot)", "\\dddot: argument not found", 6) \
    FORMULA_REJECT(R"(\dddot})", "\\dddot: argument has an extra }", 6) \
    FORMULA_REJECT(R"(\ddddot)", "\\ddddot: argument not found", 7) \
    FORMULA_REJECT(R"(\ddddot})", "\\ddddot: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\d)", "\\d: argument not found", 2) \
    FORMULA_REJECT(R"(\d})", "\\d: argument has an extra }", 2) \
    FORMULA_REJECT(R"(\b)", "\\b: argument not found", 2) \
    FORMULA_REJECT(R"(\b})", "\\b: argument has an extra }", 2) \
    FORMULA_REJECT(R"(\overline)", "\\overline: argument not found", 9) \
    FORMULA_REJECT(R"(\overline})", "\\overline: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\underline)", "\\underline: argument not found", 10) \
    FORMULA_REJECT(R"(\underline})", "\\underline: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\overbrace)", "\\overbrace: argument not found", 10) \
    FORMULA_REJECT(R"(\overbrace})", "\\overbrace: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\underbrace)", "\\underbrace: argument not found", 11) \
    FORMULA_REJECT(R"(\underbrace})", "\\underbrace: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\overrightarrow)", "\\overrightarrow: argument not found", 15) \
    FORMULA_REJECT(R"(\overrightarrow})", "\\overrightarrow: argument has an extra }", 15) \
    FORMULA_REJECT(R"(\overleftarrow)", "\\overleftarrow: argument not found", 14) \
    FORMULA_REJECT(R"(\overleftarrow})", "\\overleftarrow: argument has an extra }", 14) \
    FORMULA_REJECT(R"(\overleftrightarrow)", "\\overleftrightarrow: argument not found", 19) \
    FORMULA_REJECT(R"(\overleftrightarrow})", "\\overleftrightarrow: argument has an extra }", 19) \
    FORMULA_REJECT(R"(\underrightarrow)", "\\underrightarrow: argument not found", 16) \
    FORMULA_REJECT(R"(\underrightarrow})", "\\underrightarrow: argument has an extra }", 16) \
    FORMULA_REJECT(R"(\underleftarrow)", "\\underleftarrow: argument not found", 15) \
    FORMULA_REJECT(R"(\underleftarrow})", "\\underleftarrow: argument has an extra }", 15) \
    FORMULA_REJECT(R"(\underleftrightarrow)", "\\underleftrightarrow: argument not found", 20) \
    FORMULA_REJECT(R"(\underleftrightarrow})", "\\underleftrightarrow: argument has an extra }", 20) \
    FORMULA_REJECT(R"(\text)", "\\text: argument not found", 5) \
    FORMULA_REJECT(R"(\text})", "\\text: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\mbox)", "\\mbox: argument not found", 5) \
    FORMULA_REJECT(R"(\mbox})", "\\mbox: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\textit)", "\\textit: argument not found", 7) \
    FORMULA_REJECT(R"(\textit})", "\\textit: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\textbf)", "\\textbf: argument not found", 7) \
    FORMULA_REJECT(R"(\textbf})", "\\textbf: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\textsf)", "\\textsf: argument not found", 7) \
    FORMULA_REJECT(R"(\textsf})", "\\textsf: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\texttt)", "\\texttt: argument not found", 7) \
    FORMULA_REJECT(R"(\texttt})", "\\texttt: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\textrm)", "\\textrm: argument not found", 7) \
    FORMULA_REJECT(R"(\textrm})", "\\textrm: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\textsc)", "\\textsc: argument not found", 7) \
    FORMULA_REJECT(R"(\textsc})", "\\textsc: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\textcircled)", "\\textcircled: argument not found", 12) \
    FORMULA_REJECT(R"(\textcircled})", "\\textcircled: argument has an extra }", 12) \
    FORMULA_REJECT(R"(\textsuperscript)", "\\textsuperscript: argument not found", 16) \
    FORMULA_REJECT(R"(\textsuperscript})", "\\textsuperscript: argument has an extra }", 16) \
    FORMULA_REJECT(R"(\textsubscript)", "\\textsubscript: argument not found", 14) \
    FORMULA_REJECT(R"(\textsubscript})", "\\textsubscript: argument has an extra }", 14) \
    FORMULA_REJECT(R"(\mathbf)", "\\mathbf: argument not found", 7) \
    FORMULA_REJECT(R"(\mathbf})", "\\mathbf: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathit)", "\\mathit: argument not found", 7) \
    FORMULA_REJECT(R"(\mathit})", "\\mathit: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathrm)", "\\mathrm: argument not found", 7) \
    FORMULA_REJECT(R"(\mathrm})", "\\mathrm: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathsf)", "\\mathsf: argument not found", 7) \
    FORMULA_REJECT(R"(\mathsf})", "\\mathsf: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathtt)", "\\mathtt: argument not found", 7) \
    FORMULA_REJECT(R"(\mathtt})", "\\mathtt: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathbb)", "\\mathbb: argument not found", 7) \
    FORMULA_REJECT(R"(\mathbb})", "\\mathbb: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathcal)", "\\mathcal: argument not found", 8) \
    FORMULA_REJECT(R"(\mathcal})", "\\mathcal: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathfrak)", "\\mathfrak: argument not found", 9) \
    FORMULA_REJECT(R"(\mathfrak})", "\\mathfrak: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\boldsymbol)", "\\boldsymbol: argument not found", 11) \
    FORMULA_REJECT(R"(\boldsymbol})", "\\boldsymbol: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\bold)", "\\bold: argument not found", 5) \
    FORMULA_REJECT(R"(\bold})", "\\bold: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\frak)", "\\frak: argument not found", 5) \
    FORMULA_REJECT(R"(\frak})", "\\frak: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\Bbb)", "\\Bbb: argument not found", 4) \
    FORMULA_REJECT(R"(\Bbb})", "\\Bbb: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\oldstylenums)", "\\oldstylenums: argument not found", 13) \
    FORMULA_REJECT(R"(\oldstylenums})", "\\oldstylenums: argument has an extra }", 13) \
    FORMULA_REJECT(R"(\mathop)", "\\mathop: argument not found", 7) \
    FORMULA_REJECT(R"(\mathop})", "\\mathop: argument has an extra }", 7) \
    FORMULA_REJECT(R"(\mathbin)", "\\mathbin: argument not found", 8) \
    FORMULA_REJECT(R"(\mathbin})", "\\mathbin: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathrel)", "\\mathrel: argument not found", 8) \
    FORMULA_REJECT(R"(\mathrel})", "\\mathrel: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathopen)", "\\mathopen: argument not found", 9) \
    FORMULA_REJECT(R"(\mathopen})", "\\mathopen: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\mathclose)", "\\mathclose: argument not found", 10) \
    FORMULA_REJECT(R"(\mathclose})", "\\mathclose: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\mathpunct)", "\\mathpunct: argument not found", 10) \
    FORMULA_REJECT(R"(\mathpunct})", "\\mathpunct: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\mathord)", "\\mathord: argument not found", 8) \
    FORMULA_REJECT(R"(\mathord})", "\\mathord: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\mathinner)", "\\mathinner: argument not found", 10) \
    FORMULA_REJECT(R"(\mathinner})", "\\mathinner: argument has an extra }", 10) \
    FORMULA_REJECT(R"(\operatorname)", "\\operatorname: argument not found", 13) \
    FORMULA_REJECT(R"(\operatorname})", "\\operatorname: argument has an extra }", 13) \
    FORMULA_REJECT(R"(\phantom)", "\\phantom: argument not found", 8) \
    FORMULA_REJECT(R"(\phantom})", "\\phantom: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\hphantom)", "\\hphantom: argument not found", 9) \
    FORMULA_REJECT(R"(\hphantom})", "\\hphantom: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\vphantom)", "\\vphantom: argument not found", 9) \
    FORMULA_REJECT(R"(\vphantom})", "\\vphantom: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\llap)", "\\llap: argument not found", 5) \
    FORMULA_REJECT(R"(\llap})", "\\llap: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\rlap)", "\\rlap: argument not found", 5) \
    FORMULA_REJECT(R"(\rlap})", "\\rlap: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\clap)", "\\clap: argument not found", 5) \
    FORMULA_REJECT(R"(\clap})", "\\clap: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\mathllap)", "\\mathllap: argument not found", 9) \
    FORMULA_REJECT(R"(\mathllap})", "\\mathllap: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\mathrlap)", "\\mathrlap: argument not found", 9) \
    FORMULA_REJECT(R"(\mathrlap})", "\\mathrlap: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\mathclap)", "\\mathclap: argument not found", 9) \
    FORMULA_REJECT(R"(\mathclap})", "\\mathclap: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\substack)", "\\substack: argument not found", 9) \
    FORMULA_REJECT(R"(\substack})", "\\substack: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\pmod})", "\\pmod: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\mod})", "\\mod: argument has an extra }", 4) \
    FORMULA_REJECT(R"(\pod})", "\\pod: argument has an extra }", 4) \
    /* 补充：取参数的细节、可选参数、花括号、列数上限 */ \
    FORMULA_REJECT(R"(\makebox[a[b])", "\\makebox: argument not found", 13) \
    FORMULA_REJECT(R"(\sqrt[3])", "\\sqrt: argument not found", 8) \
    FORMULA_REJECT(R"({{{a}})", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"({{a})", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"({a{b})", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"({a{b}}})", "Unmatched closing brace '}'", 6) \
    FORMULA_REJECT("{a%}\nb", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"({\left(a\right))", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"({a\left(b})", "\\left has no matching \\right", 2) \
    FORMULA_REJECT(R"({)", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"(})", "Unmatched closing brace '}'", 0) \
    FORMULA_REJECT(R"(\frac{{a}})", "\\frac: argument not found", 10) \
    FORMULA_REJECT(R"(\frac{a}{b}})", "Unmatched closing brace '}'", 11) \
    FORMULA_REJECT(R"(\frac{a}})", "\\frac: argument has an extra }", 8) \
    FORMULA_REJECT(R"(\frac\})", "\\frac: argument not found", 7) \
    FORMULA_REJECT(R"(\begin{alignat}{1}a&b&c\end{alignat})", "\\begin{alignat}: too many columns", 21) \
    FORMULA_REJECT(R"(\begin{multline}a&b\end{multline})", "\\begin{multline}: too many columns", 17) \
    FORMULA_REJECT(R"(\begin{gather}a&b\end{gather})", "\\begin{gather}: too many columns", 15) \
    FORMULA_REJECT(R"(\begin{split}a&b\\c&d&e\end{split})", "\\begin{split}: too many columns", 21) \
    FORMULA_REJECT(R"(\begin{array}{cc}a&b\\c&d&e\end{array})", "\\begin{array}: too many columns", 25) \
    FORMULA_REJECT(R"(\begin{matrix}a\end{matrix}&b)", "'&' only available in array mode", 27) \
    FORMULA_REJECT(R"(a&\begin{matrix}b\end{matrix})", "'&' only available in array mode", 1) \
    FORMULA_REJECT(R"(a&)", "'&' only available in array mode", 1) \
    FORMULA_REJECT(R"(&a)", "'&' only available in array mode", 0) \
    FORMULA_REJECT(R"({{a&b}})", "'&' only available in array mode", 3) \
    FORMULA_REJECT(R"(\begin{matrix}\begin{cases}a\end{matrix}\end{cases})", "\\begin{cases} has no matching \\end{cases}", 14) \
    FORMULA_REJECT(R"(\end)", "\\end: argument not found", 4) \
    FORMULA_REJECT(R"(\begin)", "\\begin: argument not found", 6) \
    FORMULA_REJECT(R"(\begin{matrix)", "\\begin: argument not found", 6) \
    FORMULA_REJECT(R"(\right)x\left()", "\\right without matching \\left", 0) \
    FORMULA_REJECT(R"(\begin{matrix}\left(a\end{matrix}\right))", "\\left has no matching \\right", 14) \
    FORMULA_REJECT(R"(\left{\right})", "\\left invalid delimiter", 5) \
    FORMULA_REJECT(R"(x^\text{a}^b)", "Double superscript", 10) \
    FORMULA_REJECT(R"(x^\frac{a}{b}^c)", "Double superscript", 13) \
    FORMULA_REJECT(R"(\begin{matrix}a^b^c\end{matrix})", "Double superscript", 17) \
    FORMULA_REJECT(R"({{{{{{{{{{{{{{{{{{{{{{{{{{{{{{a}}}}}}}}}}}}}}}}}}}}}}}}}}}}})", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"(\begin{matrix}a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a&a\end{matrix})", "\\begin{matrix}: too many columns", 33) \
    FORMULA_REJECT(R"(\text{a&b})", "'&' only available in array mode", 7) \
    FORMULA_REJECT(R"(\mathrm{a&b})", "'&' only available in array mode", 9) \
    /*---- 上下标 ---- */ \
    FORMULA_REJECT(R"(x^2^3)", "Double superscript", 3) \
    FORMULA_REJECT(R"(x^2')", "Double superscript", 3) \
    FORMULA_REJECT(R"(x^{}'')", "Double superscript", 4) \
    FORMULA_REJECT(R"(x^{2}^3)", "Double superscript", 5) \
    FORMULA_REJECT(R"(a_i_j)", "Double subscript", 3) \
    FORMULA_REJECT(R"(x_'_2)", "Double subscript", 3) \
    FORMULA_REJECT(R"(x^'_)", "Double superscript", 2) \
    FORMULA_REJECT(R"(x__2)", "Double subscript", 2) \
    FORMULA_REJECT(R"(x^_2)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"(x_^2)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"(x_^')", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"(a^)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"(a_)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"({a^})", "Subscript/superscript has no content", 2) \
    FORMULA_REJECT(R"(a^&b)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT(R"(x_&b)", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT("x^ ", "Subscript/superscript has no content", 1) \
    FORMULA_REJECT("x^%c", "Subscript/superscript has no content", 1) \
    /*keep 命令的参数组闭合后恢复上下标状态，撇号/上下标触发双上标/双下标 */ \
    FORMULA_REJECT(R"(x^\hat{b}')", "Double superscript", 9) \
    FORMULA_REJECT(R"(x_\hat{b}_c)", "Double subscript", 9) \
    FORMULA_REJECT(R"(x^2_3^4)", "Double superscript", 5) \
    /*注释连同换行一起跳过，下一行的 ^ 仍然接在同一个原子上 */ \
    FORMULA_REJECT("x^2%\n^3", "Double superscript", 5) \
    /*---- 花括号 ---- */ \
    FORMULA_REJECT(R"(a})", "Unmatched closing brace '}'", 1) \
    FORMULA_REJECT(R"({a)", "Unmatched opening brace '{'", 0) \
    FORMULA_REJECT(R"(a{b}})", "Unmatched closing brace '}'", 4) \
    /*---- & ---- */ \
    FORMULA_REJECT(R"(a&b)", "'&' only available in array mode", 1) \
    FORMULA_REJECT(R"({a&b})", "'&' only available in array mode", 2) \
    /*& 写在环境里的花括号组里也报错 */ \
    FORMULA_REJECT(R"(\begin{matrix}{a&b}\end{matrix})", "'&' only available in array mode", 16) \
    /*未知环境里花括号组中的 & */ \
    FORMULA_REJECT(R"(\begin{foo}{a&b}\end{foo})", "'&' only available in array mode", 13) \
    /*---- 列数超过环境上限 ---- */ \
    FORMULA_REJECT(R"(\begin{cases}a&b&c\end{cases})", "\\begin{cases}: too many columns", 16) \
    FORMULA_REJECT(R"(\begin{pmatrix}a&b&c&d&e&f&g&h&i&j&k\end{pmatrix})", "\\begin{pmatrix}: too many columns", 34) \
    FORMULA_REJECT(R"(\begin{array}{cc}a&b&c\end{array})", "\\begin{array}: too many columns", 20) \
    FORMULA_REJECT(R"(\begin{array}{c}a&b\end{array})", "\\begin{array}: too many columns", 17) \
    FORMULA_REJECT(R"(\begin{array}{*{3}{c}}a&b&c&d\end{array})", "\\begin{array}: too many columns", 27) \
    FORMULA_REJECT(R"(\begin{array}{*{2}c}a&b&c\end{array})", "\\begin{array}: too many columns", 23) \
    /* *{k} 嵌套展开总列数 ≥10^5：引擎展开会耗尽内存，TeX 也挂死无法完成（实测），报错位置在 \begin */ \
    FORMULA_REJECT(R"(\begin{array}{*{100}{*{100}{*{100}{c}}}}a\end{array})", "\\begin{array}: column format too large", 0) \
    FORMULA_REJECT(R"(\begin{array}{*{999}{*{999}{*{999}{*{999}{c}}}}}a\end{array})", "\\begin{array}: column format too large", 0) \
    FORMULA_REJECT(R"(\begin{array}{*{10000}{*{10000}{c}}}a\end{array})", "\\begin{array}: column format too large", 0) \
    FORMULA_REJECT(R"(\begin{alignedat}{2}a&b&c&d&e\end{alignedat})", "\\begin{alignedat}: too many columns", 27) \
    FORMULA_REJECT(R"(\begin{split}a&b&c\end{split})", "\\begin{split}: too many columns", 16) \
    FORMULA_REJECT(R"(\begin{gathered}a&b\end{gathered})", "\\begin{gathered}: too many columns", 17) \
    FORMULA_REJECT(R"(\begin{bmatrix}a&a&a&a&a&a&a&a&a&a&a\end{bmatrix})", "\\begin{bmatrix}: too many columns", 34) \
    /*嵌套环境超列报内层环境名 */ \
    FORMULA_REJECT(R"(\begin{matrix}\begin{cases}a&b&c\end{cases}\end{matrix})", "\\begin{cases}: too many columns", 30) \
    FORMULA_REJECT(R"(\begin{alignedat}{0}a&b\end{alignedat})", "\\begin{alignedat}: too many columns", 21) \
    /*\cr 换行后仍检查列数 */ \
    FORMULA_REJECT(R"(\begin{cases}a&b\cr c&d&e\end{cases})", "\\begin{cases}: too many columns", 23) \
    /*---- \left、\right ---- */ \
    FORMULA_REJECT(R"(\left(x)", "\\left has no matching \\right", 0) \
    FORMULA_REJECT(R"(\left()", "\\left has no matching \\right", 0) \
    FORMULA_REJECT(R"(\right)x)", "\\right without matching \\left", 0) \
    FORMULA_REJECT(R"(\right))", "\\right without matching \\left", 0) \
    FORMULA_REJECT(R"(a\right))", "\\right without matching \\left", 1) \
    /*多个未配对的 \left 报第一个；组闭合时组内 \left 未配对 */ \
    FORMULA_REJECT(R"(\left(\left(x\right))", "\\left has no matching \\right", 0) \
    FORMULA_REJECT(R"({\left(a}b\right)", "\\left has no matching \\right", 1) \
    /*配对之后再出现 \right */ \
    FORMULA_REJECT(R"(\left(a\right)\right))", "\\right without matching \\left", 14) \
    /*\left、\right 后面不是定界符 */ \
    FORMULA_REJECT(R"(\left x)", "\\left invalid delimiter", 6) \
    FORMULA_REJECT(R"(\left)", "\\left invalid delimiter", 5) \
    FORMULA_REJECT(R"(\right)", "\\right invalid delimiter", 6) \
    FORMULA_REJECT(R"(\left(x\right)", "\\right invalid delimiter", 13) \
    FORMULA_REJECT(R"(\left(x\right\right))", "\\right invalid delimiter", 13) \
    FORMULA_REJECT(R"(\left(x\left(y\right)z\right)", "\\right invalid delimiter", 28) \
    FORMULA_REJECT(R"(\left\alpha x)", "\\left invalid delimiter", 5) \
    FORMULA_REJECT(R"(\left\mid x\right.)", "\\left invalid delimiter", 5) \
    FORMULA_REJECT(R"(\left\colon x\right.)", "\\left invalid delimiter", 5) \
    /*控制符号 \% 不是定界符；末尾单独的反斜杠 */ \
    FORMULA_REJECT(R"(\left\%)", "\\left invalid delimiter", 5) \
    FORMULA_REJECT(R"(\left\)", "\\left invalid delimiter", 5) \
    /*---- 环境 ---- */ \
    FORMULA_REJECT(R"(\begin{pmatrix}a\end{bmatrix})", "\\begin{pmatrix} has no matching \\end{pmatrix}", 0) \
    FORMULA_REJECT(R"(\begin{matrix}a)", "\\begin{matrix} has no matching \\end{matrix}", 0) \
    FORMULA_REJECT(R"(\begin{equation}a\end{align})", "\\begin{equation} has no matching \\end{equation}", 0) \
    /*\end 不带花括号；array 列格式未闭合吞掉 \end */ \
    FORMULA_REJECT(R"(\begin{matrix}a\end matrix)", "\\begin{matrix} has no matching \\end{matrix}", 0) \
    FORMULA_REJECT(R"(\begin{array}{cc a&b\end{array})", "\\begin{array} has no matching \\end{array}", 0) \
    /*---- 取参数 ---- */ \
    FORMULA_REJECT(R"(\frac{a})", "\\frac: argument not found", 8) \
    FORMULA_REJECT(R"(\frac{a)", "\\frac: argument not found", 5) \
    FORMULA_REJECT(R"(\frac})", "\\frac: argument has an extra }", 5) \
    FORMULA_REJECT(R"(\genfrac{a}{b})", "\\genfrac: argument not found", 14) \
    FORMULA_REJECT(R"(\sqrt[3)", "\\sqrt: optional argument not closed", 5) \
    /*末尾未闭合的必选参数组优先于外层未闭合花括号，取最内层 */ \
    FORMULA_REJECT(R"({\frac{a)", "\\frac: argument not found", 6) \
    FORMULA_REJECT(R"(\frac{\sqrt{a)", "\\sqrt: argument not found", 11) \
    FORMULA_REJECT(R"(\underaccent{a)", "\\underaccent: argument not found", 14) \
    /*] 在花括号组里不闭合可选参数 */ \
    FORMULA_REJECT(R"(\sqrt[{3])", "\\sqrt: optional argument not closed", 5) \
    /*\end 的环境名花括号未闭合 */ \
    FORMULA_REJECT(R"(\end{matrix)", "\\end: argument not found", 4) \
    /*参数位置的控制命令同样检查配对状态，TeX 对这些输入都报错 */ \
    FORMULA_REJECT(R"(\hat\right))", "\\right without matching \\left", 4) \
    FORMULA_REJECT(R"(\frac{a}\right))", "\\right without matching \\left", 8) \
    FORMULA_REJECT(R"(\hat\left()", "\\left has no matching \\right", 4) \
    FORMULA_REJECT(R"(\hat\begin{matrix})", "\\begin{matrix} has no matching \\end{matrix}", 4) \
    /*参数位置的命令自己的参数也要读全，上下标参数里的命令参数组闭合后保留上下标状态 */ \
    FORMULA_REJECT(R"(\frac\dot)", "\\frac: argument not found", 9) \
    FORMULA_REJECT(R"(x^\hat\frac{a}{b}^c)", "Double superscript", 17) \
    FORMULA_REJECT(R"(x^\frac{}{b}^c)", "Double superscript", 12) \
    /*\pmod 族参数组里的例外只限直接出现的单参数命令：下面这些 TeX 都报错 */ \
    FORMULA_REJECT(R"(\pmod{\frac})", "\\frac: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\pmod{{\dot}})", "\\dot: argument has an extra }", 11) \
    FORMULA_REJECT(R"(\mod{\dot})", "\\dot: argument has an extra }", 9) \
    FORMULA_REJECT(R"(\pmod{a\dot)", "\\dot: argument not found", 11) \
    /*---- \verb：定界符没有闭合时 TeX 报 \verb ended by end of line ---- */ \
    FORMULA_REJECT(R"(\verb)", "\\verb has no closing delimiter", 5) \
    FORMULA_REJECT(R"(\verb|a)", "\\verb has no closing delimiter", 7) \
    FORMULA_REJECT(R"(\verb*)", "\\verb has no closing delimiter", 6) \
    FORMULA_REJECT("\\verb|a\nb", "\\verb has no closing delimiter", 7) \
    FORMULA_REJECT(R"(\verb a b)", "\\verb has no closing delimiter", 9) \
    /*---- 双标变体、\left 无配对、array 列数超上限 ---- */ \
    FORMULA_REJECT(R"(x^a_b')", "Double superscript", 5) \
    FORMULA_REJECT(R"(\hat a^2')", "Double superscript", 8) \
    FORMULA_REJECT(R"(\underbrace{a}_{b}_{c})", "Double subscript", 18) \
    FORMULA_REJECT(R"(\left(\left.a\right))", "\\left has no matching \\right", 0) \
    FORMULA_REJECT(R"(\begin{array}{c}a&b&c\end{array})", "\\begin{array}: too many columns", 17)
// clang-format on
