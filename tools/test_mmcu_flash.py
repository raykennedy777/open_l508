#!/usr/bin/env python3
"""Offline unit tests for tools/mmcu_flash.py and tools/mmcu_offline.py.

Never opens BLE or touches hardware. Uses a simulated L508 nRF+AT32 MMCU
transport that reassembles every Q 0x26 chunk and verifies exact SHA-256,
1-based indexing, CRC-16/IBM, error aborts, Q 0x29 body[4] failure remap,
and --resume-bootloader recovery.
"""
from __future__ import annotations

import asyncio
import hashlib
import os
import struct
import sys
import tempfile

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_flash as mf
import mmcu_offline as mmcu


class MockL508Transport:
    def __init__(
        self,
        *,
        mtu: int = 247,
        battery: int = 85,
        fail_pkt: int | None = None,
        fail_q29_remap: bool = False,
    ):
        self._mtu = mtu
        self.battery = battery
        self.fail_pkt = fail_pkt
        self.fail_q29_remap = fail_q29_remap
        self.ops_seen: list[int] = []
        self.reassembled = bytearray()
        self.expected_total_packets: int | None = None
        self.expected_file_size: int | None = None
        self.last_pkt_idx = 0
        self.q27_crc: int | None = None

    @property
    def mtu_size(self) -> int:
        return self._mtu

    async def read_battery(self) -> int:
        return self.battery

    async def exchange_q(self, frame: bytes, expected_op: int, timeout: float) -> bytes:
        assert frame[0] == 0x51
        op = frame[1]
        assert op == expected_op
        ln = struct.unpack_from("<H", frame, 2)[0]
        assert len(frame) == 4 + ln
        assert len(frame) <= self._mtu - 3, f"frame {len(frame)} > MTU-3 ({self._mtu - 3})"
        body = frame[4:]
        self.ops_seen.append(op)

        if op == 0x22:
            # Exact live 17-byte Q 0x22 Node 1 response: product=320, node_id=263, hw=1, fw=0.112
            return bytes.fromhex("51220d0001030000014001070101007000")
        if op in (0x23, 0x24):
            assert body[:3] == mmcu.AT32_NODE
            return b"\x51" + bytes((op, 5, 0)) + mmcu.AT32_NODE + b"\x00\x00"
        if op == 0x25:
            assert body[:3] == mmcu.AT32_NODE and len(body) == 15
            self.expected_total_packets, self.expected_file_size = struct.unpack_from("<HI", body, 9)
            return b"\x51\x25\x04\x00" + mmcu.AT32_NODE + b"\x00"
        if op == 0x26:
            assert body[:3] == mmcu.AT32_NODE
            pkt_idx, chunk_len = struct.unpack_from("<HH", body, 3)
            chunk = body[7:]
            assert len(chunk) == chunk_len
            assert pkt_idx == self.last_pkt_idx + 1, f"expected 1-based sequential pkt {self.last_pkt_idx + 1}, got {pkt_idx}"
            self.last_pkt_idx = pkt_idx
            if self.fail_pkt is not None and pkt_idx == self.fail_pkt:
                return b"\x51\x26\x04\x00" + mmcu.AT32_NODE + b"\x01"
            self.reassembled.extend(chunk)
            return b"\x51\x26\x04\x00" + mmcu.AT32_NODE + b"\x00"
        if op == 0x27:
            assert body[:3] == mmcu.AT32_NODE and len(body) == 5
            self.q27_crc = struct.unpack_from("<H", body, 3)[0]
            assert self.last_pkt_idx == self.expected_total_packets
            assert len(self.reassembled) == self.expected_file_size
            return b"\x51\x27\x04\x00" + mmcu.AT32_NODE + b"\x00"
        if op == 0x28:
            assert body[:3] == mmcu.AT32_NODE
            return b"\x51\x28\x04\x00" + mmcu.AT32_NODE + b"\x00"
        if op == 0x29:
            assert body[:3] == mmcu.AT32_NODE and len(body) == 6
            if self.fail_q29_remap:
                # Simulates nRF 0x33ad2: status byte body[3]=0, confirm fail moved to body[4]=1
                return b"\x51\x29\x05\x00" + mmcu.AT32_NODE + b"\x00\x01"
            return b"\x51\x29\x05\x00" + mmcu.AT32_NODE + b"\x00\x00"
        raise AssertionError(f"unexpected op 0x{op:02x}")

    async def read_w08_snapshot(self) -> dict:
        return {"count": 0, "targets": [], "radar_git_hash": "ea64fb9"}


