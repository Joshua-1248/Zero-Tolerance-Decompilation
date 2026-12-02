#!/usr/bin/env python3
"""Optional original-ROM X11 smoke for the *development* character selector.

Requires Xvfb, xwininfo and libXtst.so.6. Validates that each native build
opens the original ROM-derived viewport, handles X11 Escape, and exits cleanly.
Does NOT certify animated navigation, authentic power-on title or gameplay.

Usage: python3 tests/test_r147_x11_smoke.py /path/to/ROM ./build/zt_pc ./build/zt_pc_clang
"""
import ctypes
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    rom, gcc, clang = map(str, sys.argv[1:])
    if not Path(rom).is_file():
        sys.exit('Retail ROM path does not exist')
    if not shutil.which('Xvfb') or not shutil.which('xwininfo'):
        sys.exit('This optional test needs Xvfb and xwininfo')
    number = next((n for n in range(110, 160)
                   if not Path(f'/tmp/.X11-unix/X{n}').exists()), None)
    if number is None:
        sys.exit('No available Xvfb display number')
    display_name = f':{number}'
    env = dict(os.environ, DISPLAY=display_name)
    xvfb = subprocess.Popen(['Xvfb', display_name, '-screen', '0', '800x600x24',
                             '-nolisten', 'tcp'], stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL)
    try:
        time.sleep(.4)
        xlib = ctypes.CDLL('libX11.so.6')
        xtest = ctypes.CDLL('libXtst.so.6')
        xlib.XOpenDisplay.argtypes = [ctypes.c_char_p]
        xlib.XOpenDisplay.restype = ctypes.c_void_p
        xlib.XSetInputFocus.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
                                       ctypes.c_int, ctypes.c_ulong]
        xlib.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        xlib.XKeysymToKeycode.restype = ctypes.c_uint
        xlib.XFlush.argtypes = [ctypes.c_void_p]
        xlib.XCloseDisplay.argtypes = [ctypes.c_void_p]
        xtest.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint,
                                            ctypes.c_int, ctypes.c_ulong]
        display = xlib.XOpenDisplay(display_name.encode())
        if not display:
            raise RuntimeError('Unable to connect to Xvfb')
        try:
            for program in (gcc, clang):
                p = subprocess.Popen([program, '--rom', rom,
                    '--interactive-character-select'], env=env,
                    text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                try:
                    window = None
                    for _ in range(40):
                        time.sleep(.15)
                        if p.poll() is not None:
                            break
                        result = subprocess.run(['xwininfo', '-root', '-tree'],
                            env=env, text=True, capture_output=True, check=True)
                        line = next((x for x in result.stdout.splitlines()
                                     if 'character-selection DEVELOPMENT VIEW' in x), None)
                        if line:
                            match = re.search(r'0x[0-9a-f]+', line)
                            if match:
                                window = int(match.group(), 16)
                                break
                    if window is None:
                        raise RuntimeError(f'{program} did not open X11 window')
                    xlib.XSetInputFocus(display, window, 2, 0)
                    esc = xlib.XKeysymToKeycode(display, 0xFF1B)
                    xtest.XTestFakeKeyEvent(display, esc, 1, 0)
                    xlib.XFlush(display)
                    time.sleep(.12)
                    xtest.XTestFakeKeyEvent(display, esc, 0, 0)
                    xlib.XFlush(display)
                    _, err = p.communicate(timeout=12)
                    if p.returncode != 0 or 'R147 DEV VIEW' not in err:
                        raise RuntimeError(f'{program} unexpected exit: {err[-800:]}')
                    print('PASS optional R147 X11 character-selection window/Esc:',program)
                finally:
                    if p.poll() is None:
                        p.terminate()
                        try:
                            p.wait(timeout=3)
                        except subprocess.TimeoutExpired:
                            p.kill()
        finally:
            xlib.XCloseDisplay(display)
    finally:
        xvfb.terminate()
        try:
            xvfb.wait(timeout=3)
        except subprocess.TimeoutExpired:
            xvfb.kill()


if __name__ == '__main__':
    main()
