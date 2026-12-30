# Magene L508 — Battery Measurement, LED Duty-Cycle & Power Optimization Analysis

Grounded in `decompilation/nrf52/L508.c` (`0x2D6F0`, `0x2B1B8`–`0x2B658`),
`firmware/open_nrf52/include/l508/battery_table.h`, and
`decompilation/at32/AT32.c` (`0x08007A60`, `0x0800DCB0`).

---

## 1. How the Stock Battery Gauge Works (and Why Short Logs Jitter)

`sample_battery()` (`L508.c` `0x2D6F0`) measures the `3.7 V / 1500 mAh` (`5.55 Wh`)
Li-Po pouch on nRF52832 `SAADC` channel 0 (`AIN4` / `P0.28`):

1. **5-sample raw average, zero IIR/hysteresis:** Reads 5 consecutive SAADC samples,
   computes `(sum + 3) / 5`, converts to volts (`* 4.0`), and looks up the first
   matching entry in the 100-threshold table (`battery_table.h`).
2. **+5% display offset & cliff:** Whenever `raw_pct >= 5`, firmware adds `+5`
   (clamped at `100%`).
   - Reported `100%` spans **`4.205 V` down to `4.098 V`** (`raw 100%..95%`).
   - Reported `10%` (`raw 5%`, `3.562 V`) drops **straight to `4%`** (`3.518 V`) once
     `raw_pct` falls below `5`.
3. **Why readings bounce ±1–2% in short bench logs:**
   - Around `99% <-> 98%` reported (`4.085 V` vs `4.074 V`), 1% is only **`11.4 mV`**.
   - In the mid-discharge Li-Po plateau (`60% -> 20%` raw, `3.806 V -> 3.686 V`),
     1% is only **`3.0 mV`**!
   - The BGT24 radar pulses RF current on/off ~8–10× per second (`PB4`/`PB5`), so
     brief ~10–15 mV ESR droop makes any 5-sample SAADC snapshot jitter by ±1%
     (high SOC) to ±4% (mid-plateau).
   - **Rule of thumb for accurate `%/hr` benchmarking:** log for **≥ 45–60 minutes**
     and use OLS linear regression (`tools/analyze_battery.py`) rather than two endpoints.

---

## 2. Exact LED Average PWM Duty Cycles (All 7 Light Modes)

All 12 red SMD LEDs are driven by `PWM0` (`P0.16`–`P0.19`, `COUNTERTOP = 1600`,
active-low). `W 0x44` sets the quiet-road (no-vehicle) brightness multiplier
`q ∈ [0.50, 1.00]`, which automatically snaps back to `1.00` when a vehicle approaches.

Exact formulas extracted from `L508.c` (`0x2B1B8`–`0x2B658`):

| Mode | Setting | Stock (`q=100%`) | Quiet (`W 0x44 = 50%`) | Lowest Configurable | Key Finding |
|---|---|---:|---:|---:|---|
| **0 Solid** (`0x2B540`) | `W 0x0E` (`0..200`, def `50`) | **36.00%** | **18.00%** | **7.0%** (`W0E=0, q=50%`) | Highest LED draw; `W0E=200` = `100%` |
| **1 Flashing** (`0x2B1B8`) | `W 0x40` `pk/vl` (`0..5`), `W 0x05` period | **15.00%** | **7.50%** | **5.0%** (`pk=0,vl=0,q=50%`) | Always 50/50 duty; period `W 0x05` changes speed only, not avg power |
| **2 Pulse** (`0x2B290`) | `W 0x41` `pk/vl` (`0..5`), `W 0x07` period | **16.00%** | **7.50%** | **5.0%** (`pk=0,vl=0,q=50%`) | Triangle wave; avg duty ≈ `(peak+valley)/2` |
| **3 Peloton** (`0x2B5EC`) | `W 0x0F` (`0..100`, def `50`) | **7.00%** | **4.00%** | **2.0%** (`W0F=0, q=50%`) | Lowest continuous light mode |
| **4 Rotation** (`0x2B3B0`) | `W 0x42` `pk/vl`, `W 0x43` step | **23.50%** | **11.25%** | **7.5%** (`pk=0,vl=0,q=50%`) | **Surprise:** 3 of 4 channels are ON at peak (1.6× higher LED load than Flashing!) |
| **5 QuickFlash** (`0x2B480`) | `W 0x45` (`0..200`, def `50`) | **4.65%** | **2.70%** | **0.85%** (`W45=0, q=50%`) | **Best visibility-per-watt:** 3 × 100 ms flashes per 2.0 s (`15%` ON-time). Even at **max `W45=200` (`100%` peak flash)**, avg duty is only **`15.0%`** (`8.25%` with `W 0x44=50`)! |
| **6 RadarOnly** (`0x2F84C`) | — | **0.00%** | **0.00%** | **0.0%** | Pure radar + BLE/ANT+ baseline |

