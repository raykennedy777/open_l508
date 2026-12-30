#!/usr/bin/env python3
"""Build and verify the L508 AT32F403A custom node-info image (offline only).

This tool never touches BLE, hardware, or a live device. It starts from the
stock AT32 0.112 image and changes exactly one 10-byte data constant: the node
descriptor at 0x08011de0 (file offset 0x0cde0) that the stock AT 0x00 handler
(0x0800e188) copies into frame bytes 5..14. All code, including MG 0x01
recovery (TAGM @ 0x08004800 + SYSRESETREQ) and MG 0x02..0x07 handlers, stays
bit-identical to stock.

Commands:
  .venv-emu/bin/python tools/build_nodeinfo_at32.py build
  .venv-emu/bin/python tools/build_nodeinfo_at32.py verify

`build` writes builds/at32_nodeinfo_l508.bin reproducibly.
`verify` reruns the static safety checks and the offline Unicorn assertions
(AT 0x00 reply, normal AT 0xAA reports, MG 0x01 TAGM + reset, MG 0x07 version
check, and the nRF Q 0x22 saved-r4/LR mapping).
"""
from __future__ import annotations

import argparse
import hashlib
import os
import struct
import sys

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu  # noqa: E402
import tune_at32 as T  # noqa: E402

ROOT = os.path.dirname(_TOOLS_DIR)
STOCK = os.path.join(
    ROOT, "stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin"
)
OUTPUT = os.path.join(ROOT, "builds/at32_nodeinfo_l508.bin")
STOCK_SHA256 = "60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9"
BASE = 0x08005000
SIZE = 133128

NODE_ADDR = 0x08011DE0
NODE_OFF = NODE_ADDR - BASE                    # 0x0cde0
STOCK_NODE = bytes.fromhex("01 00 40 01 07 01 01 00 70 00")
TARGET_NODE = bytes.fromhex("20 00 df 94 02 00 00 00 00 00")
AT00_HANDLER = 0x0800E188
AT00_NODE_PTR_LITERAL = 0x0800E2FC             # holds NODE_ADDR in stock
NODE_PTR_LITERAL_OFF = AT00_NODE_PTR_LITERAL - BASE
TAGM_ADDR = 0x08004800


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def static_checks(stock: bytes) -> list[str]:
    problems: list[str] = []
    if len(stock) != SIZE:
        problems.append(f"stock size {len(stock)} != {SIZE}")
    if sha256(stock) != STOCK_SHA256:
        problems.append("stock image SHA-256 does not match 0.112")
    if stock[NODE_OFF:NODE_OFF + 10] != STOCK_NODE:
        problems.append(f"stock node descriptor is {stock[NODE_OFF:NODE_OFF + 10].hex(' ')}, expected {STOCK_NODE.hex(' ')}")
    ptr = struct.unpack_from("<I", stock, NODE_PTR_LITERAL_OFF)[0]
    if ptr != NODE_ADDR:
        problems.append(f"AT 0x00 node pointer literal is 0x{ptr:08x}, expected 0x{NODE_ADDR:08x}")
    # The 10-byte stock descriptor and its pointer must be unique in the image.
    if stock.count(STOCK_NODE) != 1:
        problems.append("stock node descriptor bytes occur more than once")
    needle = struct.pack("<I", NODE_ADDR)
    if stock.count(needle) != 1:
        problems.append("node descriptor pointer occurs more than once")
    return problems


def make_image(stock: bytes) -> bytes:
    problems = static_checks(stock)
    if problems:
        raise SystemExit("Refusing to build: " + "; ".join(problems))
    d = bytearray(stock)
    d[NODE_OFF:NODE_OFF + len(TARGET_NODE)] = TARGET_NODE
    changed = [i for i in range(len(d)) if d[i] != stock[i]]
    slot = set(range(NODE_OFF, NODE_OFF + len(TARGET_NODE)))
    if not changed or not set(changed) <= slot:
        raise SystemExit(f"Refusing to build: changed offsets {changed[:16]} outside node slot")
    if d[NODE_OFF:NODE_OFF + len(TARGET_NODE)] != TARGET_NODE:
        raise SystemExit("Refusing to build: node descriptor mismatch")
    return bytes(d)


def write_image(stock: bytes) -> bytes:
    image = make_image(stock)
    os.makedirs(os.path.dirname(OUTPUT), exist_ok=True)
    with open(OUTPUT, "wb") as f:
        f.write(image)
    return image


