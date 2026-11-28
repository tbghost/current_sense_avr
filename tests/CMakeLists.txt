add_compile_options(-Wall -Wextra -g -O0)

# Host stand-ins for <avr/*.h> and the ATmega48 registers.
add_library(avr_stubs STATIC stubs/avr_stub.c)
target_include_directories(avr_stubs PUBLIC stubs)

add_executable(test_eep test_eep.c ${PROJECT_SOURCE_DIR}/src/eep.c)
target_include_directories(test_eep PRIVATE ${PROJECT_SOURCE_DIR}/src)

add_executable(test_firmware test_firmware.cpp)
target_include_directories(test_firmware PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(test_firmware PRIVATE avr_stubs)

add_test(NAME eep COMMAND test_eep)
add_test(NAME firmware COMMAND test_firmware)
