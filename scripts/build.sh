#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Usage: build.sh [atmega|tests|all] [args...]   (default: atmega)
case "${1:-atmega}" in
    atmega)
        shift || true
        exec "${script_dir}/build-atmega.sh" "$@"
        ;;
    tests)
        shift
        exec "${script_dir}/build-tests.sh" "$@"
        ;;
    all)
        "${script_dir}/build-tests.sh"
        exec "${script_dir}/build-atmega.sh"
        ;;
    *)
        exec "${script_dir}/build-atmega.sh" "$@"
        ;;
esac