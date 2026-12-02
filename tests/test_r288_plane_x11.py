#!/usr/bin/env python3
"""Retail-ROM world-sprite PNG worker integration test.
Requires Pillow, Xvfb, X11, Xtst and xwininfo. Synthetic test artwork is temporary.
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


def run(rom, executable, asset_root, replacement, output):
    asset_root=Path(asset_root).resolve(); replacement=Path(replacement).resolve(); output=Path(output).resolve()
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
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nwindow_resolution_3d=0\nstabilize_frame_rate=1\nremove_vertical_striping=1\nsmooth_gradients=1\nhigh_resolution_textures=16\n')
            pack=p/'hi_res_textures'/'world'/'planes'
            (pack/'reference').mkdir(parents=True)
            shutil.copy2(asset_root/'reference'/replacement.name,pack/'reference'/replacement.name)
            shutil.copy2(replacement,pack/replacement.name)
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
            def wait_for(pred):
                for _ in range(100):
                    assert proc.poll() is None, state()[-2000:]
                    if pred(): return
                    time.sleep(.1)
                raise AssertionError(state()[-2000:])
            def tap(sym):
                press(sym,.075); time.sleep(.10)
            # First-map route contains distant actors; exercise turns and walking
            # if the initial view does not contain a proven opaque store.
            for _ in range(35):
                if re.search(r'HD World: [1-9][0-9]* pixels',title()[1]):break
                press(0xff52,.23);time.sleep(.2)
                if re.search(r'HD World: [1-9][0-9]* pixels',title()[1]):break
                press(0xff53,.22);time.sleep(.2)
            wait_for(lambda: re.search(r'R285 plane patterns: [1-9][0-9]* edited assets',state()) and 'R281 world sprites: 0 edited assets' in state() and re.search(r'HD World: [1-9][0-9]* pixels',title()[1]))
            print(Path(executable).name,'live plane pattern writes:',title()[1],flush=True)
            assert 'HD HUD:' not in title()[1]
            ImageGrab.grab(bbox=(0,0,1280,896),xdisplay=display).save(output)
            # At 1280x896 the native image is exactly 4x. A continuous floor
            # strip in the lower viewport must match the supplied row color.
            im=Image.open(output).convert('RGB'); art=Image.open(replacement).convert('RGB')
            colors=set(art.getdata()); crop=im.crop((128,320,1152,512))
            count=sum(px in colors for px in crop.getdata()); assert count>1000, count
            print('Screenshot pixels matching supplied art colors:',count,flush=True)
            tap(0xffc9)
            for _ in range(3): tap(0xff52)
            tap(0xff0d)
            for _ in range(6): tap(0xff54)
            tap(0xff0d) # enter High-Resolution Textures submenu
            ImageGrab.grab(bbox=(0,0,1280,896),xdisplay=display).save(output.with_name(output.stem+'-menu.png'))
            for _ in range(4): tap(0xff54)
            tap(0xff0d); tap(0xffc9)
            wait_for(lambda:'HD World:' not in title()[1] and 'HD HUD:' not in title()[1]);assert 'high_resolution_textures=0' in (p/'zt_enhancements.cfg').read_text()
            print('PASS R288 live supplied plane-only pack, automatic 3D, independent submenu disable and saved config',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=6: raise SystemExit('usage: test_r288_plane_x11.py RETAIL_ROM EXECUTABLE PLANE_ROOT REPLACEMENT OUTPUT_PNG')
    run(*sys.argv[1:])
