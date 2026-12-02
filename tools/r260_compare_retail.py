#!/usr/bin/env python3
"""Build an R259 reference compositor and compare complete sprite output on
R247's sprite-bearing retail routes. Uses private ROM only at runtime."""
import sys, pathlib, zipfile, tempfile, subprocess as sp, os, re
root=pathlib.Path(__file__).resolve().parent.parent
parent,rom=map(pathlib.Path,sys.argv[1:3]); rom=rom.resolve()
slots=[]
for line in (root/'R259_CAMPAIGN_gcc.txt').read_text().splitlines():
    match=re.search(r'slot=([0-9a-f]+).*opaque=(\d+)',line)
    if match and int(match[2]): slots.append(match[1])
with zipfile.ZipFile(parent) as z,tempfile.TemporaryDirectory() as td:
    t=pathlib.Path(td); src=next(n for n in z.namelist() if n.endswith('/src/native_window3d_r176.c'))
    (t/'parent.c').write_bytes(z.read(src))
    for cc in ['gcc','clang']:
        if os.environ.get('ZT_CC',cc)!=cc:continue
        flags=['-O2','-g','-std=c11','-Wall','-Wextra','-Werror','-pedantic','-Isrc','-Isrc/original_c','-ffunction-sections','-fdata-sections']
        obj=t/'parent.o';exe=t/'compare'
        sp.run([cc,*flags,'-c',str(t/'parent.c'),'-o',str(obj)],cwd=root,check=True)
        syms=sp.check_output(['nm','-g','--defined-only',str(obj)],text=True)
        (t/'symbols').write_text(''.join(f'{a[2]} r259_ref_{a[2]}\n' for a in map(str.split,syms.splitlines()) if len(a)==3))
        sp.run(['objcopy','--redefine-syms='+str(t/'symbols'),str(obj)],check=True)
        host=['native_game_r158','native_present_r158','native_direct_controls_r160','native_frame_stability_r161','native_audio_r164','native_sound_chips_r164','native_cheats_r165','native_intro_skip_r165','native_menu_vdp','native_window3d_r176']
        objects=[f'build/{cc}_{n}.o' for n in ['native_view_r158_gen','native_z80_r164_gen','native_game_r208_adapted']]
        sp.run([cc,*flags,'tests/test_r260_retail_compare.c',*[f'src/{n}.c' for n in host],*objects,str(obj),'-Wl,--gc-sections','-pthread','-ldl','-lm','-lcrypto','-o',str(exe)],cwd=root,check=True)
        print(cc,flush=True)
        for slot in slots:sp.run([str(exe),str(rom),slot],cwd=root,env=dict(os.environ,ZT_AUDIO_DEVICE='null'),check=True)
