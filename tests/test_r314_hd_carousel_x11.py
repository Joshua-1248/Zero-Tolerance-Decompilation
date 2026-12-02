#!/usr/bin/env python3
"""Retail-ROM continuous inventory carousel with edited HD icons, live X11 regression.
Requires Pillow, Xvfb, X11, Xtst and xwininfo. Captures are held only in memory.
"""
import ctypes as C
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time
from PIL import Image, ImageDraw, ImageGrab


def run(rom, executable, asset_root, high):
    asset_root=Path(asset_root).resolve()
    high=int(high)
    assert high in (0,1)
    rom, executable = str(Path(rom).resolve()), str(Path(executable).resolve())
    assert Path(rom).is_file() and Path(executable).is_file()
    assert shutil.which('Xvfb') and shutil.which('xwininfo')
    number = next(n for n in (range(200, 230) if 'clang' in executable else range(170, 200)) if not Path(f'/tmp/.X11-unix/X{n}').exists())
    display = f':{number}'
    env = dict(os.environ, DISPLAY=display, ZT_AUDIO_DEVICE='null', ZT_RENDER_PROFILE='1')
    server = subprocess.Popen(['Xvfb', display, '-screen', '0', '2560x1440x24', '-nolisten', 'tcp'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    x = C.CDLL('libX11.so.6'); xt = C.CDLL('libXtst.so.6')
    x.XOpenDisplay.argtypes = [C.c_char_p]; x.XOpenDisplay.restype = C.c_void_p
    x.XCloseDisplay.argtypes = [C.c_void_p]
    x.XSetInputFocus.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_ulong]
    x.XResizeWindow.argtypes = [C.c_void_p, C.c_ulong, C.c_uint, C.c_uint]
    x.XKeysymToKeycode.argtypes = [C.c_void_p, C.c_ulong]; x.XKeysymToKeycode.restype = C.c_uint
    x.XSync.argtypes = [C.c_void_p, C.c_int]
    xt.XTestFakeKeyEvent.argtypes = [C.c_void_p, C.c_uint, C.c_int, C.c_ulong]
    proc = None; d = None
    try:
        time.sleep(.5); d = x.XOpenDisplay(display.encode()); assert d
        with tempfile.TemporaryDirectory(prefix='zt_r240_x11_') as tmp:
            p = Path(tmp); log = p/'game.log'
            (p/'zt_enhancements.cfg').write_text(f'skip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d={high}\nhigh_resolution_textures=1\n')
            pack=p/'hi_res_textures'/'hud'/'whole'
            colors={}
            for i,src in enumerate(sorted((asset_root/'reference'/'inventory').glob('*.png')),1):
                ref=pack/'reference'/'inventory'/src.name; art=pack/'inventory'/src.name
                ref.parent.mkdir(parents=True,exist_ok=True);art.parent.mkdir(parents=True,exist_ok=True)
                shutil.copy(src,ref)
                color=(255,i*11,253);colors[color]=i
                Image.new('RGBA',(128,128),color+(255,)).save(art)
            assert len(colors)==14
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\nvideo.smooth_presentation=0\n')
            with log.open('w') as out:
                proc = subprocess.Popen([executable, '--rom', rom], cwd=p, env=env, stdout=subprocess.DEVNULL, stderr=out)
            def state():
                return log.read_text(errors='replace')
            def title():
                tree = subprocess.check_output(['xwininfo', '-root', '-tree'], env=env, text=True)
                line = next((line for line in tree.splitlines() if 'Zero Tolerance' in line), '')
                match = re.search(r'0x[0-9a-f]+', line)
                return (int(match.group(), 16) if match else None, line.strip())
            def key(sym, down):
                xt.XTestFakeKeyEvent(d, x.XKeysymToKeycode(d, sym), int(down), 0); x.XSync(d, 0)
            def press(sym, duration=.18):
                key(sym, True); time.sleep(duration); key(sym, False)
            win = None
            for _ in range(100):
                if proc.poll() is not None: break
                win, _ = title()
                if win: break
                time.sleep(.1)
            assert win, state()[-2000:]
            time.sleep(.4) # wait until the X11 window is mapped before focusing
            x.XSetInputFocus(d, win, 2, 0); x.XResizeWindow(d, win, 1280, 896); x.XSync(d, 0)
            time.sleep(2)
            for _ in range(40):
                if '($1442) reached' in state() or proc.poll() is not None: break
                press(0xff0d); time.sleep(.85)
            assert '($1442) reached' in state(), state()[-3000:]
            print(f"{Path(executable).name}: live campaign reached",flush=True)
            time.sleep(1.2)
            assert "pack loaded" in state(),state()[-2000:]
            def hud():
                # Original inventory occupies the top 70 native-scaled pixels.
                im=ImageGrab.grab(bbox=(0,0,1280,148),xdisplay=display).convert('RGB')
                slots=[]
                for x in (40,88,144,200,248):
                    histogram=im.crop((x*4,12,(x+32)*4,140)).getcolors(128*128)
                    ids=[colors[c] for n,c in histogram if c in colors and n>=16]
                    assert len(ids)<=1,ids
                    slots.append(ids[0] if ids else 0)
                return tuple(slots)
            baseline=hud()
            print("HD baseline:",baseline,flush=True)
            assert baseline[2]!=0,baseline
            forward=[]; backward=[]
            for sym,frames in ((ord('e'),forward),(ord('r'),backward)):
                for i in range(15):
                    press(sym,.10); time.sleep(.48)
                    assert proc.poll() is None, state()[-3000:]
                    assert 'native game stopped' not in state(),state()[-3000:]
                    frames.append(hud())
                    expected=(baseline if len(frames)==1 else frames[-2])
                    if sym==ord("e"): assert frames[-1][:4]==expected[1:],(i,expected,frames[-1])
                    else: assert frames[-1][1:]==expected[:4],(i,expected,frames[-1])
                print(f"15 {chr(sym)} presses: {len(set(frames))} distinct HUD captures",flush=True)
            assert len(set(forward))>=5 and len(set(backward))>=5
            assert forward[-1]==baseline, 'Forward circuit did not restore starting HUD'
            assert backward[-1]==baseline, 'Reverse circuit did not restore starting HUD'
            assert backward[:-1]==list(reversed(forward[:-1])), 'Forward and reverse visual paths differ'
            print('PASS live X11 15 forward and 15 reverse inputs; visible HUD wraps and reverses exactly',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=5: raise SystemExit('usage: test_r314_hd_carousel_x11.py RETAIL_ROM EXECUTABLE WHOLE_ASSET_ROOT WINDOW_3D_0_OR_1')
    run(*sys.argv[1:])
