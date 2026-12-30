# L508 nRF flash safety review · 30 December 2026

**NO-GO for the first experimental app-page write on the only sealed unit.**
Even an identical rewrite can leave a page erased if programming stops.
The only demonstrated signed restore starts in the app that could be lost.
Keep this unit on stock firmware.

## Live evidence and limits

- **Phases A–D (non-persistent nRF validation):**
  - *Phase A:* verified clean baseline (nRF `0.116`, HW 1, AT32 `trka1`).
  - *Phase B:* flashed `builds/at32_nodeinfo_l508.bin` (`--chunk-size 128`),
    verified read-only `Q 0x22` node bytes `20 00 df 94 02 00 00 00 00 00`,
    and restored stock AT32 `0.112` via `Q 0x23` + `--resume-bootloader`.
  - *Phase C:* reflashed node-info image and verified read-only `Q 0x22`
    priming (`51 22 05 00 01 13 68` → saved `r4=0x20006813`, `LR=0x000294df`).
  - *Phase D:* ran the non-persistent `Q 0x26` marker+reset chain
    (`tools/poc_nrf_rop_reset.py` / `tools/live_q26_reset_test.py`, no SVC or
    flash writes). The unit disconnected immediately and re-advertised as stock
    nRF `0.116` with matching identity and node reply.
- **Later stock reinstall:** The local DFU log (`dfu.log`) and audit (`audit.log`) show healthy-app
  buttonless entry, signed command acceptance, 16 successful data objects
  (63,196 bytes, final CRC32 `1c4c60e0`), return to 0.116 and matching
  settings and node reports. There was no independent flash readback or
  proof of a bank swap. **No experimental nRF page write is documented.**
- **Recovery.** The [probe](PROBE_NOTES.md#live-probe-run-2026-12-30) returned
  after rejection and Abort with an intact app. Idle Abort, automatic fallback,
  standalone recovery with a broken app and interrupted recovery remain unproven.
  AT32 recovery cannot restore the nRF.

## Failure and stop rules

Stop at the first discrepancy, rejection, missed transition or timeout.
Record the last confirmed operation, time, power and visible mode. Preserve
power and any active updater link. No retry, Abort, forced reset, power cycle,
cell drain or partial resume.

| Failure | Recovery and stopping point |
| --- | --- |
| Hang, loop or no BLE | Only if no write may be active, exclude competing clients and allow one normal wake from known sleep. If still silent at the agreed deadline, seek service. No sealed hard reset or USB rescue is proven. |
| Partial or invalid app | Preserve any reachable mode for Magene. Abort cannot replace missing bytes. No further writes. |
| Bootloader visible | Only an independently identified, idle bootloader is a candidate for separately authorized signed recovery. This starting state is untested. Stop for service if identity or transfer state is uncertain. |
| Power loss during write | Assume incomplete programming even if BLE returns. Record the interruption and seek service before any restart or transfer. |
| Buttonless entry unavailable | Preserve a responsive app. A dead app cannot accept entry. Without independent bootloader access, stop for service or replacement. |
| Settings drift or CRC uncertainty | Save differences and withdraw the unit. Transfer CRC cannot establish boot policy. Refer to service without editing settings or metadata. |

## Gates for reconsideration

**Offline** — prepare the bench record and compare local hashes with the
[restore report](NRF_DFU_RESTORE_TEST.md). Local checks cannot resolve the
catalog MD5 mismatch. The signed ZIP covers only the app. It cannot replace
S313, the bootloader or device configuration.

**Requires outside evidence** — obtain vendor confirmation of package,
updater and recovery procedure. Require controlled power, independent reset,
demonstrated recovery after app loss and interruption, and a verified full
nRF flash and UICR backup or equivalent factory recovery. Require independent
evidence of write completion and readback on a recoverable matching spare or
fixture first. Offline checks alone cannot lift the hold.

### Checklist for any separately authorized bench session

- [ ] Record scope, owner approval, service route and explicit observation
      deadlines. Before any update, confirm the recovery gates and have the
      approved package and updater locally available.
- [ ] Dry, stationary bench. Fully charged, healthy unit with stable power,
      no abnormal heat or damage. Keep charging unchanged and host powered and awake.
- [ ] One target and one BLE client. Disable auto-reconnect, companion apps,
      battery logging and restart jobs. The logger can change sleep time.
- [ ] Save fresh identity, services, battery, settings and both node reports.
      Check nRF 0.116, HW 1, AT32 0.112 (`ea64fb9`), five-minute sleep and
      owner light, brake and radar settings. Stop on drift or unstable BLE.
- [ ] Keep fresh private timestamped logs of power, transitions, errors and
      final state. Preserve the originals.
- [ ] Before road use, verify stock identity, both nodes, settings, sleep/wake,
      lamp, radar and bike-computer behavior off-road. If uncertain, keep the
      unit off the bike and document its state for service.

## Documentation gaps

- [Write preparation §§2, 7–9](NRF_FLASH_WRITE_PREP.md) calls scratch RAM safe
  by inference. The [static map](../hardware-and-protocols/HARDWARE_AND_PROTOCOL.md) cannot prove runtime
  ownership. Flash readiness and completion were modeled. An unobservable busy
  state cannot serve as a stop gate. An unchanged app could mean no write occurred.
- Preparation allows 30% charge despite an upward-biased gauge; use a full
  charge at the bench before any flash write.
- The hardware reference expects `DfuTarg`. Both observed modes used `L508-XXXXX`
  and exposed FE59. Neither identifies mode alone. The [recovery matrix](../hardware-and-protocols/FLASHING_AND_RECOVERY.md)
  documents physical pads, leaving debug access and backup availability unproven.
- Cold boot remains untested. Warm return, button cycling, sleep/wake and USB
  removal cannot establish complete loss and restoration of supply.
