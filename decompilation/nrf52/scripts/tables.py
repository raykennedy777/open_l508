"""Rebuild the event table and battery curve from firmware and initialized data."""
import csv
from pathlib import Path
from struct import unpack_from
from ram_init import unpack
out=Path(__file__).resolve().parents[1]
repo_root=Path(__file__).resolve().parents[3]
app=(repo_root/'stock_firmware/nrf52/L508_NRF52832_S313_APP.bin').read_bytes()
ram=unpack(app)
events=[]
for start,count,group in [(0x200033e0,6,'light'),(0x200034a8,3,'blink'),(0x200034f0,12,'status')]:
    for index in range(count):
        addr=start+index*24
        name,flag,priority,event_id,pad,repeats,interval,fn1,fn2=unpack_from('<IBBBBiIII',ram,addr-0x20003310)
        label=app[name-0x26000:].split(b'\0')[0].decode('ascii')
        assert all(x==0 or (x%2 and 0x26200<x<0x34b00) for x in (fn1,fn2))
        events.append([event_id,label,group,hex(addr),priority,repeats,interval,hex(fn1 & ~1),hex(fn2 & ~1) if fn2 else ''])
assert sorted(row[0] for row in events)==list(range(21))
with (out/'events.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['id','label','group','ram','priority','count','interval_field','callback_10','callback_14'])
    w.writerows(sorted(events))
with (out/'battery.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['index','nominal_percent_before_adjustment','threshold_volts'])
    for i,v in enumerate(unpack_from('<100f',app,0x34c1c-0x26000)):
        w.writerow([i,100-i,round(v,5)])
