# L508 Security Audit — Memory Corruption & Fault Injection

Date: 2026-12-30  
Scope: stock Magene L508 firmware (`nRF52832 0.116`, `AT32F403A 0.112`)  
Method: static review of the checked-in disassembly/decompilation plus offline
Unicorn emulation (`tools/emu_at32.py`). **No live device was written or
attacked.** Findings are written for the owner of this device and for
coordinated disclosure to Magene.

## Executive summary

The stock L508 has multiple real memory-safety bugs reachable over its
unauthenticated BLE GATT service. Two are directly relevant to the question:

| # | Severity | Target | Bug | Reachability |
|---|---|---|---|---|
| 1 | **High / Critical** | nRF52832 | Unbounded `Q 0x26` `chunk_len` copied into a 0x100-byte buffer both in BSS and on the stack; eventually overwrites saved LR/PC | Any BLE peer within range, no pairing, over `8CE5CC01/CC03` |
| 2 | **High** | AT32F403A | `FUN_0800b278` unpacks `(offset, value)` pairs with no bounds check; 32/64-byte writes can reach offset 255 into adjacent globals, including FFT/ring-buffer pointers | Any BLE peer writes 240 bytes to `8CE5CC01/CC02` `W 0x20` |
| 3 | Medium | AT32F403A | `FUN_0800b978` trusts index bytes from attacker buffer and reads OOB from a 72-byte RAM object into a 240-byte response | `W 0x20` / `W 0x21` path |
| 4 | Medium | AT32F403A | UART parser allows `len < 3` (16-bit underflow in checksum length) and `MG 0xAB` copies 240 bytes regardless of declared frame length | Internal UART / custom nRF or board access |

Fault-injection exposure exists mainly at the hardware-protection layer:
the nRF52832 is a Rev 2 (`QFAAE0`) part with exposed SWD pads and a
software-only Secure DFU signature check, and the AT32 has no firmware
signature check at all. Practical unauthenticated remote compromise does not
need fault injection because findings 1 and 2 are already memory corruption.

---

## 1. nRF52832 — `Q 0x26` unbounded `chunk_len` overflow

### 1.1 Where it happens

`decompilation/nrf52/thumb.txt`:

- `FUN_00030280` (0x30280) is the `CC03` write handler. It copies up to
  0xFE bytes of the BLE write into `0x20007320` (`DAT_0003035c`).
- The `Q 0x26` case at **0x30390** (called from 0x302ec) does:

```asm
00030392 ldr  r1,[0x303b8]      ; state = 0x200067fc
00030394 ldrh r2,[r0,#0]        ; pkt_idx  (request[7..8])
00030396 strh r2,[r1,#2]
00030398 ldrh r2,[r0,#2]        ; chunk_len (request[9..10])  <-- attacker u16
0003039a strh r2,[r1,#0]
0003039c ldr  r3,[r1,#4]
0003039e add  r3,r2
000303a0 str  r3,[r1,#4]
000303a2 adds r1,r0,#4          ; src = request + 11 = 0x2000732b
000303a4 ldr  r0,[0x303b8]
000303a6 adds r0,#8             ; dst = 0x200067fc + 8 = 0x20006804
000303a8 bl   0x00026464        ; block_copy(dst, src, chunk_len)
```

`block_copy` (0x26464) is a plain forward copy of exactly `r2` bytes.
The destination data area is the 0x100-byte region
`0x20006804..0x20006903` (the whole struct is cleared as `0x108` bytes at
`0x200067fc` by `FUN_0002ffc8`). `chunk_len` is never checked against 0x100,
240, or the actual BLE write length.

The node check is only `FUN_00030430`: request bytes `[4]=0x01`, `[5]=0x33`.
No authentication or pairing is required for `CC02`/`CC03`.

### 1.2 Second, worse copy: stack buffer overflow in `FUN_0002ff48`

The `Q 0x26` handler schedules pending request 4 (`0x303b0`). The main loop
then calls `send_pending_request` → `FUN_0002ff48` (0x304c4), the `MG 04`
frame builder. Its disassembly:

```asm
0002ff48 push {r4,lr}
0002ff4a sub  sp,#0x100          ; 256-byte stack buffer
...
0002ff68 ldr  r4,[0x0002ffc4]    ; 0x200067fc
...
0002ff7c ldrh r2,[r4,#0]         ; chunk_len again (attacker controlled)
0002ff7e add  r1,r4,#8           ; src = 0x20006804
...
0002ff8c add  r0,sp,#8           ; dst = stack + 8
0002ff8e bl   0x00026464         ; block_copy(sp+8, 0x20006804, chunk_len)
```

