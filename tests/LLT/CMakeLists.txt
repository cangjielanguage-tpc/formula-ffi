# 公式校验器和引擎解析的单元测试（LLT，底层测试），是独立的工程，不依赖主工程的 CMakeLists.txt。
#
# 用法（在引擎根目录执行，build/ 已在 .gitignore 里）：
#   cmake -S tests/LLT -B build/tests
#   cmake --build build/tests
#   build/tests/formula_tests
# 或者直接运行 tests/LLT/run_tests.sh，一次完成上面三步。

cmake_minimum_required(VERSION 3.10)
project(formula_tests CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

get_filename_component(ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

# doctest 是单头文件的单元测试框架，third_party 不入库。
# 本地没有 doctest.h 时，配置阶段自动下载与仓库同版本的 2.4.12。
# 断网机器请手动放置到 tests/LLT/third_party/doctest/doctest.h，
# 或者用 -DDOCTEST_URL=<镜像地址> 指定可用的下载地址。
set(DOCTEST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/doctest/doctest.h")
set(DOCTEST_URL "https://raw.githubusercontent.com/doctest/doctest/v2.4.12/doctest/doctest.h"
    CACHE STRING "doctest.h 的下载地址")
if(NOT EXISTS "${DOCTEST_FILE}")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/third_party/doctest")
    message(STATUS "Downloading doctest.h from ${DOCTEST_URL}")
    file(DOWNLOAD "${DOCTEST_URL}" "${DOCTEST_FILE}" STATUS doctest_status TIMEOUT 60)
    list(GET doctest_status 0 doctest_code)
    if(NOT doctest_code EQUAL 0)
        file(REMOVE "${DOCTEST_FILE}")
        message(FATAL_ERROR
            "下载 doctest.h 失败（${doctest_status}）。\n"
            "请手动放置 ${DOCTEST_FILE}（github.com/doctest/doctest v2.4.12），\n"
            "或用 -DDOCTEST_URL=<镜像地址> 指定可用的下载地址。")
    endif()
endif()

# 引擎的全部源文件。示例程序和平台相关的绘制代码不参与编译：
# 测试只需要解析公式，字体和文字排版由 platform_stub.cpp 提供空实现。
file(GLOB_RECURSE ENGINE_SRC "${ENGINE_DIR}/src/*.cpp")
list(FILTER ENGINE_SRC EXCLUDE REGEX "/samples/.*")
list(FILTER ENGINE_SRC EXCLUDE REGEX "/platform/.*")

add_executable(formula_tests
    test_main.cpp
    platform_stub.cpp
    formula_cases.cpp
    ${ENGINE_SRC}
)

target_include_directories(formula_tests PRIVATE
    "${ENGINE_DIR}/src"
    third_party
)

# 源文件是 UTF-8 编码，注释里有中文
if(MSVC)
    target_compile_options(formula_tests PRIVATE /utf-8)
endif()

# Windows 的头文件只有定义了 _USE_MATH_DEFINES 才提供 M_PI，引擎的源码里用到了它
if(WIN32)
    target_compile_definitions(formula_tests PRIVATE _USE_MATH_DEFINES)
endif()
