#!/usr/bin/env python3
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('captures',type=Path);p.add_argument('--sanitize',action='store_true');p.add_argument('--sustained',action='store_true');a=p.parse_args();root=Path(__file__).resolve().parent.parent;src=root/'hi_res_textures/hud/whole'
with tempfile.TemporaryDirectory() as t:
    dst=Path(t);shutil.copytree(src/'reference'/'weapons_full',dst/'reference'/'weapons_full');(dst/'weapons_full').mkdir();shutil.copy(src/'weapons_full'/'frames.txt',dst/'weapons_full')
    for i,f in enumerate(sorted((dst/'reference'/'weapons_full').glob('*.png'))):
        w,h=(1254,1254) if f.stem=='handgun' else (37+i,59+i);im=Image.new('RGBA',(w,h));im.putdata([(255,0,255,255) if x<w//2 else (0,255,255,255) if y<h//2 else (255,255,0,255) for y in range(h) for x in range(w)]);im.save(dst/'weapons_full'/f.name)
    for cc in ('gcc','clang'):
        exe=dst/f'test_{cc}';flags=['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if a.sanitize else ['-O2','-g'];subprocess.run([cc,*flags,'-std=c11','-Wall','-Wextra','-Werror','-pedantic','-Isrc/original_c','-Isrc','-ffunction-sections','-fdata-sections','tests/test_r282_weapon.c','src/native_hud_assets_r275.c','src/native_menu_vdp.c','-Wl,--gc-sections','-lpng','-o',str(exe)],cwd=root,check=True);subprocess.run([str(exe),str(a.rom.resolve()),str(dst),str(a.captures.resolve()),*(['--sustained'] if a.sustained else [])],check=True)
