# Documentation Index & Project Guide

This page is the map to the Magene L508 hardware reference, protocol specs,
tuning guides, tools, and offline test workflows.

## Project Status

- **Sealed BLE tooling (live-verified):** `tools/l508_ctl.py` works on stock
  `0.116` without flashing anything.
- **AT32 radar tuning (`trka1_nodeinfo`, live-verified & road-tested):**
  custom sensitivity, adaptive idle, warm-up `WFI`, sticky-suppression fix,
  and node-info descriptor for BLE staging. See
  [AT32_LIVE_TUNE_AND_PATCHES.md](AT32_LIVE_TUNE_AND_PATCHES.md) and
  [AT32_NODEINFO_IMAGE.md](AT32_NODEINFO_IMAGE.md).
- **nRF52832 Garmin ANT+ membership v2 (live-verified on sealed `0.116`):**
  retains Garmin light-network membership across automatic sleep/wake and
  long-press power cycles (including charging). Uses page-`0x36` staging and a
  CRC-32 self-check before touching app pages. See
  [OFFLINE_NRF_PATCH_V2.md](OFFLINE_NRF_PATCH_V2.md).
- **Offline / not yet flashed:** open-source AT32 firmware
  ([OPEN_AT32_FIRMWARE.md](OPEN_AT32_FIRMWARE.md)), AT32 idle AHB `/2` clock
  scaling ([AT32_IDLE_CLOCK_SCALING.md](AT32_IDLE_CLOCK_SCALING.md)),
  open-source nRF52 starter ([`firmware/open_nrf52/`](../firmware/open_nrf52/README.md)),
  and the parked FDS cold-boot persistence design
  ([FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md)).

## Hardware Summary

| Component | Part | Notes |
|---|---|---|
| Wireless / Light MCU | **Nordic `N52832 QFAAE0`** (Rev 2, 512 KB Flash / 64 KB RAM) | SoftDevice S313 (`0xD0`), app at `0x26000`; SWD pads `GND1`/`CLK1`/`DIO1`; BLE DFU enforces ECDSA P-256 signatures |
| Radar DSP MCU | **Artery `AT32F403ACGT7`** (240 MHz Cortex-M4F, 1 MB Flash / 224 KB SRAM) | App at `0x08005000` (unsigned `.bin`, `MMCU`, `node_id: 263`); SWD pads `SWDCLK`/`SWDIO`/`RST`/`GND` |
| 24 GHz RF Front End | **Infineon BGT24** + 2×2 patch array | Driven by AT32 `TMR8`→`DMA2_Ch3`→`DAC` (chirp) and `ADC1`→`DMA1_Ch1`; Weye-Tech `"Bicycle"` DSP stack |
| Inter-MCU Link | 115200 8N1 UART (`AT` / `MG` frames) | nRF `P0.02`/`P0.03` ↔ AT32 `UART5` (`PB9` TX / `PB8` RX, pads `MRX`/`MTX`) |
| Tail Light & Power | 12 red SMD LEDs (`PWM0` `P0.16–19`), I²C accel (`0x6C`), button (`P0.20`), `1500 mAh` 3.7 V Li-Po | PCB `E50100178 VER.A` (FCC ID `2ALZG-320` internal photos) |

> Internal hardware photos from FCC filing `2ALZG-320` (exhibits 6054364 and
> 6054368) are kept locally in `pics/` (git-ignored) and are publicly available
> from the FCC database.

## Documentation Map

### Core Hardware, Protocols & Power
- [HARDWARE_AND_PROTOCOL.md](HARDWARE_AND_PROTOCOL.md) — nRF52832 pinout, memory map, UART `AT`/`MG` frames, ANT+ and BLE internals
- [BLE_PROTOCOL.md](BLE_PROTOCOL.md) — full `8ce5cc01` (`CC02` `'W'` and `CC03` `'Q'`) BLE command and telemetry spec
- [BATTERY_AND_POWER_ANALYSIS.md](BATTERY_AND_POWER_ANALYSIS.md) — battery ADC/LUT quirks, exact 7-mode LED PWM duty-cycle math, and benchmarking workflow
- [FLASHING_AND_RECOVERY.md](FLASHING_AND_RECOVERY.md) — BLE DFU, `MMCU`, SWD pads, APPROTECT, and recovery options
- [SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md](SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md) — audit of what can and cannot be flashed on a sealed L508

### AT32 Radar DSP Tuning & Open Firmware
- [AT32_RADAR_AND_MMCU.md](AT32_RADAR_AND_MMCU.md) — AT32F403A radar DSP pipeline, Mode 1 RF self-test, and unsigned `MMCU` OTA wire spec
- [AT32_TUNING_AND_POWER.md](AT32_TUNING_AND_POWER.md) — BGT24 power pins (`PB4`/`PB5`), chirp geometry, CFAR, and motorbike TTC/SNR thresholds
- [AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md](AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md) — emulated frame budget, adaptive-idle design, real sensitivity limits, and presets
- [AT32_LIVE_TUNE_AND_PATCHES.md](AT32_LIVE_TUNE_AND_PATCHES.md) — dead FFT code cave (`1,708 B`), opt-in `--live-tune` (`TUN1`), `--fix-sticky-suppress`, and `--tag`
- [AT32_IDLE_CLOCK_SCALING.md](AT32_IDLE_CLOCK_SCALING.md) — offline AHB `/2` idle clock-scaling patch and power estimates
- [AT32_NODEINFO_IMAGE.md](AT32_NODEINFO_IMAGE.md) — custom AT32 node-info image used for nRF `Q 0x22` priming
- [OPEN_AT32_FIRMWARE.md](OPEN_AT32_FIRMWARE.md) — clean-sheet open-source AT32 radar firmware architecture, Unicorn verification, and bring-up plan

