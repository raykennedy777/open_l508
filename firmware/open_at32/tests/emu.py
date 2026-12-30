"""Unicorn model of the L508 AT32F403A for any application image at 0x08005000.

It starts each interrupt through the vector table of the image (VTOR) and obeys the NVIC enable
bits, the priorities and PRIMASK. So it runs the stock image and the open image in the same way.
OFFLINE ONLY: no BLE and no device access.

CPU time is an ESTIMATE from a static cost per instruction with zero wait states. Peripheral time
(SysTick, TMR8, UART) comes from the register values that the firmware writes.
"""
import math
import random
import struct

from capstone import CS_ARCH_ARM, CS_MODE_MCLASS, CS_MODE_THUMB, Cs
from unicorn import (UC_ARCH_ARM, UC_HOOK_BLOCK, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED, UC_MODE_MCLASS,
                     UC_MODE_THUMB, Uc, UcError)
from unicorn import arm_const as A

BASE, RET = 0x08005000, 0x0807FF00
UART5, TMR8, DMA1, DMA2 = 0x40005000, 0x40013400, 0x40020000, 0x40020400
CRM, FMC, GPIOB, TAGM = 0x40021000, 0x40022000, 0x40010C00, 0x08004800
CLK = 240e6                      # cycles of virtual time per second
SYSTICK, IRQ_DMA1C1, IRQ_UART5, IRQ_DMA2C3 = -1, 11, 53, 58
RANGE_BIN_M, VEL_BIN = 2.4, 0.49
STOCK_CHIRP_S = 99.59e-6

_REGS = [getattr(A, f"UC_ARM_REG_R{i}") for i in range(13)] + [
    A.UC_ARM_REG_SP, A.UC_ARM_REG_LR, A.UC_ARM_REG_PC, A.UC_ARM_REG_XPSR, A.UC_ARM_REG_FPSCR,
] + [getattr(A, f"UC_ARM_REG_D{i}") for i in range(16)]


def mg_frame(cmd, payload=b""):
    body = b"MG" + bytes((cmd, 7 + len(payload))) + payload
    return body + bytes((sum(body) & 0xFF,)) + b"\r\n"


