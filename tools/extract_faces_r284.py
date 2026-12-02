#!/usr/bin/env python3
"""Export complete original metatexture faces from verified retail traces."""
import argparse, hashlib, json, re
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('output',type=Path);p.add_argument('logs',type=Path,nargs='+');a=p.parse_args()
rom=a.rom.read_bytes();sha=hashlib.sha256(rom).hexdigest();assert sha=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
records={}
# Prefer an actual wall draw's palette over map-table-only metadata.
for kind in ('FACE','TABLE'):
 for f in sorted(a.logs):
  for line in f.read_text().splitlines():
   if kind=='FACE':m=re.fullmatch(r'FACE ([0-9a-f]{16}) bank=(\d+) cram=([0-9a-f]{256})',line)
   else:m=re.fullmatch(r'TABLE ([0-9a-f]{16}) tile=(\d+) face=(\d+) meta=(\d+) bank=(\d+) cram=([0-9a-f]{256})',line)
   if not m:continue
   key=m[1];bank=int(m[2] if kind=='FACE' else m[5]);pal=bytes.fromhex(m[3] if kind=='FACE' else m[6])[bank*32:bank*32+32]
   r=records.setdefault(key,{'id':key,'texture_ids':list(bytes.fromhex(key)),'palette_hex':pal.hex(),'observations':[],'render_observed':False})
   entry={'capture':f.parent.name+'/'+f.name,'bank':bank,'palette_hex':pal.hex(),'kind':kind}
   if kind=='FACE':r['render_observed']=True
   else:entry.update(tile=int(m[2]),face=int(m[3]),meta=int(m[4]))
   r['observations'].append(entry)
(a.output/'reference').mkdir(parents=True,exist_ok=True)
for key,r in sorted(records.items()):
 im=Image.new('RGBA',(128,64));palette=bytes.fromhex(r['palette_hex']);colors=[]
 for i in range(16):
  w=int.from_bytes(palette[2*i:2*i+2],'big');colors.append((((w>>1)&7)*255//7,((w>>5)&7)*255//7,((w>>9)&7)*255//7,255 if i else 0))
 raw=[];idx=bytearray(128*64)
 for j,t in enumerate(r['texture_ids']):
  assert t<255;b=rom[0x12ef26+t*512:0x12ef26+(t+1)*512];raw.append(b);repacked=bytearray(512)
  for y in range(32):
   for x in range(32):
    v=b[x//2*32+y];c=v&15 if x&1 else v>>4;xx=x+32*(j//2);yy=y+32*(j%2);idx[yy*128+xx]=c;im.putpixel((xx,yy),colors[c]);repacked[x//2*32+y]|=c if x&1 else c<<4
  assert repacked==b
 r['source_sha256']=hashlib.sha256(b''.join(raw)).hexdigest();r['file']=name=f'wall_{key}.png';r['native_size']=[128,64];r['indices_hex']=idx.hex()
 im.save(a.output/'reference'/name)
 if not (a.output/name).exists():im.resize((512,256),Image.Resampling.NEAREST).save(a.output/name)
(a.output/'manifest.json').write_text(json.dumps({'rom_sha256':sha,'layout':'4 columns x 2 rows, 32x32 original cells in metatexture order; index zero transparent; first observed palette is editing reference; map-table-only records use captured bank 0 provisionally','walls':list(records.values())},indent=2)+'\n')
print(f'{len(records)} complete wall faces, {len({t for r in records.values() for t in r["texture_ids"]})} distinct source cells, {len(records)*4096} original bytes round-tripped (including repeats)')
