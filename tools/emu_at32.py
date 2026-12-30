#!/usr/bin/env python3
"""Offline whole-image emulator for the L508 AT32F403A radar application.

Runs the real 133,128-byte `.bin` from Reset_Handler in Unicorn (Cortex-M4F),
with functional models of the peripherals that the image uses: CRM, SysTick,
UART5, TMR8 + DMA1_Ch1 capture, DMA2_Ch5 copy, ADC2, FMC and SCB reset.
Synthetic beat-frequency echoes are put in the ADC DMA buffer. The stock FFT,
CFAR, tracker and AT 0xAA code then process them.

OFFLINE ONLY. This module never imports bleak and never opens a device.

Limits of the time model
------------------------
* CPU time is an ESTIMATE: a static Cortex-M4F cost per instruction, zero
  wait-state flash. It does not model NZW flash, bus contention or DMA stalls.
* Peripheral times (SysTick, TMR8 sample clock, UART byte time) are exact
  functions of the register values that the firmware writes.
* It models no analogue behaviour. It cannot show detection range or current.

Unicorn and capstone live in a separate environment:
  python3 -m venv .venv-emu && .venv-emu/bin/pip install unicorn==2.1.4 capstone==5.0.7

Examples:
  .venv-emu/bin/python tools/emu_at32.py                         # stock, empty road
  .venv-emu/bin/python tools/emu_at32.py image.bin --frames 20
  .venv-emu/bin/python tools/emu_at32.py --target 60:10 --exact
"""
from __future__ import annotations

import argparse
import json
import math
import os
import random
import struct
import sys

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu  # noqa: E402

try:
    from capstone import CS_ARCH_ARM, CS_MODE_MCLASS, CS_MODE_THUMB, Cs
    from unicorn import (UC_ARCH_ARM, UC_HOOK_BLOCK, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED,
                         UC_MODE_MCLASS, UC_MODE_THUMB, Uc)
    from unicorn import arm_const as A
except ImportError as exc:  # pragma: no cover
    raise SystemExit(f"{exc}. Use .venv-emu/bin/python (see the header of this file).")

BASE = 0x08005000
RET = 0x0807FF00              # erased flash; return address for emulated exceptions
SYSTICK_H, DMA1C1_H, DMA2C3_H, UART5_H = 0x08009B1C, 0x08008638, 0x08008774, 0x08009DBC
UART5, TMR8, DMA1, DMA2 = 0x40005000, 0x40013400, 0x40020000, 0x40020400
CRM, FMC, GPIOB = 0x40021000, 0x40022000, 0x40010C00
CLK = 240_000_000
DSP_ENTRY, FRAME_ENTRY = 0x0800EEE4, 0x0800DCB0
DSP_CYCLES = 12_100_000        # fast mode: 50.4 ms, from the exact mode with the cost model below
RANGE_BIN_M, VEL_BIN_MPS = 2.4, 0.49   # constants at 0x08007e5c / 0x08007e68

_REGS = [getattr(A, f"UC_ARM_REG_R{i}") for i in range(13)] + [
    A.UC_ARM_REG_SP, A.UC_ARM_REG_LR, A.UC_ARM_REG_PC, A.UC_ARM_REG_XPSR, A.UC_ARM_REG_FPSCR,
] + [getattr(A, f"UC_ARM_REG_D{i}") for i in range(16)]


def mg_frame(cmd: int, payload: bytes = b"") -> bytes:
    body = b"MG" + bytes((cmd, 7 + len(payload))) + payload
    return body + bytes((sum(body) & 0xFF,)) + b"\r\n"


def w23_frame(payload: bytes) -> bytes:
    """MG 0xAE as nRF 0.116 sends it for `W 0x23` + payload.

    0x0002e522 passes the start of the raw BLE frame, not the start of its payload. So the AT32
    receives `57 23`, then the first 238 payload bytes.
    """
    return mg_frame(0xAE, (b"\x57\x23" + payload)[:240].ljust(240, b"\0"))


