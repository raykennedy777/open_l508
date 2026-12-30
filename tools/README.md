# Tools

Python utilities, patch builders, emulators, flashers, and offline test suites
for the Magene L508.

[← Back to Main README](../README.md) · [Documentation Index](../docs/README.md)

## Setup

```sh
# Live BLE tools (bleak)
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt

# Optional offline Unicorn/Capstone emulator & patch test suites
python3 -m venv .venv-emu && .venv-emu/bin/pip install -r requirements-emu.txt
```

Offline patch builders and Unicorn tests expect your own copies of stock `0.116`
firmware under `stock_firmware/` (git-ignored).

## Live BLE Control, Telemetry & Benchmarking

| Tool | Purpose |
|---|---|
| [`l508_ctl.py`](l508_ctl.py) | No-flash BLE controller (`dump`, `nodes`, `watch --poll\|--stream`, `set`, `battery-log`, `self-test`, `radar-cfg`, `tune-live`) |
| [`analyze_battery.py`](analyze_battery.py) | Battery CSV regression analyzer (`%/hr`, `mV/hr`, estimated runtime) and exact 7-mode LED PWM duty-cycle calculator |
| [`benchmark_l508.py`](benchmark_l508.py) | Before/after radar benchmark (`capture` is live; `compare` and `dry-run` are offline) |

## AT32 Radar Tuning, Emulation & `MMCU` Flashing

| Tool | Purpose |
|---|---|
| [`tune_at32.py`](tune_at32.py) | Offline AT32 DSP parameter inspector and patcher (`--preset`, `--tag`, `--adaptive-idle`, `--warmup-wfi`, `--live-tune`, `--fix-sticky-suppress`) |
| [`mmcu_flash.py`](mmcu_flash.py) | Sealed-device BLE `MMCU` flasher for AT32 (dry-run by default, pre-flight checks, `--resume-bootloader`) |
| [`mmcu_offline.py`](mmcu_offline.py) | Offline `Q 0x23`–`0x29` packet builder, chunk planner, and AT32 image safety checker |
| [`enter_at32_bootloader.py`](enter_at32_bootloader.py) | Standalone `Q 0x23` helper to place the AT32 into its bootloader |
| [`emu_at32.py`](emu_at32.py) | Offline whole-image Unicorn emulator for the AT32 radar application with synthetic echoes |
| [`build_nodeinfo_at32.py`](build_nodeinfo_at32.py) | Offline builder/verifier for the custom AT32 node-info image (`Q 0x22` priming) |
| [`build_at32_nodeinfo_variant.py`](build_at32_nodeinfo_variant.py) | Builds AT32 node-info variants combined with tuning patches |
| [`build_at32_power_variant.py`](build_at32_power_variant.py) | Builds the offline `trka1 + nodeinfo + idle AHB/2` power variant |

## nRF52832 Garmin ANT+ Patch, DFU & Security Research

| Tool | Purpose |
|---|---|
| [`build_nrf_membership_v2.py`](build_nrf_membership_v2.py) | Reproducible offline builder for the live-verified `v2` retained-membership patch (`nrf_membership_v2_far.S`) |
| [`build_nrf_membership_patch.py`](build_nrf_membership_patch.py) | Earlier v1 retained-membership patch builder (`nrf_membership_patch_*.S`) |
| [`build_nrf_testapp.py`](build_nrf_testapp.py) | Builder for minimal nRF52832 observation test apps |
| [`poc_nrf_v2_install.py`](poc_nrf_v2_install.py) | Offline `v2` installer planner and Unicorn simulation |
| [`nrf_v2_requests.py`](nrf_v2_requests.py) | Pure-Python BLE wire request builders for the `v2` staged install |
| [`live_v2_stage.py`](live_v2_stage.py) | Live BLE frontend for the `v2` staged install |
| [`probe_l508_dfu.py`](probe_l508_dfu.py) | Non-destructive Nordic Secure DFU probe |
| [`decode_init_packet.py`](decode_init_packet.py) | Standalone Nordic `.dat` protobuf decoder (with [`dfu-cc.proto`](dfu-cc.proto)) |
| [`restore_l508_0116.py`](restore_l508_0116.py) | Pinned stock `0.116` Secure DFU restore helper (reads device IDs from env vars) |
| [`poc_nrf_q26.py`](poc_nrf_q26.py), [`poc_nrf_rop.py`](poc_nrf_rop.py), [`poc_nrf_rop_reset.py`](poc_nrf_rop_reset.py), [`poc_nrf_flash_chain.py`](poc_nrf_flash_chain.py) | Offline `Q 0x26` overflow, ROP chain, controlled reset, and flash-write proofs |
| [`send_q22_priming_readonly.py`](send_q22_priming_readonly.py), [`live_q26_reset_test.py`](live_q26_reset_test.py) | Live Phase C read-only `Q 0x22` check and Phase D non-persistent marker+reset test |

## Disassembly Helpers & Offline Test Suites

- **Helpers:** [`getfunc.py`](getfunc.py), [`thumbrange.py`](thumbrange.py)
- **AT32 tests:** [`test_at32_tuning.py`](test_at32_tuning.py), [`test_at32_idle_clock_scale.py`](test_at32_idle_clock_scale.py), [`test_mmcu_flash.py`](test_mmcu_flash.py)
- **nRF52 / membership / battery tests:** [`test_nrf_membership_v2.py`](test_nrf_membership_v2.py), [`test_v2_core_regression.py`](test_v2_core_regression.py), [`test_v2_install_plan.py`](test_v2_install_plan.py), [`test_nrf_membership_patch.py`](test_nrf_membership_patch.py), [`test_retained_membership_spec.py`](test_retained_membership_spec.py), [`test_retained_edge_cases.py`](test_retained_edge_cases.py), [`test_full_membership_policy.py`](test_full_membership_policy.py), [`test_bt_ant_stack.py`](test_bt_ant_stack.py), [`test_battery_efficiency_candidates.py`](test_battery_efficiency_candidates.py)
