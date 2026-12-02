#!/usr/bin/env python3
"""R152 exact-ROM GUI F12 overlay smoke; never captures/distributes game art.
Checks the host overlay's real X11 pixels and that Esc exits only the overlay.
"""
import ctypes
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path


def verify(rom, programs):
    assert Path(rom).is_file()
    for tool in ('Xvfb', 'xwininfo'):
        assert shutil.which(tool), f'Missing {tool}'
    n = next(i for i in range(150, 200)
             if not Path(f'/tmp/.X11-unix/X{i}').exists())
    env = dict(os.environ, DISPLAY=f':{n}', ZT_R163_STAGED_FRONTEND='1', ZT_NO_AUDIO='1')
    srv = subprocess.Popen(['Xvfb', f':{n}', '-screen', '0', '800x600x24',
                            '-nolisten', 'tcp'], stdout=subprocess.DEVNULL,
                           stderr=subprocess.DEVNULL)
    link = Path(programs[0]).resolve().parent / 'ZT_R152_TEMP_AUTODETECT_REFERENCE.bin'
    assert len({Path(p).resolve().parent for p in programs}) == 1
    assert not link.exists() and not link.is_symlink()
    x = ctypes.CDLL('libX11.so.6')
    xtst = ctypes.CDLL('libXtst.so.6')
    x.XOpenDisplay.argtypes = [ctypes.c_char_p]
    x.XOpenDisplay.restype = ctypes.c_void_p
    x.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
    x.XKeysymToKeycode.restype = ctypes.c_uint
    x.XSetInputFocus.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
                                 ctypes.c_int, ctypes.c_ulong]
    x.XGetImage.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_int,
                            ctypes.c_int, ctypes.c_uint, ctypes.c_uint,
                            ctypes.c_ulong, ctypes.c_int]
    x.XGetImage.restype = ctypes.c_void_p
    x.XGetPixel.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int]
    x.XGetPixel.restype = ctypes.c_ulong
    x.XDestroyImage.argtypes = [ctypes.c_void_p]
    x.XFlush.argtypes = [ctypes.c_void_p]
    xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint,
                                       ctypes.c_int, ctypes.c_ulong]
    display = None
    try:
        time.sleep(.5)
        display = x.XOpenDisplay(f':{n}'.encode())
        if not display:
            raise RuntimeError('Xvfb unavailable')
        link.symlink_to(Path(rom).resolve())

        def find_window():
            out = subprocess.run(['xwininfo', '-root', '-tree'],
                                 env=env, check=True, capture_output=True,
                                 text=True).stdout
            for line in out.splitlines():
                if 'original Genesis intro' in line:
                    return int(re.search(r'0x[0-9a-f]+', line).group(), 16)
            return None

        def press(key, delay=.18):
            code = x.XKeysymToKeycode(display, key)
            assert code
            xtst.XTestFakeKeyEvent(display, code, 1, 0)
            x.XFlush(display)
            time.sleep(delay)
            xtst.XTestFakeKeyEvent(display, code, 0, 0)
            x.XFlush(display)
            time.sleep(.15)

        def overlay_backdrop_count(window):
            # The overlay draws solid 0x101820 in its 548x382 rectangle.
            # Samples avoid its labels/text. This does not inspect ROM art.
            im = x.XGetImage(display, window, 0, 0, 640, 448,
                             ctypes.c_ulong(-1).value, 2)
            if not im:
                raise RuntimeError('XGetImage failed')
            try:
                return sum((x.XGetPixel(im, sx, sy) & 0xffffff) == 0x101820
                           for sx in (48, 58, 380, 570, 590)
                           for sy in (32, 40, 218, 330, 405))
            finally:
                x.XDestroyImage(im)

        for program in programs:
            proc = subprocess.Popen([program], env=env,
                                    stdout=subprocess.PIPE,
                                    stderr=subprocess.PIPE, text=True)
            try:
                window = None
                for _ in range(55):
                    time.sleep(.12)
                    if proc.poll() is not None:
                        raise RuntimeError(f'{program} ended before X11 appeared')
                    window = find_window()
                    if window:
                        break
                assert window, f'No intro window for {program}'
                x.XSetInputFocus(display, window, 2, 0)
                # $1F85E fade-in renders before the original intro enters
                # the regular event loop. Do not fire F12 during that fade.
                time.sleep(3.5)
                press(0xffc9)  # XK_F12
                assert overlay_backdrop_count(window) >= 22, f'F12 failed to display host overlay: {program}'
                press(0xff1b)  # Esc closes F12 overlay, not the game
                assert proc.poll() is None, 'Esc inside F12 overlay closed the program'
                press(0xff1b)  # Esc closes program normally
                out, err = proc.communicate(timeout=12)
                assert proc.returncode == 0, f'{program} rc={proc.returncode}: {err[-600:]}'
                print('PASS original-ROM normal-launch F12 overlay, Esc dismissal and exit:', program)
            finally:
                if proc.poll() is None:
                    proc.terminate()
                    proc.wait(timeout=5)
    finally:
        if link.is_symlink():
            link.unlink()
        if display:
            x.XCloseDisplay(display)
        srv.terminate()
        try:
            srv.wait(timeout=5)
        except subprocess.TimeoutExpired:
            srv.kill()

if __name__ == '__main__':
    if len(sys.argv) != 4:
        raise SystemExit('usage: test_r152_f12_x11.py ROM GCC CLANG')
    verify(sys.argv[1], sys.argv[2:])
