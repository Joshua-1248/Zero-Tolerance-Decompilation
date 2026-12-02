#!/usr/bin/env python3
"""Decode the authored title strip, using a retail-captured CRAM bank."""
import hashlib, struct, sys
from pathlib import Path
from PIL import Image
rom=Path(sys.argv[1]).read_bytes(); cram=Path(sys.argv[2]).read_bytes(); out=Path(sys.argv[3]); assert len(cram)==128
assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
words=struct.unpack_from('>1536H',rom,0x119b8e); pal=struct.unpack('>64H',cram)
im=Image.new('RGBA',(1024,96)); data=[]
for y in range(96):
    for x in range(1024):
        t=words[y//8*128+x//8]; tile=t&2047; assert tile<143
        tx=7-x%8 if t&2048 else x%8; ty=7-y%8 if t&4096 else y%8
        v=rom[0x11b38e+tile*32+ty*4+tx//2]; ci=v&15 if tx&1 else v>>4
        c=pal[((t>>9)&48)|ci]; data.append(((c>>1&7)*255//7,(c>>5&7)*255//7,(c>>9&7)*255//7,255 if ci else 0))
im.putdata(data); (out/'reference').mkdir(parents=True,exist_ok=True); im.save(out/'reference/title_scroll.png')
if not (out/'title_scroll.png').exists(): im.resize((4096,384),Image.Resampling.NEAREST).save(out/'title_scroll.png')
