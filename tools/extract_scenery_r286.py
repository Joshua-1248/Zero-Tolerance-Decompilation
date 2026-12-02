#!/usr/bin/env python3
"""Extract the two complete original scrolling panoramas, not VRAM ring-buffer snapshots."""
import argparse, hashlib, json, struct
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('palettes',type=Path);p.add_argument('output',type=Path);a=p.parse_args()
rom=a.rom.read_bytes();assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
root=a.output; (root/'reference').mkdir(parents=True,exist_ok=True)
manifest=[]
for label,base,gfx,count in [('city skyline',0x153106,0x14f046,518),('starfield and planet',0x1553e6,0x154406,127)]:
    palette=(a.palettes/f'panorama_{base:016x}.cram').read_bytes();assert len(palette)==128
    colors=[]
    for i,c in enumerate(struct.unpack('>64H',palette)):
        colors.append((((c>>1)&7)*255//7,((c>>5)&7)*255//7,((c>>9)&7)*255//7,255 if i%16 else 0))
    words=struct.unpack('>2048H',rom[base:base+4096]);data=bytearray(1024*128*4)
    for i,t in enumerate(words):
        n=(t&2047)-321;assert 0<=n<count
        for y in range(8):
            for x in range(8):
                tx=7-x if t&2048 else x;ty=7-y if t&4096 else y
                b=rom[gfx+32*n+4*ty+tx//2];ci=b&15 if tx&1 else b>>4
                at=4*((i//128*8+y)*1024+i%128*8+x);data[at:at+4]=bytes(colors[((t>>9)&48)|ci])
    name=f'scenery_{base:016x}.png';im=Image.frombytes('RGBA',(1024,128),bytes(data));im.save(root/'reference'/name)
    if not (root/name).exists():im.resize((4096,512),Image.Resampling.NEAREST).save(root/name)
    manifest.append(dict(name=name,description=label,source_map=f'0x{base:x}',source_graphics=f'0x{gfx:x}',source_tiles=count,map_dimensions=[128,16],native_dimensions=[1024,128],palette_cram_hex=palette.hex(),map_sha256=hashlib.sha256(rom[base:base+4096]).hexdigest(),graphics_sha256=hashlib.sha256(rom[gfx:gfx+count*32]).hexdigest()))
(root/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
