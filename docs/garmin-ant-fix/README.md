# Garmin ANT+ Sleep/Wake Fix

Root-cause analysis, protocol specifications, and the live-verified nRF52832
`v2` retained-membership patch — fixing annoyance #1 (Garmin Edge losing tail
light control and battery status after automatic sleep).

[← Back to Documentation Index](../README.md)

## Documents

| Document | Status | Summary |
|---|---|---|
| [GARMIN_ANT_SLEEP_WAKE_BUG.md](GARMIN_ANT_SLEEP_WAKE_BUG.md) | Verified | Root-cause proof of why Garmin loses light control and battery status after auto-sleep |
| [BT_ANT_STACK_PATCHES.md](BT_ANT_STACK_PATCHES.md) | Analysis | Ranked Bluetooth and ANT+ fix designs |
| [RETAINED_MEMBERSHIP_SPEC.md](RETAINED_MEMBERSHIP_SPEC.md) | Spec | Retained light-membership RAM record format and lifecycle rules |
| [OFFLINE_NRF_PATCH_V2.md](OFFLINE_NRF_PATCH_V2.md) | Live-verified | `v2` retained-membership patch, page-`0x36` layout, artifact digests, safety rules, and offline test suite |
| [FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md) | Parked / offline | Flash-backed FDS design for surviving true cold power loss |

## Related Code, Security & Decompilation

- **Install mechanism & safety gates:** [docs/nrf52-security-and-dfu/](../nrf52-security-and-dfu/README.md)
- **Open nRF52 firmware starter:** [`firmware/open_nrf52/README.md`](../../firmware/open_nrf52/README.md)
- **nRF52832 decompilation & replay harness:** [`decompilation/nrf52/README.md`](../../decompilation/nrf52/README.md)
- **Patch builders & tests:** [`tools/README.md`](../../tools/README.md) (`build_nrf_membership_v2.py`, `poc_nrf_v2_install.py`, `live_v2_stage.py`)
