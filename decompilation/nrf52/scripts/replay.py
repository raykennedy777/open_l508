"""Offline replay of L508 0.116 target processing. Requires unicorn 2.1.4."""
from pathlib import Path
import struct
import unicorn as uc
from unicorn import arm_const as arm
from ram_init import unpack

ROOT = Path(__file__).resolve().parents[3]
IMAGE = (ROOT/'stock_firmware/nrf52/L508_NRF52832_S313_APP.bin').read_bytes()
RAM = unpack(IMAGE)
RETURN = 0x35ff0
INPUT = 0x20001000
FILTERED = 0x20004c1c
CONTROL = 0x20003478
LIGHT = 0x2000339c

class Replay:
    def __init__(self):
        self.cpu = cpu = uc.Uc(uc.UC_ARCH_ARM,uc.UC_MODE_THUMB | uc.UC_MODE_MCLASS)
        cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_CORTEX_M4)
        cpu.mem_map(0x26000,0x10000)
        cpu.mem_write(0x26000,IMAGE)
        cpu.mem_protect(0x26000,0x10000,uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        cpu.mem_map(0x20000000,0x10000,uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        cpu.mem_write(0x20003310,bytes(RAM))
        cpu.reg_write(arm.UC_ARM_REG_C1_C0_2,0xf00000)
        cpu.reg_write(arm.UC_ARM_REG_FPEXC,0x40000000)
        # Keep the physical lamp disabled. The decision logic still runs.
        cpu.mem_write(0x20003398,b'\0')
        cpu.mem_write(0x20003784,struct.pack('<I',60))

    def call(self,addr,arg):
        cpu=self.cpu
        cpu.reg_write(arm.UC_ARM_REG_SP,0x2000f000)
        cpu.reg_write(arm.UC_ARM_REG_LR,RETURN|1)
        cpu.reg_write(arm.UC_ARM_REG_R0,arg)
        try:
            cpu.emu_start(addr|1, RETURN, count=150000)
        finally:
            pc=cpu.reg_read(arm.UC_ARM_REG_PC)
            if pc != RETURN:
                raise RuntimeError(f'Execution stopped at {pc:#x} in call to {addr:#x}')

    def frame(self,targets):
        # Start inside the receive handler, after frame validation.
        blob=bytearray(85)
        struct.pack_into('<I',blob,9,len(targets))
        for idx,(distance,rate) in enumerate(targets):
            struct.pack_into('<ff',blob,13+8*idx,distance,rate)
        self.cpu.mem_write(INPUT,bytes(blob))
        self.call(0x2e88c,INPUT)
        count=self.word(FILTERED+4)
        state,empty=self.cpu.mem_read(CONTROL+1,2)
        scale=struct.unpack('<f',self.cpu.mem_read(0x2000376c,4))[0]
        pairs=[struct.unpack('<ff',self.cpu.mem_read(FILTERED+8+8*i,8)) for i in range(count)]
        return pairs,state,empty,scale

    def word(self,a):
        return struct.unpack('<I',self.cpu.mem_read(a,4))[0]

if __name__=='__main__':
    sim=Replay()
    print('step,input_count,filtered_count,range,active,empty_counter,light_scale,warning_budget')
    for step in range(1,31):
        targets = [(60,8)] if step == 1 else []
        pairs,active,empty,scale = sim.frame(targets)
        distance = pairs[0][0] if pairs else ''
        print(f'{step},{len(targets)},{len(pairs)},{distance},{active},{empty},{scale:.2f},{sim.word(LIGHT+0x40)}')
