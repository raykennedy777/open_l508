# open_l508

A deep-dive into the workings of the Magene L508 tail-light radar based on two
minor annoyances. 1) the failure to fix the bug so that light/battery data is
retransmitted to a Garmin after sleep, and 2) wanting to see what battery
optimisations were out there, as poor battery has been a constant bugbear of
mine with this product.

> **Disclaimer:** Independent community project, unaffiliated with Magene, no
> warranty. Read-only BLE commands and settings tweaks are safe; flashing
> modified firmware onto a sealed unit can brick it.

## Highlights

- **No-flash BLE control (`tools/l508_ctl.py`):** inspect settings, stream live
  radar targets, enable quiet-road dimming, log battery drain, and disable the
  5-flash warning cap.
- **AT32 radar tuning & open firmware:** unsigned BLE updates (`MMCU`) for
  stock-based radar tuning (live-verified) plus clean-sheet open radar firmware
  in [`firmware/open_at32/`](firmware/open_at32/README.md) (emulated).
- **Garmin ANT+ sleep/wake fix:** root-cause analysis and live-verified
  nRF52832 `v2` membership-retention patch, plus an open nRF52 starter in
  [`firmware/open_nrf52/`](firmware/open_nrf52/README.md).

## Quick start (BLE, no flashing)

```sh
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/python tools/l508_ctl.py dump
.venv/bin/python tools/l508_ctl.py watch --poll
.venv/bin/python tools/l508_ctl.py set --quiet-brightness 50 --sleep-min 2 --fix-warning-limit
```

## Documentation

- **Start here:** [`docs/README.md`](docs/README.md) — full doc index, hardware
  summary, tools reference, and offline build/test commands
- **BLE & battery:** [`docs/BLE_PROTOCOL.md`](docs/BLE_PROTOCOL.md) · [`docs/BATTERY_AND_POWER_ANALYSIS.md`](docs/BATTERY_AND_POWER_ANALYSIS.md)
- **AT32 radar:** [`docs/AT32_LIVE_TUNE_AND_PATCHES.md`](docs/AT32_LIVE_TUNE_AND_PATCHES.md) · [`docs/OPEN_AT32_FIRMWARE.md`](docs/OPEN_AT32_FIRMWARE.md)
- **Garmin ANT+ fix:** [`docs/GARMIN_ANT_SLEEP_WAKE_BUG.md`](docs/GARMIN_ANT_SLEEP_WAKE_BUG.md) · [`docs/OFFLINE_NRF_PATCH_V2.md`](docs/OFFLINE_NRF_PATCH_V2.md)
- **Hardware & recovery:** [`docs/HARDWARE_AND_PROTOCOL.md`](docs/HARDWARE_AND_PROTOCOL.md) · [`docs/FLASHING_AND_RECOVERY.md`](docs/FLASHING_AND_RECOVERY.md)

## License

Released under the [MIT License](LICENSE).
