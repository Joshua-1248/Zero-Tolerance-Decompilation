#!/usr/bin/env python3
"""Private retail-ROM X11 smoke test of actual high-res/smooth presentation.
The ROM and any artwork are never saved or distributed. Requires Xvfb, X11,
Xtst and xwininfo. A failed visual diagnostic is not hidden by the test.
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


def run(rom, executable, depth=24, width=2560, height=1440):
    rom, executable = str(Path(rom).resolve()), str(Path(executable).resolve())
    assert Path(rom).is_file() and Path(executable).is_file()
    assert shutil.which('Xvfb') and shutil.which('xwininfo')
    number = next(n for n in range(170, 200) if not Path(f'/tmp/.X11-unix/X{n}').exists())
    display = f':{number}'
    env = dict(os.environ, DISPLAY=display, ZT_AUDIO_DEVICE='null', ZT_RENDER_PROFILE='1')
    server = subprocess.Popen(['Xvfb', display, '-screen', '0', f'{width}x{height}x{depth}', '-nolisten', 'tcp'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    x = C.CDLL('libX11.so.6'); xt = C.CDLL('libXtst.so.6')
    x.XOpenDisplay.argtypes = [C.c_char_p]; x.XOpenDisplay.restype = C.c_void_p
    x.XCloseDisplay.argtypes = [C.c_void_p]
    x.XSetInputFocus.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_ulong]
    x.XResizeWindow.argtypes = [C.c_void_p, C.c_ulong, C.c_uint, C.c_uint]
    x.XKeysymToKeycode.argtypes = [C.c_void_p, C.c_ulong]; x.XKeysymToKeycode.restype = C.c_uint
    x.XClearArea.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_int, C.c_uint, C.c_uint, C.c_int]
    x.XSync.argtypes = [C.c_void_p, C.c_int]
    xt.XTestFakeKeyEvent.argtypes = [C.c_void_p, C.c_uint, C.c_int, C.c_ulong]
    proc = None; d = None
    try:
        time.sleep(.5); d = x.XOpenDisplay(display.encode()); assert d
        with tempfile.TemporaryDirectory(prefix='zt_r261_x11_') as tmp:
            p = Path(tmp); log = p/'game.log'
            destripe = os.environ.get('ZT_TEST_DESTRIPE') == '1'
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nwindow_resolution_3d=1\nstabilize_frame_rate=1\n' + ('remove_vertical_striping=1\n' if destripe else ''))
            (p/'zt_video.cfg').write_text('video.presentation_hz=240\nvideo.smooth_presentation=1\n')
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
            x.XSetInputFocus(d, win, 2, 0); x.XResizeWindow(d, win, width, height); x.XSync(d, 0)
            time.sleep(2)
            for _ in range(40):
                if '($1442) reached' in state() or proc.poll() is not None: break
                press(0xff0d); time.sleep(.85)
            assert '($1442) reached' in state(), state()[-3000:]
            print(f'{Path(executable).name}: original retail gameplay reached, options stable=1 high=1 smooth=1, {width}x{height}x{depth} Xvfb', flush=True)
            samples = []
            for sym in (None, 0xff52, 0xff53, None):
                if sym: key(sym, True)
                for _ in range(3):
                    # Repeated exposure requests, without resizing the viewport.
                    for _ in range(5):
                        x.XClearArea(d, win, 200, 200, 96, 96, 1)
                        x.XSync(d, 0)
                        time.sleep(.21)
                    assert proc.poll() is None, state()[-3000:]
                    _, line = title(); samples.append(line); print(line, flush=True)
                if sym: key(sym, False)
            data = state()
            profile = [line for line in data.splitlines() if line.startswith(('R216 window3d:', 'R216 state:', 'R216 scratch:', 'R216 performance:', 'R240 pacing:'))]
            for line in profile[-48:]: print(line)
            high = sum('composited' in s and re.search(r'[1-9][0-9]* changed pixels', s) is not None for s in samples)
            smooth = sum('Smooth: replay' in s for s in samples)
            print(f'RETAIL_DIAGNOSTIC samples={len(samples)} high_res={high} smooth_replay={smooth}')
            assert 'native game stopped' not in data and 'original game stopped' not in data
            assert high == len(samples), 'High-resolution frame missing'
            pacing = [tuple(map(int, m)) for m in re.findall(r'R240 pacing: enabled=(\d+) active=(\d+) on_deadline=(\d+) missed=(\d+) idle_vblanks=(\d+)', data)]
            active = [p for p in pacing if p[0] == p[1] == 1 and p[2] > 0]
            assert active and all(p[3] == 0 for p in active), pacing
            print('R240 saved stabilizer active; final deadline counters:', active[-1])
            assert smooth == len(samples), 'Scratch smooth replay missing'
            if destripe:
                assert all('Destripe:' in line for line in samples), samples
                assert any(re.search(r'Destripe: [1-9][0-9]* pixels', line) for line in samples), samples
                print('PASS R265 saved stripe enhancement active in completed high-resolution viewport')
            print('PASS R261 retail saved stabilizer, high-res output and scratch replay under 60 exposure requests')
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv) not in (3,6): raise SystemExit('usage: test_r261_repaint_x11.py RETAIL_ROM EXECUTABLE [DEPTH WIDTH HEIGHT]')
    run(*sys.argv[1:3], *map(int,sys.argv[3:]))
