#!/usr/bin/env python3
"""Extend an existing R281 pack with source-verified fired-weapon captures.
Never overwrite existing editing PNGs or reassign original art IDs.
"""
import argparse, hashlib, json, re, subprocess, sys, tempfile, shutil
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('pack',type=Path);p.add_argument('logs',type=Path,nargs='+');a=p.parse_args()
rom=a.rom.read_bytes();sha=hashlib.sha256(rom).hexdigest();assert sha=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
m=json.loads((a.pack/'manifest.json').read_text());assert m['rom_sha256']==sha
existing={r['rom_offset']:r for r in m['sprites']}; observations={}
for log in a.logs:
 for line in log.read_text().splitlines():
  q=re.match(r'ART ([0-9a-f]{6}) .* state=(\d+) frame=(\d+)$',line)
  if q:observations.setdefault(int(q[1],16),set()).add((int(q[2]),int(q[3])))
with tempfile.TemporaryDirectory() as t:
 out=Path(t);subprocess.run([sys.executable,str(Path(__file__).with_name('extract_world_r281.py')),str(a.rom),str(out),*map(str,a.logs)],check=True)
 extra=json.loads((out/'manifest.json').read_text());added=[]
 for r in extra['sprites']:
  addr=r['rom_offset'];name=r['file'];assert addr in observations
  if addr not in existing:
   for base in ('reference',''):
    dst=a.pack/base/name
    if not dst.exists():shutil.copyfile(out/base/name,dst)
   m['sprites'].append(r);existing[addr]=r;added.append(addr)
  r=existing[addr];r['r283_weapon_state_observations']=[dict(state=k,first_sample=f) for k,f in sorted(observations[addr])]
  assert hashlib.sha256(rom[addr:addr+512]).hexdigest()==r['source_sha256']
 m['sprites'].sort(key=lambda x:x['rom_offset']);(a.pack/'manifest.json').write_text(json.dumps(m,indent=2)+'\n')
 print('Added:',*[f'{x:06x}' for x in added],'; total',len(m['sprites']))
