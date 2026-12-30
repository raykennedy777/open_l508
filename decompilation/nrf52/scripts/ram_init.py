"""Reconstruct only the initialized RAM block using the L508 0.116 startup copy routine at 0x26b3a."""
from pathlib import Path
from struct import unpack_from
import hashlib

def unpack(image):
    if hashlib.sha256(image).hexdigest() != 'e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d':
        raise ValueError("Expected L508 0.116 application")
    rom,ram,size,entry=unpack_from('<IIII',image,0x35354-0x26000)
    assert (rom,ram,size,entry)==(0x3540c,0x20003310,0x630,0x26b3a)
    data=iter(image[rom-0x26000:])
    out=bytearray()
    while len(out)<size:
        tag=next(data)
        literal=(tag&7) or next(data)
        run=(tag>>4) or next(data)
        out.extend(next(data) for _ in range(literal-1))
        if tag&8:
            back=next(data)
            assert 0 < back <= len(out)
            for _ in range(run+2):
                out.append(out[-back])
        else:
            out.extend(bytes(run))
    assert len(out)==size
    return out

if __name__=='__main__':
    directory=Path(__file__).resolve().parents[1]
    repo_root=Path(__file__).resolve().parents[3]
    data=unpack((repo_root/'stock_firmware/nrf52/L508_NRF52832_S313_APP.bin').read_bytes())
    (directory/'ram-20003310.bin').write_bytes(data)
