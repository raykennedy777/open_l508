# Documentation Index & Project Guide

This page is the map to the Magene L508 hardware reference, protocol specs,
tuning guides, open firmware, decompilations, and tools. The documentation and
work in this repository were produced by a combination of **Gemini 4 Neon**,
**GPT 6.3 Astra**, and **Deepseek 4.1 Flash**.

## Project Status

- **Sealed BLE tooling (live-verified):** [`tools/l508_ctl.py`](../tools/l508_ctl.py)
  works on stock `0.116` without flashing anything.
- **AT32 radar tuning (`trka1_nodeinfo`, live-verified & road-tested):**
  custom sensitivity, adaptive idle, warm-up `WFI`, sticky-suppression fix,
  and node-info descriptor for BLE staging. See
  [AT32_LIVE_TUNE_AND_PATCHES.md](at32-radar/AT32_LIVE_TUNE_AND_PATCHES.md) and
  [AT32_NODEINFO_IMAGE.md](at32-radar/AT32_NODEINFO_IMAGE.md).
- **nRF52832 Garmin ANT+ membership v2 (live-verified on sealed `0.116`):**
  retains Garmin light-network membership across automatic sleep/wake and
  long-press power cycles (including charging). Uses page-`0x36` staging and a
  CRC-32 self-check before touching app pages. See
  [OFFLINE_NRF_PATCH_V2.md](garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md).
- **Offline / not yet flashed:** open-source AT32 firmware
  ([OPEN_AT32_FIRMWARE.md](at32-radar/OPEN_AT32_FIRMWARE.md)), AT32 idle AHB `/2`
  clock scaling ([AT32_IDLE_CLOCK_SCALING.md](at32-radar/AT32_IDLE_CLOCK_SCALING.md)),
  open-source nRF52 starter ([`firmware/open_nrf52/`](../firmware/open_nrf52/README.md)),
  and the parked FDS cold-boot persistence design
  ([FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](garmin-ant-fix/FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md)).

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

## Documentation Categories

| Category | Docs | Focus |
|---|---|---|
| [Hardware & Protocols](hardware-and-protocols/README.md) | 4 | Board pinout, BLE & UART specs, DFU/`MMCU`/SWD flashing and recovery |
| [Battery & Power](battery-and-power/README.md) | 2 | Battery ADC/LUT quirks, LED PWM duty-cycle math, and power efficiency notes |
| [AT32 Radar DSP & Open Firmware](at32-radar/README.md) | 7 | Radar DSP pipeline, tuning patches, adaptive idle, clock scaling, and clean-sheet firmware |
| [Garmin ANT+ Sleep/Wake Fix](garmin-ant-fix/README.md) | 5 | Root-cause proof, retained-membership spec, live-verified `v2` patch, and FDS design |
| [nRF52 Security, DFU & Flash Safety](nrf52-security-and-dfu/README.md) | 8 | Secure DFU decode/probes, `Q 0x26` overflow/ROP, flash safety gates, and stock restore |

### [Hardware & Protocols](hardware-and-protocols/README.md)
- [HARDWARE_AND_PROTOCOL.md](hardware-and-protocols/HARDWARE_AND_PROTOCOL.md) — nRF52832 pinout, memory map, UART `AT`/`MG` frames, ANT+ and BLE internals
- [BLE_PROTOCOL.md](hardware-and-protocols/BLE_PROTOCOL.md) — full `8ce5cc01` (`CC02` `'W'` and `CC03` `'Q'`) BLE command and telemetry spec
- [FLASHING_AND_RECOVERY.md](hardware-and-protocols/FLASHING_AND_RECOVERY.md) — BLE DFU, `MMCU`, SWD pads, APPROTECT, and recovery options
- [SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md](hardware-and-protocols/SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md) — audit of what can and cannot be flashed on a sealed L508

### [Battery & Power](battery-and-power/README.md)
- [BATTERY_AND_POWER_ANALYSIS.md](battery-and-power/BATTERY_AND_POWER_ANALYSIS.md) — battery ADC/LUT quirks, exact 7-mode LED PWM duty-cycle math, and benchmarking workflow
- [BATTERY_EFFICIENCY_CANDIDATES.md](battery-and-power/BATTERY_EFFICIENCY_CANDIDATES.md) — stock battery/radio efficiency observations

