# Open AT32F403A radar application for the L508. OFFLINE build and tests only.
#   make            build/open_at32.elf and build/open_at32.bin
#   make test       host unit tests with sanitizers
#   make emu        Unicorn tests of the real .bin (runs the groups in parallel)
#   make check      all of the above
# Options (use a separate BUILD directory for each set):
#   IDLE_AHB_DIV2=1   experimental AHB/2 clock in the idle gap. Off by default.
TARGET_CC ?= clang
HOST_CC   ?= cc
LLVM      ?= $(shell dirname "$$(command -v llvm-objdump 2>/dev/null || echo /opt/homebrew/opt/llvm/bin/llvm-objdump)")
PY        ?= python3
EMU_PY    ?= ../../.venv-emu/bin/python
BUILD     ?= build
TAG       ?= open001
IDLE_AHB_DIV2 ?= 0

DEFS   := -DBUILD_TAG='"$(TAG)"' -DIDLE_AHB_DIV2=$(IDLE_AHB_DIV2)
WARN   := -std=c11 -Wall -Wextra -Werror -Wshadow -Wconversion -Wno-sign-conversion \
          -Wdouble-promotion -Wmissing-prototypes
ARCH   := --target=arm-none-eabi -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS := $(ARCH) $(WARN) $(DEFS) -Iinclude -O2 -g -ffreestanding -fno-builtin -fno-math-errno \
          -ffunction-sections -fdata-sections -fno-stack-protector \
          -fno-unwind-tables -fno-asynchronous-unwind-tables
LDFLAGS := -nostdlib -fuse-ld=lld -Wl,-T,linker/at32f403a_app.ld -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/open_at32.map

PURE := src/fastmath.c src/fft.c src/radar_dsp.c src/tracker.c src/vco_comp.c src/config.c \
        src/selftest.c src/mg_proto.c
SRCS := $(PURE) src/at32_hw.c src/main.c src/libc_stubs.c
OBJS := $(patsubst src/%.c,$(BUILD)/obj/%.o,$(SRCS)) $(BUILD)/obj/startup.o
HDRS := $(wildcard include/*.h)

.PHONY: all test emu check inspect clean
all: $(BUILD)/open_at32.bin

$(BUILD)/obj/%.o: src/%.c $(HDRS) Makefile
	@mkdir -p $(@D)
	$(TARGET_CC) $(CFLAGS) -c $< -o $@
$(BUILD)/obj/startup.o: src/startup.S Makefile
	@mkdir -p $(@D)
	$(TARGET_CC) $(ARCH) -c $< -o $@
$(BUILD)/open_at32.elf: $(OBJS) linker/at32f403a_app.ld
	$(TARGET_CC) $(ARCH) $(OBJS) $(LDFLAGS) -o $@
	$(LLVM)/llvm-size $@
$(BUILD)/open_at32.bin: $(BUILD)/open_at32.elf tools/elf2bin.py
	$(PY) tools/elf2bin.py $< $@
	$(LLVM)/llvm-objdump -d --no-show-raw-insn $< > $(BUILD)/open_at32.lst

$(BUILD)/test_core: tests/test_core.c $(PURE) $(HDRS) Makefile
	@mkdir -p $(@D)
	$(HOST_CC) $(WARN) $(DEFS) -Wno-double-promotion -Wno-conversion -Iinclude -O2 -g \
	  -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_core.c $(PURE) -lm -o $@
test: $(BUILD)/test_core
	./$(BUILD)/test_core

$(BUILD)/ahb2/open_at32.bin: $(SRCS) src/startup.S $(HDRS) Makefile
	$(MAKE) BUILD=$(BUILD)/ahb2 IDLE_AHB_DIV2=1 all
emu: $(BUILD)/open_at32.bin $(BUILD)/ahb2/open_at32.bin
	$(EMU_PY) tests/test_emu_open_at32.py
inspect: $(BUILD)/open_at32.bin
	$(PY) tools/check_image.py $<
check: all test emu inspect
clean:
	rm -rf $(BUILD)
