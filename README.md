CMake project for current sensing with an ATmega48 clocked at 7.3728 MHz.

## Layout

| Path | Purpose |
| --- | --- |
| `src/eep.c`, `src/spiuart.h` | Consolidated `spiuart` firmware (C++, C-compatible firmware modules) |
| `src/main.cpp`, `src/eep.c`, `src/spiuart.h`, `src/support.c`, `src/asm.S` | Consolidated firmware (C++, C and AVR assembly) |
| `tests/` | Host unit tests with stubbed `<avr/*.h>` headers |
| `cmake/avr-gcc.cmake` | AVR toolchain file |

## Requirements

- VS Code with the C/C++ and CMake Tools extensions
- Ubuntu/Debian with `cmake`, `build-essential`, `apt`, and `dpkg-deb`
- USBasp for ISP flashing
- Atmel-ICE connected to RESET/debugWIRE for hardware debugging

Run `scripts/install-tools.sh` once to install AVR-GCC, AVR-GDB, avrdude, and AVaRICE under `~/.local/avr` without root access. The script downloads Debian packages, so apt sources must be configured. Set `AVR_TOOL_ROOT` to use another location; if no toolchain is found there, `avr-gcc` from `PATH` is used.

## Build

```sh
scripts/build-atmega.sh                    # firmware
scripts/build-atmega.sh --target spiuart   # one image
scripts/build-tests.sh                     # build and run unit tests
scripts/build.sh [atmega|tests|all]        # dispatcher, default: atmega
```

The ELF and Intel HEX files are written to `output/atmega48/`, the unit tests to `output/tests/`. C++ exceptions and RTTI are disabled in the firmware.

## Flash

Connect USBasp to the target's ISP header, then run:

```sh
scripts/flash.sh
```

USBasp is the default programmer. Select another avrdude programmer with `AVR_PROGRAMMER`, and set `AVR_PORT` when that programmer uses a serial port. The script builds and flashes the consolidated `spiuart` image.

## Debug

Connect Atmel-ICE to target VCC, GND, and RESET/debugWIRE. Enable the ATmega48 DWEN fuse using your programmer/debugger before launching `ATmega48: debugWIRE (Atmel-ICE)` in VS Code. Do not enable DWEN while an ISP operation is in progress; use the debugger's disable-debugWIRE action before returning to ISP programming. The VS Code launch configuration builds the ELF, starts AVaRICE, and connects AVR-GDB on port 1234.

## Wiring

- UART TX: PD1 (9600 baud, 8-N-1)
- LED: PB5 through a current-limiting resistor to GND
- Clock: 7.3728 MHz; configure the hardware clock source/fuses accordingly

## API documentation

Install Doxygen and Graphviz, then generate the HTML documentation:

```sh
scripts/build-docs.sh
```

The generated pages are written to `docs/output/html/index.html`. When configuring with CMake, the optional `docs` target also generates this documentation:

```sh
cmake --build output/tests --target docs
```