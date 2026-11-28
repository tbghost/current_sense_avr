#!/usr/bin/env bash
set -euo pipefail

tool_root="${AVR_TOOL_ROOT:-${HOME}/.local/avr}"
export LD_LIBRARY_PATH="${tool_root}/usr/lib/x86_64-linux-gnu:${tool_root}/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
exec "${AVARICE_BIN:-${tool_root}/usr/bin/avarice}" --edbg --debugwire "${AVARICE_PORT:-:1234}"