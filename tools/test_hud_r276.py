#!/usr/bin/env python3
"""Check all 14 item IDs, 5 positions and 100 values with one edited font atlas."""
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image,ImageDraw
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('cram',type=Path);p.add_argument('--sanitize',action='store_true');p.add_argument('--size',nargs=2,type=int,default=(160, 24));a=p.parse_args();root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
    pack=Path(tmp);name=Path('fonts/inventory_quantity.png');ref=pack/'reference'/name;art=pack/name;ref.parent.mkdir(parents=True);art.parent.mkdir(parents=True);shutil.copyfile(root/'hi_res_textures/hud/whole/reference'/name,ref)
    im=Image.new('RGBA',tuple(a.size));d=ImageDraw.Draw(im)
    for n in range(10):d.rectangle((n*a.size[0]//10,0,(n+1)*a.size[0]//10-1,a.size[1]-1),fill=(n+1,0,160,255))
    im.save(art)
    for cc in ('gcc','clang'):
        exe=root/f'build/test_r276_{cc}'
        if a.sanitize:
            exe=pack/f'san_{cc}';subprocess.run([cc,'-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer','-Isrc','-Isrc/original_c','tests/test_r276_quantity.c','src/native_hud_assets_r275.c','-lpng','-o',str(exe)],cwd=root,check=True)
        else:subprocess.run(['make',f'build/test_r276_{cc}'],cwd=root,check=True)
        subprocess.run([str(exe),str(a.rom.resolve()),str(a.cram.resolve()),str(pack)],check=True)
