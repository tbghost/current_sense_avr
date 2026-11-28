set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)

if(DEFINED ENV{AVR_TOOL_ROOT})
    set(_avr_root "$ENV{AVR_TOOL_ROOT}")
else()
    set(_avr_root "$ENV{HOME}/.local/avr")
endif()

# Use the user-local toolchain from scripts/install-tools.sh, else fall back to PATH.
if(EXISTS "${_avr_root}/usr/bin/avr-gcc")
    set(_avr_bin "${_avr_root}/usr/bin/")
else()
    set(_avr_bin "")
endif()

if(NOT DEFINED AVR_MCU)
    set(AVR_MCU atmega48)
endif()
if(NOT DEFINED AVR_F_CPU)
    set(AVR_F_CPU 7372800UL)
endif()

set(CMAKE_C_COMPILER   "${_avr_bin}avr-gcc")
set(CMAKE_CXX_COMPILER "${_avr_bin}avr-g++")
set(CMAKE_ASM_COMPILER "${_avr_bin}avr-gcc")
set(AVR_OBJCOPY "${_avr_bin}avr-objcopy")
set(AVR_SIZE    "${_avr_bin}avr-size")

set(_avr_flags "-mmcu=${AVR_MCU} -DF_CPU=${AVR_F_CPU}")
set(CMAKE_C_FLAGS_INIT   "${_avr_flags}")
set(CMAKE_CXX_FLAGS_INIT "${_avr_flags}")
set(CMAKE_ASM_FLAGS_INIT "${_avr_flags}")

set(CMAKE_C_FLAGS_DEBUG_INIT   "-Og -g3")
set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Og -g3")
set(CMAKE_ASM_FLAGS_DEBUG_INIT "-g3")
set(CMAKE_C_FLAGS_RELEASE_INIT   "-Os")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Os")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
