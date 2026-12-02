#!/usr/bin/env python3
"""R335 profiled no-clip renderer stress (no quicksave while profiling).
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


def run(rom, executable, output):
    output=Path(output).resolve()
    rom, executable = str(Path(rom).resolve()), str(Path(executable).resolve())
    assert Path(rom).is_file() and Path(executable).is_file()
    assert shutil.which('Xvfb') and shutil.which('xwininfo')
    number = next(n for n in (range(200, 230) if 'clang' in executable else range(170, 200)) if not Path(f'/tmp/.X11-unix/X{n}').exists())
    display = f':{number}'
    env = dict(os.environ, DISPLAY=display, ZT_AUDIO_DEVICE='null')
    env['ZT_RENDER_PROFILE']='1'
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
            (p/'zt_cheats.cfg').write_text('no_clip=1\ninvincibility=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\nvideo.smooth_presentation=1\n')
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
            time.sleep(1)
            def check():
                assert proc.poll() is None,state()[-6000:]
                assert 'native game stopped' not in state(),state()[-6000:]
                assert not list(game_dir.glob('zt_crash_*')),state()[-6000:]
            def wait_log(token,count):
                for _ in range(150):
                    check()
                    if state().count(token)>count:return
                    time.sleep(.1)
                raise AssertionError(state()[-6000:])
            def move(keys,seconds):
                for sym in keys:key(sym,True)
                try:time.sleep(seconds)
                finally:
                    for sym in keys:key(sym,False)
                check()
            titles=[]
            # Long held inputs, rather than the short save/load intervals in R334.
            for width,height in ((1280,896),(1920,1080)):
                x.XResizeWindow(d,win,width,height);x.XSync(d,0)
                for keys in ((ord('w'),),(ord('a'),),(ord('s'),),(ord('d'),),(ord('w'),0xff53)):
                    move(keys,3.0)
                titles.append(title()[1])
                press(ord('e'),.12);time.sleep(.3);press(ord('r'),.12);time.sleep(.3)
                print(f'PASS {width}x{height}: sustained mixed movement, inventory input',flush=True)
            check()
            text=session(); profile=state();output.write_text(profile)
            masks=[int(m,16) for m in re.findall(r'settings_mask=(0x[0-9a-f]+)',text)]
            assert any(m&0xef==0xef for m in masks),text[-3000:]
            samples=re.findall(r'R216 scratch: attempts=(\d+) failed=(\d+) timeouts=(\d+) budget_skips=(\d+) total_ms=([0-9.]+) max_ms=([0-9.]+) last_steps=(\d+) last_fault=\$([0-9A-Fa-f]+) info=([0-9A-Fa-f]+)',profile)
            assert samples and sum(int(v[0]) for v in samples)>0
            assert any(re.search(r'[1-9][0-9]* columns / [1-9][0-9]* changed pixels',t) and 'Smooth:' in t for t in titles),titles
            print(f'PASS {len(masks)} diagnostic samples; {len(samples)} profiler intervals; attempts={sum(int(v[0]) for v in samples)} failures={sum(int(v[1]) for v in samples)} timeouts={sum(int(v[2]) for v in samples)} max_ms={max(float(v[5]) for v in samples):.3f}',flush=True)
            for v in samples:
                if int(v[1]):print('FAILURE INTERVAL:',v,flush=True)
            for t in titles:print(t,flush=True)
            print('PASS no runtime fault or crash report during observed live session',flush=True)

    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=4: raise SystemExit('usage: test_r335_noclip_profile_x11.py RETAIL_ROM EXECUTABLE PROFILE_LOG')
    run(*sys.argv[1:])
