cmake_minimum_required(VERSION 3.20)
project(l508_firmware C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Host unit tests (core logic, no hardware registers)
add_executable(test_core
  tests/test_core.c
  src/target_tracker.c
  src/battery.c
  src/radar_protocol.c)
target_include_directories(test_core PRIVATE include)
target_compile_options(test_core PRIVATE -Wall -Wextra -Werror -O2)

# Cross target: expects an arm-none-eabi toolchain file, e.g.
#   cmake -B build -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
if(CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_PROCESSOR MATCHES "arm")
  add_executable(l508_firmware.elf
    src/startup.S
    src/main.c
    src/board.c
    src/radar_uart.c
    src/radar_protocol.c
    src/target_tracker.c
    src/battery.c
    src/led_pwm.c
    src/libc_stubs.c)
  target_include_directories(l508_firmware.elf PRIVATE include)
  target_compile_options(l508_firmware.elf PRIVATE
    -Wall -Wextra -Werror -ffreestanding -fno-builtin -Os
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
  target_link_options(l508_firmware.elf PRIVATE
    -nostdlib -T ${CMAKE_CURRENT_SOURCE_DIR}/linker/nrf52832_s313.ld
    -Wl,-e,Reset_Handler -Wl,--gc-sections)
  add_custom_command(TARGET l508_firmware.elf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "Use tools/elf2bin.py to create the raw .bin")
endif()
