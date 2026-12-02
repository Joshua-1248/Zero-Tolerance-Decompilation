#!/usr/bin/env python3
"""Generate synthetic arbitrary-resolution textures and compare retail snapshots."""
import argparse, os, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('--sanitize',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parent.parent; rom=a.rom.resolve();plain=root/'hi_res_textures/world/sprites'
with tempfile.TemporaryDirectory() as tmp:
    edited=Path(tmp)/'edited';shutil.copytree(plain/'reference',edited/'reference')
    for i,f in enumerate(sorted((edited/'reference').glob('sprite_*.png'))):
        Image.new('RGBA',(1254,1254) if i==0 else (53+i,71+i),(230,20,180,255)).save(edited/f.name)
    for cc in ('gcc','clang'):
        if a.sanitize:
            exe=Path(tmp)/('san_'+cc)
            files=['tests/test_r281_retail.c','src/native_game_r158.c','src/native_present_r158.c','src/native_direct_controls_r160.c','src/native_frame_stability_r161.c','src/native_audio_r164.c','src/native_sound_chips_r164.c','src/native_cheats_r165.c','src/native_intro_skip_r165.c','src/native_menu_vdp.c','src/native_window3d_r176.c','src/native_world_hd_r281.c']+[f'build/{cc}_native_{n}.o' for n in ('view_r158_gen','z80_r164_gen','game_r208_adapted')]
            subprocess.run([cc,'-O1','-g','-std=c11','-Isrc/original_c','-Isrc','-Itests','-ffunction-sections','-fdata-sections','-fsanitize=address,undefined','-fno-omit-frame-pointer',*files,'-Wl,--gc-sections','-pthread','-ldl','-lm','-lcrypto','-lpng','-o',str(exe)],cwd=root,check=True)
            slots=(0,16,43)
        else:
            exe=root/'build'/f'test_r281_retail_{cc}';subprocess.run(['make',f'build/test_r281_retail_{cc}'],cwd=root,check=True);slots=range(48)
        for slot in slots:
            subprocess.run([str(exe),str(rom),f'{slot:02x}',str(plain),str(edited)],env=dict(os.environ,ZT_AUDIO_DEVICE='null'),cwd=root,check=True)
