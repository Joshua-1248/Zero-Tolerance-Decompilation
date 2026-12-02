#!/usr/bin/env python3
import argparse, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image,ImageDraw
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('capture',type=Path);p.add_argument('--sanitize',action='store_true');p.add_argument('--size',nargs=2,type=int,default=(320, 128));a=p.parse_args();root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
 pack=Path(tmp);name=Path('fonts/radio_text.png');ref=pack/'reference'/name;art=pack/name;ref.parent.mkdir(parents=True);art.parent.mkdir(parents=True);shutil.copyfile(root/'hi_res_textures/hud/whole/reference'/name,ref)
 im=Image.new('RGBA',tuple(a.size));d=ImageDraw.Draw(im)
 for g in range(40):
  x=g%10;y=g//10;d.rectangle((x*a.size[0]//10,y*a.size[1]//4,(x+1)*a.size[0]//10-1,(y+1)*a.size[1]//4-1),fill=(g+1,0,160,255))
 im.save(art)
 for cc in ('gcc','clang'):
  exe=root/f'build/test_r278_{cc}'
  if a.sanitize:
   exe=pack/f'san_{cc}';subprocess.run([cc,'-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer','-Isrc','-Isrc/original_c','tests/test_r278_radio.c','src/native_hud_assets_r275.c','-lpng','-o',str(exe)],cwd=root,check=True)
  else:subprocess.run(['make',f'build/test_r278_{cc}'],cwd=root,check=True)
  subprocess.run([str(exe),str(a.rom.resolve()),str((a.capture/'game_96.cram').resolve()),str(pack),str(a.capture.resolve())],check=True)
