# Magene L508 — Artery AT32F403A Radar DSP & `MMCU` OTA Analysis

Derived from Ghidra 12.1.4 decompilation of the official AT32F403A radar DSP
binary (`stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin`,
133,128 bytes, SHA-256 `60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9`,
298/298 functions decompiled in [AT32.c](../../decompilation/at32/AT32.c)),
cross-referenced with the nRF52832 `0.116` firmware (`L508.c`) and Magene Utility 1.9.1.

## 1. AT32F403A Memory Map & Silicon Config

| Region / Item | Value | Evidence |
|---|---|---|
| MCU | Artery `AT32F403ACGT7` (240 MHz Cortex-M4F, 1 MB Flash, 224 KB SRAM) | FCC `2ALZG-320` PCB back photo |
| SRAM Option Byte | `0x1FFFF810` (`EOPB0 = 0xFE` → 224 KB SRAM mode) | `0x080094a4` called from `Reset_Handler`; does not touch RDP (`0x1FFFF800`) |
| AT32 Bootloader | `0x08000000`–`0x080047FF` (18 KB, inferred; not in `.bin`) | App base `0x08005000`, magic page `0x08004800` |
| OTA Trigger Page | `0x08004800`–`0x08004FFF` (2 KB Flash page) | `MG 0x01` (`0x0800e1f6`) erases and writes **`0x4D474154`** (`"TAGM"` / LE `"MGAT"`); `MG 0x07` (`0x0800e266`) erases it |
| Radar DSP App | `0x08005000`–`0x08025807` (133,128 bytes, raw unsigned `.bin`) | Vector table: `SP = 0x20026fd8`, `Reset_Handler = 0x0800531d` |
| Embedded Identity | `HW--V1.0APP-V0.9BOOT-0.9ea64fb9` (`20210707`) | Offset `0xCE72`; matches live `ea64fb9` from BLE `W 0x08` |
| Node Descriptor | `0x08011de0`: `01 00 40 01 07 01 01 00 70 00` | `node_id = 263 (0x0107)`, `hw = 1`, `fw = 0.112 (0x70)` |
| Radar Stack | `www.weye-tech.com_RadarCopyRight` / `STM32-INFI-BGT24` / `Bicycle` | `0x08011dfa`–`0x08011e5a` (Infineon BGT24 24 GHz front end) |

## 2. Peripherals & 24 GHz Radar DSP Pipeline

Active interrupts in the vector table (`0x08005000`):
- **`DMA1_Ch1` (`0x08008638`)**: Synchronous dual-channel **`ADC1` + `ADC2`** capture of amplified I/Q baseband signals from the Infineon BGT24.
- **`DMA2_Ch3` (`0x08008774`)**: **`TMR8`**-triggered **`DAC`** ramp driving the BGT24 VCO (`VTUNE`) for FMCW chirps.
- **`UART5` (`0x08009dbc`)**: 115200-baud link to the nRF52832 (`MG` commands RX / `AT` reports TX).
- **`UART4` (`0x08009d98`)**: 9600-baud (`0x2580`) secondary/diagnostic serial channel (`0x08010ed4`).

Core execution flow (`main` at `0x0800dc42`):
1. `0x0800d5c0`: Clocks, GPIO, SysTick (1 ms), UART4 (9600), DAC, ADC1/ADC2, TMR8.
2. `0x0800ded0`: UART5 init (115200, nRF52832 link).
3. `0x0800dc9c` → `0x08009828` → `0x08009fa4`: Initializes Weye-Tech `"Bicycle"` radar config (FFT size `128`, range/velocity bounds `0.0 / 120.0 / 240.0 / 360.0`, timing constants `600`, `1500`).
4. Main loop:
   - `0x0800e044`: Processes incoming `MG` frames on UART5 (`MG 0x00`–`0x07`, `MG 0xAB`–`0xAE`).
   - `0x0800dcb0`: Runs radar acquisition & DSP (`0x08009880` → `0x08007a60` 11-state FMCW capture → `0x0800eee4` windowing/FFT/Doppler/CFAR → `0x0800f830` → `0x080106e0` → `0x08010770` multi-target tracker & TTC/speed/range filter).
   - Formats up to 8 targets (`0x080099e4`, negating radial velocity so approaching targets are positive) into an 88-byte `AT 0xAA` frame and transmits over UART5 (`0x0800df94`).
   - Sleeps 30 iterations of `0x0800960c(1)` (light `WFI` sleep with `SLEEPDEEP` cleared — peripherals & BGT24 remain powered).

