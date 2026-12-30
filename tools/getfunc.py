import os, sys, re
addr=sys.argv[1].lower().replace('0x','').zfill(8)
root=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
path=os.path.join(root, 'decompilation/at32/AT32.c' if addr.startswith('08') else 'decompilation/nrf52/L508.c')
txt=open(path).read()
# find blocks starting with /* ADDR  name */
blocks=re.split(r'(?=/\* [0-9a-fA-F]{8}  )', txt)
for b in blocks:
    m=re.match(r'/\* ([0-9a-fA-F]{8})', b)
    if m and m.group(1).lower()==addr:
        print(b.rstrip())
        break
else:
    # search any comment containing addr
    for b in blocks:
        if addr in b[:80]:
            print(b.rstrip()); break
