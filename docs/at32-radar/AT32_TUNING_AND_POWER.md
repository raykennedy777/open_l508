# Magene L508 — AT32F403A Radar Tuning & Power Optimization Reference

Grounded in Ghidra 12.1.4 decompilation of `dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin`
(`decompilation/at32/AT32.c`, `thumb.txt`) and exact ARMCC `__decompress1`
reconstruction of the AT32 `.data` segment (`decompilation/at32/ram-20000000.bin`,
1,260 bytes expanded from `0x080254f4`–`0x08025808`).

> Corrected by whole-image emulation. For the frame budget, the real sensitivity limits and the
> adaptive-idle patch, read [`AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md`](AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md).

## 1. AT32F403A Clocks, RF Power Pins & Duty Cycle

| Item | Confirmed Value | Evidence |
|---|---|---|
| Core Clock | **240 MHz** (HICK 8 MHz / 2 = 4 MHz × `PLLMULT 60`) | `0x08009b20` (`CRM_CFG |= 0xe02c0000`) |
| BGT24 / Baseband Power Pin | **`GPIOB PB5`** (`0x40010c00`, mask `0x20`) | `0x0800d8c4` (OFF) / `0x0800d8d4` (ON) |
| BGT24 TX / RF Enable Pin | **`GPIOB PB4`** (`0x40010c00`, mask `0x10`) | `0x0800d8e4` (OFF) / `0x0800d8f4` (ON) |
| FMCW VCO Chirp Ramp (`DAC` + `DMA2_Ch3`) | Mode 1 (`"0.7"`): **`0.60 V → 1.19 V`**, idle `1.30 V` (alt `"2.0"`/`"1.4"` uses `2.60 V`) | `0x08007964` (`0x08007a34`–`0x08007a4c`), `0x08008028` |
| Chirp Frame Geometry | **128 chirps × 164 ADC samples** (`0x80` × `0xa4`), 34 (17 × 2) settling samples skipped → **64 range bins (2.4 m) × 128 Doppler bins (0.49 m/s)** | `0x08007964`, `0x08009380` |
| Active RF Sequence (`0x08007a60`) | State 2: `PB5=1` + 25 ms warm-up (`0x08009ad8`) → State 3: VCO cal + `PB4=1` → State 4–5: 128-chirp DMA capture → **`PB4=0, PB5=0`** → State 7: 2D FFT/CFAR/tracker → `AT 0xAA` | `0x08007c6a`–`0x08007d8e` |
| Inter-Frame Sleep (`0x0800dcb0`) | **30 × 1 ms `WFI`** (`0x0800960c(1)`, `SLEEPDEEP=0`, CPU still at 240 MHz) | `0x0800dcb0` (`bVar4 < 0x1e`) |

### Power Optimization Opportunities (AT32F403A)

1. **Adaptive Radar Frame Rate (biggest win):**
   - Stock already shuts down `PB4` and `PB5` between sweeps, but runs at **8.0 Hz continuously** (`96 ms` work + `30 ms` WFI sleep) even on completely empty roads.
   - Stretching the `0x0800dcb0` inter-frame sleep from `30 ms` to **`150–200 ms`** whenever `target_count == 0` (adaptive **4 Hz idle → 8 Hz on first detection**) cuts BGT24 RF + AT32 active duty cycle roughly in half. Implemented as the opt-in `tune_at32.py --adaptive-idle`. (The nRF52832 freshness watchdog at `0x2E9A4` tolerates 30 unchanged report checks before resetting the radar, giving generous margin.)
2. **True Deeper Sleep / Clock Scaling During Idle:**
   - During the inter-frame window while `PB4=0` and `PB5=0`, the AT32 currently stays in light `WFI` at 240 MHz. Switching PLL down or entering AT32 Sleep/Stop (waking on SysTick/RTC/UART5 RX) saves substantial MCU idle current.

---

## 2. Radar Detection & Filtering Knobs (Motorbikes, False Alerts, Range)