### Key DSP Tuning / Improvement Targets (in `AT32.c`)
- **Target filtering & threat thresholds (`0x08010770`)**: Computes `TTC = -range / velocity` and filters against distance (`52.0 m` primary gate, `100.0 m` far gate, `20.0 / 40.0 m` hysteresis), speed/SNR tiers (`22.5`, `25.0`, `26.5`), and TTC (`6.5 s`, `5.0 s`, `4.0 s`) — directly where missed motorbikes and false alerts are decided.
- **Radar power consumption (`0x0800dcb0` / `0x0800960c`)**: Currently only uses light `WFI` between frames without duty-cycling the BGT24 RF front end or entering deeper sleep when idle.

### Mode 1: Factory RF Self-Test & Calibration Protocol (`MG 0xAB` / `0xAC` / `0xAD` ↔ BLE `W 0x20` / `0x21` / `0x22`)
Fully decoded from `0x08007a60` (state 1), `0x0800ecc0`, `0x0800ed98`, `0x0800b278`, `0x0800b870`, `0x0800b978`, `0x0800fe88`, and `0x0800d16c`:
- **Encoding (`0x0800b278`):** `MG 0xAB` (`W 0x20`, 240 bytes) contains two index-value interleaved blocks, each ending with a 4-byte little-endian additive sum:
  1. **68 bytes** = 32 `(byte_offset, byte_value)` pairs + 4-byte sum → unpacks into 32-byte test config (`u32 frame_count` `8..32`, `f32 timeout_ms` `0` or `>=1000`, `f32 target_range_m` `5..100`, `f32 range_tol_m` `0.01..5`, `f32 target_vel_mps` `-30..30`, `f32 vel_tol_mps` `0.01..5`, `f32 min_hit_rate_pct` `60..100`, `f32 snr_thresh` `3.5..6.0`).
  2. **132 bytes** = 64 `(byte_offset, byte_value)` pairs + 4-byte sum → 4-byte magic check (`0x200000d8`) + `[start_date, end_date, current_date]` authorization window.
- **Measurement (`0x0800ed98` + `0x0800d16c`):** Accumulates radar detections over `frame_count` sweeps and computes detection hit-rate %, **mean/min/max measured range**, **mean/min/max measured SNR/power**, and pass/fail error code (`0x101–0x110`, `0x200`, `0x400`, `0x800`, `0x1000`, `0x2000`).
- **Readback (`0x0800b978`):** Packs the 72-byte (`0x48`) result into `+0x998` using the same index-value interleaving + 4-byte sum, returned over `MG 0xAC` (`W 0x21`) as 240 bytes (`AT 0xAC`). Sending `MG 0xAD` (`W 0x22`) exits Mode 1 back to normal target reporting.

## 3. Complete `MMCU` BLE → UART AT32 Flashing Protocol

Bridged verbatim by the nRF52832 (`0x30280`, `0x30390`, `0x303bc`, `0x30430`,
`0x2fe78`–`0x3007c`) between BLE **`8ce5cc03` (`'Q'`)** and AT32 **`UART5` (`MG`/`AT`)**:

| Step | BLE `CC03` (`'Q'`) | nRF → AT32 (`MG`) | AT32 Behavior |
|---|---|---|---|
| 0. Version | `Q 22 03 00 01 03 00` | `MG 00 07` (`4d4700079b0d0a`) | App (`0x0800e188`) returns 18-byte `AT 00` with `node_id=263, hw=1, fw=0.112` |
| 1. Start / Enter BL | `Q 23 08 00 01 33 00 ...` | `MG 01 07` (`4d4701079c0d0a`) | App (`0x0800e1f6`) erases `0x08004800`, writes **`0x4D474154`** (`"TAGM"`), and calls `NVIC_SystemReset()` into AT32 bootloader (`0x08000000`), which replies `AT 01` |
| 2. Ready | `Q 24 03 00 01 33 00` | `MG 02 07` (`4d4702079d0d0a`) | Bootloader/app replies `AT 02 08 00 <sum> 0d 0a` |
| 3. FileInfo | `Q 25 0f 00 01 33 00 <info>` | `MG 03 0E <flag:1> <total_pkts_be:2> <size_be:4> <sum> 0d 0a` | Sends **only 7 bytes of metadata** (`flag=0`, `total_packets`, `file_size`) — **no signature or cryptographic hash** |
| 4. FileData | `Q 26 <len> 01 33 00 <idx_le:2> <clen_le:2> <data>` | `MG 04 <tlen> <idx_be:2> <clen_be:2> <data> <sum> 0d 0a` | Streams raw `.bin` chunks (`pkt_idx` is **1-based**: `1..total_packets`) to AT32 bootloader |
| 5. FileDone | `Q 27 05 00 01 33 00 <crc16_le:2>` | `MG 05 07` (`4d470507a00d0a`) | Finalizes AT32 flash update and boots `0x08005000` (nRF drops CRC-16) |
| 6. UpdateResult | `Q 28 03 00 01 33 00` | `MG 06 07` (`4d470607a10d0a`) | AT32 replies `AT 06 08 00 <sum> 0d 0a` |
| 7. Confirm | `Q 29 06 00 01 33 00 <maj> <min> <pad>` | `MG 07 09 <maj> <min> <sum> 0d 0a` | App (`0x0800e266`) erases `0x08004800` (clears `"TAGM"`) and checks version `(0, 0x70)` |

