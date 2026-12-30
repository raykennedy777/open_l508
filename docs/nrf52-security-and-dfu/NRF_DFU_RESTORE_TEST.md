# L508 signed stock recovery test · 30 December 2026

**PASS for 0.116 → 0.116 from a working app.** The bootloader accepted the
signed command and all 63,196 application bytes in one session. The original
app identity, settings and both nodes returned. **Recovery with a broken app
remains unproven. Hold custom nRF writes on this sealed unit.**

## Bench record

All times AEDT (UTC+11). Local log files (kept under git-ignored
`logs/nrf_restore_20261230/` because they contain device identifiers) record
this test. An initial 13:25:30 lookup failed before connection
(`before-dump.log`). After waking the unit, a fresh baseline succeeded and the
DFU ran in one attempt.

| Time | Observation |
| --- | --- |
| 13:27:37–46 | Baseline dump and nodes passed. Host on AC with 80% battery, no matching local BLE clients or loggers. |
| 13:28:35.639–36.486 | Verified serial, HW, FW, CC04 and battery. FE59 / 8EC90003 write 01 returned indication 20 01 01, then disconnect. |
| 13:28:44.518–45.271 | Unique L508-XXXXX advertising FE59, CoreBluetooth ID `[redacted-corebluetooth-id]`. 8EC90001 write/notify and 8EC90002 write without response. Identity inferred from transition and unique target. No bootloader serial read. |
| 13:28:45.390–45.644 | Command Select reported 512 maximum, zero offset and CRC. Signed 141-byte command CRC32 `d9db63c1`, Execute `60 04 01`. |
| 13:28:45.675–59.939 | Data Select reported 4,096 maximum, zero offset and CRC. 15 × 4,096 + 1,756 bytes, 47 cumulative data CRC checks, 16 successful Executes. Final CRC32 `1c4c60e0`, final response `60 04 01`. |
| 13:29:00.215–12.420 | Bootloader disconnected. Original app ID rediscovered by 13:29:11.263. Buttonless service and identity verified 36.781 s after entry command. |
| 13:29:15–22 | Fresh dump and nodes matched the baseline line for line after excluding timestamps. No settings writes needed. |

