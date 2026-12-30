#!/usr/bin/env python3
"""Before/after benchmark for AT32 radar images on a sealed Magene L508.

  capture   LIVE. Opens one BLE connection and writes one JSON file. It changes no
            settings. The Mode 1 self-test stops normal radar for some seconds.
  compare   OFFLINE. Compares two JSON files, and optionally two battery-log CSV files.
  dry-run   OFFLINE. Writes synthetic JSON and CSV files, then compares them.

The L508 has one BLE slot. `capture` refuses to start while `l508_ctl.py battery-log` runs.

What the rates mean
-------------------
* ant_page_hz    : rate of the ANT+ radar pages in the W 0x09 stream. The nRF52832 sets this
                   rate. It is NOT the AT32 frame rate, and tuning the AT32 does not change it.
* w08_change_hz  : how often the W 0x08 target list changes while it is polled. With a moving
                   target this follows the AT32 report rate. It is an estimate.
* at32_hz_est    : w08_change_hz when there is enough evidence, otherwise null.

A tuned image keeps the stock version string, so the radar cannot say which image it runs.
Pass --image to `capture` to record the file that you flashed.

Examples:
  .venv/bin/python tools/benchmark_l508.py dry-run
  .venv/bin/python tools/benchmark_l508.py capture --label stock -o logs/bench_stock.json
  .venv/bin/python tools/benchmark_l508.py capture --label motorbike --image tuned_at32.bin -o logs/bench_mb.json
  .venv/bin/python tools/benchmark_l508.py compare logs/bench_stock.json logs/bench_mb.json \\
      --battery-before logs/battery_baseline.csv --battery-after logs/battery_mb.csv
"""
from __future__ import annotations

import argparse
import asyncio
import csv
import datetime as dt
import hashlib
import json
import os
import statistics
import struct
import subprocess
import sys
import tempfile
import time

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import analyze_battery as ab  # noqa: E402

SCHEMA = "l508-benchmark/1"
MIN_CHANGES = 10               # fewer changes give no usable rate


# --- pure calculations ---------------------------------------------------------------
def event_rate(times: list[float]) -> dict:
    """Rate of a series of event times in seconds, without gaps longer than 1.8 x the median."""
    gaps = [b - a for a, b in zip(times, times[1:])]
    if not gaps or statistics.median(gaps) <= 0:
        return {"events": len(times), "hz": None, "median_ms": None, "max_ms": None}
    # The mean of the normal gaps removes the quantization by the poll grid. The median does not.
    normal = [g for g in gaps if g <= 1.8 * statistics.median(gaps)]
    return {
        "events": len(times),
        "hz": round(1 / statistics.fmean(normal), 2),
        "median_ms": round(statistics.median(gaps) * 1e3, 1),
        "max_ms": round(max(gaps) * 1e3, 1),
    }


def rate_summary(page_times: list[float], polls: list[tuple[float, bytes]]) -> dict:
    """polls: (time, W 0x08 payload). Only the 17 target bytes count, not the status bytes."""
    pages = event_rate(page_times)
    poll = event_rate([t for t, _ in polls])
    changes = [t1 for (_, a), (t1, b) in zip(polls, polls[1:]) if a[:17] != b[:17]]
    change = event_rate(changes)
    est, note = None, "ok"
    if len(changes) < MIN_CHANGES:
        note = f"only {len(changes)} changes in the target list; repeat with a moving target"
    elif not poll["hz"] or poll["hz"] < 2 * change["hz"]:
        note = "polling is slower than 2x the change rate; the estimate would be too low"
    else:
        est = change["hz"]
    return {
        "ant_page_hz": pages["hz"], "ant_pages": pages["events"],
        "w08_poll_hz": poll["hz"], "w08_polls": poll["events"],
        "w08_change_hz": change["hz"], "w08_changes": change["events"],
        "at32_hz_est": est, "at32_hz_note": note,
    }