### A. 2D CFAR Peak Detector (`0x0800ce20`)
- Tests each Range-Doppler bin against `noise_floor[range] * CFAR_MULT` plus 4-neighbor local maximum.
- The initial value `CFAR_MULT = 3.0f` in `.data` (`0x200000f8`) is **never used**. `0x0800f95c` replaces it before each CFAR run with `10^(16.0 / 20) = 6.31`.
- The real threshold is the immediate `vmov.f32 s0, #16.0` at `0x08007ada` (`tune_at32.py --cfar-db`).
- At low noise a second gate limits sensitivity: the start magnitude table at RAM `0x20000204` (`tune_at32.py --mag-offset-db`).

### B. Target Validation & Suppression Filter (`0x08010770`)
This is where stock firmware decides which tracked objects actually get reported to the nRF52832 (`flags` bit 2 = `0x04`):

| Filter Stage | Stock Thresholds (Flash Addr) | Effect | Tuning Impact |
|---|---|---|---|
| **Short-range / low-SNR / short-TTC suppression** (sets `flags \|= 0x20`) | If `range < 52.0 m` (`0x08010bcc`): suppress if (`SNR < 22.5` [`0x08010bd0`] & `TTC < 6.5 s`), OR (`SNR < 25.0` [immediate at `0x0801085c`] & `TTC < 5.0 s`), OR (`SNR < 26.5` [`0x08010bd4`] & `TTC < 4.0 s`) | **Drops low-RCS fast-approaching targets (classic missed-motorbike symptom!)** | Lowering the `22.5 / 25.0 / 26.5` SNR cutoffs or shortening the TTC gates fixes missed motorbikes |
| **Far-range weak clutter gate** (sets `flags \|= 0x10`) | `range > 100.0 m` (`0x08010bd8`), gates at `110.0 m` (`0x08010bdc`) & `130.0 m` (`0x08010be0`), `(SNR - noise) * \|v_ego + v_tgt\| < 10.0 / 15.0` | Rejects weak stationary clutter past 100 m | Raise for fewer far false alerts, lower for earlier pickup on straight roads |
| **Closing-speed gate** | `velocity < -1.0 m/s` (approaching faster than `3.6 km/h`) | Ignores receding / near-matching-speed objects | Adjust if desired for slow-closing bikes |
| **Shadow / duplicate suppression** (sets `flags \|= 0x08`) | Another target within `1.0 m/s` velocity and `< 15.0 m` behind | Prevents double-counting a single vehicle | Keep or tighten for multi-car convoys |

---

## 3. Mode 1 Factory RF Self-Test Magic (Usable Sealed over BLE!)

From decompressed `.data` at `0x200000d8`:
- **4-byte factory magic (`0x0800b870`):** **`66 0a 54 29`** (`0x29540a66`).
- With a valid date window (`start_ymd < cur_ymd < end_ymd`) and 32-byte test spec interleaved per `0x0800b278`, sending `W 0x20` (`MG 0xAB`) puts the AT32 into Mode 1 RF self-test, `W 0x21` (`MG 0xAC`) reads back live **detection hit-rate + mean/min/max range + mean/min/max SNR**, and `W 0x22` (`MG 0xAD`) returns to normal Mode 0.

---

## 4. Confirmed Sealed AT32 `MMCU` Wire Format (Ready for Safe Prototyping)

Disassembly of `libapp.so` (`0x7d6fb0`–`0x7d9490`) resolved all remaining `MMCU` fields:
- `Q 0x25` (`FileInfo` → `MG 03 0E`): `flag = 0` (`.bin`), `u16 = total_packets = ceil(file_size / chunk_size)` where `chunk_size = floor((ble_mtu - 11) / 4) * 4`, `u32 = file_size`.
- `Q 0x27` (`FileDone` → `MG 05 07`): `CRC-16/IBM` (poly `0x8005` reflected, init `0x0000`) is sent to the nRF52832, which sends `MG 05 07` without any signature or hash to the AT32.
- **Safety rule:** Any custom/patched AT32 image MUST preserve `UART5` `MG 0x01` (`0x08004800 = 0x4D474154` + `NVIC_SystemReset()`) so you can always re-enter the AT32 bootloader over BLE and restore stock `0.112`.
