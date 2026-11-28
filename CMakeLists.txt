cmake_minimum_required(VERSION 3.20)
project(current_sense_avr LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_SYSTEM_PROCESSOR STREQUAL "avr")
    enable_language(ASM)

    function(add_avr_firmware target)
        add_executable(${target} ${ARGN})
        set_target_properties(${target} PROPERTIES SUFFIX ".elf")
        target_include_directories(${target} PRIVATE src)
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:C,CXX>:-Wall>
            $<$<COMPILE_LANGUAGE:C,CXX>:-Wextra>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${AVR_OBJCOPY} -O ihex -R .eeprom
                    $<TARGET_FILE:${target}> $<TARGET_FILE_DIR:${target}>/${target}.hex
            COMMAND ${AVR_SIZE} -C --mcu=${AVR_MCU} $<TARGET_FILE:${target}>
            VERBATIM)
    endfunction()

    # Consolidated firmware implemented in main.cpp, with C EEPROM support.
    add_avr_firmware(spiuart src/main.cpp src/eep.c src/support.c src/asm.S)
else()
    enable_testing()
    add_subdirectory(tests)
endif()

find_package(Doxygen)
if(Doxygen_FOUND)
    add_custom_target(docs
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_SOURCE_DIR}/docs/output"
        COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/Doxyfile"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Generating Doxygen documentation"
        VERBATIM)
endif()