### Garmin ANT+ Sleep/Wake Bug & nRF52832 Patch
- [GARMIN_ANT_SLEEP_WAKE_BUG.md](GARMIN_ANT_SLEEP_WAKE_BUG.md) — root-cause proof of why Garmin loses light control and battery status after auto-sleep
- [BT_ANT_STACK_PATCHES.md](BT_ANT_STACK_PATCHES.md) — ranked Bluetooth and ANT+ fix designs
- [RETAINED_MEMBERSHIP_SPEC.md](RETAINED_MEMBERSHIP_SPEC.md) — retained light-membership record format and lifecycle rules
- [OFFLINE_NRF_PATCH_V2.md](OFFLINE_NRF_PATCH_V2.md) — v2 retained-membership patch, page-`0x36` layout, artifact digests, safety rules, and offline test suite
- [FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md) — parked flash-backed design for surviving true power loss
- [BATTERY_EFFICIENCY_CANDIDATES.md](BATTERY_EFFICIENCY_CANDIDATES.md) — stock battery/radio efficiency observations

### Security Research, DFU & Safety Notes
- [SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md](SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md) — memory-corruption and fault-injection audit
- [NRF_Q26_OVERFLOW_POC.md](NRF_Q26_OVERFLOW_POC.md) & [NRF_Q26_ROP_CHAIN.md](NRF_Q26_ROP_CHAIN.md) — `Q 0x26` stack overflow and ROP chain analysis
- [NRF_FLASH_WRITE_PREP.md](NRF_FLASH_WRITE_PREP.md), [NRF_FLASH_SAFETY_REVIEW.md](NRF_FLASH_SAFETY_REVIEW.md), & [NRF_DFU_RESTORE_TEST.md](NRF_DFU_RESTORE_TEST.md) — flash write prep, safety gates, Phase A–D validation, and stock DFU restore verification
- [DFU_INIT_PACKET_DECODE.md](DFU_INIT_PACKET_DECODE.md) & [PROBE_NOTES.md](PROBE_NOTES.md) — Nordic `.dat` protobuf decode, catalog API lookup, and live ECDSA signature-enforcement probe

## Tools Overview

Live BLE tools need `requirements.txt` (`bleak`). Offline emulation and patch
tests need `requirements-emu.txt` (`unicorn==2.1.4`, `capstone`) plus your own
copies of the stock firmware placed under `stock_firmware/` (git-ignored).

| Tool | Purpose |
|---|---|
| [`tools/l508_ctl.py`](../tools/l508_ctl.py) | Live BLE controller (`dump`, `nodes`, `watch --poll\|--stream`, `set`, `battery-log`, `self-test`, `radar-cfg`, `tune-live`) |
| [`tools/analyze_battery.py`](../tools/analyze_battery.py) | Battery CSV regression analyzer (`%/hr`, `mV/hr`, estimated runtime) + LED PWM duty-cycle calculator |
| [`tools/tune_at32.py`](../tools/tune_at32.py) | Offline AT32 radar DSP inspector and patcher (`--preset`, `--tag`, `--adaptive-idle`, `--warmup-wfi`, `--live-tune`, `--fix-sticky-suppress`) |
| [`tools/mmcu_flash.py`](../tools/mmcu_flash.py) | Sealed-device BLE `MMCU` flasher for AT32 (dry-run by default, pre-flight checks, `--resume-bootloader`) |
| [`tools/mmcu_offline.py`](../tools/mmcu_offline.py) | Offline `Q 0x23`–`0x29` packet builder, chunk planner, and AT32 image checker |
| [`tools/benchmark_l508.py`](../tools/benchmark_l508.py) | Before/after radar benchmark (`capture` is live; `compare` and `dry-run` are offline) |
| [`tools/emu_at32.py`](../tools/emu_at32.py) | Offline whole-image Unicorn emulator for the AT32 radar app with synthetic echoes |
| [`tools/probe_l508_dfu.py`](../tools/probe_l508_dfu.py) | Non-destructive Nordic Secure DFU probe |
| [`tools/decode_init_packet.py`](../tools/decode_init_packet.py) | Standalone Nordic `.dat` protobuf decoder |
| [`tools/restore_l508_0116.py`](../tools/restore_l508_0116.py) | Pinned stock `0.116` Secure DFU restore helper (reads device IDs from env vars) |

## Offline AT32 Tuning & Test Commands

```sh
# Optional emulator/test environment
python3 -m venv .venv-emu
.venv-emu/bin/pip install -r requirements-emu.txt

# Inspect presets, build a patched AT32 image, and dry-run the flasher
.venv/bin/python tools/tune_at32.py patch --list-presets
.venv/bin/python tools/tune_at32.py patch --preset balanced -o builds/tuned_at32.bin
.venv/bin/python tools/tune_at32.py inspect builds/tuned_at32.bin
.venv/bin/python tools/mmcu_flash.py builds/tuned_at32.bin

# Run offline AT32 & MMCU tests
.venv/bin/python tools/test_at32_tuning.py && .venv/bin/python tools/test_mmcu_flash.py

# Build & test the open-source firmware trees
make -C firmware/open_at32 check
make -C firmware/open_nrf52 test all
```