async def run_tests() -> None:
    plan, probs, _ = mf.build_plan(mmcu.STOCK_AT32, mtu=247)
    assert not probs, f"stock image failed safety checks: {probs}"
    assert plan.is_stock
    assert plan.chunk_size == 232
    assert plan.total_packets == 574

    # 1. Full happy-path stock 0.112 round-trip
    tr = MockL508Transport(mtu=247, battery=95)
    res = await mf.run_mmcu_flash(
        tr, plan, bl_settle_s=0.0, post_settle_s=0.0, quiet_progress=True
    )
    assert hashlib.sha256(tr.reassembled).hexdigest() == mmcu.STOCK_AT32_SHA256
    assert tr.q27_crc == 0x91AB
    assert tr.ops_seen[:4] == [0x22, 0x23, 0x24, 0x25]
    assert tr.ops_seen[-4:] == [0x27, 0x28, 0x29, 0x22]
    assert res["packets_sent"] == 574
    assert res["bytes_sent"] == mmcu.STOCK_AT32_SIZE

    # 2. --resume-bootloader skips Q 0x22 and Q 0x23
    tr_res = MockL508Transport(mtu=517, battery=80)
    plan_517, _, _ = mf.build_plan(mmcu.STOCK_AT32, mtu=517)
    assert plan_517.chunk_size == 240 and plan_517.total_packets == 555
    await mf.run_mmcu_flash(
        tr_res, plan_517, resume_bootloader=True, bl_settle_s=0.0, post_settle_s=0.0, quiet_progress=True
    )
    assert tr_res.ops_seen[:2] == [0x24, 0x25]
    assert hashlib.sha256(tr_res.reassembled).hexdigest() == mmcu.STOCK_AT32_SHA256

    # 3. Low battery guard aborts before any Q frame
    tr_low = MockL508Transport(mtu=247, battery=15)
    try:
        await mf.run_mmcu_flash(tr_low, plan, min_battery=30, bl_settle_s=0.0, post_settle_s=0.0)
        raise AssertionError("expected low battery error")
    except mf.MMCUError as e:
        assert "Battery too low" in str(e)
        assert tr_low.ops_seen == []

    # 4. Mid-transfer error aborts immediately with no retry
    tr_fail = MockL508Transport(mtu=247, battery=90, fail_pkt=10)
    try:
        await mf.run_mmcu_flash(tr_fail, plan, bl_settle_s=0.0, post_settle_s=0.0, quiet_progress=True)
        raise AssertionError("expected packet 10 error")
    except mf.MMCUError as e:
        assert "packet 10/574" in str(e)
        assert "--resume-bootloader" in str(e)
        assert tr_fail.last_pkt_idx == 10

    # 5. Q 0x29 nRF 0x33ad2 remapped error (body[3]=0, body[4]=1) is caught
    tr_q29 = MockL508Transport(mtu=247, battery=90, fail_q29_remap=True)
    try:
        await mf.run_mmcu_flash(tr_q29, plan, bl_settle_s=0.0, post_settle_s=0.0, quiet_progress=True)
        raise AssertionError("expected Q 0x29 confirm error")
    except mf.MMCUError as e:
        assert "body[4]=1" in str(e)

    # 6. Tuned AT32 binary from tune_at32.py passes safety invariants & flags non-stock
    with tempfile.TemporaryDirectory() as td:
        out_bin = os.path.join(td, "tuned.bin")
        import tune_at32
        ns = type("Args", (), dict(
            input=mmcu.STOCK_AT32,
            output=out_bin,
            allow_non_stock=False,
            sleep_ms=120,
            ttc_range=None,
            snr_tier1=18.0,
            snr_tier3=21.0,
            far_clutter=None,
            clutter_a=None,
            clutter_b=None,
        ))()
        tune_at32.patch_bin(ns)
        t_plan, t_probs, _ = mf.build_plan(out_bin, mtu=247)
        assert not t_probs, f"tuned image failed safety checks: {t_probs}"
        assert not t_plan.is_stock

        # 7. All code patches and a build tag: full round trip. The version frame does not change
        vars(ns).update(adaptive_idle=True, warmup_wfi=True, live_tune=True, fix_sticky_suppress=True, tag="moto-1")
        tune_at32.patch_bin(ns)
        a_plan, a_probs, a_info = mf.build_plan(out_bin, mtu=247)
        assert not a_probs and not a_plan.is_stock, a_probs
        assert any("moto-1" in line and "CUSTOM" in line for line in a_info), a_info
        assert (a_plan.fw_major, a_plan.fw_minor, a_plan.total_packets) == (0, 112, 574)
        tr_all = MockL508Transport(mtu=247, battery=95)
        await mf.run_mmcu_flash(tr_all, a_plan, bl_settle_s=0.0, post_settle_s=0.0, quiet_progress=True)
        assert bytes(tr_all.reassembled) == open(out_bin, "rb").read() and tr_all.q27_crc == a_plan.crc16

        # 8. A bad build tag, or a missing version prefix, stops the plan
        off = tune_at32.OFF_TAG
        for pos, raw in ((off, b"\0"), (off + 7, b"x"), (off, b"\x80"), (off - 3, b"x")):
            d = bytearray(open(mmcu.STOCK_AT32, "rb").read())
            d[pos:pos + 1] = raw
            with open(out_bin, "wb") as f:
                f.write(d)
            assert any("version string" in p for p in mf.build_plan(out_bin, mtu=247)[1]), (pos, raw)

    print("ALL 8 MMCU OFFLINE TESTS PASSED!")


if __name__ == "__main__":
    asyncio.run(run_tests())
