#!/usr/bin/env python3
"""Battery log analyzer and exact firmware LED duty-cycle calculator for Magene L508.

Reads CSV logs produced by `tools/l508_ctl.py battery-log`, maps reported BLE
percentages back through the stock 0.116 Li-Po voltage LUT (accounting for the
firmware's +5% reporting offset), and fits least-squares drain rates (%/hr,
mV/hr, estimated mA / mW on the 1500 mAh / 3.7 V pack, projected runtime).

Also includes an exact firmware LED PWM duty-cycle calculator grounded in
`L508.c` (`0x2B1B8`–`0x2B658`) for comparing light modes and BLE settings.

Examples:
  .venv/bin/python tools/analyze_battery.py logs/battery_baseline.csv
  .venv/bin/python tools/analyze_battery.py logs/run_stock.csv logs/run_tuned.csv
  .venv/bin/python tools/analyze_battery.py --led-modes
"""
from __future__ import annotations

import argparse
import csv
import math
import os
import re
from dataclasses import dataclass
from typing import Optional

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BATTERY_TABLE_H = os.path.join(ROOT, "firmware/open_nrf52/include/l508/battery_table.h")
PACK_MAH = 1500.0
PACK_NOMINAL_V = 3.7


def load_voltage_lut() -> list[float]:
    """Load the 100 descending thresholds (index 0 = raw 100%, index 99 = raw 1%)."""
    text = open(BATTERY_TABLE_H, "r").read()
    vals = [float(m) for m in re.findall(r"([0-9]+\.[0-9]+)f,", text)]
    if len(vals) != 100:
        raise RuntimeError(f"Expected 100 LUT entries in {BATTERY_TABLE_H}, got {len(vals)}")
    return vals


def reported_to_raw_pct(reported: int) -> int:
    """Invert stock 0.116's +5% offset (applied when raw_pct >= 5, clamped at 100)."""
    if reported >= 10:
        return max(5, reported - 5)
    return reported


def raw_pct_to_volts(raw_pct: int, lut: list[float]) -> float:
    """Return the threshold voltage (V) corresponding to raw_pct (1..100)."""
    p = max(1, min(100, raw_pct))
    return lut[100 - p]


def ols_slope(xs: list[float], ys: list[float]) -> tuple[float, float, float]:
    """Return (slope, intercept, r2) for y = slope*x + intercept."""
    n = len(xs)
    if n < 2:
        return 0.0, ys[0] if ys else 0.0, 0.0
    mx = sum(xs) / n
    my = sum(ys) / n
    sxx = sum((x - mx) ** 2 for x in xs)
    if sxx == 0.0:
        return 0.0, my, 0.0
    sxy = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
    slope = sxy / sxx
    intercept = my - slope * mx
    syy = sum((y - my) ** 2 for y in ys)
    r2 = (sxy * sxy) / (sxx * syy) if syy > 0 else 0.0
    return slope, intercept, r2


@dataclass
class RunSummary:
    path: str
    samples: int
    duration_h: float
    mode_name: str
    quiet_bri: int
    start_rep: int
    end_rep: int
    start_raw: int
    end_raw: int
    start_v: float
    end_v: float
    pct_per_hr_ols: float
    r2_pct: float
    mv_per_hr_ols: float
    est_ma: Optional[float]
    est_mw: Optional[float]
    est_runtime_h: Optional[float]
    min_temp_raw: int
    max_temp_raw: int


