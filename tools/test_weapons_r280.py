#!/usr/bin/env python3
"""Test arbitrary-size whole weapon replacements against all original and additional native captures."""
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('capture',type=Path);p.add_argument('extra',type=Path);p.add_argument('--sanitize',action='store_true');a=p.parse_args();root=Path(__file__).resolve().parent.parent
src=root/'hi_res_textures/hud/whole'
with tempfile.TemporaryDirectory() as t:
    dst=Path(t);shutil.copytree(src/'reference'/'weapons',dst/'reference'/'weapons');(dst/'weapons').mkdir();shutil.copy(src/'weapons'/'frames.txt',dst/'weapons')
    for i,f in enumerate(sorted((dst/'reference'/'weapons').glob('*.png'))):Image.new('RGBA',(1254+i,107+i),(255,0,255,255)).save(dst/'weapons'/f.name)
    for cc in ('gcc','clang'):
        if a.sanitize:
            exe=dst/f'san_{cc}';subprocess.run([cc,'-O1','-g','-std=c11','-Isrc/original_c','-Isrc','-ffunction-sections','-fdata-sections','-fsanitize=address,undefined','-fno-omit-frame-pointer','tests/test_r280_weapon.c','src/native_hud_assets_r275.c','src/native_menu_vdp.c','-Wl,--gc-sections','-lpng','-o',str(exe)],cwd=root,check=True)
        else:
            exe=root/f'build/test_r280_{cc}';subprocess.run(['make',f'build/test_r280_{cc}'],cwd=root,check=True)
        subprocess.run([str(exe),str(dst),str(a.capture.resolve()),str(a.extra.resolve())],check=True)
