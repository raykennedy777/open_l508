# Firmware

Open-source replacement firmware trees and stock-based assembly patches for the
two MCUs inside the Magene L508 (`AT32F403ACGT7` radar DSP and `nRF52832`
wireless/light controller).

[← Back to Main README](../README.md) · [Documentation Index](../docs/README.md)

## Subdirectories

| Directory | Target MCU | Status | Details |
|---|---|---|---|
| [`open_at32/`](open_at32/README.md) | Artery `AT32F403ACGT7` | Offline / emulated (`make check`) | Clean-sheet open-source radar DSP application replacing stock `0.112` on the unsigned `MMCU` path (`0x08005000`). See [OPEN_AT32_FIRMWARE.md](../docs/at32-radar/OPEN_AT32_FIRMWARE.md). |
| [`open_nrf52/`](open_nrf52/README.md) | Nordic `nRF52832` (S313) | Host-tested / cross-compiles | Bare-metal open-source starter app at `0x26000` (UART `AT`/`MG`, per-track warning fix, battery table without +5% offset, LED PWM). |
| `at32_patches/` | Artery `AT32F403ACGT7` | Live-verified (`adaptive_idle`, `live_tune`); offline (`idle_clock_scale`) | Thumb-2 assembly sources for opt-in patches applied to stock `0.112` by [`tools/tune_at32.py`](../tools/tune_at32.py). |

## AT32 Assembly Patches

Sources in `firmware/at32_patches/` are assembled and verified against the
embedded bytes in [`tools/tune_at32.py`](../tools/tune_at32.py) by the offline
test suites:

- [`adaptive_idle.s`](at32_patches/adaptive_idle.s) — adaptive idle sleep (`--adaptive-idle`) and RF warm-up `WFI` (`--warmup-wfi`); see [AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md](../docs/at32-radar/AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md)
- [`live_tune.s`](at32_patches/live_tune.s) — RAM-only live tuning (`--live-tune`, `TUN1` over `W 0x23`/`W 0x21`) and sticky-suppression release (`--fix-sticky-suppress`); see [AT32_LIVE_TUNE_AND_PATCHES.md](../docs/at32-radar/AT32_LIVE_TUNE_AND_PATCHES.md)
- [`idle_clock_scale.s`](at32_patches/idle_clock_scale.s) — experimental AHB `/2` idle clock scaling (`--idle-clock-scale`); see [AT32_IDLE_CLOCK_SCALING.md](../docs/at32-radar/AT32_IDLE_CLOCK_SCALING.md)

## Quick Build & Test

```sh
make -C firmware/open_at32 check
make -C firmware/open_nrf52 test all
```