class AT32Emu:
    def __init__(self, image: bytes, seed: int = 1, noise: float = 3.0, exact: bool = False):
        self.image = image
        self.rng = random.Random(seed)
        self.noise = noise
        self.exact = exact             # exact: cost every block. fast: skip polls, fixed DSP time
        self.polled = False
        self.dsp_pending = False
        # Each target: (range_m at t0, closing m/s, ADC amplitude, t0_ms, t_end_ms).
        # The amplitude is a number, or a function of the current range in metres.
        self.targets: list[tuple] = []
        self.now = 0.0                 # reference cycles at 240 MHz
        self.awake = 0.0               # cycles spent executing
        self.asleep = 0.0              # cycles spent in WFI
        self.awake_by_div: dict[int, float] = {}
        self.asleep_by_div: dict[int, float] = {}
        self.events: list[tuple[float, object]] = []
        self.next_t = math.inf
        self.tick = None
        self.tick_gen = 0
        self.pending_irqs: list[int] = []
        self.tx = bytearray()
        self.tx_busy_until = 0.0
        self.frames: list[dict] = []   # decoded AT frames with time stamps
        self.gpio: list[tuple[float, str, int]] = []
        self.crm_events: list[dict] = []
        self.tx_pclk1: list[tuple[float, int, float, int]] = []
        self.rx_pclk1: list[tuple[float, int, float, int]] = []
        self.clock_violations: list[str] = []
        self.rx: list[tuple[float, int]] = []
        self.rx_dr = 0
        self.rx_full = False
        self.reset_requested = False
        self.wfi_count: dict[int, int] = {}
        self.chirp = 0
        self.fault = None
        self.marks: dict[int, list[float]] = {}
        self.cost: dict[tuple[int, int], int] = {}
        self.md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        self.dma2_sts = 0
        self.dma1_sts = 0
        self.in_isr = False
        self.last_block = 0
        self._boot()

    # ---- set-up -------------------------------------------------------------
    def _boot(self) -> None:
        uc = self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc.ctl_set_cpu_model(A.UC_CPU_ARM_CORTEX_M4)
        uc.mem_map(0x08000000, 0x100000)
        uc.mem_write(0x08000000, b"\xff" * 0x100000)
        uc.mem_write(BASE, self.image)
        # Reset_Handler reloads SP from the bootloader vector at 0x08000000 (not in our possession).
        uc.mem_write(0x08000000, struct.pack("<I", 0x20001000))
        uc.mem_map(0x20000000, 0x38000)
        # Undefined RAM after power-up: use a non-zero pattern, not friendly zeros.
        uc.mem_write(0x20000000, b"\xa5\x5a\xc3\x3c" * (0x38000 // 4))
        # MMIO callbacks, not UC_HOOK_MEM_*: in Unicorn 2.1.4 a memory hook that fires inside
        # an IT block leaves stale IT state and later instructions are silently skipped.
        self.io = {0x40000000: bytearray(0x30000), 0xE000E000: bytearray(0x1000)}
        for base, mem in self.io.items():
            uc.mmio_map(base, len(mem), self._mmio_read, base, self._mmio_write, base)
        uc.mem_map(0x1FFFF000, 0x1000)
        uc.mem_write(0x1FFFF810, struct.pack("<H", 0x01FE))
        self.block_hook = uc.hook_add(UC_HOOK_BLOCK, self._on_block)
        if not self.exact:
            uc.hook_add(UC_HOOK_CODE, self._on_dsp, begin=DSP_ENTRY, end=DSP_ENTRY)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self._on_unmapped)
        # WFI/WFE become NOPs in emulated flash. The hook moves virtual time to the next event.
        # This keeps IT state correct: the stock code uses `itt eq; wfieq; bxeq lr`.
        for off in range(0, len(self.image) - 1, 2):
            op = self.image[off:off + 2]
            if op in (b"\x30\xbf", b"\x20\xbf"):
                uc.mem_write(BASE + off, b"\x00\xbf")
                uc.hook_add(UC_HOOK_CODE, self._on_wfi, begin=BASE + off, end=BASE + off)
            elif op == b"\x62\xb6" and off + 2 < len(self.image):  # cpsie i: deliver pending IRQs right after
                uc.hook_add(UC_HOOK_CODE, self._on_after_cpsie, begin=BASE + off + 2, end=BASE + off + 2)
        sp, pc = struct.unpack_from("<II", self.image, 0)
        uc.reg_write(A.UC_ARM_REG_SP, sp)
        self.pc = pc | 1

    def hclk_div(self) -> int:
        d = (self.u32(CRM + 4) >> 4) & 0xF
        return 1 if d < 8 else (2, 4, 8, 16, 64, 128, 256, 512)[d - 8]

    def pclk1(self) -> float:
        cfg = self.u32(CRM + 4)
        if (cfg & 0x3) != 0x2:
            return CLK / 2
        d = (cfg >> 8) & 7
        return CLK / self.hclk_div() / (1 if d < 4 else 2 << (d - 4))

    def _tick_len(self) -> float:
        return ((self.u32(0xE000E014) & 0xFFFFFF) + 1) * self.hclk_div()

    def _mmio_read(self, uc, off, size, base):
        if base == 0x40000000:
            self._on_read(base + (off & ~3))
        return int.from_bytes(self.io[base][off:off + size], "little")

    def _mmio_write(self, uc, off, size, value, base):
        value &= (1 << (8 * size)) - 1
        old = int.from_bytes(self.io[base][off:off + size], "little")
        self.io[base][off:off + size] = value.to_bytes(size, "little")
        if base == 0x40000000:
            self._on_write(uc, base + off, value, old)
        else:
            self._on_ppb(uc, base + off, value)

    def _io(self, addr: int):
        for base, mem in self.io.items():
            if base <= addr < base + len(mem):
                return mem, addr - base
        return None, 0

    def u32(self, addr: int) -> int:
        mem, off = self._io(addr)
        if mem is not None:
            return struct.unpack_from("<I", mem, off)[0]
        return struct.unpack("<I", self.uc.mem_read(addr, 4))[0]

    def u16(self, addr: int) -> int:
        return struct.unpack("<H", self.uc.mem_read(addr, 2))[0]

    def f32(self, addr: int) -> float:
        return struct.unpack("<f", self.uc.mem_read(addr, 4))[0]

    def w32(self, addr: int, val: int) -> None:
        mem, off = self._io(addr)
        if mem is not None:
            struct.pack_into("<I", mem, off, val & 0xFFFFFFFF)
            return
        self.uc.mem_write(addr, struct.pack("<I", val & 0xFFFFFFFF))

    # ---- static Cortex-M4F cost model ----------------------------------------
    def _block_cost(self, addr: int, size: int) -> int:
        code = bytes(self.uc.mem_read(addr, size))
        total = 0
        for ins in self.md.disasm(code, addr):
            m = ins.mnemonic
            if m.startswith(("vdiv", "vsqrt")):
                total += 14
            elif m.startswith(("vmla", "vmls", "vfma", "vfms", "vnml")):
                total += 3
            elif m.startswith(("udiv", "sdiv")):
                total += 7
            elif m.startswith(("ldm", "stm", "push", "pop", "vldm", "vstm", "vpush", "vpop")):
                total += 1 + max(1, ins.op_str.count(",") + 1)
            elif m.startswith(("ldrd", "strd")):
                total += 3
            elif m.startswith(("ldr", "str", "vldr", "vstr")):
                total += 2
            elif m.startswith(("b", "tbb", "tbh")) and not m.startswith(("bic", "bfc", "bfi")):
                total += 3
            else:
                total += 1
        return max(1, total)

    # ---- hooks ---------------------------------------------------------------
    def _on_block(self, uc, addr, size, _):
        key = (addr, size)
        c = self.cost.get(key)
        if c is None:
            c = self.cost[key] = self._block_cost(addr, size)
        div = self.hclk_div()
        c *= div
        self.now += c
        self.awake += c
        self.awake_by_div[div] = self.awake_by_div.get(div, 0.0) + c
        self.last_block = addr
        if addr in self.marks:
            self.marks[addr].append(self.now)
        if addr == FRAME_ENTRY and not self.exact:
            # States 2, 3 and 5 only poll. Nothing can change before the next event, so skip to it.
            if self.polled and uc.mem_read(0x2000002C, 1)[0] in (2, 3, 5) \
                    and self.next_t > self.now and self.u16(0x20000832) == 0:
                dt = self.next_t - self.now
                self.awake += dt
                self.awake_by_div[div] = self.awake_by_div.get(div, 0.0) + dt
                self.now = self.next_t
            self.polled = True
        if not self.in_isr and (
            self.now >= self.next_t
            or (self.pending_irqs and not (uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1))
        ):
            uc.emu_stop()

    def _on_after_cpsie(self, uc, addr, size, _):
        if not self.in_isr and self.pending_irqs and not (uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1):
            uc.emu_stop()

    def _on_dsp(self, uc, addr, size, _):
        if not self.dsp_pending:
            self.dsp_pending = True
            uc.emu_stop()

    def _run_dsp(self) -> None:
        """Run one DSP call at full speed (real code, no block hook) and charge DSP_CYCLES."""
        ret = self.uc.reg_read(A.UC_ARM_REG_LR) & ~1
        self.uc.hook_del(self.block_hook)
        self.uc.emu_start(self.pc | 1, ret)
        self.pc = self.uc.reg_read(A.UC_ARM_REG_PC)
        self.block_hook = self.uc.hook_add(UC_HOOK_BLOCK, self._on_block)
        self.dsp_pending = False
        div = self.hclk_div()
        dt = DSP_CYCLES * div
        self.now += dt
        self.awake += dt
        self.awake_by_div[div] = self.awake_by_div.get(div, 0.0) + dt

    def _on_wfi(self, uc, addr, size, _):
        self.wfi_count[addr] = self.wfi_count.get(addr, 0) + 1
        if self.pending_irqs and not (uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1):
            uc.emu_stop()
            return
        if self.next_t > self.now:
            dt = self.next_t - self.now
            div = self.hclk_div()
            self.asleep += dt
            self.asleep_by_div[div] = self.asleep_by_div.get(div, 0.0) + dt
            self.now = self.next_t

    def _on_unmapped(self, uc, access, addr, size, value, _):
        self.fault = f"unmapped access {addr:#x} in block {self.last_block:#x}"
        return False

    def _on_read(self, addr):
        if addr == CRM:
            v = self.u32(CRM) | 2
            v = v | (1 << 25) if v & (1 << 24) else v & ~(1 << 25)
            self.w32(CRM, v)
        elif addr == CRM + 4:
            v = self.u32(CRM + 4)
            self.w32(CRM + 4, (v & ~0xC) | ((v & 3) << 2))
        elif addr in (UART5, 0x40004C00):
            if self.now < self.tx_busy_until:   # polled TX: jump to end of byte, CPU stays awake
                self.awake += self.tx_busy_until - self.now
                self.now = self.tx_busy_until
            self.w32(addr, 0xC0 | (0x20 if self.rx_full and addr == UART5 else 0))
        elif addr == UART5 + 4:
            self.w32(addr, self.rx_dr)
            self.rx_full = False
        elif addr == DMA1:
            self.w32(addr, self.dma1_sts)
        elif addr == DMA2:
            self.w32(addr, self.dma2_sts)
        elif addr in (0x40012400, 0x40012800):
            self.w32(addr, 0x1F)
        elif addr in (0x4001244C, 0x4001284C):
            self.w32(addr, 2000)
        elif addr == FMC + 0xC:
            self.w32(addr, 0)

    def _on_write(self, uc, addr, value, old=0):
        if addr == CRM + 4:
            if (old & 0x3) == 0x2 and (value & 0x3) == 0x2:
                od = (old >> 4) & 0xF
                old_div = 1 if od < 8 else (2, 4, 8, 16, 64, 128, 256, 512)[od - 8]
                new_div = self.hclk_div()
                if new_div != old_div:
                    pclk1 = self.pclk1()
                    odt = self.u32(GPIOB + 0x0C)
                    pb4, pb5 = int(bool(odt & 0x10)), int(bool(odt & 0x20))
                    misc3 = self.u32(CRM + 0x54)
                    primask = uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1
                    t_ms = self.now / CLK * 1e3
                    self.crm_events.append({
                        "t_ms": t_ms, "old": old, "new": value,
                        "old_div": old_div, "new_div": new_div,
                        "pclk1": pclk1, "pb4": pb4, "pb5": pb5,
                        "misc3": misc3, "primask": primask,
                    })
                    if new_div > 1 and (pb4 or pb5):
                        self.clock_violations.append(f"AHB/{new_div} entered with PB4={pb4} PB5={pb5} at {t_ms:.2f} ms")
                    if new_div < old_div and new_div == 1 and (misc3 & 0x30) != 0x30:
                        self.clock_violations.append(f"HCLK step-up without CRM_MISC3 auto-step at {t_ms:.2f} ms")
                    if primask == 0:
                        self.clock_violations.append(f"AHBDIV change {old_div}->{new_div} with PRIMASK=0 at {t_ms:.2f} ms")
                    if abs(pclk1 - 120_000_000.0) > 1.0:
                        self.clock_violations.append(f"PCLK1={pclk1:.0f} Hz after CRM_CFG={value:#x} at {t_ms:.2f} ms")
        elif addr == UART5 + 4:
            brr = self.u32(UART5 + 8) & 0xFFFF
            pclk1 = self.pclk1()
            self.tx_pclk1.append((self.now / CLK * 1e3, value & 0xFF, pclk1, self.hclk_div()))
            if abs(pclk1 - 120_000_000.0) > 1.0:
                self.clock_violations.append(f"UART5 TX at PCLK1={pclk1:.0f} Hz")
            self.tx_busy_until = self.now + (brr / pclk1) * 10 * CLK
            self._tx_byte(value & 0xFF)
        elif addr == TMR8:
            if value & 1:
                div = (self.u32(TMR8 + 0x28) & 0xFFFF) + 1
                arr = (self.u32(TMR8 + 0x2C) & 0xFFFF) + 1
                n = self.u32(0x4002000C) & 0xFFFF
                self._schedule(self.now + div * arr * n, "capture")
        elif addr == DMA1 + 4:
            self.dma1_sts &= ~value
        elif addr == DMA2 + 4:
            self.dma2_sts &= ~value
        elif addr == 0x40020458 and value & 1:   # DMA2_Ch5 memory-to-memory
            n, a, b = self.u32(0x4002045C), self.u32(0x40020460), self.u32(0x40020464)
            src, dst = (b, a) if value & 0x10 else (a, b)
            uc.mem_write(dst, bytes(uc.mem_read(src, n)))
            dt = 5 * n * self.hclk_div()         # ~5 bus cycles per byte beat
            self.now += dt
            self.awake += dt
            self.dma2_sts |= 1 << 17
        elif addr == GPIOB + 0x10 or addr == GPIOB + 0x14:
            level = 1 if addr == GPIOB + 0x10 else 0
            odt = self.u32(GPIOB + 0x0C)
            if addr == GPIOB + 0x10:
                odt = (odt | (value & 0xFFFF)) & ~((value >> 16) & 0xFFFF)
            else:
                odt &= ~(value & 0xFFFF)
            self.w32(GPIOB + 0x0C, odt)
            for bit, name in ((0x10, "PB4"), (0x20, "PB5")):
                if value & bit:
                    self.gpio.append((self.now, name, level))
                    if level and self.hclk_div() > 1:
                        self.clock_violations.append(f"{name}=1 while AHB/{self.hclk_div()}")
        elif addr == FMC + 0x10 and value & 0x40 and value & 2:
            page = self.u32(FMC + 0x14) & ~0x7FF
            uc.mem_write(page, b"\xff" * 0x800)

    def _cancel_ticks(self) -> None:
        self.events = [e for e in self.events if not (isinstance(e[1], tuple) and e[1][0] == "tick")]
        self.next_t = min((e[0] for e in self.events), default=math.inf)

    def _on_ppb(self, uc, addr, value):
        if addr == 0xE000E010:
            self.tick_gen += 1
            self._cancel_ticks()
            if value & 1:
                self.tick = self._tick_len()
                self._schedule(self.now + self.tick, ("tick", self.tick_gen))
        elif addr == 0xE000E018 and self.u32(0xE000E010) & 1:
            self.tick_gen += 1
            self._cancel_ticks()
            self.tick = self._tick_len()
            self._schedule(self.now + self.tick, ("tick", self.tick_gen))
        elif addr == 0xE000ED0C and value >> 16 == 0x5FA and value & 4:
            self.reset_requested = True
            uc.emu_stop()

    # ---- UART helpers --------------------------------------------------------
    def _tx_byte(self, b: int) -> None:
        self.tx.append(b)
        while len(self.tx) >= 4:
            if self.tx[:2] != b"AT":
                del self.tx[0]
                continue
            n = self.tx[3]
            if len(self.tx) < n:
                return
            f = bytes(self.tx[:n])
            del self.tx[:n]
            rec = {"t_ms": self.now / CLK * 1e3, "type": f[2], "raw": f,
                   "ok": f[-2:] == b"\r\n" and f[-3] == sum(f[:-3]) & 0xFF}
            if f[2] == 0xAA:
                cnt = struct.unpack_from("<I", f, 9)[0]
                rec["targets"] = [struct.unpack_from("<ff", f, 13 + 8 * i) for i in range(min(cnt, 8))]
            self.frames.append(rec)

    def send(self, data: bytes, at_ms: float | None = None) -> None:
        """Queue UART5 RX bytes at 115200 baud."""
        t = self.now if at_ms is None else at_ms / 1e3 * CLK
        for b in data:
            t += 10 / 115200 * CLK
            self.rx.append((t, b))
            self._schedule(t, "rx")

    # ---- events --------------------------------------------------------------
    def _schedule(self, t: float, kind: str) -> None:
        self.events.append((t, kind))
        self.next_t = min(self.next_t, t)

    def _isr(self, handler: int) -> None:
        uc = self.uc
        saved = [uc.reg_read(r) for r in _REGS]
        sp = (uc.reg_read(A.UC_ARM_REG_SP) - 0x68) & ~7
        uc.reg_write(A.UC_ARM_REG_SP, sp)
        uc.reg_write(A.UC_ARM_REG_LR, RET | 1)
        self.in_isr = True
        dt = 24 * self.hclk_div()
        self.now += dt
        self.awake += dt
        uc.emu_start(handler | 1, RET)
        self.in_isr = False
        for r, v in zip(_REGS, saved):
            uc.reg_write(r, v)

    def _deliver_pending(self) -> None:
        while self.pending_irqs and not self.reset_requested and not (self.uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1):
            handler = self.pending_irqs.pop(0)
            self._isr(handler)

    def _service(self) -> None:
        due = sorted((e for e in self.events if e[0] <= self.now), key=lambda e: e[0])
        self.events = [e for e in self.events if e[0] > self.now]
        for t, kind in due:
            if isinstance(kind, tuple) and kind[0] == "tick":
                if kind[1] != self.tick_gen:
                    continue
                self.tick = self._tick_len()
                self._schedule(t + self.tick, kind)
                if SYSTICK_H not in self.pending_irqs:
                    self.pending_irqs.append(SYSTICK_H)
            elif kind == "rx":
                self.rx_dr = self.rx.pop(0)[1]
                self.rx_full = True
                pclk1 = self.pclk1()
                self.rx_pclk1.append((t / CLK * 1e3, self.rx_dr, pclk1, self.hclk_div()))
                if abs(pclk1 - 120_000_000.0) > 1.0:
                    self.clock_violations.append(f"UART5 RX at PCLK1={pclk1:.0f} Hz")
                if self.u32(UART5 + 0xC) & 0x20:
                    self.pending_irqs.append(UART5_H)
            elif kind == "capture":
                self._fill_adc()
                self.dma2_sts |= 1 << 9
                self.pending_irqs.append(DMA2C3_H)
                self.dma1_sts |= 1 << 1
                self.pending_irqs.append(DMA1C1_H)
            self._deliver_pending()
        self.next_t = min((e[0] for e in self.events), default=math.inf)

    def _fill_adc(self) -> None:
        n, dst = self.u32(0x4002000C) & 0xFFFF, self.u32(0x40020014)
        k = self.chirp % 128
        self.chirp += 1
        g = self.rng.gauss
        t_ms = self.now / CLK * 1e3
        echoes = []
        for r0, v, amp, t0, t1 in self.targets:
            if t0 <= t_ms < t1:
                rng = r0 - v * (t_ms - t0) / 1e3
                echoes.append((amp(rng) if callable(amp) else amp, rng / RANGE_BIN_M / 128, -v / VEL_BIN_MPS / 128))
        out = []
        for i in range(n):
            s = 2048.0 + g(0, self.noise)
            for amp, fr, fd in echoes:
                s += amp * math.cos(2 * math.pi * (fr * (i - 34) + fd * k))
            out.append(max(0, min(4095, int(round(s)))))
        self.uc.mem_write(dst, struct.pack(f"<{n}H", *out))

    # ---- run loop ------------------------------------------------------------
    def run(self, ms: float | None = None, until=None) -> None:
        end = math.inf if ms is None else self.now + ms / 1e3 * CLK
        while self.now < end and not self.reset_requested:
            if until and until(self):
                return
            if self.now >= self.next_t:
                self.polled = False
                self._service()
            elif self.pending_irqs:
                self._deliver_pending()
            if self.reset_requested:
                return
            if self.dsp_pending:
                self._run_dsp()
                continue
            self.uc.emu_start(self.pc | 1, RET)
            self.pc = self.uc.reg_read(A.UC_ARM_REG_PC)
            if self.fault:
                raise RuntimeError(self.fault)

    def reports(self) -> list[dict]:
        return [f for f in self.frames if f["type"] == 0xAA]

    def rf_on_ms(self, pin: str, t0: float, t1: float) -> float:
        total, on = 0.0, None
        for t, name, lvl in self.gpio:
            if name != pin:
                continue
            if lvl and on is None:
                on = t
            elif not lvl and on is not None:
                total += max(0.0, min(t, t1) - max(on, t0))
                on = None
        if on is not None:
            total += max(0.0, t1 - max(on, t0))
        return total / CLK * 1e3


def measure(image: bytes, frames: int = 8, skip: int = 3, targets=(), **kw) -> dict:
    """Steady-state per-frame budget over `frames` reports after `skip` reports."""
    e = AT32Emu(image, **kw)
    e.targets = list(targets)
    e.run(until=lambda x: len(x.reports()) >= skip)
    t0, a0, s0, r0 = e.now, e.awake, e.asleep, len(e.reports())
    s2_0 = e.asleep_by_div.get(2, 0.0)
    e.run(until=lambda x: len(x.reports()) >= r0 + frames)
    n = len(e.reports()) - r0
    span = (e.now - t0) / CLK * 1e3
    return {
        "frames": n,
        "period_ms": round(span / n, 2),
        "hz": round(1000 * n / span, 2),
        "pb5_ms": round(e.rf_on_ms("PB5", t0, e.now) / n, 2),
        "pb4_ms": round(e.rf_on_ms("PB4", t0, e.now) / n, 2),
        "cpu_awake_ms": round((e.awake - a0) / CLK * 1e3 / n, 2),
        "cpu_wfi_ms": round((e.asleep - s0) / CLK * 1e3 / n, 2),
        "cpu_wfi_ahb2_ms": round((e.asleep_by_div.get(2, 0.0) - s2_0) / CLK * 1e3 / n, 2),
        "frames_ok": all(f["ok"] for f in e.frames),
    }


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("image", nargs="?", default=mmcu.STOCK_AT32)
    ap.add_argument("--frames", type=int, default=8)
    ap.add_argument("--skip", type=int, default=3)
    ap.add_argument("--target", action="append", default=[], help="start_range_m:closing_mps[:adc_amplitude]")
    ap.add_argument("--exact", action="store_true", help="cost every instruction block (~1 s per frame)")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    tg = []
    for t in args.target:
        p = [float(x) for x in t.split(":")]
        tg.append((p[0], p[1], p[2] if len(p) > 2 else 40.0, 0.0, math.inf))
    res = measure(open(args.image, "rb").read(), args.frames, args.skip, tg, exact=args.exact)
    if args.json:
        print(json.dumps(res, indent=2))
    else:
        for k, v in res.items():
            print(f"  {k:14s}: {v}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