### Immediate Sealed-Device LED Wins (Zero Flashing Required)
1. **Use Mode 5 (`QuickFlash`) instead of Mode 1 (`Flashing`) or Mode 4 (`Rotation`) for daytime visibility:**
   - Default `QuickFlash` (`W45=50`) draws **3.2× less LED power than Flashing** and **5× less than Rotation** while producing a brighter peak pulse (`41%` vs `30%`).
   - Even cranking `QuickFlash` to **`W45=200` (100% peak brightness)** with `W 0x44=50` uses only **`8.25%` avg duty** on quiet roads—nearly half the LED power of stock Flashing (`15%`) with >3× brighter flashes!
2. **Keep `W 0x44 = 50%` (quiet-road dimming):** cuts LED power in half whenever no vehicle is approaching, with zero loss of brightness when a car enters range.
3. **Avoid Mode 4 (`Rotation`) when maximizing battery:** 3 of its 4 LED groups stay at peak brightness simultaneously (`23.5%` avg duty).

---

## 3. Radar Subsystem Power Budget (`AT32F403A` + `BGT24`)

In Mode 6 (`RadarOnly`), 100% of battery drain comes from:
- **Infineon BGT24 24 GHz RF front end** (`PB5` power + `PB4` TX/RF enable, active during warmup + 128 FMCW chirps, then shut off between sweeps)
- **Artery AT32F403A DSP @ 240 MHz** (128×128 2D FFT + CFAR + tracker, then `30 × 1 ms WFI` at 240 MHz via `0x0800deac`)
- **Nordic nRF52832** (BLE + ANT+ radio; ~5–10 mA average)

Magene's rated `RadarOnly` runtime is **~16 hours** (`~94 mA / ~347 mW` average on the 1500 mAh pack, `~6.25%/hr`), meaning the radar subsystem alone accounts for roughly **300–350 mW** continuously.

### Sealed AT32 Power Levers (via `tools/tune_at32.py` + `tools/mmcu_flash.py`)
1. **Constant-only `sleep_ms` patch (`@0x08eac`, stock `30 ms` → `120–200 ms`):**
   - Stock runs at 8.0 Hz continuously (`96 ms` active sweep+DSP+TX + `30 ms` WFI = `125 ms/frame`, emulated).
   - Increasing `sleep_ms` to `120 ms` drops frame rate to 4.7 Hz and cuts active BGT24 RF + DSP duty cycle by 42% (still well inside the nRF52832's 30-check freshness watchdog at `0x2E9A4`).
2. **Opt-in code patches (`--adaptive-idle`, `--warmup-wfi`):** 4.1 Hz on an empty road and 8.0 Hz with a target. Emulator-tested only. Estimates and the clock-scaling design are in [`AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md`](../at32-radar/AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md).

---

## 4. Benchmarking Workflow

```sh
# 1. Run live logger (leave running >= 45–60 min for solid R²)
.venv/bin/python tools/l508_ctl.py battery-log --interval 60 --keep-awake --csv logs/battery_baseline.csv

# 2. Analyze current log + exact LED mode table
.venv/bin/python tools/analyze_battery.py --led-modes logs/battery_baseline.csv

# 3. Compare stock vs tuned AT32 or different light modes side-by-side
.venv/bin/python tools/analyze_battery.py logs/battery_baseline.csv logs/battery_tuned.csv
```
