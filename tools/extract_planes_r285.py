#!/usr/bin/env python3
"""Recover complete screen-space floor/ceiling patterns from verified traces."""
import json,sys
from pathlib import Path
from PIL import Image
out=Path(sys.argv[1]); (out/'reference').mkdir(parents=True,exist_ok=True)
records={}
for p in sorted(map(Path,sys.argv[2:])):
 for line in p.read_text().splitlines():
  if not line.startswith('PATTERN '):continue
  _,key,*fields=line.split(); d=dict(x.split('=') for x in fields)
  phase=list(map(int,d['phase'].split(','))); assert phase[0]==phase[3]==0 and phase[1] and phase[2]
  a,b=bytes.fromhex(d['a']),bytes.fromhex(d['b']); assert len(a)==len(b)==80
  h=14695981039346656037
  for v in a+b:h=((h^v)*1099511628211)&((1<<64)-1)
  assert int(key,16)==h&0x7ffffffffffffffe
  palette=bytes.fromhex(d['cram'])[:32];banks=list(map(int,d['banks'].split(',')));assert not any(banks[1:])
  if key in records:
   r=records[key];assert (r['a'],r['b'],r['palette'])==(d['a'],d['b'],palette.hex());r['slots'].add(d['slot']);r['captures']+=1;continue
  records[key]=r={'a':d['a'],'b':d['b'],'palette':palette.hex(),'slots':{d['slot']},'captures':1,'assets':[]}
  colors=[]
  for i in range(16):
   v=int.from_bytes(palette[i*2:i*2+2],'big');colors.append((((v>>1)&7)*255//7,((v>>5)&7)*255//7,((v>>9)&7)*255//7,255 if i else 0))
  for half in range(2):
   name=f'plane_{int(key,16)|half:016x}.png';im=Image.new('RGBA',(256,40));indices=[]
   for y in range(40):
    for x in range(256):
     v=(b if x//2%2==0 else a)[half*40+y];i=v&15 if x&1 else v>>4;im.putpixel((x,y),colors[i]);indices.append(i)
   # verify all four original lanes round trip, no RGB ambiguity
   for y in range(40):
    assert (indices[y*256]<<4|indices[y*256+1])==b[half*40+y]
    assert (indices[y*256+2]<<4|indices[y*256+3])==a[half*40+y]
   im.save(out/'reference'/name)
   if not (out/name).exists():im.resize((1024,160),Image.Resampling.NEAREST).save(out/name)
   r['assets'].append({'file':name,'region':'floor' if half else 'ceiling','opaque_pixels':sum(bool(i) for i in indices)})
for r in records.values():r['slots']=sorted(r['slots'])
(out/'manifest.json').write_text(json.dumps({'patterns':records,'mapping':'even packed columns use 6276; odd use 6226; bank 0; screen-space 256x40 per half'},indent=2)+'\n')
print(len(records),'pattern pairs',sum(r['captures'] for r in records.values()),'observed scenes',sum(bool(a['opaque_pixels']) for r in records.values() for a in r['assets']),'opaque assets')
