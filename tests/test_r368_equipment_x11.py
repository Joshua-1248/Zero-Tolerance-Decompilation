#!/usr/bin/env python3
"""R368: exercise new direct equipment controls with a recovered save.
Requires Xvfb, X11, Xtst and xwininfo. The source save is read-only.
Pass baseline (other cheats off, Escape exit) or matched (save-recorded cheats on, WM close exit).
"""
import ctypes as C
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time


def run(rom, executable, save, scenario):
    save = Path(save).resolve()
    assert scenario in ("baseline", "matched")
    assert hashlib.sha256(save.read_bytes()).hexdigest() == "ccb6ef23f0a2271e6f75041293625ee86888182dc46ff4b16346e16054d7373e"
    assert hashlib.sha256(Path(rom).read_bytes()).hexdigest() == "02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb"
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

            (p/'zt_enhancements.cfg').write_text('smooth_automap=1\nskip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d=1\nhigh_resolution_textures=0\nresponsive_movement=1\nstabilize_frame_rate=1\n')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_cheats.cfg').write_text('no_clip=0\ninvincibility=0\n' if scenario == 'baseline' else 'no_clip=0\ninvincibility=1\ninfinite_health=1\ninfinite_ammo=1\n')
            if scenario == 'matched':
                with (p/'zt_enhancements.cfg').open('a') as cfg: cfg.write('disable_player_knockback=1\n')
            (p/'zt_preferences.cfg').write_text('player_pain_sounds=0\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=240\nvideo.smooth_presentation='+os.environ.get('ZT_TEST_SMOOTH_3D','1')+'\n')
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
            shutil.copy2(save,p/'zt_quicksave.dat')
            press(0xffc6,.15)
            for _ in range(150):
                if 'loaded (fresh gameplay runtime)' in state() or proc.poll() is not None: break
                time.sleep(.1)
            assert 'loaded (fresh gameplay runtime)' in state(),state()[-3000:]
            print('PASS actual save loaded',flush=True)
            # F12 root starts at row zero after Quickload.
            down,up,enter,esc,f12=0xff54,0xff52,0xff0d,0xff1b,0xffc9
            def repeat(key,n):
                for _ in range(n):press(key,.07)
            def expect(text):
                for _ in range(80):
                    if text in state():return
                    time.sleep(.1)
                raise AssertionError(state()[-4000:])
            press(f12);time.sleep(.3);repeat(down,15);press(enter);time.sleep(.2)
            repeat(down,5);press(enter);time.sleep(.2)
            assert 'infinite_items=1' in (p/'zt_cheats.cfg').read_text()
            press(down);press(enter);expect('R367 inventory action 2 kind 14: applied')
            print('PASS live Give All Weapons and Infinite Item Usage preference',flush=True)
            press(f12);time.sleep(.2);press(down);press(enter);time.sleep(.2)
            # Give Item: flashlight is row 4.
            repeat(down,4);press(enter);expect('R367 inventory action 1 kind 6: applied')
            print('PASS live Give Item flashlight',flush=True)
            # The Give Item menu retains its selected row on reopening.
            press(f12);time.sleep(.2);press(down);press(enter);expect('R367 inventory action 1 kind 9: applied')
            press(f12);time.sleep(.2);repeat(up,5);press(enter);expect('R367 inventory action 1 kind 1: applied')
            def action_count(op,kind):
                return state().count(f'R367 inventory action {op} kind {kind}: applied')
            def wait_count(op,kind,wanted):
                for _ in range(80):
                    if action_count(op,kind)>=wanted:break
                    time.sleep(.1)
                assert action_count(op,kind)==wanted,state()[-4000:]
            for sym,kind in [('l',6),('n',9),('b',1)]:
                before=action_count(3,kind)
                press(ord(sym),1.1);wait_count(3,kind,before+1);time.sleep(.25)
                assert action_count(3,kind)==before+1,'held-key repeat'
                press(ord(sym));wait_count(3,kind,before+2)
            print('PASS live L/N/B toggles twice, held keys do not repeat',flush=True)
            # Cycle the actual inventory until one of the toggleable types is selected.
            for attempt in range(18):
                before=sum(action_count(4,k) for k in (1,6,9))
                press(ord('t'));time.sleep(.35)
                if sum(action_count(4,k) for k in (1,6,9))==before+1:break
                press(ord('e'));time.sleep(.35)
            else:raise AssertionError('selected item never toggleable: '+state()[-4000:])
            print('PASS live selected-item binding',flush=True)
            # Open Modern bindings and rebind flashlight (row 16); select the bottom
            # of the long menu first to exercise scrolling, then return to row 16.
            press(f12);time.sleep(.2);press(esc);press(esc);repeat(down,7);press(enter);time.sleep(.2)
            press(up);repeat(up,8);press(enter);press(ord('w'));time.sleep(.2)
            assert 'Binding conflicts with an existing control.' in state()
            press(ord('u'));time.sleep(.2)
            cfg=(p/'zt_modern_controls.cfg').read_text()
            assert 'key18=117\n' in cfg,cfg
            assert 'key19=110\n' in cfg and 'key20=98\n' in cfg and 'key21=116\n' in cfg
            press(esc);press(esc);time.sleep(.3)
            before=action_count(3,6);press(ord('l'));time.sleep(.35);assert action_count(3,6)==before
            press(ord('u'));wait_count(3,6,before+1)
            print('PASS live rebinding, conflict rejection and previous key disabled',flush=True)
            press(esc);assert proc.wait(timeout=15)==0,state()[-2000:]
            assert (p/'zt_quicksave.dat').read_bytes()==save.read_bytes()
            print('PASS clean shutdown and save unchanged',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()
if __name__ == '__main__':
    run(*sys.argv[1:])
