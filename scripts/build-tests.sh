#!/usr/bin/env bash
# Build and run the host unit tests. Extra arguments go to ctest (e.g. -R firmware).
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cmake="${CMAKE_BIN:-cmake}"
ctest="${CTEST_BIN:-ctest}"

cd "$project_dir"
"$cmake" --preset tests
"$cmake" --build --preset tests
exec "$ctest" --preset tests "$@"
