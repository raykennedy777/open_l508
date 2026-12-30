# Magene L508 starter firmware — cross build (clang/lld) + host unit tests.
#
# Cross toolchain: defaults to clang (--target=arm-none-eabi) + lld.
# On a machine with arm-none-eabi-gcc, override:
#   make TARGET_CC=arm-none-eabi-gcc TARGET_LD=... (or use CMakeLists.txt)
TARGET_CC ?= clang
HOST_CC   ?= cc
BUILD     ?= build

INCLUDES := -Iinclude
COMMON_CFLAGS := -std=c11 -Wall -Wextra -Werror $(INCLUDES) \
                 -ffreestanding -fno-builtin -fno-stack-protector \
                 -fno-asynchronous-unwind-tables -fno-unwind-tables
TARGET_ARCH := --target=arm-none-eabi -mcpu=cortex-m4 -mthumb \
               -mfpu=fpv4-sp-d16 -mfloat-abi=hard -Os -g
TARGET_LDFLAGS := -nostdlib -fuse-ld=lld -Wl,-T,linker/nrf52832_s313.ld \
                  -Wl,-e,Reset_Handler -Wl,--gc-sections \
                  -Wl,-Map=$(BUILD)/l508_firmware.map

TARGET_C_SRCS := src/main.c src/board.c src/radar_uart.c src/radar_protocol.c \
                 src/target_tracker.c src/battery.c src/led_pwm.c \
                 src/libc_stubs.c
TARGET_ASM_SRCS := src/startup.S
TARGET_OBJS := $(patsubst src/%.c,$(BUILD)/obj/%.o,$(TARGET_C_SRCS)) \
               $(patsubst src/%.S,$(BUILD)/obj/%.o,$(TARGET_ASM_SRCS))

CORE_HOST_SRCS := tests/test_core.c src/target_tracker.c src/battery.c \
                  src/radar_protocol.c

.PHONY: all test size clean

all: $(BUILD)/l508_firmware.bin $(BUILD)/l508_firmware.elf

$(BUILD)/obj:
	@mkdir -p $@

$(BUILD)/obj/%.o: src/%.c | $(BUILD)/obj
	$(TARGET_CC) $(TARGET_ARCH) $(COMMON_CFLAGS) -c $< -o $@

$(BUILD)/obj/%.o: src/%.S | $(BUILD)/obj
	$(TARGET_CC) $(TARGET_ARCH) -c $< -o $@

$(BUILD)/l508_firmware.elf: $(TARGET_OBJS) linker/nrf52832_s313.ld | $(BUILD)/obj
	$(TARGET_CC) $(TARGET_ARCH) $(TARGET_OBJS) $(TARGET_LDFLAGS) -o $@
	@llvm-size $@ 2>/dev/null || size $@ 2>/dev/null || true

$(BUILD)/l508_firmware.bin: $(BUILD)/l508_firmware.elf tools/elf2bin.py
	python3 tools/elf2bin.py $< $@

$(BUILD)/test_core: $(CORE_HOST_SRCS) include/l508/*.h | $(BUILD)/obj
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror -Iinclude -O2 \
		$(CORE_HOST_SRCS) -o $@

test: $(BUILD)/test_core
	./$(BUILD)/test_core

size: $(BUILD)/l508_firmware.elf
	@llvm-size $< 2>/dev/null || size $<

clean:
	rm -rf $(BUILD)
