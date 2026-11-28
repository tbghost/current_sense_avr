#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
tool_root="${AVR_TOOL_ROOT:-${HOME}/.local/avr}"
avrdude="${AVRDUDE_BIN:-${tool_root}/usr/bin/avrdude}"
programmer="${AVR_PROGRAMMER:-usbasp}"

firmware="${AVR_FIRMWARE:-spiuart}"

"${project_dir}/scripts/build-atmega.sh" --target "$firmware"
image="${project_dir}/output/atmega48/${firmware}.hex"

args=(-C "${tool_root}/etc/avrdude.conf" -p m48 -c "$programmer")
if [[ -n "${AVR_PORT:-}" ]]; then
    args+=(-P "$AVR_PORT")
fi
"$avrdude" "${args[@]}" -U "flash:w:${image}:i" "$@"