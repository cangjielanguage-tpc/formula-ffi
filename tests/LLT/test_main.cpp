#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest/doctest.h"

#include "test_util.h"

// 自己提供 main 函数，是为了在 doctest 重定向标准输出之前留下标准输出的副本
int main(int argc, char** argv) {
    openReportOut();
    doctest::Context context;
    context.applyCommandLine(argc, argv);
    return context.run();
}
