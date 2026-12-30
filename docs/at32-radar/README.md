# AT32 Radar DSP & Open Firmware

Reverse engineering, sensitivity/power tuning patches, and a clean-sheet
open-source radar application for the Artery `AT32F403ACGT7` DSP MCU and
Infineon `BGT24` 24 GHz RF front end.

[← Back to Documentation Index](../README.md)

## Documents

| Document | Status | Summary |
|---|---|---|
| [AT32_RADAR_AND_MMCU.md](AT32_RADAR_AND_MMCU.md) | Reference | AT32F403A radar DSP pipeline, Mode 1 RF self-test, and unsigned `MMCU` BLE OTA wire spec |
| [AT32_TUNING_AND_POWER.md](AT32_TUNING_AND_POWER.md) | Live-verified | BGT24 power pins (`PB4`/`PB5`), chirp geometry, CFAR, and motorbike TTC/SNR thresholds |
| [AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md](AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md) | Live-verified | Emulated frame budget, adaptive-idle design, real sensitivity limits, and tuning presets |
| [AT32_LIVE_TUNE_AND_PATCHES.md](AT32_LIVE_TUNE_AND_PATCHES.md) | Live-verified | Dead FFT code cave (`1,708 B`), opt-in `--live-tune` (`TUN1`), `--fix-sticky-suppress`, and `--tag` |
| [AT32_NODEINFO_IMAGE.md](AT32_NODEINFO_IMAGE.md) | Live-verified | Custom AT32 node-info image used for nRF `Q 0x22` priming |
| [AT32_IDLE_CLOCK_SCALING.md](AT32_IDLE_CLOCK_SCALING.md) | Offline only | AHB `/2` idle clock-scaling patch and power-saving estimates |
| [OPEN_AT32_FIRMWARE.md](OPEN_AT32_FIRMWARE.md) | Offline only | Clean-sheet open-source AT32 radar firmware architecture, Unicorn verification, and bring-up plan |

## Related Code & Decompilation

- **Open-source AT32 firmware:** [`firmware/open_at32/README.md`](../../firmware/open_at32/README.md)
- **Thumb-2 assembly patches:** [`firmware/at32_patches/`](../../firmware/README.md#at32-assembly-patches)
- **AT32 decompilation:** [`decompilation/at32/README.md`](../../decompilation/at32/README.md)
- **Patching, emulation & flashing tools:** [`tools/README.md`](../../tools/README.md) (`tune_at32.py`, `mmcu_flash.py`, `emu_at32.py`, `benchmark_l508.py`)
