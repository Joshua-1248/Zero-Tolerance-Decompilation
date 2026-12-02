#!/usr/bin/env python3
"""Assemble original complete world-sprite descriptors, preserving cell flips."""
import argparse,hashlib,json,re
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('output',type=Path);p.add_argument('sprite_manifest',type=Path);p.add_argument('logs',type=Path,nargs='+');a=p.parse_args()
rom=a.rom.read_bytes();sha=hashlib.sha256(rom).hexdigest();assert sha=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
arts={r['rom_offset']:r for r in json.loads(a.sprite_manifest.read_text())['sprites']};records={}
for f in sorted(a.logs):
 text=f.read_text();palettes={}
 for m in re.finditer(r'^ART ([0-9a-f]{6}) shade=[0-9a-f]{6} bank=(\d+) flip=\d+ geom=[-\d,]+ cram=([0-9a-f]{256})$',text,re.M):
  bank=int(m[2]);palettes[int(m[1],16)]=bytes.fromhex(m[3])[bank*32:bank*32+32]
 wall=re.search(r'^FACE [0-9a-f]{16} bank=(\d+) cram=([0-9a-f]{256})$',text,re.M)
 fallback=bytes.fromhex(wall[2])[32*int(wall[1]):32*(int(wall[1])+1)] if wall else None
 for m in re.finditer(r'^COMPOSITE ([0-9a-f]{6}) bank=([0-9a-f]{6}) pc=([0-9a-f]{6}) descriptor=([0-9a-f]{76})$',text,re.M):
  d,b=int(m[1],16),int(m[2],16);desc=bytes.fromhex(m[4]);assert rom[d:d+38]==desc
  w,h=desc[4:6];assert 1<=w<=4 and 1<=h<=4
  cells=[(b+512*desc[22+y*4+x],bool(desc[6+y*4+x]),x,y) for y in range(h) for x in range(w)]
  local=next((palettes[addr] for addr,_,_,_ in cells if addr in palettes),None)
  known=next((bytes.fromhex(arts[addr]['palette_hex']) for addr,_,_,_ in cells if addr in arts),None)
  palette=local or known or fallback
  if not palette:continue
  quality=2 if local else 1 if known else 0;key=(d,b)
  if key not in records or records[key]['palette_quality']<quality:
   records[key]={'descriptor_address':d,'bank_address':b,'descriptor_hex':desc.hex(),'native_size':[w*32,h*32],'cells':[{'rom_offset':addr,'flip_x':flip,'x':x,'y':y} for addr,flip,x,y in cells],'palette_hex':palette.hex(),'palette_quality':quality,'capture':f.name}
(a.output/'reference').mkdir(parents=True,exist_ok=True)
for (d,b),r in sorted(records.items()):
 palette=bytes.fromhex(r['palette_hex']);colors=[]
 for i in range(16):
  v=int.from_bytes(palette[2*i:2*i+2],'big');colors.append((((v>>1)&7)*255//7,((v>>5)&7)*255//7,((v>>9)&7)*255//7,255 if i else 0))
 w,h=r['native_size'];im=Image.new('RGBA',(w,h));indices=bytearray(w*h)
 for c in r['cells']:
  addr=c['rom_offset'];raw=rom[addr:addr+512];assert len(raw)==512;c['sha256']=hashlib.sha256(raw).hexdigest();repack=bytearray(512)
  for y in range(32):
   for x in range(32):
    packed=raw[x//2*32+y];i=packed&15 if x&1 else packed>>4;xx=c['x']*32+(31-x if c['flip_x'] else x);yy=c['y']*32+y;im.putpixel((xx,yy),colors[i]);indices[yy*w+xx]=i;repack[x//2*32+y]|=i if x&1 else i<<4
  assert repack==raw
 r['file']=name=f'composite_{d:06x}{b:06x}.png';r['indices_hex']=indices.hex();im.save(a.output/'reference'/name)
 if not (a.output/name).exists():im.resize((w*4,h*4),Image.Resampling.NEAREST).save(a.output/name)
(a.output/'manifest.json').write_text(json.dumps({'rom_sha256':sha,'layout':'original 38-byte frame descriptors; cell indices and per-cell horizontal mirror flags; palette_quality 2=observed source cell in same slot, 1=observed source cell elsewhere, 0=wall palette fallback','composites':list(records.values())},indent=2)+'\n')
print('Complete descriptor records',len(records),'distinct source cells',len({c['rom_offset'] for r in records.values() for c in r['cells']}),'palette quality counts',{i:sum(r['palette_quality']==i for r in records.values()) for i in range(3)})
