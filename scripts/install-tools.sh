#!/usr/bin/env bash
set -euo pipefail

tool_root="${HOME}/.local/avr"
tmp_dir="$(mktemp -d)"
trap 'rm -rf "$tmp_dir"' EXIT

mkdir -p "$tool_root"

packages=(gcc-avr binutils-avr avr-libc gdb-avr avrdude avarice libelf1t64 libftdi1 libhidapi-libusb0 libreadline8t64 libusb-0.1-4 libusb-1.0-0)
cd "$tmp_dir"
apt download "${packages[@]}"
for package in ./*.deb; do
    dpkg-deb -x "$package" "$tool_root"
done

printf 'AVR tools installed under %s\n' "$tool_root"
printf 'CMake, make and a host C compiler (cmake, build-essential) must be installed via apt.\n'