def analyze_csv(path: str, lut: list[float], skip_minutes: float = 0.0) -> RunSummary:
    rows = []
    with open(path, newline="") as f:
        for r in csv.DictReader(f):
            elapsed_s = float(r["elapsed_s"])
            if elapsed_s < skip_minutes * 60.0:
                continue
            rep = int(r["batt_reported"])
            raw = reported_to_raw_pct(rep)
            rows.append({
                "elapsed_h": elapsed_s / 3600.0,
                "mode_name": r["mode_name"],
                "quiet_bri": int(r["quiet_bri"]),
                "rep": rep,
                "raw": raw,
                "v": raw_pct_to_volts(raw, lut),
                "temp_raw": int(r["temp_raw"]),
            })
    if not rows:
        raise SystemExit(f"No rows left in {path} (skip_minutes={skip_minutes})")

    t0 = rows[0]["elapsed_h"]
    xs = [r["elapsed_h"] - t0 for r in rows]
    ys_raw = [float(r["raw"]) for r in rows]
    ys_mv = [r["v"] * 1000.0 for r in rows]
    dur_h = xs[-1]

    slope_pct, _, r2_pct = ols_slope(xs, ys_raw)
    slope_mv, _, _ = ols_slope(xs, ys_mv)
    drain_pct_hr = -slope_pct  # positive when discharging
    drain_mv_hr = -slope_mv

    if dur_h >= 0.05 and drain_pct_hr > 0.1:
        est_runtime_h = 100.0 / drain_pct_hr
        est_ma = PACK_MAH * (drain_pct_hr / 100.0)
        est_mw = est_ma * PACK_NOMINAL_V
    else:
        est_runtime_h = None
        est_ma = None
        est_mw = None

    return RunSummary(
        path=path,
        samples=len(rows),
        duration_h=dur_h,
        mode_name=rows[-1]["mode_name"],
        quiet_bri=rows[-1]["quiet_bri"],
        start_rep=rows[0]["rep"],
        end_rep=rows[-1]["rep"],
        start_raw=rows[0]["raw"],
        end_raw=rows[-1]["raw"],
        start_v=rows[0]["v"],
        end_v=rows[-1]["v"],
        pct_per_hr_ols=drain_pct_hr,
        r2_pct=r2_pct,
        mv_per_hr_ols=drain_mv_hr,
        est_ma=est_ma,
        est_mw=est_mw,
        est_runtime_h=est_runtime_h,
        min_temp_raw=min(r["temp_raw"] for r in rows),
        max_temp_raw=max(r["temp_raw"] for r in rows),
    )


def print_summary(s: RunSummary) -> None:
    print(f"=== Battery Log: {os.path.basename(s.path)} ===")
    print(f"  Samples / Span   : {s.samples} samples over {s.duration_h * 60:.1f} min ({s.duration_h:.2f} h)")
    print(f"  Mode / Quiet Bri : {s.mode_name} / quiet={s.quiet_bri}%")
    print(
        f"  Battery (rep)    : {s.start_rep}% -> {s.end_rep}%  "
        f"(de-offset raw: {s.start_raw}% -> {s.end_raw}%, Δ={s.end_raw - s.start_raw:+d}%)"
    )
    print(
        f"  Est. Cell Volts  : {s.start_v:.4f} V -> {s.end_v:.4f} V  "
        f"(Δ={(s.end_v - s.start_v) * 1000:+.1f} mV)"
    )
    print(f"  NTC Temp Raw     : {s.min_temp_raw} .. {s.max_temp_raw}")
    if s.est_runtime_h is not None:
        conf = "EARLY/NOISY (<30 min)" if s.duration_h < 0.5 else ("MODERATE" if s.duration_h < 1.5 else "SOLID")
        print(f"  OLS Drain Rate   : {s.pct_per_hr_ols:.2f}%/hr (R²={s.r2_pct:.2f}, {s.mv_per_hr_ols:.1f} mV/hr) [{conf}]")
        print(f"  Est. Pack Draw   : ~{s.est_ma:.0f} mA (~{s.est_mw:.0f} mW @ 3.7 V, 1500 mAh pack)")
        print(f"  Est. Runtime     : ~{s.est_runtime_h:.1f} hours (100% -> 0% raw)")
    else:
        print("  OLS Drain Rate   : insufficient discharge / duration yet (keep logging!)")