def image_safety_checks(image: bytes, stock: bytes) -> list[str]:
    problems: list[str] = []
    if len(image) != SIZE:
        problems.append(f"image size {len(image)} != {SIZE}")
    if stock[NODE_OFF:NODE_OFF + 10] != STOCK_NODE:
        problems.append("stock reference node descriptor changed")
    # Static MMCU safety invariants (vectors, SP/reset, MG 01 TAGM/AIRCR literals).
    import tempfile
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(image)
        f.flush()
        probs, _info = mmcu.check_at32_image(f.name)
    problems.extend(probs)
    # All recovery code/literals must be byte-identical to stock.
    problems.extend(f"recovery range changed: {p}" for p in T.recovery_problems(image))
    for a, b, what in T.RECOVERY_RANGES:
        if image[a - BASE:b - BASE] != stock[a - BASE:b - BASE]:
            problems.append(f"{what} differs from stock")
    changed = [i for i in range(len(image)) if image[i] != stock[i]]
    slot = set(range(NODE_OFF, NODE_OFF + len(TARGET_NODE)))
    if not changed or not set(changed) <= slot:
        problems.append(f"diff vs stock is not confined to the node slot: {[hex(x) for x in changed[:20]]}")
    if image[NODE_OFF:NODE_OFF + 10] != TARGET_NODE:
        problems.append("node descriptor does not equal target bytes")
    if struct.unpack_from("<I", image, NODE_PTR_LITERAL_OFF)[0] != NODE_ADDR:
        problems.append("AT 0x00 node pointer literal changed")
    if bytes(image[AT00_HANDLER - BASE:AT00_HANDLER - BASE + 4]) != bytes(stock[AT00_HANDLER - BASE:AT00_HANDLER - BASE + 4]):
        problems.append("AT 0x00 handler entry changed")
    return problems


# ---------------------------------------------------------------------------
# nRF Q 0x22 node-1 response mapping (offline mirror of nRF 0.116 0x339e4)
# ---------------------------------------------------------------------------
Q22_REQUEST = bytes.fromhex("51 22 05 00 01 13 68")


def nrf_q22_node1_response(request: bytes, node: bytes) -> bytes:
    """Mirror of nRF FUN_000339e4 Q 0x22 node-1 branch (docs/nrf52-security-and-dfu/NRF_Q26_ROP_CHAIN.md).

    request[4] must be 1; response[5..6] copy request[5..6]; response[7] is 0
    from FUN_0003020c(0); response[8..16] = [node[0], node[2], node[3],
    node[4], node[5], node[6], node[7], node[8], 0].
    """
    if len(request) < 7 or request[0] != 0x51 or request[1] != 0x22:
        raise ValueError("not a Q 0x22 request")
    if request[4] != 1:
        raise ValueError("Q 0x22 response builder needs node 1 (request[4] == 1)")
    if request[5] & 0x0F != 3:
        raise ValueError("Q 0x22 response builder needs (request[5] & 0xf) == 3")
    response = bytearray(17)
    response[0:7] = request[0:7]
    response[7] = 0
    response[8:17] = bytes((node[0], node[2], node[3], node[4], node[5],
                            node[6], node[7], node[8], 0))
    return bytes(response)


def q22_mapping_checks(image: bytes) -> dict:
    node = image[NODE_OFF:NODE_OFF + 10]
    resp = nrf_q22_node1_response(Q22_REQUEST, node)
    saved_r4 = struct.unpack_from("<I", resp, 5)[0]
    saved_lr = struct.unpack_from("<I", resp, 9)[0]
    if saved_r4 != 0x20006813:
        raise AssertionError(f"saved r4 = 0x{saved_r4:08x}, expected 0x20006813")
    if saved_lr != 0x000294DF:
        raise AssertionError(f"saved LR = 0x{saved_lr:08x}, expected 0x000294df")
    if resp[8] != 0x20 or resp[9:13] != bytes.fromhex("df 94 02 00"):
        raise AssertionError(f"Q 0x22 response node witness mismatch: {resp.hex(' ')}")
    # What the stock-style Q 0x22 node-1 request would decode from the same bytes.
    std_resp = nrf_q22_node1_response(bytes.fromhex("51 22 03 00 01 03 00"), node)
    fields = {
        "node_type": std_resp[8],
        "product_id": struct.unpack_from("<H", std_resp, 9)[0],
        "node_id": struct.unpack_from("<H", std_resp, 11)[0],
        "hw_ver": struct.unpack_from("<H", std_resp, 13)[0],
        "fw_u16": struct.unpack_from("<H", std_resp, 15)[0],
    }
    return {"r4": saved_r4, "lr": saved_lr, "response": resp, "fields": fields}


