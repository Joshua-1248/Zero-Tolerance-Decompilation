#!/usr/bin/env python3
"""R158 original-ROM X11 smoke of the normal launch into NATIVE ORIGINAL GAMEPLAY.

Normal boot (no flags) -> original intro -> original character selection ->
confirmation -> the reconstructed original play routine ($102C/$1442/$0AA2)
running natively.  Walks and turns with the keyboard, toggles Smooth
Presentation through the F12 menu, captures screenshots, exits with Escape.
Screenshots go to $ZT_R158_SHOTS (default: a temporary directory) and are
ROM-derived images: never commit or distribute them.
"""
import ctypes
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time
import struct
import zlib


def run():
    if len(sys.argv) < 3:
        raise RuntimeError('usage: SCRIPT ROM BINARY...')
    rom, *programs = sys.argv[1:]
    assert Path(rom).is_file()
    for tool in ('Xvfb', 'xwininfo'):
        if not shutil.which(tool):
            raise RuntimeError(f'Requires {tool}')
    number = next((n for n in range(150, 200) if not Path(f'/tmp/.X11-unix/X{n}').exists()), None)
    name = f':{number}'
    env = dict(os.environ, DISPLAY=name, ZT_R163_STAGED_FRONTEND='1', ZT_NO_AUDIO='1')
    shots = Path(os.environ.get('ZT_R158_SHOTS') or tempfile.mkdtemp(prefix='zt_r158_shots_'))
    shots.mkdir(parents=True, exist_ok=True)
    server = subprocess.Popen(['Xvfb', name, '-screen', '0', '800x600x24', '-nolisten', 'tcp'],
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        time.sleep(.5)
        x11 = ctypes.CDLL('libX11.so.6')
        xtst = ctypes.CDLL('libXtst.so.6')
        x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
        x11.XOpenDisplay.restype = ctypes.c_void_p
        x11.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        x11.XKeysymToKeycode.restype = ctypes.c_uint
        x11.XSetInputFocus.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_int, ctypes.c_ulong]
        x11.XFlush.argtypes = [ctypes.c_void_p]
        x11.XCloseDisplay.argtypes = [ctypes.c_void_p]
        x11.XSync.argtypes = [ctypes.c_void_p, ctypes.c_int]
        x11.XGetImage.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
            ctypes.c_int, ctypes.c_int, ctypes.c_uint, ctypes.c_uint,
            ctypes.c_ulong, ctypes.c_int]
        class XImage(ctypes.Structure):
            _fields_ = [('width', ctypes.c_int), ('height', ctypes.c_int),
                ('xoffset', ctypes.c_int), ('format', ctypes.c_int),
                ('data', ctypes.c_void_p), ('byte_order', ctypes.c_int),
                ('bitmap_unit', ctypes.c_int), ('bitmap_bit_order', ctypes.c_int),
                ('bitmap_pad', ctypes.c_int), ('depth', ctypes.c_int),
                ('bytes_per_line', ctypes.c_int), ('bits_per_pixel', ctypes.c_int),
                ('red_mask', ctypes.c_ulong), ('green_mask', ctypes.c_ulong),
                ('blue_mask', ctypes.c_ulong), ('obdata', ctypes.c_void_p),
                ('create_image', ctypes.c_void_p), ('destroy_image', ctypes.c_void_p),
                ('get_pixel', ctypes.c_void_p), ('put_pixel', ctypes.c_void_p),
                ('sub_image', ctypes.c_void_p), ('add_pixel', ctypes.c_void_p)]
        x11.XGetImage.restype = ctypes.POINTER(XImage)
        x11.XGetGeometry.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
            ctypes.POINTER(ctypes.c_ulong), ctypes.POINTER(ctypes.c_int),
            ctypes.POINTER(ctypes.c_int), ctypes.POINTER(ctypes.c_uint),
            ctypes.POINTER(ctypes.c_uint), ctypes.POINTER(ctypes.c_uint),
            ctypes.POINTER(ctypes.c_uint)]
        x11.XGetGeometry.restype = ctypes.c_int
        xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]
        disp = x11.XOpenDisplay(name.encode())
        assert disp, 'Xvfb did not initialize'

        def find_window(contains):
            tree = subprocess.run(['xwininfo', '-root', '-tree'], env=env, text=True,
                                  capture_output=True, check=True).stdout
            line = next((l for l in tree.splitlines() if contains in l), None)
            return int(re.search(r'0x[0-9a-f]+', line).group(), 16) if line else None

        def wait_window(contains, proc, attempts=80):
            for _ in range(attempts):
                time.sleep(.12)
                if proc.poll() is not None:
                    return None
                w = find_window(contains)
                if w:
                    return w
            return None

        def key(keysym, down):
            code = x11.XKeysymToKeycode(disp, keysym)
            xtst.XTestFakeKeyEvent(disp, code, 1 if down else 0, 0)
            x11.XFlush(disp)

        def press(keysym, hold=.16):
            key(keysym, True); time.sleep(hold); key(keysym, False); time.sleep(.08)

        def shot(win, label):
            # Read pixels directly from the X11 window.  The older harness
            # used ImageMagick `import`, which is often built WITHOUT X11
            # support and fails even while the native game is running.
            path = shots / f'{label}.png'
            root = ctypes.c_ulong()
            x = ctypes.c_int()
            y = ctypes.c_int()
            width = ctypes.c_uint()
            height = ctypes.c_uint()
            border = ctypes.c_uint()
            depth = ctypes.c_uint()
            x11.XSync(disp, 0)
            if not x11.XGetGeometry(disp, win, ctypes.byref(root),
                    ctypes.byref(x), ctypes.byref(y), ctypes.byref(width),
                    ctypes.byref(height), ctypes.byref(border),
                    ctypes.byref(depth)):
                raise RuntimeError('X11 gameplay window disappeared before capture')
            im = x11.XGetImage(disp, win, 0, 0, width.value, height.value,
                              ctypes.c_ulong(-1).value, 2)
            if not im:
                raise RuntimeError('XGetImage failed')
            try:
                info = im.contents
                if info.bits_per_pixel != 32:
                    raise RuntimeError(f'Expected 32-bit Xvfb image, got {info.bits_per_pixel}')
                raw = ctypes.string_at(info.data, info.bytes_per_line * info.height)
                masks = (info.red_mask, info.green_mask, info.blue_mask)
                shifts = tuple((int(m) & -int(m)).bit_length()-1 for m in masks)
                scales = tuple(max(1, int(m) >> shift) for m, shift in zip(masks, shifts))
                fmt = 'little' if info.byte_order == 0 else 'big'
                rows = bytearray()
                for yy in range(info.height):
                    rows.append(0)  # PNG filter type 0
                    for xx in range(info.width):
                        pos = yy * info.bytes_per_line + xx * 4
                        pixel = int.from_bytes(raw[pos:pos+4], fmt)
                        rows.extend((((pixel & mask) >> shift)*255//scale)
                                    for mask, shift, scale in zip(masks, shifts, scales))
                def chunk(kind, data):
                    return (struct.pack('>I', len(data)) + kind + data
                        + struct.pack('>I', zlib.crc32(kind + data) & 0xffffffff))
                png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR',
                    struct.pack('>2I5B', info.width, info.height, 8, 2, 0, 0, 0))
                png += chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b'')
                path.write_bytes(png)
                return path
            finally:
                close = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p)(
                    im.contents.destroy_image)
                close(im)

        folders = {Path(x).resolve().parent for x in programs}
        assert len(folders) == 1, 'binaries must share a directory'
        link = folders.pop() / 'ZT_R158_TEMP_AUTODETECT_REFERENCE.bin'
        if link.exists() or link.is_symlink():
            raise RuntimeError('temporary ROM link already exists')
        link.symlink_to(Path(rom).resolve())
        try:
            for program in programs:
                tag = Path(program).name
                with tempfile.TemporaryDirectory(prefix='zt_r158_x11_') as tmp:
                    proc = subprocess.Popen([str(Path(program).resolve())], env=env, cwd=tmp,
                                            text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                    try:
                        win = wait_window('original Genesis intro', proc)
                        assert win, f'{program}: no intro window'
                        x11.XSetInputFocus(disp, win, 2, 0)
                        x11.XSync(disp, 0)
                        press(0xFF0D)                        # intro -> character selection
                        sel = wait_window('original character selection', proc)
                        assert sel, f'{program}: no character selection'
                        x11.XSetInputFocus(disp, sel, 2, 0)
                        x11.XSync(disp, 0)
                        time.sleep(.3)
                        press(0xFF0D)                        # confirm -> original $102C
                        game = wait_window('original game (native R158)', proc, attempts=120)
                        assert game, f'{program}: native original game did not start'
                        x11.XSetInputFocus(disp, game, 2, 0)
                        x11.XSync(disp, 0)
                        time.sleep(3.0)
                        shot(game, f'{tag}_1_start')
                        key(0xFF52, True); time.sleep(1.6); key(0xFF52, False)   # Up: walk
                        time.sleep(.3)
                        shot(game, f'{tag}_2_walk')
                        key(0xFF51, True); time.sleep(.9); key(0xFF51, False)    # Left: turn
                        time.sleep(.3)
                        shot(game, f'{tag}_3_turn')
                        press(0x0063)                        # C = Genesis B (fire)
                        time.sleep(.4)
                        shot(game, f'{tag}_4_fire')
                        press(0xFFC9)                        # F12 host menu
                        for _ in range(13):
                            press(0xFF54)                    # down to Smooth Presentation
                        press(0xFF0D)                        # toggle it
                        press(0xFFC9)                        # close menu
                        key(0xFF53, True); time.sleep(.7); key(0xFF53, False)    # Right: turn
                        time.sleep(.3)
                        shot(game, f'{tag}_5_toggled_smooth')
                        assert proc.poll() is None, f'{program} exited early'
                        press(0xFF1B)                        # Escape
                        out, err = proc.communicate(timeout=20)
                        assert proc.returncode == 0, f'{program} rc={proc.returncode}: {err[-1500:]}'
                        assert 'R158 original game running natively' in err, err[-1500:]
                        assert 'R158 native game stopped' not in err, err[-1500:]
                        print('PASS R158 normal launch -> original character select -> native original '
                              'gameplay, walk/turn/fire, F12 smooth toggle, exit:', program)
                    finally:
                        if proc.poll() is None:
                            proc.terminate(); proc.wait(timeout=5)
        finally:
            link.unlink(missing_ok=True)
            x11.XCloseDisplay(disp)
        print('screenshots in', shots)
    finally:
        server.terminate(); server.wait(timeout=5)


if __name__ == '__main__':
    run()
