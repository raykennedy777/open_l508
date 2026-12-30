"""Regression checks on the unmodified Thumb routines. No device or radio access."""
import unittest
import unicorn as uc
import struct
from replay import Replay,LIGHT,FILTERED,RAM

class ReplayTests(unittest.TestCase):
    def test_startup(self):
        s=Replay()
        from unicorn.arm_const import UC_ARM_REG_R1,UC_ARM_REG_R2
        s.cpu.reg_write(UC_ARM_REG_R1,0x20003310)
        s.cpu.reg_write(UC_ARM_REG_R2,0x630)
        s.cpu.mem_write(0x20003310,bytes(0x630))
        s.call(0x26b3a,0x3540c)
        self.assertEqual(s.cpu.mem_read(0x20003310,0x630),RAM)

    def test_quiet(self):
        s=Replay()
        pairs,active,empty,scale=s.frame([])
        self.assertEqual((pairs,active,empty),([],0,0))
        self.assertAlmostEqual(scale,0.60)

    def test_dropout_and_recovery(self):
        s=Replay()
        s.frame([(60,8)])
        for gap in range(1,13):
            pairs,active,empty,scale=s.frame([])
            self.assertEqual((pairs,active,empty,scale),([(60-gap,8)],1,0,1.0))
        for n in range(1,11):
            pairs,active,empty,scale=s.frame([])
            self.assertEqual((pairs,active,empty),([],int(n<10),n%10))
            self.assertAlmostEqual(scale,0.60)

    def test_reacquisition(self):
        s=Replay()
        s.frame([(60,8)])
        for _ in range(17): s.frame([])
        pairs,active,empty,scale=s.frame([(44,9)])
        self.assertEqual((pairs,active,empty,scale),([(44,9)],1,0,1.0))

    def test_warning_counter(self):
        s=Replay()
        # Mode 0, both eligibility masks set, limited warning bit also set.
        for offset,value in [(0x38,0),(0x28,1),(0x1c,0x10001),(0x40,6)]:
            s.cpu.mem_write(LIGHT+offset,struct.pack('<I',value))
        for n in range(8):
            s.frame([(60,8)])
            self.assertEqual(s.word(LIGHT+0x40),max(5-n,0))
        for _ in range(22): s.frame([])
        self.assertEqual(s.word(LIGHT+0x40),6)

    def test_two_targets(self):
        s=Replay()
        s.frame([(30,8),(50,4)])
        self.assertEqual(s.frame([(29,8)])[0],[(29,8),(49.5,4)])
        self.assertEqual(s.frame([(28,8)])[0],[(28,8),(49,4)])
        self.assertEqual(s.frame([(27,8),(48,4)])[0],[(27,8),(48,4)])

    def test_mode_specific_warning_gate(self):
        # Count passes of the eligibility check, before the physical lamp check.
        # The emulator keeps the light disabled so this is not a flash count.
        for limited in (False,True):
            s=Replay()
            for offset,value in [(0x38,0),(0x28,1),(0x1c,1+(limited<<16)),(0x40,6)]:
                s.cpu.mem_write(LIGHT+offset,struct.pack('<I',value))
            passes=[]
            def observe(cpu,addr,size,data):
                passes.append(addr)
            s.cpu.hook_add(uc.UC_HOOK_CODE,observe,begin=0x2ddf4,end=0x2ddf4)
            for _ in range(8): s.frame([(60,8)])
            self.assertEqual(len(passes),5 if limited else 8)
            for _ in range(15): s.frame([])
            before=len(passes)
            s.frame([(70,8)])
            self.assertEqual(len(passes)-before,0 if limited else 1)
            for _ in range(22): s.frame([])
            before=len(passes)
            s.frame([(70,8)])
            self.assertEqual(len(passes)-before,1)

    def test_range_spacing(self):
        s=Replay()
        s.frame([(30,3),(31,5),(60,2)])
        s.call(0x32fa4,FILTERED)
        self.assertEqual(list(s.cpu.mem_read(0x200037ed,3)),[10,11,19])

    def test_pwm_callback(self):
        s=Replay()
        # Exercise the duty computation in RAM without enabling a peripheral.
        s.cpu.mem_write(0x20003784+0x40,struct.pack('<I',6))
        for tick,expected in [(1,960),(500,1600),(1000,960),(8001,1600)]:
            s.cpu.mem_write(0x20003770,struct.pack('<I',tick-1))
            s.call(0x2b69c,0)
            self.assertEqual(struct.unpack('<4H',s.cpu.mem_read(0x2000377c,8)),(expected,)*4)

if __name__=='__main__':
    unittest.main(verbosity=2)
