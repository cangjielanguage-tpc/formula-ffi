#!/usr/bin/env bash
# 一键编译并运行单元测试（LLT）。可以在任意目录下执行，例如：
#   bash tests/LLT/run_tests.sh
#   ./tests/LLT/run_tests.sh
#
# 产物放在引擎根目录的 build/tests 下（build/ 已被 .gitignore 忽略）。
# 脚本退出码就是测试程序的退出码：全部通过时为 0。

set -euo pipefail

# 引擎根目录是本脚本所在目录的上两级
ENGINE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="$ENGINE_DIR/build/tests"

# 有 ninja 就用 ninja，否则用 make
if command -v ninja >/dev/null 2>&1; then
    GENERATOR=(-G Ninja)
else
    GENERATOR=()
fi

echo "== 配置"
cmake -S "$ENGINE_DIR/tests/LLT" -B "$BUILD_DIR" "${GENERATOR[@]}"

echo "== 编译"
cmake --build "$BUILD_DIR" -j

echo "== 运行"
"$BUILD_DIR/formula_tests"
