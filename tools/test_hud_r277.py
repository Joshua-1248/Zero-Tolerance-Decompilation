#!/usr/bin/env python3
"""Exercise both large HUD readouts and five original status colors."""
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image, ImageDraw
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('cram',type=Path);p.add_argument('--sanitize',action='store_true');p.add_argument('--size',nargs=2,type=int,default=(320, 192));a=p.parse_args();root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
    pack=Path(tmp);name=Path('fonts/status_numbers.png');ref=pack/'reference'/name;art=pack/name;ref.parent.mkdir(parents=True);art.parent.mkdir(parents=True);shutil.copyfile(root/'hi_res_textures/hud/whole/reference'/name,ref)
    im=Image.new('RGBA',tuple(a.size));draw=ImageDraw.Draw(im)
    for r in range(6):
        for d in range(10):draw.rectangle((d*a.size[0]//10,r*a.size[1]//6,(d+1)*a.size[0]//10-1,(r+1)*a.size[1]//6-1),fill=(r+1,d+1,160,255))
    im.save(art)
    for cc in ('gcc','clang'):
        exe=root/f'build/test_r277_{cc}'
        if a.sanitize:
            exe=pack/f'san_{cc}';subprocess.run([cc,'-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer','-Isrc','-Isrc/original_c','tests/test_r277_status.c','src/native_hud_assets_r275.c','-lpng','-o',str(exe)],cwd=root,check=True)
        else:subprocess.run(['make',f'build/test_r277_{cc}'],cwd=root,check=True)
        subprocess.run([str(exe),str(a.rom.resolve()),str(a.cram.resolve()),str(pack)],check=True)
