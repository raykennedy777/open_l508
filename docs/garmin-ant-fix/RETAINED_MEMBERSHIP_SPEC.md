# L508 0.116 sleep-only ANT light membership

Proposed behavior for a supported source build. The [stock observations](BT_ANT_STACK_PATCHES.md)
and [sleep analysis](GARMIN_ANT_SLEEP_WAKE_BUG.md) supply the RAM field names
and lifecycle. The [offline model](../../tools/test_retained_membership_spec.py)
tests the policy separately from unmodified stock routines.

## Record v1

One 20-byte record, byte offsets inclusive. Serialize explicitly, including
unaligned little-endian fields. Treat the marker as a separate commit byte.

| Offset | Value |
|---|---|
| 0–3 | ASCII `L508` |
| 4–5 | Version 1, total length 20, one byte each |
| 6 | Accepted page ID 0x21 |
| 7 | Index 1 main, 2–5 secondary. Derive role from index |
| 8 | Original sub-light count 0–4. Apply to main only |
| 9 | Original connect sequence |
| 10 | Opaque connect byte 4, unchanged |
| 11–12 | Shared device number, connect bytes 5–6 LE |
| 13 | Transmission type, connect byte 7 |
| 14 | Last accepted sequence, initially offset 9 |
| 15–18 | LE CRC-32 as in Python zlib.crc32 over offsets 0–14 |
| 19 | 0 invalid, 1 sleep prepared, 2 confirmed wake pending. Reject all others |

Retain the accepted connect bytes separately from the last applied sequence.
Update the latter only on successful application, including supported broadcast
commands. Ignore wrong targets and unsupported commands. Sequence wrap is valid.
Any peer forwarding needs its own acceptance decision. At `L = 0x200066C0`,
`+0x0F` can echo ignored commands and `+0x50` holds the last settings payload.
Neither proves application. The seven bytes at `+0x48` survive disconnect.
A valid CRC over those bytes cannot establish live membership.

## Lifecycle

1. On accepted connect, revoke prior eligibility immediately. Serialize closure
   and unassignment of the previous shared channel before configuring its
   replacement, even for an ID change at the same index. Track the accepted
   assignment in this boot. Require confirmed shared open and matching ID.
2. At confirmed automatic transition from awake 2 to sleep 4 (event 7),
   before shutdown starts, serialize against disconnect and reassignment.
   Clear the marker first. Require a current accepted assignment, no pending
   revocation, matching live index at `+0x0C`, main count at `+1` if applicable,
   matching ID/type at `+0x3C..0x3E`, and open light and expected shared channels.
   Write body and CRC, ensure completion, then commit marker 1. Normal sleep
   teardown, including the main's outgoing disconnect, preserves this snapshot.
   Aborted sleep invalidates it.
3. Only on state 4 motion (8) or short press (3) immediately before the
   intentional reset, change 1 to 2. Require independent confirmation of that
   reset path at boot. A software-reset flag alone is ambiguous. If that
   confirmation cannot be implemented reliably, start unassigned. The model
   supplies this evidence as a Boolean. No wall clock or generation is assumed.
   CRC and marker alone cannot detect replay of an intact older snapshot.
4. After normal startup initialization and channel configuration, before
   requesting either ordinary channel open or queuing light traffic, copy the
   record locally and clear its marker durably even on failure. Require confirmed
   wake, marker 2, exact size/header, CRC, page ID, index and count bounds.
   Reject unsupported channel parameters through normal assignment validation.
   On failure discard the copy, leave index zero and open ordinary channels.
5. On success accept the original assignment locally for this boot. This allows
   another sleep after confirmed rejoin without a fresh controller connect.
   Set index and mirror `+0x30`, main count (zero for secondary), ID/type and
   accepted sequence. Initialize four seven-byte status slots at `+0x13` from
   fresh state. Rebuild channel objects, timers and queues. Request shared
   channel 3 for main or 2 for secondary, device type 0x24, with saved number
   and transmission type, then radar 0 and light 1. Roll back on configuration
   failure. Require TX on 3 or peer RX on 2 before saving again. Publish the
   restored index and accepted sequence in first page 1 bytes 1 and 4.
   Avoid unsolicited connection responses in the source implementation.
6. Revoke both live eligibility and pending record on accepted inbound 0x20
   for self or broadcast **before** any deferred timer, secondary search timeout
   before cleanup, user reset (BLE W 0x13), entry to button-off 3 and its
   long-press reset, unrelated boot, failed validation or reassignment. Cancel
   stale callbacks when replacing membership. Radar-only shutdown cannot arm
   a wake. A controller connect always supersedes local recovery.

## Storage and feasibility

Reserve an aligned 20-byte NOLOAD section outside startup copy/zero ranges in
a supported linker map. Exclude SoftDevice RAM through 0x2000330F. The 1,584
initialized bytes starting at 0x20003310 end immediately before 0x20003940.
The documented clear runs through 0x20009687. Neither region offers retention.
Memory above initial MSP needs ownership and retention checks across all boot
stages, including scratch users. No address is qualified. Flash settings would
need explicit expiry, torn-write recovery and wear management, and would
survive power loss beyond this policy's lifetime.

Image fit requires a linked build and map including lifecycle logic and CRC.
A 20-byte record gives no estimate of executable size. Installation feasibility
is separate and untested. No binary hook placement, free-space map or exploit
delivery analysis is included.

## Acceptance

- Offline, exercise indices 1–5 through motion then short-button wake, check
  both first statuses, channel ID and order, matching mode change and wrong
  target rejection. Verify one-shot consumption, missing marker, unrelated
  reset, stale version, corrupt data, immediate and delayed disconnect,
  timeout and replacement. Stock still echoes wrong targets. Require a fixed
  build to keep the last accepted echo unchanged.
- On hardware, repeat both wake types at every index over multiple cycles,
  with main counts 0–4. Capture the first page 1 and sustained control without
  any incoming 0x21. Check page 2, peer refresh and actual secondary rejoin
  after main shutdown. Verify cold power, user reset, button-off, interrupted
  writes, disconnect during teardown and timeout all stay unassigned until
  a fresh join. Verify reset provenance, RAM survival and controller behavior.
- Check battery page 0x52 on both channels, BLE level and Garmin display.
  Stock light voltage trails by one battery page after a step from 3.90 to
  4.10 V (suffix e6 a3 then 19 94). A freshness fix should publish the new
  value at the next eligible page without changing counters or cadence.
  Sharing one five-read acquisition across three startup consumers models
  ten fewer driver reads out of fifteen. Preserve later sampling and all
  low-battery actions. Reject sharing if settling, changing load or threshold
  crossings alter required decisions. Measure energy separately.

## Offline report

- The harness verified the stock image and RAM fixture hashes. The image's
  initial MSP reads 0x20009688. The fixture observes state 4 before delayed
  teardown, index zero after closure, and reset request 0x05FA0004. Broadcast
  disconnect leaves the old index until the 8,192-tick cleanup.
- Both scripts ran with `.venv-emu/bin/python -B`. New suite **7/7**,
  [existing suite](../../tools/test_bt_ant_stack.py) **12/12**. The fixture injects
  a local synthetic connect before ordinary opens and can queue page 0x12
  first. It does not execute a retained boot. Disconnect and timeout policy
  notifications are host inputs. ADC returns are stubs with voltage supplied
  downstream. Constant-input outputs matched, while a held 3.90 V missed the
  simulated final 4.10 V rise (80 versus 100 at the BLE boundary).
- No hardware, radio, bootloader retention, real ADC, energy, Garmin or
  installation tests. No stock hook addresses or RAM reservations certified.
