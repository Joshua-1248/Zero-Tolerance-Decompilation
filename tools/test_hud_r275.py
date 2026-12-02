#!/usr/bin/env python3
"""Create temporary edited whole-asset packs and run both fixture binaries."""
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('cram',type=Path);a=p.parse_args();root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
    base=Path(tmp)
    for kind in ('inventory','portraits'):
        pack=base/kind
        for ref in (root/'hi_res_textures/hud/whole/reference'/kind).glob('*.png'):
            r=pack/'reference'/kind/ref.name;out=pack/kind/ref.name;r.parent.mkdir(parents=True,exist_ok=True);out.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(ref,r)
            with Image.open(ref) as im: Image.new('RGBA',(im.width*4,im.height*4),(255,0,255,255)).save(out)
    for cc in ('gcc','clang'):
        subprocess.run(['make',f'build/test_r275_{cc}'],cwd=root,check=True)
        subprocess.run([str(root/f'build/test_r275_{cc}'),str(a.rom.resolve()),str(a.cram.resolve()),str(base/'inventory'),str(base/'portraits')],check=True)