### Complete `Q 0x23`–`Q 0x29` Wire Spec (100% Verified from `libapp.so` ARM64 + `L508.c`)

Disassembled directly from Magene Utility 1.9.1 `_kDartIsolateSnapshotInstructions`
(`0x7d6fb0`–`0x7d9490`) and cross-checked with nRF52832 `L508.c` (`0x30280`–`0x30478`);
see also [`SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md`](../hardware-and-protocols/SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md)
and [`tools/mmcu_offline.py`](../../tools/mmcu_offline.py):

- **Chunk sizing (`0x7d7018`–`0x7d709c`):**
  - `chunk_size = min(240, floor((write_budget - 11) / 4) * 4)` (4-byte aligned, e.g. MTU 247 → 232 B → 574 packets)
  - `total_packets = ceil(file_size / chunk_size)`
- **`Q 0x23` (`Start / Enter BL`, `0x7d9170`):** `51 23 08 00 01 33 00 <5 bytes>` → nRF sends `MG 01 07` (AT32 writes `0x4D474154` `"TAGM"` at `0x08004800` and resets into bootloader → `AT 01`)
- **`Q 0x24` (`Ready`, `0x7d9088`):** `51 24 03 00 01 33 00` → nRF sends `MG 02 07` (`AT 02`)
- **`Q 0x25` (`FileInfo`, `0x7d8930`, 19 bytes):**
  - `[0..3]` `51 25 0f 00`
  - `[4..6]` `01 33 00` (AT32 node)
  - `[7]` `fw_type` (ignored by nRF)
  - `[8]` `file_ext_flag` (**`0x00` for `.bin`**) → **`MG 03` byte `4`**
  - `[9]` `hw_ver`, `[10]` `fw_major`, `[11..12]` `fw_minor_le` (ignored by nRF)
  - `[13..14]` **`total_packets_le`** (`u16`) → **`MG 03` bytes `5..6` (`u16_be`)**
  - `[15..18]` **`file_size_le`** (`u32`) → **`MG 03` bytes `7..10` (`u32_be`)**
- **`Q 0x26` (`FileData`, `0x7d84dc`):** `51 26 <len_le:2> 01 33 00 <pkt_idx_le:2> <chunk_len_le:2> <chunk_bytes>` (**1-based `pkt_idx`**: `1..total_packets`) → **`MG 04`** (`pkt_idx_be`, `chunk_len_be`, `chunk_bytes`)
- **`Q 0x27` (`FileDone`, `0x7d82fc`, 9 bytes):** `51 27 05 00 01 33 00 <crc16_ibm_le:2>` (`CRC-16/IBM` poly `0x8005` reflected / init `0x0000` at `0x7d8fbc`) → nRF sends **`MG 05 07`** (does not forward CRC-16 to AT32)
- **`Q 0x28` (`UpdateResult`, `0x7d8290`, 7 bytes):** `51 28 03 00 01 33 00` → nRF sends `MG 06 07` (`AT 06`)
- **`Q 0x29` (`End`, `0x7d80d0`, 10 bytes):** `51 29 06 00 01 33 00 <maj> <min> <pad>` → nRF sends `MG 07 09 <maj> <min>` (AT32 erases `0x08004800` `"TAGM"` flag)

### Can we flash custom firmware onto the AT32F403A while sealed?

**CONFIRMED YES (protocol is 100% unsigned):**
1. The AT32 binary is raw, unencrypted, unsigned ARM Cortex-M4F code linked at `0x08005000`.
2. `MG 03` (`FileInfo`) sends only `flag = 0`, `total_packets`, and `file_size`, and `MG 05` (`FileDone`) sends no signature or hash at all — only per-frame 8-bit UART checksums exist on the AT32 wire.
3. **Recovery / safety rule:** Because we do not have an SWD backup of the 18 KB AT32 bootloader (`0x08000000–0x080047FF`), any custom/patched AT32 image **must** preserve `UART5` `MG 0x01` (`0x08004800 = 0x4D474154` + `NVIC_SystemReset()`) so the radar can always re-enter the AT32 bootloader over BLE and restore stock `0.112`. If a buggy AT32 image crashes before UART5 init, recovery requires opening the case and using the exposed AT32 SWD pads (`SWDCLK`/`SWDIO`/`RST`/`GND`).