def emulator_checks(image: bytes, stock: bytes) -> dict:
    try:
        from emu_at32 import AT32Emu, mg_frame
        from unicorn import arm_const as A
    except ImportError as exc:  # pragma: no cover
        raise SystemExit(f"{exc}; run verify with .venv-emu/bin/python") from exc

    out: dict = {}

    # 1. Stock reference still returns the stock node descriptor.
    e = AT32Emu(stock)
    e.run(until=lambda x: len(x.reports()) >= 1)
    n = len(e.frames)
    e.send(mg_frame(0x00))
    e.run(ms=200)
    got = [f for f in e.frames[n:] if f["type"] == 0x00]
    if len(got) != 1 or not got[0]["ok"]:
        raise AssertionError(f"stock AT 0x00 reply missing/bad: {got}")
    if got[0]["raw"][5:15] != STOCK_NODE:
        raise AssertionError(f"stock AT 0x00 payload changed: {got[0]['raw'].hex(' ')}")
    out["stock_at00"] = got[0]["raw"]

    # 2. Custom image boots and emits normal AT 0xAA reports on an empty road.
    e = AT32Emu(image)
    e.run(until=lambda x: len(x.reports()) >= 5, ms=3000)
    reports = e.reports()
    if len(reports) < 5:
        raise AssertionError(f"custom image produced only {len(reports)} AT 0xAA reports")
    if not all(f["ok"] and len(f["raw"]) == 88 for f in reports):
        raise AssertionError("custom AT 0xAA report malformed")
    if any(f["targets"] for f in reports):
        raise AssertionError("empty-road custom image reported a target")
    out["at_aa_reports"] = len(reports)
    out["first_report_ms"] = round(reports[0]["t_ms"], 1)

    # 3. AT 0x00 must equal 20 00 df 94 02 00 00 00 00 00 in frame[5..14].
    n = len(e.frames)
    e.send(mg_frame(0x00))
    e.run(ms=200)
    got = [f for f in e.frames[n:] if f["type"] == 0x00]
    if len(got) != 1 or not got[0]["ok"]:
        raise AssertionError(f"custom AT 0x00 reply missing/bad: {got}")
    raw = got[0]["raw"]
    if raw[0:3] != b"AT\x00" or raw[3] != 0x12 or len(raw) != 18:
        raise AssertionError(f"custom AT 0x00 header/length unexpected: {raw.hex(' ')}")
    if raw[5:15] != TARGET_NODE:
        raise AssertionError(f"custom AT 0x00 node = {raw[5:15].hex(' ')}, expected {TARGET_NODE.hex(' ')}")
    out["custom_at00"] = raw
    out["custom_at00_node"] = raw[5:15]

    # 4. Normal MG 0x02 / 0x06 / 0x07 handlers still reply as stock; MG 0x07
    #    version check (0, 0x70) is hardcoded in stock code and still passes.
    for cmd, payload, want_status in ((0x02, b"", 0), (0x06, b"", 0),
                                      (0x07, b"\x00\x70", 0), (0x07, b"\x00\x00", 1)):
        n = len(e.frames)
        e.send(mg_frame(cmd, payload))
        e.run(ms=150)
        got = [f for f in e.frames[n:] if f["type"] != 0xAA]
        if len(got) != 1 or got[0]["type"] != cmd or not got[0]["ok"]:
            raise AssertionError(f"MG {cmd:#04x} reply missing/bad: {got}")
        status = got[0]["raw"][4]
        if status != want_status:
            raise AssertionError(f"MG {cmd:#04x} status {status} != {want_status}")
    out["mg02_06_07"] = "ok (MG 07 version 0,0x70 status 0; wrong version status 1)"

    # 5. MG 0x01 recovery: TAGM written to 0x08004800, SYSRESETREQ raised,
    #    within 100 ms, and application flash unchanged (apart from emulator WFI NOPs).
    e = AT32Emu(image)
    e.run(until=lambda x: len(x.reports()) >= 1, ms=2000)
    t0 = e.now
    e.send(mg_frame(0x01))
    e.run(ms=500)
    if not e.reset_requested:
        raise AssertionError("MG 0x01 did not request reset")
    if (e.now - t0) / 240e3 >= 100:
        raise AssertionError("MG 0x01 reset took >= 100 ms")
    if bytes(e.uc.mem_read(TAGM_ADDR, 4)) != b"TAGM":
        raise AssertionError(f"MG 0x01 TAGM = {bytes(e.uc.mem_read(TAGM_ADDR, 8)).hex(' ')}")
    app_mem = bytes(e.uc.mem_read(BASE, len(image)))
    for off in range(len(image) - 1):
        if app_mem[off] != image[off]:
            if image[off:off + 2] in (b"\x30\xbf", b"\x20\xbf", b"\x00\xbf"):
                continue
            raise AssertionError(f"MG 0x01 changed application flash at 0x{BASE + off:08x}")
    out["mg01_reset_ms"] = round((e.now - t0) / 240e3, 1)
    out["mg01_tagm"] = bytes(e.uc.mem_read(TAGM_ADDR, 4))

    # 6. Offline nRF Q 0x22 mapping witness.
    q = q22_mapping_checks(image)
    out["q22_saved_r4"] = q["r4"]
    out["q22_saved_lr"] = q["lr"]
    out["q22_response"] = q["response"]
    out["q22_fields"] = q["fields"]
    return out


