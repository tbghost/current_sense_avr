#!/usr/bin/env bash
# Build the ATmega48 firmware. Extra arguments go to "cmake --build" (e.g. --target spiuart).
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cmake="${CMAKE_BIN:-cmake}"

cd "$project_dir"
"$cmake" --preset atmega48
exec "$cmake" --build --preset atmega48 "$@"
