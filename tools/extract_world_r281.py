#!/usr/bin/env python3
"""Export complete packed 32x32 original world sprite cells from traced ROM IDs."""
import argparse, hashlib, json, re
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('output',type=Path);p.add_argument('logs',type=Path,nargs='+');a=p.parse_args()
rom=a.rom.read_bytes();assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
records={}
for f in a.logs:
 for line in f.read_text().splitlines():
  m=re.search(r'ART ([0-9a-f]{6}) shade=([0-9a-f]{6}) bank=(\d+) flip=(\d+) geom=(-?\d+,-?\d+,\d+,\d+) cram=([0-9a-f]{256})',line)
  if not m: continue
  addr=int(m[1],16); bank=int(m[3]);cram=bytes.fromhex(m[6]);pal=cram[bank*32:bank*32+32]
  rec=records.setdefault(addr,{'rom_offset':addr,'observed_shade_tables':set(),'observed_banks':set(),'observed_palettes':set(),'observed_flip':set(),'palette_hex':pal.hex()})
  rec['observed_shade_tables'].add(int(m[2],16));rec['observed_banks'].add(bank);rec['observed_palettes'].add(pal.hex());rec['observed_flip'].add(int(m[4]))
(a.output/'reference').mkdir(parents=True,exist_ok=True)
for addr,r in sorted(records.items()):
 raw=rom[addr:addr+512];assert len(raw)==512
 palette=bytes.fromhex(r['palette_hex']);colors=[]
 for i in range(16):
  w=int.from_bytes(palette[2*i:2*i+2],'big');colors.append((((w>>1)&7)*255//7,((w>>5)&7)*255//7,((w>>9)&7)*255//7,255 if i else 0))
 im=Image.new('RGBA',(32,32));repacked=bytearray(512);idx=[]
 for y in range(32):
  for x in range(32):
   b=raw[x//2*32+y];c=b&15 if x&1 else b>>4;idx.append(c);im.putpixel((x,y),colors[c]);repacked[x//2*32+y]|=c if x&1 else c<<4
 assert repacked==raw
 r['source_sha256']=hashlib.sha256(raw).hexdigest();r['native_size']=[32,32];r['file']=name=f'sprite_{addr:06x}.png';r['raw_indices_hex']=bytes(idx).hex()
 for k,v in list(r.items()):
  if isinstance(v,set):r[k]=sorted(v)
 im.save(a.output/'reference'/name)
 if not (a.output/name).exists(): im.resize((128,128),Image.Resampling.NEAREST).save(a.output/name)
(a.output/'manifest.json').write_text(json.dumps({'rom_sha256':hashlib.sha256(rom).hexdigest(),'sprites':list(records.values()),'layout':'32x32; packed source columns, high nibble left; index 0 transparent in reference; live shade-table zero-lane fill retains original fallback'},indent=2)+'\n')
print(f'{len(records)} full native sprites exported, roundtrip {len(records)*512} original bytes')
