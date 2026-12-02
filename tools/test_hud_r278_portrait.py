#!/usr/bin/env python3
"""Exercise non-integer/aspect-changing HD portraits against five actual retail HUD captures."""
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('capture',type=Path);p.add_argument('--sanitize',action='store_true');p.add_argument('--size',nargs=2,type=int,default=(1024,1536));a=p.parse_args();root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
 pack=Path(tmp);name=Path('portraits/04_thomas_gjoerup.png');ref=pack/'reference'/name;art=pack/name;ref.parent.mkdir(parents=True);art.parent.mkdir(parents=True);shutil.copyfile(root/'hi_res_textures/hud/whole/reference'/name,ref)
 im=Image.new('RGB',tuple(a.size));im.putdata([(255,x%256,y%256) for y in range(im.height) for x in range(im.width)]);im.save(art)
 for cc in ('gcc','clang'):
  exe=pack/f'test_{cc}';flags=['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if a.sanitize else ['-O2','-Wall','-Wextra','-Werror','-pedantic']
  subprocess.run([cc,'-std=c11',*flags,'-Isrc','-Isrc/original_c','tests/test_r278_portrait.c','src/native_hud_assets_r275.c','-lpng','-o',str(exe)],cwd=root,check=True)
  subprocess.run([str(exe),str(a.rom.resolve()),str(a.capture.resolve()),str(pack)],check=True)