The local wire log (`dfu.log`) and offline audit (`audit.log`) establish
successful final Execute and app return — the observable validation and
activation signals in the [Nordic DFU protocol](https://docs.nordicsemi.com/r/bundle/nrf5_sdk_v17.1.0/page/lib_dfu_transport.html).
Same-version installation was plausible because the reference SDK accepts
equal application versions by default. [Version policy is configurable](https://docs.nordicsemi.com/r/bundle/sdk_nrf5_v16.0.0/page/group_nrf_dfu_validation_config.html).
Only this package and device combination was tested.

Both `baseline-dump.log` and `after-dump.log` showed nRF 0.116, HW 1,
serial `[redacted-serial]`, CC04 0x50, battery 85%, RadarOnly, sleep 5 min, masks 0x7f,
five-flash limit 0, quiet/solid/peloton/QuickFlash values 50 and periods
2000/4000/100 ms. Node reports (`after-nodes.log`)
showed product 320, node 0 at 116 and node 263 at 112, both HW 1 and status 0.
Radar hash remained `ea64fb9`.

## Package and tooling

The stock archive (`stock_firmware/nrf52/dfu_L508_Radar_Nordic_M320_V0.116.zip`,
git-ignored) passed ZIP CRCs, and its three entries match the extracted copies
byte for byte. All six recorded SHA-256 sums passed before and after transfer.

| File | SHA-256 | MD5 |
| --- | --- | --- |
| ZIP | `2bfab33601c2037175acea5934521b305f206e92caaab9645393b0df6231fef2` | `2c3081e51043d9d91cfdd622b47b3d14` |
| BIN | `e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d` | `f4517f1d4f85b82d3e2c1b7ec7ceeab6` |
| DAT | `79488d435683ee34c110d4737d1825c1c7f08e1d384be04e24a6e0d5451a9092` | `217ec193bb64273a7fe31af036002479` |
| Manifest | `f22fe3434da637dd71f2eb53059a4224bce3e1e38d8ae26db9a2441a01dc49b4` | `08b19f73e872321b742dc521b32f55ff` |

**Unresolved** — catalog (`stock_firmware/nrf52/response.json`) MD5
`38b34862ea41db117535839f844ad60e` differs from the ZIP. The decoded init
packet (`preflight.log`)
has DFU version 1, HW 52, SD requirement 0xD0, application only, debug off,
generated CRC boot validation and a 64-byte P-256 signature. Size and
little-endian SHA-256 match the BIN. Signature verification was left to the
bootloader. Its key and enforcement settings were unavailable for independent
verification. Acceptance cannot explain the catalog discrepancy.

No nrfutil was installed and the existing probe cannot install a stock image.
The [local helper](../../tools/restore_l508_0116.py) uses Python 3 and
Bleak 3.1.0 on CoreBluetooth. It pins the archive and entries, uses the
[Secure DFU BLE flow](https://docs.nordicsemi.com/r/bundle/nrf5_sdk_v17.0.2/page/lib_dfu_transport_ble.html)
and checks offsets and CRCs every 12 packets and at object boundaries.
This run used 120-byte packets with a reported 244-byte limit. The
offline simulation (`simulation.log`) checked
byte equality and stops on partial state, CRC error and rejection.

## Stock image boundaries and pre-flash checklist

The linked app covers `[0x26000, 0x356DC)`, length `0xF6DC`. The
page inventory (`layout.log`) lists each 4 KiB
page, BIN range and cumulative CRC. Pages 0x26–0x34 are full. Page 0x35
contains 1,756 image bytes. Its remaining `[0x356DC, 0x36000)` is outside
the package, with unknown contents. The first page contains the vectors
(MSP 0x20009688, reset vector 0x263C1). For a read-only single-page review
of the [stock revision display](DFU_INIT_PACKET_DECODE.md), page 0x2F spans
`[0x2F000, 0x30000)`, BIN `[0x9000, 0xA000)`. This is an offline reference.
No patch was made or tested. Secure DFU here takes the entire signed app.

- [x] Check exact package, power, identity, baseline, stock transfer and return.
- [x] Compare both processors and settings, including five-minute sleep.
- [ ] Establish recovery independent of a healthy app before relying on rollback.
  Standalone DFU entry, interrupted updates, invalid-app fallback and cold
  boot were untested. The same version string cannot prove a physical bank
  swap or byte-for-byte flash contents.
- [ ] Resolve package provenance and obtain independent recovery or service
  access. No spare, SWD, full backup, SoftDevice, bootloader or settings
  image is available. A failed app may remove the only known entry path.
- [ ] Verify physical lamp, radar and bike-computer behavior before road use.
  This bench test checked BLE reports only.

## Scope and stop rules

One sealed M320, serial [redacted-serial], app name L508-XXXXX. Only the existing signed
0.116 nRF app package is authorized. No AT32 update, modified image, settings
change or independent reset. Keep the unit stationary and power unchanged.
Keep other BLE clients and battery logging off. Record host power and a fresh
baseline. Stop on any ambiguity, rejection, unexpected status, CRC or offset
mismatch, timeout, missing disconnect or failed return. Preserve the last log
and state. No automatic retry, Abort, power cycle or partial transfer resume.

## Commands and recovery path

From the project root in zsh. These are separate steps with manual review
between them. Use a fresh log directory on another authorized run. The paths
below refer to this run only.

Offline package checks and live baseline

```sh
.venv/bin/python -B tools/restore_l508_0116.py 2>&1 | tee logs/nrf_restore_20261230/package.log
set -eo pipefail
out=logs/nrf_restore_20261230
id=[redacted-platform-id]
for action in dump nodes; do
  { date; .venv/bin/python -B -u tools/l508_ctl.py --address "$id" "$action"; date; } 2>&1 | tee "$out/baseline-$action.log"
done
```

From the verified healthy app, one stock reinstall

```sh
set -eo pipefail
out=logs/nrf_restore_20261230
caffeinate -i .venv/bin/python -B -u tools/restore_l508_0116.py --install-stock-0116 2>&1 | tee "$out/dfu.log"
```

Only after final Execute success, bootloader disconnect and verified app return

```sh
set -eo pipefail
out=logs/nrf_restore_20261230
id=[redacted-platform-id]
for action in dump nodes; do
  { date; .venv/bin/python -B -u tools/l508_ctl.py --address "$id" "$action"; date; } 2>&1 | tee "$out/after-$action.log"
done
```

For a **separately authorized fresh recovery** starting in an independently
identified idle bootloader, skip buttonless entry. Verify the recorded
CoreBluetooth identifier, unique name and FE59 characteristics first. A name
alone is insufficient. This is not a follow-up command after an error.

```sh
set -eo pipefail
caffeinate -i .venv/bin/python -B -u tools/restore_l508_0116.py --install-stock-0116 \
  --known-boot-id "${BOOT_ID:?require verified idle bootloader UUID}" 2>&1 | tee "logs/stock-recovery-$(date +%Y%m%d-%H%M%S).log"
```

If no app or identified idle bootloader is available, there is no verified
BLE route. Leave an uncertain or partial transfer alone. Retain evidence
for service. Keep the device off the bike until normal function is checked.