def image_record(path: str) -> dict:
    """Hash, preset and adaptive state of the image file that the user flashed."""
    import tune_at32
    data = open(path, "rb").read()
    rec = {"file": os.path.basename(path), "sha256": hashlib.sha256(data).hexdigest(),
           "crc16": f"0x{tune_at32.crc16_ibm(data):04x}"}
    if len(data) == tune_at32.mmcu.STOCK_AT32_SIZE:
        rec["preset"] = tune_at32.match_preset(tune_at32.read_values(data))
        rec["adaptive_idle"] = tune_at32.read_adaptive(data)
    return rec


# --- capture (LIVE) ------------------------------------------------------------------
def battery_log_running() -> bool:
    r = subprocess.run(["pgrep", "-f", "l508_ctl.py battery-log"], capture_output=True, text=True)
    return bool(r.stdout.strip())


async def capture_from(client, l508, L, args) -> dict:
    """Take one capture through an open client. `L` is the l508_ctl module."""
    async def u32(op: int) -> int:
        return (await l508.read_u32(op, sub_zero=True))[1]

    batt = (await client.read_gatt_char(L.BATTERY_CHAR))[0]
    _, temp = await l508.cmd(0x11)
    _, snap = await l508.cmd(0x08)
    mode, warn = await u32(0x0A), await u32(0x0D)
    out = {
        "schema": SCHEMA, "source": "live", "label": args.label,
        "created": dt.datetime.now().isoformat(timespec="seconds"),
        "image": image_record(args.image) if args.image else None,
        "device": {
            "nrf_fw": bytes(await client.read_gatt_char(L.DIS_FW)).decode("utf-8", "replace"),
            "hw_rev": bytes(await client.read_gatt_char(L.DIS_HW)).decode("utf-8", "replace"),
            "at32_git_hash": L.decode_w08_targets(snap).get("radar_git_hash"),
        },
        "state": {
            "battery_pct": batt,
            "battery_deoffset_pct": max(0, batt - 5) if batt >= 10 else batt,
            "temp_raw": struct.unpack("<b", temp[:1])[0] if temp else None,
            "mode": mode, "mode_name": L.MODE_NAMES.get(mode, str(mode)),
            "quiet_brightness": await u32(0x44), "warning_word": f"0x{warn:08x}",
        },
        "nodes": {}, "rates": None, "selftest": None, "errors": [],
    }
    for name, body in (("nrf", b"\x00\x01\x00"), ("at32", b"\x01\x03\x00")):
        try:
            out["nodes"][name] = L._parse_q22_node(await l508.q_cmd(0x22, body, timeout=6.0))
        except asyncio.TimeoutError as e:
            out["errors"].append(f"Q 0x22 {name}: {e}")

    # W 0x09 page stream, then W 0x08 polling. One after the other, so that they do not compete.
    pages: list[float] = []
    l508._stream_active = True
    try:
        await l508.cmd(0x09, b"\x01")
        end = time.monotonic() + args.stream_s
        while (left := end - time.monotonic()) > 0:
            try:
                await asyncio.wait_for(l508.stream_q.get(), timeout=left)
                pages.append(time.monotonic())
            except asyncio.TimeoutError:
                break
    finally:
        try:
            await l508.cmd(0x09, b"\x00")
        finally:
            l508._stream_active = False
    polls: list[tuple[float, bytes]] = []
    end = time.monotonic() + args.poll_s
    while time.monotonic() < end:
        t0 = time.monotonic()
        _, body = await l508.cmd(0x08)
        polls.append((time.monotonic(), body))
        await asyncio.sleep(max(0.0, 1 / args.poll_hz - (time.monotonic() - t0)))
    out["rates"] = rate_summary(pages, polls)

    if not args.no_selftest:
        payload = L.build_mode1_selftest_payload(
            frames=args.frames, target_range_m=args.range_m, range_tol_m=args.range_tol)
        try:
            st, _ = await l508.cmd(0x20, payload, timeout=5.0)
            await asyncio.sleep(args.selftest_wait_s)
            _, body = await l508.cmd(0x21, timeout=6.0)
            out["selftest"] = {"start_status": st, "range_m": args.range_m, "range_tol_m": args.range_tol,
                               **L.decode_mode1_selftest_result(body)}
        except asyncio.TimeoutError as e:
            out["errors"].append(f"self-test: {e}")
        finally:
            for attempt in range(3):           # the radar must not stay in Mode 1
                try:
                    await l508.cmd(0x22, timeout=3.0)
                    break
                except asyncio.TimeoutError as e:
                    out["errors"].append(f"W 0x22 exit, attempt {attempt + 1}: {e}")
    return out


