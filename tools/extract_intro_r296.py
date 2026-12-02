#!/usr/bin/env python3
"""Export stable complete logo artwork from original VDP compositor and the ROM font bank."""
import sys,hashlib,json,struct
from pathlib import Path
from PIL import Image
rom=Path(sys.argv[1]).read_bytes(); assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
cap=Path(sys.argv[2]); out=Path(sys.argv[3]); (out/'reference').mkdir(parents=True,exist_ok=True)
def fnv(b):
 h=14695981039346656037
 for x in b:h=((h^x)*1099511628211)&0xffffffffffffffff
 return h
def signature(b):return fnv(b[:65536]+b[65664:65763])
def save(name,im):
 im.save(out/'reference'/f'{name}.png');im.resize((im.width*4,im.height*4),Image.Resampling.NEAREST).save(out/f'{name}.png')
records=[]
for id,name,anchor,stage in [(6,'sega_logo','0246_1',1),(7,'copyright','0396_2',2),(8,'accolade_logo','0702_3',3),(9,'technopop_logo','1062_4',4)]:
 b=(cap/(anchor+'.bin')).read_bytes();pix=[v&0xffffff for v, in struct.iter_unpack('<I',b[65776:])];bg=pix[0];im=Image.new('RGBA',(320,224));im.putdata([((c>>16)&255,(c>>8)&255,c&255,255) if c!=bg else (0,0,0,0) for c in pix]);bbox=im.getbbox();assert bbox; im=im.crop(bbox);save(name,im)
 sigs=[]
 # Admit only layouts with the exact same visible silhouette as the complete reference.
 for p in sorted(cap.glob(f'*_{stage}.bin')):
  d=p.read_bytes();q=[v&0xffffff for v, in struct.iter_unpack('<I',d[65776:])];back=q[0]
  if all((x!=back)==(y!=bg) for x,y in zip(q,pix)) and signature(d) not in sigs:sigs.append(signature(d))
 records.append(dict(id=id,name=name,stage=stage,anchor=anchor,bounds=list(bbox),signatures=[f'{s:016x}' for s in sigs],opaque=sum(c!=bg for c in pix)))
b=(cap/'2406_0.bin').read_bytes(); data=rom[0x125116:0x125116+4800];assert b[1200*32:1350*32]==data
im=Image.new('RGBA',(120,80))
for g in range(75):
 for y in range(16):
  for x in range(8):
   off=(g*2+y//8)*32+(y%8)*4+x//2;ci=(data[off]&15) if x&1 else data[off]>>4
   if ci:
    p=48+ci;c=int.from_bytes(b[65536+p*2:65538+p*2],'big');rgb=tuple(((c>>s)&7)*255//7 for s in (1,5,9));im.putpixel((g%15*8+x,g//15*16+y),rgb+(255,))
save('menu_font',im);records.append(dict(id=10,name='menu_font',rom_bank='0x125116',vdp_tile=1200,tiles=150,glyphs=75,dimensions=[120,80],glyph_size=[8,16],palette=3))
data=rom[0x10cb7c:0x10cb7c+64];assert b[1198*32:1200*32]==data
im=Image.new('RGBA',(16,8))
for y in range(8):
 for x in range(16):
  off=(x//8)*32+y*4+(x%8)//2;ci=data[off]&15 if x&1 else data[off]>>4
  if ci:
   c=int.from_bytes(b[65536+ci*2:65538+ci*2],'big');im.putpixel((x,y),tuple(((c>>s)&7)*255//7 for s in (1,5,9))+(255,))
save('options_cursor',im);records.append(dict(id=11,name='options_cursor',rom_bank='0x10cb7c',vdp_tile=1198,tiles=2,dimensions=[16,8],sat=0))
(out/'intro_r296.json').write_text(json.dumps(records,indent=2)+'\n')
for r in records:print(r)