def cmd_build() -> int:
    stock = open(STOCK, "rb").read()
    image = write_image(stock)
    problems = image_safety_checks(image, stock)
    if problems:
        try:
            os.unlink(OUTPUT)
        except FileNotFoundError:
            pass
        raise SystemExit("Output failed safety checks and was removed: " + "; ".join(problems))
    print(f"Wrote {OUTPUT}")
    print(f"  size       : {len(image)} bytes")
    print(f"  sha256     : {sha256(image)}")
    print(f"  crc16-ibm  : 0x{mmcu.crc16_ibm(image):04x}")
    print(f"  changed    : {sum(a != b for a, b in zip(image, stock))} differing bytes "
          f"inside the 10-byte node descriptor at file offset 0x{NODE_OFF:05x} "
          f"(flash 0x{NODE_ADDR:08x})")
    print(f"  stock node : {STOCK_NODE.hex(' ')}")
    print(f"  custom node: {TARGET_NODE.hex(' ')}")
    print("  static MMCU/recovery safety checks passed")
    return 0


def cmd_verify() -> int:
    stock = open(STOCK, "rb").read()
    if sha256(stock) != STOCK_SHA256:
        raise SystemExit("Stock firmware SHA-256 mismatch")
    image = open(OUTPUT, "rb").read()
    if image != make_image(stock):
        raise SystemExit("Built image is not reproducible from stock 0.112")
    problems = image_safety_checks(image, stock)
    if problems:
        raise SystemExit("Image safety checks failed: " + "; ".join(problems))
    print(f"Image          : {OUTPUT}")
    print(f"Size/SHA-256   : {len(image)} bytes / {sha256(image)}")
    print(f"CRC-16/IBM     : 0x{mmcu.crc16_ibm(image):04x}")
    n_diff = sum(a != b for a, b in zip(image, stock))
    print(f"Diff vs stock  : {n_diff} differing bytes inside the 10-byte node descriptor at "
          f"0x{NODE_OFF:05x} (flash 0x{NODE_ADDR:08x})")
    print("Static checks  : mmcu.check_at32_image PASS; tune_at32.recovery_problems PASS")
    res = emulator_checks(image, stock)
    print(f"Emu stock AT00 : {res['stock_at00'].hex(' ')}")
    print(f"Emu AT 0xAA    : {res['at_aa_reports']} valid reports (first at {res['first_report_ms']} ms)")
    print(f"Emu custom AT00: {res['custom_at00'].hex(' ')}")
    print(f"Emu custom node: {res['custom_at00_node'].hex(' ')}")
    print(f"Emu MG 02/06/07: {res['mg02_06_07']}")
    print(f"Emu MG 01      : reset in {res['mg01_reset_ms']} ms, TAGM={res['mg01_tagm']!r}, app flash unchanged")
    print(f"nRF Q 0x22 map : saved r4=0x{res['q22_saved_r4']:08x}, saved LR=0x{res['q22_saved_lr']:08x}")
    print(f"Q 0x22 response: {res['q22_response'].hex(' ')}")
    f = res["q22_fields"]
    print("Q 0x22 stock-style fields decoded from custom node bytes:")
    print(f"  node_type=0x{f['node_type']:02x} product_id=0x{f['product_id']:04x} "
          f"node_id={f['node_id']} hw_ver={f['hw_ver']} fw_u16={f['fw_u16']} "
          f"(= {f['fw_u16'] >> 8}.{f['fw_u16'] & 0xff}; stock was 263/1/112)")
    print("  NOTE: exact required bytes overwrite stock node_id/version fields; "
          "AT32 MG 0x07 confirm check is hardcoded (0, 0x70) and still passes.")
    print("ALL OFFLINE CHECKS PASSED")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", nargs="?", choices=("build", "verify"), default="build")
    args = ap.parse_args()
    return cmd_build() if args.cmd == "build" else cmd_verify()


if __name__ == "__main__":
    raise SystemExit(main())