async def cmd_capture(args) -> int:
    if battery_log_running():
        raise SystemExit("l508_ctl.py battery-log is running and holds the one BLE slot. Capture refused.")
    import l508_ctl as L
    client = await L.connect_l508(args.address, args.timeout)
    async with client:
        l508 = L.L508Client(client)
        await l508.start()
        try:
            out = await capture_from(client, l508, L, args)
        finally:
            await l508.stop()
    save_json(args.output, out)
    print(f"Wrote {args.output}")
    for e in out["errors"]:
        print(f"  ! {e}")
    print(f"  rates: {out['rates']}")
    return 1 if out["errors"] else 0


# --- compare (offline) ---------------------------------------------------------------
def save_json(path: str, obj: dict) -> None:
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, "w") as f:
        json.dump(obj, f, indent=2)
        f.write("\n")


def load_capture(path: str) -> dict:
    with open(path) as f:
        obj = json.load(f)
    if obj.get("schema") != SCHEMA:
        raise SystemExit(f"{path}: schema {obj.get('schema')!r}, expected {SCHEMA!r}")
    return obj


def _get(obj, *path):
    for p in path:
        if isinstance(obj, list):
            obj = obj[p] if p < len(obj) else None
        else:
            obj = obj.get(p) if isinstance(obj, dict) else None
        if obj is None:
            return None
    return obj


ROWS = [                       # label, path in the JSON, show a difference
    ("label", ("label",), False),
    ("data source", ("source",), False),
    ("image file", ("image", "file"), False),
    ("image SHA-256", ("image", "sha256"), False),
    ("image preset", ("image", "preset"), False),
    ("AT32 version hash", ("device", "at32_git_hash"), False),
    ("AT32 node fw bytes", ("nodes", "at32", "fw_bytes"), False),
    ("nRF firmware", ("device", "nrf_fw"), False),
    ("light mode", ("state", "mode_name"), False),
    ("quiet brightness %", ("state", "quiet_brightness"), False),
    ("battery % (reported)", ("state", "battery_pct"), True),
    ("NTC temp raw", ("state", "temp_raw"), True),
    ("AT32 rate est. Hz", ("rates", "at32_hz_est"), True),
    ("ANT+ page rate Hz", ("rates", "ant_page_hz"), True),
    ("Mode 1 pass", ("selftest", "pass"), False),
    ("Mode 1 hit rate %", ("selftest", "hit_rate_pct"), True),
    ("Mode 1 SNR mean dB", ("selftest", "snr_mean_min_max_ref", 0), True),
    ("Mode 1 SNR min dB", ("selftest", "snr_mean_min_max_ref", 1), True),
    ("Mode 1 range mean m", ("selftest", "range_mean_min_max_ref", 0), True),
    ("Mode 1 vel mean m/s", ("selftest", "vel_mean_min_max_ref", 0), True),
]
BATT_ROWS = [("log span h", "duration_h"), ("drain %/h", "pct_per_hr_ols"), ("drain fit R2", "r2_pct"),
             ("est. pack mA", "est_ma"), ("est. pack mW", "est_mw"), ("est. runtime h", "est_runtime_h")]


