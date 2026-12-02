#!/usr/bin/env python3
"""Merge extra renderer-observed original world cells without overwriting edits."""
import argparse,hashlib,json,subprocess,sys,tempfile,shutil
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('pack',type=Path);p.add_argument('logs',type=Path,nargs='+');a=p.parse_args()
rom=a.rom.read_bytes();sha=hashlib.sha256(rom).hexdigest();m=json.loads((a.pack/'manifest.json').read_text());assert m['rom_sha256']==sha
old={r['rom_offset']:r for r in m['sprites']}
with tempfile.TemporaryDirectory() as t:
 out=Path(t);subprocess.run([sys.executable,str(Path(__file__).with_name('extract_world_r281.py')),str(a.rom),str(out),*map(str,a.logs)],check=True)
 added=[]
 for r in json.loads((out/'manifest.json').read_text())['sprites']:
  addr=r['rom_offset'];name=r['file'];assert hashlib.sha256(rom[addr:addr+512]).hexdigest()==r['source_sha256']
  if addr in old:continue
  r['provenance']='R284 extended retail original raster trace; address observed, actor identity and multi-part grouping not inferred'
  for sub in ('reference',''):
   dst=a.pack/sub/name
   if not dst.exists():shutil.copyfile(out/sub/name,dst)
  m['sprites'].append(r);added.append(addr)
 m['sprites'].sort(key=lambda x:x['rom_offset']);(a.pack/'manifest.json').write_text(json.dumps(m,indent=2)+'\n')
 print('Added',len(added),'records; total',len(m['sprites']))
