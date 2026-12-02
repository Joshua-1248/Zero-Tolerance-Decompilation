#!/usr/bin/env python3
"""R328 live return to original main menu regression.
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
            game_dir=p/'game';game_dir.mkdir();test_exe=game_dir/Path(executable).name
            shutil.copy2(executable,test_exe)
            def session():
                files=list(game_dir.glob('zt_session_*.log'));assert len(files)==1,files
                return files[0].read_text()

            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d=0\nhigh_resolution_textures=0\n')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\nvideo.smooth_presentation=0\n')
            with log.open('w') as out:
                proc = subprocess.Popen([str(test_exe), '--rom', rom], cwd=p, env=env, stdout=subprocess.DEVNULL, stderr=out)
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
            cfg=(p/'zt_enhancements.cfg').read_bytes()
            def wait_log(token, previous=0):
                for _ in range(300):
                    if state().count(token)>previous:return
                    assert proc.poll() is None,state()[-3000:]
                    time.sleep(.1)
                raise AssertionError(state()[-3000:])
            def return_menu(cancel=False, first=True):
                press(0xffc9,.07);time.sleep(.2) # F12
                if first:
                    press(0xff52,.05);press(0xff52,.05) # Up twice, row 19
                press(0xff0d,.06);time.sleep(.2) # confirmation; Cancel selected
                if not cancel:press(0xff54,.06)
                count=state().count('R328: returned to original main menu')
                press(0xff0d,.06)
                if cancel:
                    time.sleep(.2);assert state().count('R328: returned to original main menu')==count
                    press(0xffc9,.06);time.sleep(.3)
                else:
                    wait_log('R328: returned to original main menu',count);time.sleep(.6)
                assert proc.poll() is None,state()[-3000:]
            # Observe a heartbeat after pausing, with no advancement in VBlank.
            press(0xffc9,.07);time.sleep(.3)
            paused=session().split('event=f12_paused')[-1]
            assert 'stage=0x0000000000000005' in paused,paused
            time.sleep(4.2)
            paused=session().split('event=f12_paused')[-1]
            chunks=paused.split('event=heartbeat')[1:]
            assert len(chunks)>=2,paused
            frames=[re.search(r'last_vblank_low32=(0x[0-9a-f]+)',c).group(1) for c in chunks]
            assert len(set(frames))==1,frames
            assert all('stage=0x0000000000000005' in c for c in chunks),paused
            print('PASS paused heartbeat without advancing gameplay',flush=True)
            press(0xffc9,.07);time.sleep(.3)
            return_menu(cancel=True)
            assert hud()==baseline,'cancel altered HUD'
            print('PASS confirmation defaults to Cancel; game still active',flush=True)
            return_menu(first=False)
            assert hud()!=baseline,'returned screen still shows gameplay HUD'
            assert (p/'zt_quicksave.dat').read_bytes()==data
            assert (p/'zt_enhancements.cfg').read_bytes()==cfg
            print('PASS return to original main menu; save and config unchanged',flush=True)
            count=state().count('loaded (fresh gameplay runtime)')
            press(0xffc6,.14);wait_log('loaded (fresh gameplay runtime)',count);time.sleep(.4)
            assert hud()==baseline,'F9 after return failed to restore HUD'
            print('PASS F9 from returned menu restores saved HUD',flush=True)
            return_menu()
            count=state().count('($1442) reached')
            for _ in range(40):
                if state().count('($1442) reached')>count:break
                press(0xff0d);time.sleep(.5)
            assert state().count('($1442) reached')>count,state()[-3000:]
            assert (p/'zt_quicksave.dat').read_bytes()==data
            assert 'native game stopped' not in state()
            print('PASS second return and original New Game; no game fault',flush=True)
            text=session()
            for marker in ('quicksave_complete','return_menu_begin','runtime_replace_begin','return_menu_complete','quickload_begin','quickload_complete','f12_resumed'):
                assert f'event={marker}' in text,marker
            assert text.count('event=return_menu_complete')==2
            assert text.count('event=runtime_replace_begin')==3
            assert 'revision=R337\n' in text and 'host_phase=' in text
            assert not list(p.glob('zt_session_*.log'))
            print('PASS diagnostic transaction markers and executable-relative placement',flush=True)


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
