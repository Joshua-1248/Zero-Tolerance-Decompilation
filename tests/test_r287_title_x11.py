#!/usr/bin/env python3
"""Live title-only pack, odd-size PNG; verify actual presentation counter."""
import os, re, shutil, subprocess, sys, tempfile, time
from pathlib import Path
from PIL import Image
rom,exe,assets=map(lambda x:Path(x).resolve(),sys.argv[1:4]); assert rom.is_file() and exe.is_file()
with tempfile.TemporaryDirectory(prefix='zt287-live-') as tmp:
    p=Path(tmp); pack=p/'hi_res_textures/title'; shutil.copytree(assets/'reference',pack/'reference')
    Image.new('RGBA',(173,89),(255,0,255,255)).save(pack/'title_scroll.png')
    (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nhigh_resolution_hud=1\n')
    d=next(i for i in range(230,250) if not Path(f'/tmp/.X11-unix/X{i}').exists()); env=dict(os.environ,DISPLAY=f':{d}',ZT_AUDIO_DEVICE='null')
    server=subprocess.Popen(['Xvfb',env['DISPLAY'],'-screen','0','1280x896x24','-nolisten','tcp'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    proc=None
    try:
        time.sleep(.5)
        with (p/'log').open('w') as f:
            proc=subprocess.Popen([str(exe),'--rom',str(rom)],cwd=p,env=env,stdout=subprocess.DEVNULL,stderr=f)
            for _ in range(160):
                assert proc.poll() is None, (p/'log').read_text(errors='replace')[-2000:]
                tree=subprocess.check_output(['xwininfo','-root','-tree'],env=env,text=True)
                m=re.search(r'HD Title: ([1-9][0-9]*) pixels',tree)
                if m:
                    assert 'R287 title: pack loaded; 1 edited assets' in (p/'log').read_text(errors='replace')
                    print('PASS live title replacement',m.group(1),'pixels');break
                time.sleep(.15)
            else: raise AssertionError((p/'log').read_text(errors='replace')[-3000:])
    finally:
        if proc:proc.terminate();proc.wait(timeout=5)
        server.terminate();server.wait(timeout=5)
