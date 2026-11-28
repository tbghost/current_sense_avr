#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
project_dir="$(cd "${script_dir}/.." && pwd)"

if ! command -v doxygen >/dev/null 2>&1; then
    echo "Doxygen is not installed. Install it with: sudo apt install doxygen graphviz" >&2
    exit 127
fi

cd "${project_dir}"
doxygen Doxyfile