### [AT32 Radar DSP & Open Firmware](at32-radar/README.md)
- [AT32_RADAR_AND_MMCU.md](at32-radar/AT32_RADAR_AND_MMCU.md) — AT32F403A radar DSP pipeline, Mode 1 RF self-test, and unsigned `MMCU` OTA wire spec
- [AT32_TUNING_AND_POWER.md](at32-radar/AT32_TUNING_AND_POWER.md) — BGT24 power pins (`PB4`/`PB5`), chirp geometry, CFAR, and motorbike TTC/SNR thresholds
- [AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md](at32-radar/AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md) — emulated frame budget, adaptive-idle design, real sensitivity limits, and presets
- [AT32_LIVE_TUNE_AND_PATCHES.md](at32-radar/AT32_LIVE_TUNE_AND_PATCHES.md) — dead FFT code cave (`1,708 B`), opt-in `--live-tune` (`TUN1`), `--fix-sticky-suppress`, and `--tag`
- [AT32_NODEINFO_IMAGE.md](at32-radar/AT32_NODEINFO_IMAGE.md) — custom AT32 node-info image used for nRF `Q 0x22` priming
- [AT32_IDLE_CLOCK_SCALING.md](at32-radar/AT32_IDLE_CLOCK_SCALING.md) — offline AHB `/2` idle clock-scaling patch and power estimates
- [OPEN_AT32_FIRMWARE.md](at32-radar/OPEN_AT32_FIRMWARE.md) — clean-sheet open-source AT32 radar firmware architecture, Unicorn verification, and bring-up plan

### [Garmin ANT+ Sleep/Wake Fix](garmin-ant-fix/README.md)
- [GARMIN_ANT_SLEEP_WAKE_BUG.md](garmin-ant-fix/GARMIN_ANT_SLEEP_WAKE_BUG.md) — root-cause proof of why Garmin loses light control and battery status after auto-sleep
- [BT_ANT_STACK_PATCHES.md](garmin-ant-fix/BT_ANT_STACK_PATCHES.md) — ranked Bluetooth and ANT+ fix designs
- [RETAINED_MEMBERSHIP_SPEC.md](garmin-ant-fix/RETAINED_MEMBERSHIP_SPEC.md) — retained light-membership record format and lifecycle rules
- [OFFLINE_NRF_PATCH_V2.md](garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md) — `v2` retained-membership patch, page-`0x36` layout, artifact digests, safety rules, and offline test suite
- [FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](garmin-ant-fix/FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md) — parked flash-backed design for surviving true power loss

### [nRF52 Security, DFU & Flash Safety](nrf52-security-and-dfu/README.md)
- [DFU_INIT_PACKET_DECODE.md](nrf52-security-and-dfu/DFU_INIT_PACKET_DECODE.md) — Nordic `.dat` protobuf decode and Magene catalog API lookup
- [PROBE_NOTES.md](nrf52-security-and-dfu/PROBE_NOTES.md) — live non-destructive BLE and ECDSA signature-enforcement probe results
- [NRF_DFU_RESTORE_TEST.md](nrf52-security-and-dfu/NRF_DFU_RESTORE_TEST.md) — verified stock `0.116` Secure DFU reinstall and recovery behaviour
- [SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md](nrf52-security-and-dfu/SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md) — memory-corruption and fault-injection audit
- [NRF_Q26_OVERFLOW_POC.md](nrf52-security-and-dfu/NRF_Q26_OVERFLOW_POC.md) & [NRF_Q26_ROP_CHAIN.md](nrf52-security-and-dfu/NRF_Q26_ROP_CHAIN.md) — `Q 0x26` stack overflow and ROP chain analysis
- [NRF_FLASH_WRITE_PREP.md](nrf52-security-and-dfu/NRF_FLASH_WRITE_PREP.md) & [NRF_FLASH_SAFETY_REVIEW.md](nrf52-security-and-dfu/NRF_FLASH_SAFETY_REVIEW.md) — flash write prep, safety gates, and Phase A–D validation

## Firmware, Decompilation & Tools

| Folder | Index | Summary |
|---|---|---|
| `firmware/` | [`firmware/README.md`](../firmware/README.md) | Clean-sheet [`open_at32/`](../firmware/open_at32/README.md), [`open_nrf52/`](../firmware/open_nrf52/README.md), and stock AT32 assembly patches (`at32_patches/`) |
| `decompilation/` | [`decompilation/README.md`](../decompilation/README.md) | Ghidra C, Thumb listings, function tables, and scripts for [`nrf52/`](../decompilation/nrf52/README.md) and [`at32/`](../decompilation/at32/README.md) |
| `tools/` | [`tools/README.md`](../tools/README.md) | BLE CLI (`l508_ctl.py`), battery analyzer, AT32 tuner/emulator/`MMCU` flasher, nRF `v2` patch builders, DFU tools, and offline test suites |

## Offline Build & Test Commands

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
