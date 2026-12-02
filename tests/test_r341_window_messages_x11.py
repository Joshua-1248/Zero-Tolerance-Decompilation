#!/usr/bin/env python3
"""R341: validate X11 close-message handling with the reported save.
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

            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d=1\nhigh_resolution_textures=0\nresponsive_movement=1\nstabilize_frame_rate=1\n')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_cheats.cfg').write_text('no_clip=0\ninvincibility=0\n' if scenario == 'baseline' else 'no_clip=0\ninvincibility=1\ninfinite_health=1\ninfinite_ammo=1\n')
            if scenario == 'matched':
                with (p/'zt_enhancements.cfg').open('a') as cfg: cfg.write('disable_player_knockback=1\n')
            (p/'zt_preferences.cfg').write_text('player_pain_sounds=0\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=240\nvideo.smooth_presentation=1\n')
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
            x.XResizeWindow(d,win,1920,1080);x.XSync(d,0)
            class Client(C.Structure):
                _fields_=[('type',C.c_int),('serial',C.c_ulong),('send_event',C.c_int),('display',C.c_void_p),('window',C.c_ulong),('message_type',C.c_ulong),('format',C.c_int),('data',C.c_long*5)]
            class Destroy(C.Structure):
                _fields_=[('type',C.c_int),('serial',C.c_ulong),('send_event',C.c_int),('display',C.c_void_p),('event',C.c_ulong),('window',C.c_ulong)]
            class Event(C.Union):
                _fields_=[('client',Client),('destroy',Destroy),('pad',C.c_long*24)]
            x.XInternAtom.argtypes=[C.c_void_p,C.c_char_p,C.c_int];x.XInternAtom.restype=C.c_ulong
            x.XSendEvent.argtypes=[C.c_void_p,C.c_ulong,C.c_int,C.c_long,C.POINTER(Event)];x.XSendEvent.restype=C.c_int
            x.XDefaultRootWindow.argtypes=[C.c_void_p];x.XDefaultRootWindow.restype=C.c_ulong
            wm=x.XInternAtom(d,b'WM_PROTOCOLS',0);delete=x.XInternAtom(d,b'WM_DELETE_WINDOW',0)
            other=x.XInternAtom(d,b'ZT_TEST_UNRELATED_MESSAGE',0);root=x.XDefaultRootWindow(d)
            def message(kind,fmt,target,payload):
                ev=Event();ev.client.type=33;ev.client.window=target;ev.client.message_type=kind;ev.client.format=fmt;ev.client.data[0]=payload
                assert x.XSendEvent(d,win,0,0,C.byref(ev));x.XSync(d,0)
            def fake_destroy(target):
                ev=Event();ev.destroy.type=17;ev.destroy.event=win;ev.destroy.window=target
                assert x.XSendEvent(d,win,0,0,C.byref(ev));x.XSync(d,0)
            def alive(label):
                time.sleep(.35)
                assert proc.poll() is None and title()[0]==win, f'{label}: window closed, exit={proc.poll()}\n'+state()[-2000:]
                assert not list(game_dir.glob('zt_crash_*')),state()[-2000:]
                print('PASS ignored '+label,flush=True)
            message(other,32,win,delete);alive('unrelated message type')
            message(wm,8,win,delete);alive('incorrect message format')
            message(wm,32,root,delete);alive('incorrect target window')
            message(wm,32,win,other);alive('unrelated WM protocol')
            fake_destroy(root);alive('unrelated DestroyNotify')
            fake_destroy(win);alive('synthetic DestroyNotify')
            patterns=[(ord('w'),ord('f')),(ord('d'),),(ord('s'),ord('f')),(ord('a'),),(ord('e'),),(ord('r'),),(ord('w'),0xff53),(ord('f'),)]
            for i in range(12):
                if i%3==0:
                    w,h=((2560,1440),(1280,896),(1920,1080),(2560,1440))[i//3]
                    x.XResizeWindow(d,win,w,h);x.XSync(d,0)
                for k in patterns[i%len(patterns)]:key(k,True)
                time.sleep(.65)
                for k in patterns[i%len(patterns)]:key(k,False)
                assert proc.poll() is None,state()[-4000:]
                assert not list(game_dir.glob('zt_crash_*')),state()[-4000:]
            print('PASS 12 mixed gameplay intervals and four resize requests',flush=True)
            if scenario=='matched':
                message(wm,32,win,delete);expected='window_close_requested'
            else:
                press(0xff1b);expected='escape_exit'
            assert proc.wait(timeout=15)==0,state()[-4000:]
            assert expected in session(),session()[-5000:]
            reports=list(game_dir.glob('zt_process_*.log'));assert len(reports)==1
            report=reports[0].read_text();assert 'termination_class=clean_main_return' in report,report[-5000:]
            assert (p/'zt_quicksave.dat').read_bytes()==save.read_bytes()
            print(f'PASS {expected} clean shutdown; uploaded save unchanged',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=5: raise SystemExit('usage: test_r341_window_messages_x11.py RETAIL_ROM EXECUTABLE REPORTED_SAVE baseline|matched')
    run(*sys.argv[1:])
