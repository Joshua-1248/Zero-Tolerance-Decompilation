#!/usr/bin/env python3
"""R325 live F5/F9 global quickload regression.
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
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d=0\nhigh_resolution_textures=0\n')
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
            time.sleep(2)
            for _ in range(40):
                if '($1442) reached' in state() or proc.poll() is not None: break
                press(0xff0d); time.sleep(.85)
            assert '($1442) reached' in state(), state()[-3000:]
            print(f"{Path(executable).name}: live campaign reached",flush=True)
            time.sleep(.7)
            def hud():
                # Original inventory occupies the top 70 native-scaled pixels.
                return ImageGrab.grab(bbox=(0,0,1280,148),xdisplay=display).tobytes()
            baseline=hud()
            press(0xffc2,.15) # F5
            for _ in range(60):
                if (p/'zt_quicksave.dat').exists() and 'Quicksave/Quickload: saved' in state(): break
                time.sleep(.1)
            assert (p/'zt_quicksave.dat').exists(),state()[-10000:]
            assert (p/'zt_quicksave.dat').stat().st_size>100000,state()[-3000:]
            assert 'Quicksave/Quickload: saved' in state(),state()[-3000:]
            data=(p/'zt_quicksave.dat').read_bytes()
            press(ord('e'),.14);time.sleep(.65)
            assert hud()!=baseline,'selection did not change'
            press(0xffc6,.15) # F9
            for _ in range(60):
                if 'Quicksave/Quickload: loaded' in state(): break
                time.sleep(.1)
            assert 'Quicksave/Quickload: loaded' in state(),state()[-3000:]
            time.sleep(.4)
            assert hud()==baseline,'restored carousel differs from saved'
            bad=bytearray(data);bad[400]^=1;(p/'zt_quicksave.dat').write_bytes(bad)
            press(0xffc6,.15)
            for _ in range(60):
                if 'Quicksave/Quickload: load rejected' in state(): break
                time.sleep(.1)
            assert 'Quicksave/Quickload: load rejected' in state(),state()[-3000:]
            assert proc.poll() is None and 'native game stopped' not in state()
            print('PASS F5 persistent save, F9 restores carousel, corrupt save rejected; no game fault',flush=True)
            (p/'zt_quicksave.dat').write_bytes(data)
            press(0xff1b,.10);proc.wait(timeout=6);assert proc.returncode==0
            # Save was made with extended inventory On. Restart with it Off,
            # plus different dynamic options; the saved bank must survive.
            cfg='skip_intro_parts=1\nextended_inventory=0\nwindow_resolution_3d=0\nhigh_resolution_textures=0\nresponsive_movement=1\ndisable_player_knockback=1\n'
            (p/'zt_enhancements.cfg').write_text(cfg)
            (p/'zt_preferences.cfg').write_text('player_pain_sounds=0\n')
            with log.open('w') as out:
                proc = subprocess.Popen([executable,'--rom',rom],cwd=p,env=env,stdout=subprocess.DEVNULL,stderr=out)
            win=None
            for _ in range(100):
                if proc.poll() is not None: break
                win,_=title()
                if win:break
                time.sleep(.1)
            assert win,state()[-3000:]
            time.sleep(.4);x.XSetInputFocus(d,win,2,0);x.XResizeWindow(d,win,1280,896);x.XSync(d,0)
            time.sleep(2)
            assert '($1442) reached' not in state(),state()[-3000:]
            press(0xffc6,.14)
            for _ in range(60):
                if 'Quicksave/Quickload: loaded' in state():break
                time.sleep(.1)
            assert 'loaded (fresh gameplay runtime)' in state(),state()[-3000:]
            time.sleep(.4);assert hud()==baseline,'title load HUD mismatch'
            assert (p/'zt_enhancements.cfg').read_text()==cfg,'load rewrote user configuration'
            assert '($1442) reached' in state(),state()[-3000:]
            print('PASS restart with opposite inventory setting and different preferences; F9 restores saved HUD, config unchanged',flush=True)
            press(ord('e'),.14);time.sleep(.65);assert hud()!=baseline
            press(0xffc9,.05);time.sleep(.2)
            before=state().count('loaded (fresh gameplay runtime)')
            press(0xffc6,.14)
            for _ in range(60):
                if state().count('loaded (fresh gameplay runtime)')>before:break
                time.sleep(.1)
            assert state().count('loaded (fresh gameplay runtime)')>before,state()[-3000:]
            time.sleep(.4);assert hud()==baseline,'F12 load HUD mismatch'
            assert proc.poll() is None and 'native game stopped' not in state()
            print('PASS F9 from F12 menu, resumes saved gameplay',flush=True)


    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv) not in (3,4): raise SystemExit('usage: test_r325_global_quickload_x11.py RETAIL_ROM EXECUTABLE [LEGACY_R324]')
    run(*sys.argv[1:])
