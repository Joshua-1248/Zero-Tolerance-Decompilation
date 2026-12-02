#!/usr/bin/env python3
"""R328 live return from startup and main menu regression.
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


def run(rom, executable, legacy=None):
    rom, executable = str(Path(rom).resolve()), str(Path(executable).resolve())
    assert Path(rom).is_file() and Path(executable).is_file()
    assert shutil.which('Xvfb') and shutil.which('xwininfo')
    number = next(n for n in (range(200, 230) if 'clang' in executable else range(170, 200)) if not Path(f'/tmp/.X11-unix/X{n}').exists())
    display = f':{number}'
    env = dict(os.environ, DISPLAY=display, ZT_AUDIO_DEVICE='null')
    env.pop('ZT_RENDER_PROFILE',None)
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
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=0\nextended_inventory=1\nwindow_resolution_3d=0\nhigh_resolution_textures=0\n')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\nvideo.smooth_presentation=0\n')
            with log.open('w') as out:
                proc = subprocess.Popen([str(Path(legacy).resolve()) if legacy else executable, '--rom', rom], cwd=p, env=env, stdout=subprocess.DEVNULL, stderr=out)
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
            # Invoke from the opening sequence, without the intro skip preference.
            assert '($1442) reached' not in state()
            press(0xffc9,.06);time.sleep(.2)
            press(0xff52,.05);press(0xff52,.05);press(0xff0d,.06);time.sleep(.15)
            press(0xff54,.06);press(0xff0d,.06)
            for _ in range(300):
                if 'R328: returned to original main menu' in state():break
                assert proc.poll() is None,state()[-3000:]
                time.sleep(.1)
            assert 'R328: returned to original main menu' in state(),state()[-3000:]
            assert '($1442) reached' not in state()
            assert (p/'zt_enhancements.cfg').read_text().startswith('skip_intro_parts=0\n')
            assert not (p/'zt_quicksave.dat').exists()
            time.sleep(.4)
            # Main menu itself supports the same return action.
            press(0xffc9,.06);time.sleep(.2)
            press(0xff52,.05);press(0xff52,.05);press(0xff0d,.06);time.sleep(.15)
            press(0xff54,.06);press(0xff0d,.06)
            for _ in range(300):
                if state().count('R328: returned to original main menu')==2:break
                assert proc.poll() is None,state()[-3000:];time.sleep(.1)
            assert state().count('R328: returned to original main menu')==2,state()[-3000:]
            assert '($1442) reached' not in state()
            print('PASS opening sequence and main menu return, intro setting and save absence unchanged',flush=True)


    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv) not in (3,4): raise SystemExit('usage: test_r328_return_menu_x11.py RETAIL_ROM EXECUTABLE [LEGACY_R324]')
    run(*sys.argv[1:])
