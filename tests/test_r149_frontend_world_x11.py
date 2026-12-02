#!/usr/bin/env python3
"""ROM-backed smoke for R148's *normal* boot (no frontend dev flag).

Verifies the native X11 window opens on authentic ROM intro artwork, then
that START reaches the recovered character-selection bridge in the same window,
and Escape closes cleanly. Not a claim that New Game/Options or gameplay works.
"""
import ctypes
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time


def run():
    if len(sys.argv) != 4:
        raise RuntimeError('usage: SCRIPT ROM GCC_BINARY CLANG_BINARY')
    rom, *programs = sys.argv[1:]
    assert Path(rom).is_file()
    if not all(shutil.which(name) for name in ('Xvfb', 'xwininfo')):
        raise RuntimeError('Requires Xvfb and xwininfo')
    number = next((n for n in range(150, 200)
                   if not Path(f'/tmp/.X11-unix/X{n}').exists()), None)
    if number is None:
        raise RuntimeError('No unused virtual X server display')
    name = f':{number}'
    env = dict(os.environ, DISPLAY=name, ZT_R163_STAGED_FRONTEND='1', ZT_NO_AUDIO='1')
    server = subprocess.Popen(['Xvfb', name, '-screen', '0', '800x600x24',
                               '-nolisten', 'tcp'],
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        time.sleep(.45)
        x11 = ctypes.CDLL('libX11.so.6')
        xtst = ctypes.CDLL('libXtst.so.6')
        x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
        x11.XOpenDisplay.restype = ctypes.c_void_p
        x11.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        x11.XKeysymToKeycode.restype = ctypes.c_uint
        x11.XSetInputFocus.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
                                       ctypes.c_int, ctypes.c_ulong]
        x11.XFlush.argtypes = [ctypes.c_void_p]
        x11.XCloseDisplay.argtypes = [ctypes.c_void_p]
        xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint,
                                            ctypes.c_int, ctypes.c_ulong]
        disp = x11.XOpenDisplay(name.encode())
        if not disp:
            raise RuntimeError('Xvfb did not initialize')
        try:
            def find_window(contains):
                tree = subprocess.run(['xwininfo', '-root', '-tree'], env=env,
                    text=True, capture_output=True, check=True).stdout
                line = next((line for line in tree.splitlines()
                             if contains in line), None)
                return int(re.search(r'0x[0-9a-f]+', line).group(), 16) if line else None

            def wait_window(contains, proc, attempts=45):
                for _ in range(attempts):
                    time.sleep(.12)
                    if proc.poll() is not None:
                        return None
                    window = find_window(contains)
                    if window:
                        return window
                return None

            def press(keysym):
                key = x11.XKeysymToKeycode(disp, keysym)
                if not key:
                    raise RuntimeError(f'Keycode not found for {keysym}')
                xtst.XTestFakeKeyEvent(disp, key, 1, 0)
                x11.XFlush(disp)
                time.sleep(.16)
                xtst.XTestFakeKeyEvent(disp, key, 0, 0)
                x11.XFlush(disp)

            # Test the user's actual normal launch, with NO command-line
            # flags. A temporary symlink exercises SHA-256 autodetection from
            # the executable directory; the retail bytes are never copied.
            folders = {Path(x).resolve().parent for x in programs}
            if len(folders) != 1:
                raise RuntimeError('Both binaries must be in the same directory')
            rom_link = folders.pop() / 'ZT_R149_TEMP_AUTODETECT_REFERENCE.bin'
            if rom_link.exists() or rom_link.is_symlink():
                raise RuntimeError('Temporary ROM autodetection link already exists')
            rom_link.symlink_to(Path(rom).resolve())
            try:
                for program in programs:
                    proc = subprocess.Popen([program], env=env,
                        text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                    try:
                        win = wait_window('original Genesis intro', proc)
                        if not win:
                            raise RuntimeError(f'{program} did not open Genesis intro')
                        x11.XSetInputFocus(disp, win, 2, 0)
                        press(0xFF0D)  # Genesis START mapped to Enter
                        switched = wait_window('original character selection', proc)
                        if not switched:
                            raise RuntimeError(f'{program} did not progress to the recovered character selection')
                        x11.XSetInputFocus(disp, switched, 2, 0)
                        press(0xFF0D)  # confirm first available character
                        ingame = wait_window('provisional native world viewport', proc, attempts=70)
                        if not ingame:
                            proc.terminate(); out, err=proc.communicate(timeout=5); raise RuntimeError(f'{program}: confirmation path: stdout={out[-500:]}, stderr={err[-1700:]}')
                        x11.XSetInputFocus(disp, ingame, 2, 0)
                        press(0x0077) # W key
                        press(0xFF1B)
                        out, err = proc.communicate(timeout=12)
                        if proc.returncode:
                            raise RuntimeError(f'{program}: abnormal exit {proc.returncode}: {err[-1200:]}')
                        if 'Original ROM intro graphics' not in err:
                            raise RuntimeError(f'{program} never entered original intro: {err[-1200:]}')
                        print('PASS original intro -> character selection -> confirm -> native level viewport -> movement -> ESC', program)
                    finally:
                        if proc.poll() is None:
                            proc.terminate()
                            try:
                                proc.wait(timeout=3)
                            except subprocess.TimeoutExpired:
                                proc.kill()
            finally:
                rom_link.unlink(missing_ok=True)
        finally:
            x11.XCloseDisplay(disp)
    finally:
        server.terminate()
        try:
            server.wait(timeout=3)
        except subprocess.TimeoutExpired:
            server.kill()

if __name__ == '__main__':
    run()