def compare(before: dict, after: dict, batt_before=None, batt_after=None) -> dict:
    """Pure comparison. The battery arguments are analyze_battery.RunSummary objects or None."""
    rows = []
    for label, path, diff in ROWS:
        a, b = _get(before, *path), _get(after, *path)
        rows.append({"metric": label, "before": a, "after": b,
                     "delta": round(b - a, 3) if diff and a is not None and b is not None else None})
    warn = []
    for key in ("mode", "quiet_brightness", "warning_word"):
        if _get(before, "state", key) != _get(after, "state", key):
            warn.append(f"{key} differs, so the power results are not comparable")
    for name, c in (("before", before), ("after", after)):
        if c.get("source") != "live":
            warn.append(f"{name}: synthetic data, not a measurement")
        if not c.get("image"):
            warn.append(f"{name}: no --image record; tuned images report the stock version hash")
        note = _get(c, "rates", "at32_hz_note")
        if note not in (None, "ok"):
            warn.append(f"{name}: AT32 rate: {note}")
        warn += [f"{name}: {e}" for e in c.get("errors", [])]
    for key in ("range_m", "range_tol_m"):
        if _get(before, "selftest", key) != _get(after, "selftest", key):
            warn.append(f"self-test {key} differs, so the SNR values are not comparable")
    if batt_before or batt_after:
        for label, key in BATT_ROWS:
            a, b = getattr(batt_before, key, None), getattr(batt_after, key, None)
            rows.append({"metric": label, "before": a, "after": b,
                         "delta": b - a if a is not None and b is not None else None})
        for name, s in (("before", batt_before), ("after", batt_after)):
            if s and s.duration_h < 1.5:
                warn.append(f"battery {name}: {s.duration_h:.2f} h log is too short for a firm drain rate")
        if batt_before and batt_after and (batt_before.mode_name, batt_before.quiet_bri) != (
                batt_after.mode_name, batt_after.quiet_bri):
            warn.append("battery logs use different light modes or brightness")
    return {"rows": rows, "warnings": warn}


def _fmt(v) -> str:
    if v is None:
        return "-"
    if isinstance(v, float):
        return f"{v:.2f}"
    s = str(v)
    return s[:16] + ".." if len(s) > 26 else s


def print_comparison(res: dict) -> None:
    print(f"{'metric':22s} {'before':>26s} {'after':>26s} {'delta':>9s}")
    for r in res["rows"]:
        delta = "" if r["delta"] is None else f"{r['delta']:+.2f}"
        print(f"{r['metric']:22s} {_fmt(r['before']):>26s} {_fmt(r['after']):>26s} {delta:>9s}")
    for w in res["warnings"]:
        print(f"! {w}")


def cmd_compare(args) -> int:
    lut = ab.load_voltage_lut() if args.battery_before or args.battery_after else None
    batt = [ab.analyze_csv(p, lut, args.skip_minutes) if p else None
            for p in (args.battery_before, args.battery_after)]
    res = compare(load_capture(args.before), load_capture(args.after), *batt)
    print(json.dumps(res, indent=2)) if args.json else print_comparison(res)
    return 0


