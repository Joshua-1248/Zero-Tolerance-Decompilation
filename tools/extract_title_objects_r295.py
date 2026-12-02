#!/usr/bin/env python3
"""Assemble complete title sprite objects from exact ROM banks and captured SAT."""
import sys,json,hashlib
from pathlib import Path
from PIL import Image
rom=Path(sys.argv[1]).read_bytes(); assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
caps=[p.read_bytes() for p in sorted(Path(sys.argv[2]).glob('*.bin'))]; assert caps
out=Path(sys.argv[3]); (out/'reference').mkdir(parents=True,exist_ok=True)
b=max(caps,key=lambda b:sum((int.from_bytes(b[i:i+2],'big')>>s)&7 for i in range(65568,65600,2) for s in (1,5,9)))
menu=next(v for v in caps if v[((v[-27]&126)<<9)+15*8+3]&127)
groups=[('soldier_lighting',0,8,136,0,56,104,0x123716,0x355,91),('soldier',8,16,136,0,56,104,0x124276,0x3b0,91),('menu_cursor',16,17,124,146,16,8,0x124dd6,0x40b,26),('menu_start',17,19,144,144,40,16,0x124dd6,0x40b,26),('menu_options',19,21,144,168,56,16,0x124dd6,0x40b,26)]
records=[]
for name,start,end,x0,y0,w,h,addr,t0,n in groups:
 v=b if start<16 else menu;sat=(v[-27]&126)<<9; data=rom[addr:addr+n*32];assert all(c[t0*32:(t0+n)*32]==data for c in caps)
 im=Image.new('RGBA',(w,h));desc=[]
 for i in range(start,end):
  s=v[sat+i*8:sat+i*8+8];x=(int.from_bytes(s[6:],'big')&511)-128;y=(int.from_bytes(s[:2],'big')&1023)-128;t=int.from_bytes(s[4:6],'big');tw=((s[2]>>2)&3)+1;th=(s[2]&3)+1;desc.append(dict(sat=i,x=x,y=y,attr=t,tw=tw,th=th))
  for yy in range(th*8):
   for xx in range(tw*8):
    u=tw*8-1-xx if t&2048 else xx;z=th*8-1-yy if t&4096 else yy;tile=(t&2047)+(u//8)*th+z//8;off=(tile-t0)*32+(z%8)*4+(u%8)//2;byte=data[off];ci=byte&15 if u&1 else byte>>4
    if ci:
     p=((t>>9)&48)+ci;c=int.from_bytes(v[65536+p*2:65538+p*2],'big');rgb=tuple(((c>>shift)&7)*255//7 for shift in (1,5,9));im.putpixel((x-x0+xx,y-y0+yy),rgb+(255,))
 im.save(out/'reference'/f'{name}.png'); im.resize((w*4,h*4),Image.Resampling.NEAREST).save(out/f'{name}.png');records.append(dict(name=name,rom_bank=hex(addr),vdp_tile=t0,bank_tiles=n,dimensions=[w,h],descriptors=desc))
(out/'objects_r295.json').write_text(json.dumps(dict(captures=len(caps),objects=records),indent=2)+'\n')
print(f'{len(records)} complete title objects, {len(caps)} exact ROM bank snapshots')
