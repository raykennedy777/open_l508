import os, sys
a=int(sys.argv[1],16); b=int(sys.argv[2],16)
root=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
p=os.path.join(root, 'decompilation/at32/thumb.txt' if a>=0x08000000 else 'decompilation/nrf52/thumb.txt')
for line in open(p):
    m=line[:8]
    try:
        x=int(m,16)
    except: 
        if line.startswith('/* '):
            h=line.split()[1][:8]
            try: x=int(h,16)
            except: continue
        else: continue
    if a<=x<=b: print(line.rstrip())
