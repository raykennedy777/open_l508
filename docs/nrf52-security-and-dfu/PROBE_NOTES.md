# Nordic Secure DFU Signature Probe Notes

How [`tools/probe_l508_dfu.py`](../../tools/probe_l508_dfu.py) checks whether the
stock nRF52832 bootloader enforces ECDSA P-256 signatures without erasing flash,
plus the live test result confirming signature enforcement (`0x05 INVALID_OBJECT`).

## Why entering the bootloader is a state change

`L508.c` at `0x2A180`/`0x2A154` clears GPREGRET0 and sets it to `0xB1`
(`sd_power_gpregret_clr(0, 0xffffffff)`, `sd_power_gpregret_set(0, 0xB1)`
via SVC 0x3D/0x3C), notifies the peer and resets. The Nordic bootloader uses
GPREGRET magic `0xB1` to stay in DFU mode. Because the application bank
remains valid in flash, a rejected init packet does not brick the app: after
reset/power-cycle the bootloader boots the existing app. However, until the
bootloader returns/times out the radar stays in DFU mode, so physical
power-cycle access is required before probing.

## Probe init packet design (offline, self-tested)

`tools/probe_l508_dfu.py --test-init` builds:

- `SignedCommand` (field 2), `signature_type=0` ECDSA P-256,
  signature = 64 zero bytes (`--signature-mode bad`, 137 bytes total) or
  omitted (`missing`, 70 bytes).
- `InitCommand`: `fw_version=1`, **`hw_version=0xFFFFFFFF`**,
  `sd_req=[0xD0]`, `type=APPLICATION`, **`app_size=0x7FFFFFFF`**,
  `hash=SHA256(32 zero bytes)`, `is_debug=false`.

Decoded by the same parser as the stock `.dat`.

## Expected outcomes (SDK 17.1 `nrf_dfu_validation.c`)

On `OBJECT_EXECUTE`, the bootloader runs
`nrf_dfu_validation_init_cmd_execute()`:

1. `nrf_dfu_validation_prevalidate()`
   - if `NRF_DFU_REQUIRE_SIGNED_APP_UPDATE` applies to `APPLICATION`:
     `nrf_dfu_validation_signature_check()` runs **first** → bad signature
     returns **`NRF_DFU_RES_CODE_INVALID_OBJECT` = 0x05**
     (`nrf_dfu_validation.c` ~line 428; `nrf_dfu_req_handler.h` result enum).
   - if not required, `nrf_dfu_ver_validation_check()` runs → checks
     `type`, `hash_type`, then **`hw_version != NRF_DFU_HW_VERSION`** →
     `EXT_ERR(HW_VERSION_FAILURE)` = result **0x0B** with extended **0x06**.
   - `sd_req`, `fw_version` checks come after hw_version; `app_size` matters
     only later.
2. Only on `SUCCESS` does `update_data_size_get()`/`update_data_addr_get()`
   run; the latter calls `nrf_dfu_cache_prepare()` which may erase flash.

Therefore both predicted rejections occur **before any flash erase**. A result
of `0x01` (success) should be impossible; the script stops without writing any
firmware data. `NRF_DFU_RESULT 0x05` vs `0x0B+0x06` distinguishes signed vs
unsigned app updates.

> Note: the brief originally mentioned "VERIFICATION_FAILED (0x05)". In the
> SDK, 0x05 is the top-level `INVALID_OBJECT` result (signature wrong/parse
> error/requirements); `VERIFICATION_FAILED` is extended error 0x0C in
> `nrf_dfu_handling_error.h` and is used for a firmware hash mismatch during
> post-validation. The probe reasoning is unchanged: a signed-enforced
> bootloader rejects with top-level 0x05 during prevalidation.

## Script usage

```sh
# passive scan
.venv/bin/python tools/probe_l508_dfu.py --scan

# read-only GATT dump when the radar is awake
.venv/bin/python tools/probe_l508_dfu.py --read-gatt

# offline packet build
python3 tools/probe_l508_dfu.py --test-init

# inspect bootloader only (no writes)
.venv/bin/python tools/probe_l508_dfu.py --probe-dfu

# full rejecting init-packet probe — review first, requires physical access
.venv/bin/python tools/probe_l508_dfu.py --probe-dfu --execute-reject --i-understand

# optionally enter bootloader from app first (state-changing)
.venv/bin/python tools/probe_l508_dfu.py --enter-bootloader --probe-dfu \
  --execute-reject --i-understand
```

Requires `bleak` (see `requirements.txt`).

## Live probe run (2026-12-30)

1. Passive scan found `L508-XXXXX` (`[redacted-platform-id]`, RSSI -47, FW `0.116`, HW `1`, serial `[redacted-serial]`).
2. Read-only GATT confirmed `FE59` (`8ec90003-...` `[write,indicate]`), Magene service `8ce5cc01-...` (`cc04` = `0x50`), Battery (`100%`), and Device Information.
3. With indications enabled on `8ec90003-...`, writing `0x01` returned `200101` (`DFU_RSP_SUCCESS`) and rebooted into the Nordic Secure DFU bootloader, which advertised as **`L508-XXXXX`** (not `DfuTarg`) with `FE59` (`8ec90001` / `8ec90002`, `max_size=512`).
4. Sending the 137-byte `SignedCommand` probe packet (`mode=bad`, zeroed 64-byte ECDSA signature, `hw_version=0xFFFFFFFF`, `app_size=0x7FFFFFFF`) and executing (`0x04`) returned **`60 04 05`** (`NRF_DFU_RES_CODE_INVALID_OBJECT`), matching failed ECDSA signature verification before `hw_version` check (`0x0B 0x06`) or `nrf_dfu_cache_prepare()`.
5. After `ABORT` (`0x0C`), the radar rebooted cleanly back into stock firmware `0.116` (confirmed via subsequent BLE scan).
6. A follow-up `--signature-mode unsigned` (`Packet.command`, expecting `0x0B 0x08 SIGNATURE_MISSING` to rule out any protobuf parse quirk) timed out connecting because the radar had already entered auto-sleep.