class Emu:
    def __init__(self, image, seed=1, noise=3.0, wfi=None, dsp=None, dsp_cycles=0, chirp_phys=False,
                 cpu_div_track=False):
        """wfi: addresses of WFI instructions (default: each 0xBF30). dsp: entry address of the
        signal processing; with it, that function runs at full speed for a cost of dsp_cycles.
        chirp_phys: Doppler phase from the true chirp start times, not from the chirp number."""
        self.image, self.rng, self.noise = image, random.Random(seed), noise
        self.dsp, self.dsp_cycles, self.chirp_phys = dsp, dsp_cycles, chirp_phys
        self.dsp_pending = False
        self.targets = []                # (range_m at t0, closing m/s, ADC amplitude, t0_ms, t_end_ms)
        self.adc2 = lambda now_ms: 1713  # temperature signal, 1.38 V
        self.now = self.awake = self.asleep = 0.0
        self.events, self.next_t = [], math.inf
        self.log = None                  # list: each peripheral write (time, address, size, value)
        self.tx, self.frames, self.gpio, self.chirps = bytearray(), [], [], []
        self.tx_busy = 0.0
        self.rx, self.rx_dr, self.rx_full, self.rx_over, self.overruns = [], 0, False, 0, 0
        self.reset_requested, self.reset_t = False, 0.0
        self.pending, self.level = set(), [256]
        self.fault = None                # address of an unmapped access
        self.trap_faults = False         # True: a fault starts the HardFault vector, as on the chip
        self.capture_dead = self.flash_dead = self.pll_dead = False
        self.stack = []                  # PC values that the active interrupts stopped
        self.reset_stack, self.reset_level = [], []
        self.fmc_busy, self.fmc_errors = 0.0, []
        self.snap_at, self.snaps = set(), {}   # chirp numbers for a copy of all peripheral registers
        self.tick_gen = 0
        self.cost = {}
        self.chirp_k = 0
        self.dma1 = self.dma2 = 0
        self.md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        self.min_sp = 0xFFFFFFFF
        self.adc_offset = 2048.0
        self._boot(wfi)

    def _boot(self, wfi):
        uc = self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc.ctl_set_cpu_model(A.UC_CPU_ARM_CORTEX_M4)
        uc.mem_map(0x08000000, 0x100000)
        uc.mem_write(0x08000000, b"\xff" * 0x100000)
        uc.mem_write(BASE, self.image)
        uc.mem_write(0x08000000, struct.pack("<I", 0x20001000))
        uc.mem_map(0x20000000, 0x38000)
        uc.mem_write(0x20000000, b"\xa5\x5a\xc3\x3c" * (0x38000 // 4))   # RAM is not zero at power-up
        # MMIO callbacks, not memory hooks: a hook inside an IT block breaks the IT state (2.1.4).
        self.io = {0x40000000: bytearray(0x30000), 0xE000E000: bytearray(0x1000)}
        for base, mem in self.io.items():
            uc.mmio_map(base, len(mem), self._rd, base, self._wr, base)
        self.w32(CRM + 0x14, 0x14)       # reset values that the code can see
        self.w32(CRM, 0x83)
        self.w32(FMC + 0x10, 0x80)
        self.w32(FMC + 0x50, 0x80)
        for port in range(0x40010800, 0x40012000, 0x400):
            self.w32(port, 0x44444444)
            self.w32(port + 4, 0x44444444)
        uc.mem_map(0x1FFFF000, 0x1000)
        uc.mem_write(0x1FFFF810, struct.pack("<H", 0x01FE))
        self.hook = uc.hook_add(UC_HOOK_BLOCK, self._block)
        if self.dsp:
            uc.hook_add(UC_HOOK_CODE, self._dsp_hook, begin=self.dsp, end=self.dsp)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self._unmapped)
        if wfi is None:
            wfi = [BASE + o for o in range(0, len(self.image) - 1, 2) if self.image[o:o + 2] == b"\x30\xbf"]
        for a in wfi:                    # WFI becomes NOP; the hook moves the time to the next event
            uc.mem_write(a, b"\x00\xbf")
            uc.hook_add(UC_HOOK_CODE, self._wfi, begin=a, end=a)
        sp, pc = struct.unpack_from("<II", self.image, 0)
        uc.reg_write(A.UC_ARM_REG_SP, sp)
        self.pc = pc | 1

    # ---- memory helpers
    def _mem(self, a):
        for b, m in self.io.items():
            if b <= a < b + len(m):
                return m, a - b
        return None, 0

    def u32(self, a):
        m, o = self._mem(a)
        return struct.unpack_from("<I", m, o)[0] if m is not None else struct.unpack("<I", self.uc.mem_read(a, 4))[0]

    def w32(self, a, v):
        m, o = self._mem(a)
        if m is not None:
            struct.pack_into("<I", m, o, v & 0xFFFFFFFF)
        else:
            self.uc.mem_write(a, struct.pack("<I", v & 0xFFFFFFFF))

    def ms(self):
        return self.now / CLK * 1e3

    # ---- clock tree
    def hclk_div(self):
        d = self.u32(CRM + 4) >> 4 & 0xF
        return 1 if d < 8 else (2, 4, 8, 16, 64, 128, 256, 512)[d - 8]

    def pclk1(self):
        d = self.u32(CRM + 4) >> 8 & 7
        return CLK / self.hclk_div() / (1 if d < 4 else 2 << (d - 4))

    # ---- hooks
    def _block_cost(self, a, size):
        n = 0
        for i in self.md.disasm(bytes(self.uc.mem_read(a, size)), a):
            m = i.mnemonic
            if m.startswith(("vdiv", "vsqrt")): n += 14
            elif m.startswith(("vmla", "vmls", "vfma", "vfms", "vnml", "vfnm")): n += 3
            elif m.startswith(("udiv", "sdiv")): n += 7
            elif m.startswith(("ldm", "stm", "push", "pop", "vldm", "vstm", "vpush", "vpop")):
                n += 2 + i.op_str.count(",")
            elif m.startswith(("ldrd", "strd")): n += 3
            elif m.startswith(("ldr", "str", "vldr", "vstr")): n += 2
            elif m.startswith(("b", "tbb", "tbh", "cbz", "cbnz")) and not m.startswith(("bic", "bfc", "bfi")): n += 3
            else: n += 1
        return max(1, n)

    def _block(self, uc, a, size, _):
        c = self.cost.get((a, size))
        if c is None:
            c = self.cost[(a, size)] = self._block_cost(a, size)
        c *= self.hclk_div()
        self.now += c
        self.awake += c
        self.last = a
        if self.now >= self.next_t:
            uc.emu_stop()

    def _dsp_hook(self, uc, a, size, _):
        if not self.dsp_pending:
            self.dsp_pending = True
            uc.emu_stop()

    def _wfi(self, uc, a, size, _):
        if self.next_t > self.now:
            self.asleep += self.next_t - self.now
            self.now = self.next_t

    def _unmapped(self, uc, access, a, size, value, _):
        self.fault = a
        return False

    # ---- peripheral reads
    def _rd(self, uc, off, size, base):
        a = base + (off & ~3)
        if a == 0xE000E018 and self.u32(0xE000E010) & 1:
            load = self.u32(0xE000E014) & 0xFFFFFF
            self.w32(a, load - int((self.now - self.tick_t) / self.hclk_div()) % (load + 1))
        elif a == CRM:
            v = self.u32(CRM) | 2
            self.w32(a, v | 1 << 25 if v & 1 << 24 and not self.pll_dead else v & ~(1 << 25))
        elif a == CRM + 4:
            v = self.u32(a)
            self.w32(a, v & ~0xC | (v & 3) << 2)
        elif a in (UART5, 0x40004C00):
            if self.now < self.tx_busy:  # polled transmit: go to its end or to the next event
                t = max(self.now, min(self.tx_busy, self.next_t))
                self.awake += t - self.now
                self.now = t
            self.w32(a, (0xC0 if self.now >= self.tx_busy else 0) | (0x20 if self.rx_full and a == UART5 else 0) | (8 if self.rx_over else 0))
        elif a == UART5 + 4:
            self.w32(a, self.rx_dr)
            self.rx_full, self.rx_over = False, 0
        elif a == DMA1: self.w32(a, self.dma1)
        elif a == DMA2: self.w32(a, self.dma2)
        elif a in (0x40012400, 0x40012800): self.w32(a, 0x1F)
        elif a == 0x4001284C: self.w32(a, self.adc2(self.ms()))
        elif a == FMC + 0xC:
            self.w32(a, int(self.now < self.fmc_busy))
            if self.now < self.fmc_busy:     # polled wait: go to the end or to the next event
                t = max(self.now, min(self.fmc_busy, self.next_t))
                self.awake += t - self.now
                self.now = t
        return int.from_bytes(self.io[base][off:off + size], "little")

    # ---- peripheral writes
    def _wr(self, uc, off, size, v, base):
        a = base + off
        v &= (1 << 8 * size) - 1
        if self.log is not None:
            self.log.append((self.ms(), a, size, v))
        if base == 0xE000E000:
            return self._wr_core(uc, a, size, v)
        if a in (FMC + 4, FMC + 0x44):   # key registers
            key = self.__dict__.setdefault("keys", {})
            if v == 0xCDEF89AB and key.get(a) == 0x45670123:
                c = FMC + (0x10 if a == FMC + 4 else 0x50)
                self.w32(c, self.u32(c) & ~0x80)
            key[a] = v
            return
        old = self.u32(a & ~3)
        self.io[base][off:off + size] = v.to_bytes(size, "little")
        if a == UART5 + 4:
            self.tx_busy = self.now + (self.u32(UART5 + 8) & 0xFFFF) / self.pclk1() * 10 * CLK
            self._tx(v & 0xFF)
        elif a == TMR8 and v & 1 and not old & 1:
            if self.capture_dead:
                return
            s = ((self.u32(TMR8 + 0x28) & 0xFFFF) + 1) * ((self.u32(TMR8 + 0x2C) & 0xFFFF) + 1)
            if len(self.chirps) in self.snap_at:
                self.snaps[len(self.chirps)] = {b: bytes(m) for b, m in self.io.items()}
            self.chirps.append(self.now)
            self._at(self.now + s * (self.u32(DMA1 + 0xC) & 0xFFFF), "capture")
        elif a == DMA1 + 4: self.dma1 &= ~v
        elif a == DMA2 + 4: self.dma2 &= ~v
        elif a == DMA2 + 0x58 and v & 1:  # DMA2 channel 5, memory to memory (stock only)
            n, p, m = self.u32(DMA2 + 0x5C), self.u32(DMA2 + 0x60), self.u32(DMA2 + 0x64)
            uc.mem_write(p, bytes(uc.mem_read(m, n)))
            self.now += 5 * n
            self.awake += 5 * n
            self.dma2 |= 1 << 17
        elif a in (GPIOB + 0x10, GPIOB + 0x14):
            for bit, name in ((0x10, "PB4"), (0x20, "PB5")):
                if v & bit:
                    self.gpio.append((self.now, name, int(a == GPIOB + 0x10)))
        elif a == FMC + 0x10:
            if old & 0x80:               # locked: writes have no effect
                self.w32(a, old)
            else:
                if self.now < self.fmc_busy:
                    self.fmc_errors.append("control write while busy")
                if v & 0x42 == 0x42:
                    if self.flash_dead:
                        uc.mem_write(TAGM, b"\x5a" * 8)
                    else:
                        uc.mem_write(self.u32(FMC + 0x14) & ~0x7FF, b"\xff" * 0x800)
                    self.w32(a, v & ~0x40)
                    self.fmc_busy = self.now + 0.04 * CLK    # typical sector erase time
                if v & 1 and not old & 1:
                    self.page = bytes(uc.mem_read(TAGM, 0x800))
                    if self.page != b"\xff" * 0x800 and not self.flash_dead:
                        self.fmc_errors.append("program of a page that is not erased")
                if old & 1 and not v & 1 and self.flash_dead:
                    uc.mem_write(TAGM, self.page)

    def _wr_core(self, uc, a, size, v):
        o = a - 0xE000E000
        if 0xE000E100 <= a < 0xE000E120 or 0xE000E180 <= a < 0xE000E1A0:
            en = 0xE000E100 + (a & 0x1F)
            self.w32(en, self.u32(en) | v if a < 0xE000E180 else self.u32(en) & ~v)
            return
        if 0xE000E280 <= a < 0xE000E2A0:
            self.pending -= {i for i in self.pending if i >= 0 and i // 32 == (a & 0x1F) // 4}
            return
        self.io[0xE000E000][o:o + size] = v.to_bytes(size, "little")
        if a in (0xE000E010, 0xE000E018) and self.u32(0xE000E010) & 1:
            self.tick_t = self.now
            self.tick_gen += 1
            self._at(self.now + self._tick_len(), ("tick", self.tick_gen))
        elif a == 0xE000E010:
            self.tick_gen += 1
        elif a == 0xE000ED0C and v >> 16 == 0x5FA and v & 4:
            self.reset_requested, self.reset_t = True, self.now
            self.reset_stack, self.reset_level = list(self.stack), list(self.level)
            uc.emu_stop()

    def _tick_len(self):
        return ((self.u32(0xE000E014) & 0xFFFFFF) + 1) * self.hclk_div()

    # ---- UART
    def _tx(self, b):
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
            r = {"t": self.ms(), "cap": (self.chirps[-1] / CLK * 1e3 - 6.4) if self.chirps else 0.0,
                 "type": f[2], "raw": f, "ok": f[-2:] == b"\r\n" and f[-3] == sum(f[:-3]) & 0xFF}
            if f[2] == 0xAA:
                r["targets"] = [struct.unpack_from("<ff", f, 13 + 8 * i) for i in range(struct.unpack_from("<I", f, 9)[0])]
            self.frames.append(r)

    def send(self, data, after_ms=0.0):
        t = max([self.now + after_ms * CLK / 1e3] + [x[0] for x in self.rx])
        for b in data:
            t += 10 / 115200 * CLK
            self.rx.append((t, b))
            self._at(t, "rx")
        return t / CLK * 1e3

    # ---- events and interrupts
    def _at(self, t, kind):
        self.events.append((t, kind))
        self.next_t = min(self.next_t, t)

    def _events(self):
        due = sorted((e for e in self.events if e[0] <= self.now), key=lambda e: e[0])
        self.events = [e for e in self.events if e[0] > self.now]
        self.next_t = min((e[0] for e in self.events), default=math.inf)
        for t, kind in due:
            if kind == "rx" and self.u32(UART5 + 0xC) & 0x2004 != 0x2004:
                self.rx.pop(0)           # the receiver is off
            elif kind == "rx":
                self.rx_over = int(self.rx_full)
                self.overruns += self.rx_over
                self.rx_dr, self.rx_full = self.rx.pop(0)[1], True
                if self.u32(UART5 + 0xC) & 0x2020 == 0x2020:
                    self.pending.add(IRQ_UART5)
            elif kind == "capture":
                self._fill()
                self.dma2 |= 1 << 9
                self.dma1 |= 1 << 1
                self.pending |= {IRQ_DMA1C1, IRQ_DMA2C3}
            elif kind[1] == self.tick_gen:
                self.tick_t = t
                self._at(t + self._tick_len(), kind)
                self.pending.add(SYSTICK)

    def _prio(self, irq):
        m = self.io[0xE000E000]
        return m[0xD23] if irq < 0 else m[0x400 + irq]

    def _deliver(self):
        """Run pending interrupts that can preempt the present level."""
        while self.pending and not self.reset_requested and not self.uc.reg_read(A.UC_ARM_REG_PRIMASK) & 1:
            ok = [i for i in self.pending if i < 0 or self.u32(0xE000E100 + i // 32 * 4) >> i % 32 & 1]
            ok = [i for i in ok if self._prio(i) < self.level[-1]]
            if not ok:
                return
            irq = min(ok, key=lambda i: (self._prio(i), i))
            self.pending.discard(irq)
            self.call_vector(16 + irq, self._prio(irq))

    def call_vector(self, n, prio):
        uc = self.uc
        saved = [uc.reg_read(r) for r in _REGS]
        sp = uc.reg_read(A.UC_ARM_REG_SP) - 0x68 & ~7
        self.min_sp = min(self.min_sp, sp)
        uc.reg_write(A.UC_ARM_REG_SP, sp)
        uc.reg_write(A.UC_ARM_REG_LR, RET | 1)
        self.now += 24
        self.awake += 24
        pc, self.pc = self.pc, self.u32(self.u32(0xE000ED08) + 4 * n)
        self.level.append(prio)
        self.stack.append(pc)
        self._go(lambda: self.pc & ~1 == RET)
        self.level.pop()
        self.stack.pop()
        self.pc = pc
        for r, v in zip(_REGS, saved):
            uc.reg_write(r, v)

    def _go(self, done):
        while not self.reset_requested and not done():
            if self.now >= self.next_t:
                self._events()
            self._deliver()
            if self.reset_requested:
                return
            if self.dsp_pending:
                self._run_dsp()
                continue
            try:
                self.uc.emu_start(self.pc | 1, RET)
            except UcError as e:
                if not self.trap_faults:
                    raise RuntimeError(f"{e} at {self.uc.reg_read(A.UC_ARM_REG_PC):#x}, address {self.fault}") from e
                self.trap_faults = False     # a second fault is an error of the handler
                self.pc = self.uc.reg_read(A.UC_ARM_REG_PC)
                self.call_vector(3, -1)
                if not self.reset_requested:
                    raise RuntimeError("the HardFault handler returned") from e
                return
            self.pc = self.uc.reg_read(A.UC_ARM_REG_PC)

    def _run_dsp(self):
        ret = self.uc.reg_read(A.UC_ARM_REG_LR) & ~1
        self.uc.hook_del(self.hook)
        self.uc.ctl_flush_tb()
        self.uc.emu_start(self.pc | 1, ret)
        self.pc = self.uc.reg_read(A.UC_ARM_REG_PC)
        self.hook = self.uc.hook_add(UC_HOOK_BLOCK, self._block)
        self.uc.ctl_flush_tb()           # translated blocks do not know the new hook
        self.dsp_pending = False
        end = self.now + self.dsp_cycles      # interrupts still arrive at their correct times
        while self.next_t < end and not self.reset_requested:
            self.awake += max(0.0, self.next_t - self.now)
            self.now = max(self.now, self.next_t)
            self._events()
            self._deliver()
        if not self.reset_requested:
            self.awake += max(0.0, end - self.now)
            self.now = max(self.now, end)

    def _fill(self):
        n, dst = self.u32(DMA1 + 0xC) & 0xFFFF, self.u32(DMA1 + 0x14)
        t0 = self.chirps[-1]
        if len(self.chirps) < 2 or t0 - self.chirps[-2] > 1e-3 * CLK:
            self.chirp_k, self.frame_t = 0, t0
        k = (t0 - self.frame_t) / CLK / STOCK_CHIRP_S if self.chirp_phys else self.chirp_k
        self.chirp_k += 1
        ms, g = self.ms(), self.rng.gauss
        echo = [(a, (r - v * (ms - s) / 1e3) / RANGE_BIN_M / 128, -v / VEL_BIN / 128)
                for r, v, a, s, e in self.targets if s <= ms < e]
        out = []
        for i in range(n):
            s = self.adc_offset + g(0, self.noise)
            for a, fr, fd in echo:
                s += a * math.cos(2 * math.pi * (fr * (i - 34) + fd * k))
            out.append(max(0, min(4095, round(s))))
        self.uc.mem_write(dst, struct.pack(f"<{n}H", *out))

    # ---- control
    def run(self, ms=None, until=None):
        end = math.inf if ms is None else self.now + ms / 1e3 * CLK
        self._go(lambda: self.now >= end or (until is not None and until(self)))
        return self

    def reports(self):
        return [f for f in self.frames if f["type"] == 0xAA]

    def on_ms(self, pin, t0, t1):
        """Time in ms that a GPIOB pin was high between two times in cycles."""
        total, on = 0.0, None
        for t, name, lvl in self.gpio + [(t1, pin, 0)]:
            if name == pin and lvl and on is None:
                on = t
            elif name == pin and not lvl and on is not None:
                total += max(0.0, min(t, t1) - max(on, t0))
                on = None
        return total / CLK * 1e3
