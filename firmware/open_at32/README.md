# Open AT32F403A radar application for the L508

This directory has a new radar application for the AT32F403A of the Magene L508. It replaces stock image 0.112 on the
unsigned `MMCU` path (app base `0x08005000`).

**Status: tested only in emulation and in host unit tests. It never ran on a real AT32 or a real BGT24. Do not flash it
before you complete the stages in [OPEN_AT32_FIRMWARE.md](../../docs/at32-radar/OPEN_AT32_FIRMWARE.md#8-stages-before-a-flash).**

## Build and test

Requires `clang` with an ARM target, `ld.lld`, LLVM binutils (`llvm-objdump`,
`llvm-nm`, `llvm-size` — on `PATH` or overridden via `LLVM=/path/to/llvm/bin`),
and `.venv-emu` with `unicorn` and `capstone` (`requirements-emu.txt`).

```bash
make            # build/open_at32.elf, .bin, .lst, .map
make test       # host unit tests with sanitizers, about 5 s
make emu        # Unicorn tests of the real .bin against stock, about 60 s
make inspect    # image checks for the MMCU path
make check      # all of the above
```

One emulator group: `../../.venv-emu/bin/python tests/test_emu_open_at32.py mg01_active`. Option `-l` gives the list.

| Option | Default | Effect |
|---|---|---|
| `TAG=open001` | `open001` | Build tag in `AT 0xAA` and in `W 0x21`. It must have 7 characters |
| `IDLE_AHB_DIV2=1` | 0 | Experimental AHB / 2 clock in the idle gap. Use a different `BUILD` directory |

## Files

| Path | Content |
|---|---|
| `src/startup.S`, `linker/at32f403a_app.ld` | Vector table, reset code, fault entry, memory map |
| `src/at32_hw.c`, `include/at32_regs.h` | Clocks, UART5, capture, recovery (`MG 01`) |
| `src/main.c` | Boot window, frame loop, adaptive idle, readback pages |
| `src/mg_proto.c` | `MG` parser and `AT` replies |
| `src/fft.c`, `src/radar_dsp.c`, `src/tracker.c` | FFT, CFAR, clusters, tracks, TTC filter |
| `src/config.c` | `TUN1` live tuning |
| `src/selftest.c`, `src/vco_comp.c` | Mode 1, VCO ramp and temperature compensation |
| `tests/test_core.c` | Host unit tests |
| `tests/emu.py`, `tests/test_emu_open_at32.py` | Emulator model and test groups |
| `tools/elf2bin.py`, `tools/check_image.py` | Image conversion and image checks |

## Rules for a change

1. Keep `MG 01` in the UART5 interrupt, at the highest priority, with no dependency on `main()`.
2. Do not add a wait without a limit. A main loop stop of 2 s writes `TAGM` and resets into the bootloader.
3. Do not write to flash, except to the `TAGM` page `0x08004800`.
4. Run `make check`. All groups must pass before an image leaves this directory.
