#!/usr/bin/env python3
"""Export whole visible weapon frames from the parked retail VDP capture."""
import argparse, hashlib, json
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('capture',type=Path);p.add_argument('pack',type=Path);a=p.parse_args()
root=a.pack; art=root/'weapons'; ref=root/'reference'/'weapons';art.mkdir(parents=True,exist_ok=True);ref.mkdir(parents=True,exist_ok=True)
seen={};frames=[];names=['handgun','handgun','handgun','unarmed','shotgun']; counts={}
for path in sorted(a.capture.glob('char[0-4]_*.rgba')):
    c=int(path.stem[4]); n=int(path.stem.split('_')[1]); im=Image.frombytes('RGBA',(256,88),path.read_bytes()); box=im.getbbox()
    if box is None:continue
    sprite=im.crop(box); data=sprite.tobytes();key=(sprite.size,data)
    if key not in seen:
        weapon=names[c];index=counts.get(weapon,0);counts[weapon]=index+1;name=f'{weapon}_{index:02d}'
        rec={'name':name,'width':sprite.width,'height':sprite.height,'sha256_rgba':hashlib.sha256(data).hexdigest(),'observations':[]};seen[key]=rec;frames.append(rec)
        sprite.save(ref/f'{name}.png');dst=art/f'{name}.png'
        if not dst.exists():sprite.resize((sprite.width*4,sprite.height*4),Image.Resampling.NEAREST).save(dst)
    seen[key]['observations'].append({'character':c,'sample':n,'x':box[0]+32,'y':box[1]+40})
(art/'frames.txt').write_text(''.join(f"{r['name']} {r['width']} {r['height']}\n" for r in frames))
(art/'manifest.json').write_text(json.dumps({'source':'retail native VDP visible sprite layer','frames':frames},indent=2)+'\n')
print(f'{len(frames)} distinct frames: {counts}')