def led_mode_duty_table() -> None:
    """Exact firmware LED average PWM duty cycles from L508.c (0x2B1B8..0x2B658)."""
    def m0(w0e: int, q: float) -> float:
        base = int((w0e * 85.0) / 200.0) + 15
        return float(int(base * q))

    def m1_or_2(peak: int, valley: int, q: float, clamp: int = 3) -> float:
        p = int((2 * peak + 20) * q)
        v = int((2 * valley) * q)
        if v < clamp:
            v = 0
        return 0.5 * (p + v)

    def m3(w0f: int, q: float) -> float:
        return float(int(((w0f * 10.0) / 100.0) * q) + 2)

    def m4(peak: int, valley: int, q: float) -> float:
        p = int((2 * peak + 20) * q)
        v = int((2 * valley) * q)
        if v < 3:
            v = 0
        return (3.0 * p + 1.0 * v) / 4.0

    def m5(w45: int, q: float) -> tuple[float, float]:
        base = int((w45 * 98.0) / 200.0) + 2
        d = int(base * q)
        d_hi = min(100, d + 15)
        avg = (0.10 * d) + (0.05 * d_hi)
        return avg, float(d_hi)

    rows = [
        ("0 Solid (W0E=50 stock)", m0(50, 1.0), m0(50, 0.5), "W0E=0, q=50% -> 7.0%"),
        ("0 Solid (W0E=200 max)", m0(200, 1.0), m0(200, 0.5), "Full continuous beam"),
        ("1 Flashing (pk=5,vl=1 stock)", m1_or_2(5, 1, 1.0), m1_or_2(5, 1, 0.5), "pk=0,vl=0,q=50% -> 5.0%"),
        ("2 Pulse (pk=5,vl=1 stock)", m1_or_2(5, 1, 1.0, 2), m1_or_2(5, 1, 0.5, 2), "pk=0,vl=0,q=50% -> 5.0%"),
        ("3 Peloton (W0F=50 stock)", m3(50, 1.0), m3(50, 0.5), "W0F=0 -> 2.0% continuous"),
        ("4 Rotation (pk=5,vl=2 stock)", m4(5, 2, 1.0), m4(5, 2, 0.5), "3 of 4 channels ON! pk=0,q=50% -> 7.5%"),
        ("5 QuickFlash (W45=50 stock)", m5(50, 1.0)[0], m5(50, 0.5)[0], f"Peak {m5(50,1.0)[1]:.0f}%; only 15% ON-time!"),
        ("5 QuickFlash (W45=200 max)", m5(200, 1.0)[0], m5(200, 0.5)[0], "100% peak flash @ only 15% avg duty!"),
        ("6 RadarOnly", 0.0, 0.0, "Zero LED load (pure radar + BLE/ANT+)"),
    ]
    print("=== Exact L508 LED Average PWM Duty Cycle (from L508.c 0x2B1B8..0x2B658) ===")
    print(f"{'Mode / Setting':32s} | {'q=100% (stock)':>14s} | {'q=50% (W44=50)':>14s} | Notes")
    print("-" * 104)
    for label, d100, d50, note in rows:
        print(f"{label:32s} | {d100:13.2f}% | {d50:13.2f}% | {note}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("csv_files", nargs="*", help="One or more battery-log CSV files")
    ap.add_argument("--skip-minutes", type=float, default=0.0, help="Ignore first N minutes of each log (surface charge settle)")
    ap.add_argument("--led-modes", action="store_true", help="Print exact firmware LED PWM duty-cycle table")
    args = ap.parse_args()

    lut = load_voltage_lut()
    if args.led_modes or not args.csv_files:
        led_mode_duty_table()
        if args.csv_files:
            print()

    summaries = []
    for p in args.csv_files:
        s = analyze_csv(p, lut, skip_minutes=args.skip_minutes)
        print_summary(s)
        print()
        summaries.append(s)

    if len(summaries) >= 2:
        base = summaries[0]
        print("=== Side-by-Side Comparison (vs first file) ===")
        for s in summaries[1:]:
            if base.est_runtime_h and s.est_runtime_h:
                gain_pct = ((s.est_runtime_h / base.est_runtime_h) - 1.0) * 100.0
                print(
                    f"  {os.path.basename(s.path)} vs {os.path.basename(base.path)}: "
                    f"{s.pct_per_hr_ols:.2f}%/hr vs {base.pct_per_hr_ols:.2f}%/hr "
                    f"({gain_pct:+.1f}% runtime)"
                )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