# --- synthetic data (offline) --------------------------------------------------------
def synthetic_capture(label: str, at32_hz: float, snr: float, hit: float) -> dict:
    polls, pages = [], [i * 0.25 for i in range(80)]
    for i in range(600):                       # 20 s of 30 Hz polling, one target from 120 m at 5 m/s
        t = i / 30
        report = int(t * at32_hz) / at32_hz
        d = max(1, int(1200 - 50 * report))
        polls.append((t, bytes([1, d // 10, 25 + d % 10]) + bytes(23)))
    return {
        "schema": SCHEMA, "source": "synthetic", "label": label, "created": "2026-01-01T00:00:00",
        "image": {"file": f"{label}.bin", "sha256": hashlib.sha256(label.encode()).hexdigest(), "preset": label},
        "device": {"nrf_fw": "0.116", "hw_rev": "0", "at32_git_hash": "ea64fb9"},
        "state": {"battery_pct": 90, "battery_deoffset_pct": 85, "temp_raw": -80, "mode": 6,
                  "mode_name": "RadarOnly", "quiet_brightness": 50, "warning_word": "0x00000000"},
        "nodes": {"at32": {"fw_bytes": "0000700000"}},
        "rates": rate_summary(pages, polls),
        "selftest": {"start_status": 0, "range_m": 10.0, "range_tol_m": 5.0, "checksum_ok": True,
                     "pass": hit >= 60, "hit_rate_pct": hit,
                     "range_mean_min_max_ref": [10.1, 9.8, 10.4, 10.0], "vel_mean_min_max_ref": [0.0, 0.0, 0.0, 0.0],
                     "snr_mean_min_max_ref": [snr, snr - 2, snr + 2, 4.0]},
        "errors": [],
    }


def write_synthetic_battery(path: str, pct_per_h: float, hours: float = 3.0) -> None:
    with open(path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["iso_time", "elapsed_s", "mode", "mode_name", "quiet_bri", "batt_reported",
                    "batt_deoffset", "temp_raw", "target_count"])
        t0 = dt.datetime(2026, 1, 1)
        for s in range(0, int(hours * 3600) + 1, 60):
            b = round(95 - pct_per_h * s / 3600)
            w.writerow([(t0 + dt.timedelta(seconds=s)).isoformat(), s, 6, "RadarOnly", 50, b, b - 5, -80, 0])


def cmd_dry_run(args) -> int:
    out = args.out_dir or tempfile.mkdtemp(prefix="l508_bench_")
    os.makedirs(out, exist_ok=True)
    p = {n: os.path.join(out, n) for n in ("before.json", "after.json", "before.csv", "after.csv")}
    save_json(p["before.json"], synthetic_capture("stock", 8.0, 24.0, 93.75))
    save_json(p["after.json"], synthetic_capture("max-battery", 3.6, 24.2, 100.0))
    write_synthetic_battery(p["before.csv"], 6.3)
    write_synthetic_battery(p["after.csv"], 4.8)
    print(f"SYNTHETIC files in {out}. No BLE was used.\n")
    return cmd_compare(argparse.Namespace(
        before=p["before.json"], after=p["after.json"], battery_before=p["before.csv"],
        battery_after=p["after.csv"], skip_minutes=0.0, json=False))


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("capture", help="LIVE: capture one benchmark JSON over BLE")
    c.add_argument("-o", "--output", required=True)
    c.add_argument("--label", required=True)
    c.add_argument("--image", help="The AT32 .bin that is on the radar now (recorded, not flashed)")
    c.add_argument("--address")
    c.add_argument("--timeout", type=float, default=8.0)
    c.add_argument("--stream-s", type=float, default=20.0, help="W 0x09 page stream time")
    c.add_argument("--poll-s", type=float, default=30.0, help="W 0x08 polling time")
    c.add_argument("--poll-hz", type=float, default=30.0)
    c.add_argument("--no-selftest", action="store_true", help="Skip the Mode 1 self-test")
    c.add_argument("--frames", type=int, default=32)
    c.add_argument("--range-m", type=float, default=10.0, help="Range of the self-test reflector")
    c.add_argument("--range-tol", type=float, default=5.0)
    c.add_argument("--selftest-wait-s", type=float, default=5.0)
    k = sub.add_parser("compare", help="Offline comparison of two captures")
    k.add_argument("before")
    k.add_argument("after")
    k.add_argument("--battery-before")
    k.add_argument("--battery-after")
    k.add_argument("--skip-minutes", type=float, default=0.0)
    k.add_argument("--json", action="store_true")
    d = sub.add_parser("dry-run", help="Offline demo with synthetic data")
    d.add_argument("--out-dir")
    args = ap.parse_args(argv)
    if args.cmd == "capture":
        return asyncio.run(cmd_capture(args))
    return cmd_compare(args) if args.cmd == "compare" else cmd_dry_run(args)


if __name__ == "__main__":
    raise SystemExit(main())
