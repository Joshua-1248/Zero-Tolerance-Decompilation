#!/usr/bin/env python3
"""Retail-ROM HUD capture and PNG replacement integration test. Optional capture export.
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
from PIL import Image, ImageDraw


def run(rom, executable, export=None):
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
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nwindow_resolution_3d=1\nstabilize_frame_rate=1\n')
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
            time.sleep(1); tap(0xffc9)
            for _ in range(3): tap(0xff52)
            tap(0xff0d)
            for _ in range(7): tap(0xff54)
            tap(0xff0d); tap(0xffc9)
            capture=p/'hud_capture'; wait_for(lambda: (capture/'id_card_signature'/'replacement.png').exists()); time.sleep(.4)
            component=capture/'frame_top_left'
            ref=Image.open(component/'reference.png').convert('RGBA'); art=Image.open(component/'replacement.png').convert('RGBA')
            assert ref.size==(32,40) and art.size==(128,160)
            assert len(list(capture.glob('*/reference.png')))==40 and not (capture/'reference.png').exists()
            if export: shutil.copytree(capture,export)
            candidates=[]
            for by in range(0,40,8):
                for bx in range(0,32,8):
                    pix=list(ref.crop((bx,by,bx+8,by+8)).getdata())
                    if all(q[3]==255 for q in pix): candidates.append((bx,by))
            assert candidates; bx,by=candidates[0]
            pack=p/'hi_res_textures'/'hud'/'frame_top_left'; pack.mkdir(parents=True); shutil.copy(component/'reference.png',pack/'reference.png')
            test=Image.new('RGBA',art.size); draw=ImageDraw.Draw(test)
            for col in range(32): draw.line((bx*4+col,by*4,bx*4+col,by*4+31),fill=(255,0,255,255) if col%2==0 else (0,255,255,255))
            test.save(pack/'replacement.png')
            tap(0xffc9); tap(0xff52); tap(0xff0d); tap(0xffc9)
            wait_for(lambda: 'pack loaded' in state() and re.search(r'HD HUD: [1-9][0-9]* pixels',title()[1]))
            x.XGetImage.argtypes=[C.c_void_p,C.c_ulong,C.c_int,C.c_int,C.c_uint,C.c_uint,C.c_ulong,C.c_int]; x.XGetImage.restype=C.c_void_p
            x.XGetPixel.argtypes=[C.c_void_p,C.c_int,C.c_int];x.XGetPixel.restype=C.c_ulong
            x.XDestroyImage.argtypes=[C.c_void_p]
            def grab():
                im=x.XGetImage(d,win,bx*4,by*4,2,1,C.c_ulong(-1).value,2); assert im
                pix=[x.XGetPixel(im,i,0)&0xffffff for i in range(2)];x.XDestroyImage(im);return pix
            assert grab()==[0xff00ff,0x00ffff],(bx,by,title(),grab())
            print(Path(executable).name,'native HUD capture and true 4x subpixel PNG replacement verified:',title()[1],flush=True)
            tap(0xffc9); tap(0xff0d); tap(0xffc9)
            wait_for(lambda:'HD HUD:' not in title()[1]); assert grab()[0]!=0xff00ff
            assert 'high_resolution_hud=0' in (p/'zt_enhancements.cfg').read_text()
            print('PASS R274 live F12 capture, load, real window pixels, disable, saved config',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv) not in (3,4): raise SystemExit('usage: test_r274_hud_x11.py RETAIL_ROM EXECUTABLE [CAPTURE_DIRECTORY]')
    run(*sys.argv[1:])
