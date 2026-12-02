#!/usr/bin/env python3
"""Append retail held-state frames without renaming existing R279 assets."""
import argparse, hashlib, json
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('capture',type=Path);p.add_argument('pack',type=Path);a=p.parse_args()
art=a.pack/'weapons';ref=a.pack/'reference'/'weapons'
m=json.loads((art/'manifest.json').read_text());frames=m['frames'];seen={};counts={}
for r in frames:
    im=Image.open(ref/f"{r['name']}.png").convert('RGBA');key=(im.size,im.tobytes());assert hashlib.sha256(key[1]).hexdigest()==r['sha256_rgba'];seen[key]=r
    name,index=r['name'].rsplit('_',1);counts[name]=max(counts.get(name,0),int(index)+1)
names={2:'mine',4:'fire_extinguisher',7:'hand_grenade',10:'laser_aimed_gun',11:'rocket_launcher',13:'flamethrower',14:'pulse_laser'}
coverage={}
for state,name in names.items():
    paths=sorted(a.capture.glob(f'state{state:02d}_*.rgba'));assert paths
    summary={'state':state,'name':name,'sample_count':len(paths),'blank_samples':[],'distinct_frames':[]}
    for path in paths:
        n=int(path.stem.split('_')[1]);im=Image.frombytes('RGBA',(256,88),path.read_bytes());box=im.getbbox()
        if box is None:summary['blank_samples'].append(n);continue
        sprite=im.crop(box);data=sprite.tobytes();key=(sprite.size,data)
        if key not in seen:
            index=counts.get(name,0);counts[name]=index+1;ident=f'{name}_{index:02d}'
            r={'name':ident,'width':sprite.width,'height':sprite.height,'sha256_rgba':hashlib.sha256(data).hexdigest(),'observations':[]};seen[key]=r;frames.append(r)
            sprite.save(ref/f'{ident}.png');dst=art/f'{ident}.png'
            if not dst.exists():sprite.resize((sprite.width*4,sprite.height*4),Image.Resampling.NEAREST).save(dst)
        r=seen[key];obs={'held_state':state,'sample':n,'x':box[0]+32,'y':box[1]+40}
        if obs not in r['observations']:r['observations'].append(obs)
        if r['name'] not in summary['distinct_frames']:summary['distinct_frames'].append(r['name'])
    coverage[str(state)]=summary
assert len(frames)<=128
m['r280_held_state_coverage']=coverage
(art/'frames.txt').write_text(''.join(f"{r['name']} {r['width']} {r['height']}\n" for r in frames));(art/'manifest.json').write_text(json.dumps(m,indent=2)+'\n')
print(f'{len(frames)} distinct frames; {counts}; samples={sum(x["sample_count"] for x in coverage.values())}')
