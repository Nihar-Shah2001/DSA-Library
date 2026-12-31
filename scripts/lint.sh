#!/usr/bin/env bash
# Checks formatting and runs clang-tidy. With --fix, reformats the code first.
# Needs the tools in scripts/requirements-lint.txt.
set -euo pipefail
cd "$(dirname "$0")/.."

if [[ "${1:-}" == "--fix" ]]; then
  find include examples tests \( -name '*.h' -o -name '*.cpp' \) -exec clang-format -i {} +
fi
find include examples tests \( -name '*.h' -o -name '*.cpp' \) \
  -exec clang-format --dry-run --Werror {} +
echo "clang-format: ok"

cmake -S . -B build-lint -DCMAKE_EXPORT_COMPILE_COMMANDS=ON >/dev/null
args=(-p build-lint --quiet)
if [[ "$(uname)" == "Darwin" ]]; then
  # clang-tidy from pip does not know where Xcode keeps the standard library.
  args+=("--extra-arg=-isysroot$(xcrun --show-sdk-path)")
fi
find examples tests -name '*.cpp' -print0 | xargs -0 -n 1 -P "$(getconf _NPROCESSORS_ONLN)" clang-tidy "${args[@]}"
echo "clang-tidy: ok"