Frame layout: `push {r4,lr}` then `sub sp,#0x100` means:

- copied bytes 0..247 overwrite `sp+8..sp+0xFF` (the local buffer)
- copied bytes 248..251 overwrite **saved r4** at `sp+0x100`
- copied bytes 252..255 overwrite **saved LR (return address)** at `sp+0x104`

Therefore:

- `chunk_len = 253` overwrites the low byte of saved LR (partial PC overwrite)
- `chunk_len = 256` overwrites all four bytes of saved LR (full 32-bit PC control)
- any larger value produces an even larger stack smash

The same `chunk_len` also makes the first copy oversized if >0x100, but
**`chunk_len = 253..256` fits the BSS buffer exactly and still overflows the
stack**, so no earlier BSS crash is needed.

### 1.3 What controls the overwrite bytes?

The first `block_copy` source is `0x2000732b` (the request copy buffer + 11).
An ATT write is at most 244 bytes on SoftDevice with MTU 247, so the first
~233 bytes are directly attacker-controlled. Bytes at source offsets 243+
come from the adjacent Q-response buffer at **`0x2000741e`**, which is
persistent and is filled by previous Q responses:

- `FUN_000339e4` builds responses at `0x2000741e`.
- `Q 0x22` node-1 response (`0x33a5c`) copies cached node-info bytes from
  `0x200067f0` to response offsets `+8..+0x10`; specifically response
  offsets `+9..+12` receive node bytes `[2..5]`. The cache at `0x200067f0`
  is filled from AT32 `AT 0x00` frames by `FUN_00030360`. Since the AT32
  bootloader accepts unsigned firmware, an attacker can first flash a
  custom AT32 image that emits arbitrary `AT 0x00` node info and therefore
  place an arbitrary 4-byte return address into response offsets `+9..+12`.
- `Q 0x2B` response (`0x33b0a`) wrote response offset `+9` = low byte of FDS
  record 6, and `Q 0x2A` can write that record. That alone gives the
  **saved-LR low byte** for a `chunk_len = 253` partial PC overwrite using
  only BLE commands (no AT32 reflash required).

Thus the bug already gives a denial-of-service/crash from a minimal `Q 0x26`
frame, and with response-buffer priming it gives control of the saved return
address.

### 1.4 Existing documentation correction

`docs/hardware-and-protocols/SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md` and `docs/at32-radar/AT32_RADAR_AND_MMCU.md`
describe `Q 0x26` as copying a fixed `0xF0` bytes. The actual stock
instruction at `0x303a8` passes the request-provided `chunk_len` to
`block_copy`; there is no clamp to 0xF0 or 0x100. This is the root cause.

### 1.5 Suggested fix (custom/open firmware or Magene patch)

- In `FUN_00030280`/`0x30390`: require `chunk_len <= 0xF0`, require the
  actual BLE write/request length to be at least `11 + chunk_len`, and
  reject `pkt_idx == 0`/inconsistent packet counts.
- Never use the stored `chunk_len` as an unchecked `block_copy` length in
  `FUN_0002ff48`; clamp to the 0xF0 destination capacity and to the actual
  received count.
- Check `param_2` in `FUN_00030280` before copying 0xFE bytes from the
  SoftDevice event buffer (`FUN_00030280` currently always copies 254 bytes
  even for shorter writes, an OOB read of the event buffer).

---

## 2. AT32F403A — unchecked `(offset, value)` writes in `FUN_0800b278`

### 2.1 The bug

`FUN_0800b278` at `0x0800b278`:

```c
int FUN_0800b278(uint8_t *dst, uint8_t *src, int pairs) {
    int sum = 0, i = 0, j = 0;
    for (i = 0; i < pairs; i++) {
        uint8_t off = src[j++];      // attacker byte, 0..255
        dst[off] = src[j++];         // <-- no bounds check
        sum += dst[off];
    }
    if (sum == *(int *)(src + j)) return j + 4;
    return -1;
}
```

Only the additive sum check after the writes is validated; `off` is never
compared with the destination object size. It is called twice from
`FUN_0800b870` (0x0800b870), which is reached from `FUN_0800ecc0`
(0x0800ecc0) during AT32 Mode-1 radar self-test handling:

- call 1: `dst = 0x2000ebdc` (32-byte buffer), `pairs = 0x20`
- call 2: `dst = 0x2000ed34` (64-byte buffer), `pairs = 0x40`

`FUN_0800ecc0` calls `FUN_0800b870` **before** validating the config with
`FUN_0800fe88`, so the OOB writes happen even if the test config or
authorization window is deliberately invalid.

### 2.2 Reachability from BLE

