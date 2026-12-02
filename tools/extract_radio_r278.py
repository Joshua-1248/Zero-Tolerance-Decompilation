#!/usr/bin/env python3
"""Whole 40-glyph radio text atlas, in original ROM order."""
import argparse,hashlib,json
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('cram',type=Path);p.add_argument('root',type=Path);a=p.parse_args()
r=a.rom.read_bytes();assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
c=a.cram.read_bytes();pal=[tuple(((int.from_bytes(c[96+2*i:98+2*i],'big')>>b)&7)*255//7 for b in (1,5,9)) for i in range(16)]
im=Image.new('RGBA',(80,32));raw=r[0x16e758:0x16ec58]
for g in range(40):
 for y in range(8):
  for x in range(8):
   n=(raw[g*32+y*4+x//2]>>(0 if x%2 else 4))&15
   assert n in (7,15)
   if n==7:im.putpixel((g%10*8+x,g//10*8+y),(*pal[n],255))
name='fonts/radio_text';ref=a.root/'reference'/f'{name}.png';art=a.root/f'{name}.png';ref.parent.mkdir(parents=True,exist_ok=True);art.parent.mkdir(parents=True,exist_ok=True)
im.save(ref);im.resize((320,128),Image.Resampling.NEAREST).save(art)
m=a.root/'manifest.json';d=json.loads(m.read_text());d['assets']=[x for x in d['assets'] if x['name']!=name];d['assets'].append(dict(name=name,size=[80,32],source=dict(rom_offset='0x16e758',source_bytes=1280,sha256=hashlib.sha256(raw).hexdigest(),vdp_tiles=['0x574','0x59b'],layout='40 glyphs, 10 per row, ROM order',palette=3,foreground=7,background=15)));m.write_text(json.dumps(d,indent=2)+'\n')
print('PASS 40 whole radio glyphs extracted directly from verified ROM')