1. `8CE5CC01/CC02` write `W 0x20` with 240-byte body (`FUN_0002e33c`).
   nRF requires total length `>= 0xF2`, copies 0xF0 bytes from the payload
   into `0x20007210`, and schedules `MG AB F7` + 240 bytes
   (`FUN_0003010c(1)`).
2. AT32 `FUN_0800e044` UART parser dispatches `MG 0xAB` to `FUN_0800dc58`,
   copying 0xF0 bytes into the Mode-1 payload buffer and setting the mode
   flag.
3. AT32 Mode-1 path `FUN_0800ecc0` → `FUN_0800b870` → `FUN_0800b278`.
4. No pairing or authentication is required for `CC02`.

The `W 0x23` branch in nRF (`FUN_0002e33c` → `0x303f0`) also lacks the
`param_2 >= 0xF2` length check that `W 0x20` has (it uses total length as
payload length and copies 0xF0 bytes from the start of the write buffer),
which is an OOB read of the BLE write buffer into the `MG AE` frame. The
AT32 app currently ignores `MG AE` payload contents, so this is lower impact
than the `W 0x20` bug.

### 2.3 Attacker-controlled targets in the second window

Call 2 writes up to 64 attacker-chosen bytes at offsets 0..255 from
`0x2000ed34`, covering `0x2000ed34..0x2000ee33`. That range overlaps:

- `0x2000ed74` — FFT plan struct (`FUN_08006ac0` stores table pointers at
  `+4`, `+8`, `+0x14`; used by `FUN_08006a7e`/`FUN_08006754`)
- `0x2000ed8c`, `0x2000ed98` — 3-float filter states used by the DSP
- `0x2000eda4` — 0x90-byte ring/capture struct used by `FUN_0800ca04` and
  `FUN_0800cd80`

Especially important is `0x2000eda4` (`FUN_0800cd80` at 0x0800cd80):

```asm
0000cdb6 ldr  r9,[r4,#0xc]     ; struct+0xc = destination pointer
...
0000cdd0 mla  r11,r1,r0,r9     ; dst = pointer + index * size
0000cdd2 ...
0000cddc ldrh r2,[r4,#0xa]     ; length = u16 at struct+0xa
...
0000cde2 bl   0x080075f6       ; memcpy(dst, src, len)
```

Overwriting `struct+0xc` (pointer), `+0xa` (length), `+8` (modulus) and
`+4/+6` (indices) therefore turns `FUN_0800cd80` into a write-what-where
primitive on the next CFAR/DSP pass. Even without constructing that
primitive, corrupting the FFT/filter state is enough to crash or disturb
radar processing.

### 2.4 Offline proof

Using `tools/emu_at32.py` (Unicorn, stock 0.112 image, no hardware):

- Direct call `FUN_0800b870` with a crafted 240-byte payload containing a
  64-pair block wrote `0xAB` to `0x2000ed8c` (offset `0x58`) and `0xCD` to
  `0x2000eda4` (offset `0x70`), confirming arbitrary OOB bytes in the
  second window.
- Sending a single crafted `MG 0xAB F7` frame through the emulated UART5
  parser (the exact frame nRF sends for `W 0x20`) applied the same writes.
  Corrupting `0x2000eda4`'s type byte to `0xCD` then caused an invalid
  memory write crash at `0x0800899e` during subsequent radar processing.

### 2.5 Other AT32 input bugs found alongside

- **`FUN_0800b978` OOB read** (0x0800b978): the first loop reads index
  bytes from the caller's (attacker-supplied) 240-byte buffer and indexes
  the 72-byte object at `0x2000ed8c` up to offset 255, copying those bytes
  into the 240-byte response (`W 0x21` readback). Up to ~183 bytes past the
  object can be disclosed.
- **UART parser length underflow** (`FUN_0800e044`, 0x0800e0fc): if the
  declared `MG` length byte is 0..2, `len - 3` is masked to 16 bits
  (0xFFFD..0xFFFF) and the checksum loop reads ~64 KiB from the 256-byte RX
  buffer. It does not write OOB, but is a read/DoS bug.
- **`MG 0xAB` ignores declared frame length**: the handler unconditionally
  copies 0xF0 payload bytes from `frame+4` even for a short `MG` frame (the
  remaining bytes come from the 256-byte static RX buffer). A custom nRF or
  physical UART access can therefore inject a 240-byte Mode-1 payload with
  only a short valid frame checksum.
- The AT32 bootloader accepts unsigned firmware over BLE `Q 0x23..0x29`
  (already documented); this means an attacker can also replace the AT32
  image itself, which is a full compromise of the radar MCU without any
  memory bug.

### 2.6 Suggested fix

- Bounds-check every unpacked offset against the destination object size in
  `FUN_0800b278` (reject `offset >= dst_size`), and validate the expected
  sum before committing any writes (use a temporary copy).
- Validate the `MG` frame length before dispatching, and require
  `len == expected` for fixed-size commands (`MG 0xAB`, `MG 0xAC`, ...).
- In `FUN_0800b978`, validate index bytes are `< 0x48` (source object size).
- Add a firmware signature/authenticated update path for AT32.

---

## 3. Fault-injection exposure

These are hardware/fault-injection risks rather than remotely reachable
bugs. No glitch test was performed here.

### 3.1 nRF52832 APPROTECT (Rev 2 / `QFAAE0` silicon)

- The unit uses nRF52832 Rev 2 pre-Rev-3 APPROTECT. Publicly documented
  voltage/EM glitching of the debug-access enable sequence on this silicon
  revision can bypass APPROTECT and re-open the SWD debug port
  (`docs/hardware-and-protocols/FLASHING_AND_RECOVERY.md` already cites CVE-2020-27211).
- SWD pads `GND1/CLK1/DIO1` are exposed on the PCB back but require opening
  the IPX7 enclosure. If APPROTECT is disabled or successfully glitched,
  full flash/RAM read/write is possible.
- The state of APPROTECT on this unit is unverified.

### 3.2 nRF Secure DFU signature check

- The app exposes the unbonded buttonless DFU entry service `FE59`
  (`8EC90003`, opcode 0x01) to any BLE peer, which resets into the Nordic
  Secure DFU bootloader without authentication.
- The live probe documented in `docs/nrf52-security-and-dfu/PROBE_NOTES.md` confirms the bootloader
  rejects a bad ECDSA init packet with `0x60 0x04 0x05` (INVALID_OBJECT),
  so signature verification is present in normal operation.
- The ECDSA P-256 verification is implemented in bootloader software on a
  general-purpose Cortex-M4 with no hardened secure element or documented
  glitch countermeasure. A physical voltage/EM glitch timed during signature
  verification or at the verify-result branch could in principle turn a
  failed check into a successful one and permit unsigned DFU. This is a
  classic single-fault target; it is plausible but not demonstrated here.

### 3.3 AT32 fault injection

- No signature check exists in the AT32 OTA or app path, so fault injection
  is not needed to install custom AT32 firmware; only BLE (`Q 0x23..0x29`)
  or UART access is required (see §2.5 and existing docs).
- The AT32F403A read-protection (RDP) option byte state is unknown from the
  app image. If RDP is enabled, SWD flash readback would require unlock
  (mass erase) or a fault-injection bypass; if disabled, SWD backup is
  straightforward via the exposed pads. The app startup only touches
  `EOPB0` at `0x1FFFF810`, not RDP at `0x1FFFF800`.

### 3.4 Internal UART link

The nRF↔AT32 UART uses 8-bit additive checksums and no authentication;
single-byte glitches or a compromised/custom nRF can modify `MG`/`AT`
frames. This requires physical board access or already-compromised firmware,
so it is not an independent remote exploit.

---

## 4. Practical risk statement for the owner

- **Remote, unauthenticated BLE attacker (within range):**
  - can crash/reboot or potentially hijack execution on the nRF52832 via
    `Q 0x26` (`chunk_len` > 240; stack overflow at `0x30390`/`0x2ff48`);
  - can corrupt AT32 radar memory via `W 0x20` (`MG 0xAB` Mode-1 unpack
    OOB write) and likely hijack DSP state/control flow;
  - can install arbitrary unsigned AT32 firmware via `Q 0x23..0x29`
    (already known), which is a full compromise of the radar MCU.
- **Physical attacker:**
  - nRF52832 Rev 2 APPROTECT and Secure DFU signature check are plausible
    fault-injection targets; SWD pads are exposed after opening the case.
  - AT32 RDP state is unknown; unsigned OTA already gives code execution
    without needing a glitch.
- The L508 should not be treated as a trusted/safety-critical device against
  a motivated local wireless attacker until Magene ships fixes for the
  nRF `Q 0x26` and AT32 `MG 0xAB` parsing bugs (and ideally signed AT32
  updates). Keeping the device powered off when not in use removes the BLE
  attack surface. For the open-firmware project, apply the bounds checks in
  §1.5/§2.6 and treat `Q 0x26`/`W 0x20` as hostile input.

## 5. Disclosure

These issues are security-relevant and remotely triggerable. If reporting
upstream, provide Magene with the function addresses and test payload
structure above, and allow a coordinated-disclosure window before publishing
weaponized details.
