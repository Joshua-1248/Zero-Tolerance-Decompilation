#!/usr/bin/env python3
"""R164 original-ROM X11 test of the COMPLETE original program run natively.

Normal launch (no flags) runs the reconstruction from the reset vector:
legal/SEGA/Accolade/Technopop intro, the title with its original START /
OPTIONS menu, the original OPTIONS screen (navigated to Sound Test, a sound
played, Exit), then START -> briefing -> map -> gameplay, where it walks,
fires and crouches.  Audio: the original Z80 driver reconstruction drives the
native YM2612/PSG models; the run captures the output to a WAV (ZT_AUDIO_WAV)
and, if ALSA is installed, also streams it to ALSA's "null" device to exercise
the live output thread.  Asserts: no native fault, gameplay main loop reached,
Z80 driver identified with no Z80 fault, non-silent audio.  Screenshots and
the WAV are ROM-derived: never commit or distribute them.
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
    env = dict(os.environ, DISPLAY=name)
    shots = Path(os.environ.get('ZT_R164_SHOTS') or tempfile.mkdtemp(prefix='zt_r164_shots_'))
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

        def wait_log(path, text, proc, timeout):
            end = time.time() + timeout
            while time.time() < end:
                if proc.poll() is not None:
                    return False
                if text in Path(path).read_text(errors='replace'):
                    return True
                time.sleep(.25)
            return False

        def lit(png_path):
            """fraction of bright pixels (text) in a PNG written by shot()"""
            data = Path(png_path).read_bytes()
            pos, idat, w, h = 8, b'', 0, 0
            while pos < len(data):
                n = struct.unpack('>I', data[pos:pos+4])[0]; kind = data[pos+4:pos+8]
                if kind == b'IHDR': w, h = struct.unpack('>2I', data[pos+8:pos+16])
                if kind == b'IDAT': idat += data[pos+8:pos+8+n]
                pos += 12 + n
            raw = zlib.decompress(idat); stride = 1 + 3 * w; bright = 0
            for y in range(h):
                row = raw[y*stride+1:(y+1)*stride]
                bright += sum(1 for x in range(0, len(row), 3) if row[x] > 200 and row[x+1] > 200 and row[x+2] > 200)
            return bright / float(w * h)

        for program in programs:
            tag = Path(program).name
            with tempfile.TemporaryDirectory(prefix='zt_r164_x11_') as tmp:
                wav = Path(tmp, 'audio.wav'); log = Path(tmp, 'stderr.txt')
                penv = dict(env, ZT_AUDIO_WAV=str(wav), ZT_AUDIO_DEVICE='null')
                with open(log, 'w') as errf:
                    proc = subprocess.Popen([str(Path(program).resolve()), "--rom", str(Path(rom).resolve())], env=penv, cwd=tmp,
                                            text=True, stdout=subprocess.DEVNULL, stderr=errf)
                try:
                    win = wait_window('original game (native R', proc)
                    assert win, f'{program}: no R164 window: {log.read_text()[-1500:]}'
                    x11.XSetInputFocus(disp, win, 2, 0); x11.XSync(disp, 0)
                    time.sleep(4.0)
                    shot(win, f'{tag}_1_intro')
                    time.sleep(31.0)                     # original title + START/OPTIONS menu
                    title = shot(win, f'{tag}_2_title_menu')
                    press(0xFF54); time.sleep(.3)        # Down: OPTIONS
                    press(0xFF0D); time.sleep(1.5)       # Enter = Genesis Start
                    opts = shot(win, f'{tag}_3_options')
                    assert lit(opts) > 0.002 and lit(opts) != lit(title), 'original OPTIONS screen not shown'
                    for _ in range(5): press(0xFF54); time.sleep(.15)   # to Sound Test
                    press(0xFF53); time.sleep(.2)        # Right: next sound
                    press(0x0063); time.sleep(1.5)       # C = Genesis B: play it
                    shot(win, f'{tag}_4_sound_test')
                    press(0xFF54); time.sleep(.2)        # Exit
                    press(0xFF0D); time.sleep(1.5)       # back to the title menu
                    press(0xFF52); time.sleep(.2)        # Up: START
                    for _ in range(40):                  # START, briefing, dossier, map
                        press(0xFF0D); time.sleep(1.0)
                        if '($1442) reached' in log.read_text(errors='replace'): break
                    assert wait_log(log, '($1442) reached', proc, 20), f'gameplay not reached: {log.read_text()[-1500:]}'
                    time.sleep(2.0)
                    shot(win, f'{tag}_5_gameplay')
                    key(0xFF52, True); time.sleep(1.2); key(0xFF52, False)   # walk
                    press(0x0063); time.sleep(.5); press(0x0063)             # fire
                    key(0x007A, True); key(0xFF54, True); time.sleep(1.0)    # A+Down: crouch
                    press(0x0063); time.sleep(.5)                            # fire while crouched
                    key(0xFF54, False); key(0x007A, False); time.sleep(.5)
                    shot(win, f'{tag}_6_after_combat')
                    assert proc.poll() is None, f'{program} exited early: {log.read_text()[-1500:]}'
                    press(0xFF1B)
                    proc.wait(timeout=20)
                    err = log.read_text(errors='replace')
                    assert proc.returncode == 0, f'{program} rc={proc.returncode}: {err[-1500:]}'
                    assert 'native game stopped' not in err, err[-1500:]
                    m = re.search(r'R164 audio: Z80 program (\d+), Z80 faults (\d+), YM writes (\d+), PSG writes (\d+), '
                                  r'48 kHz frames (\d+) \(non-silent (\d+)\), device (\w+)', err)
                    assert m, err[-1500:]
                    prog, zf, ym, psg, frames, nonsilent, dev = m.groups()
                    assert prog == '2' and zf == '0' and int(ym) > 1000 and int(nonsilent) > 48000 * 5, m.group(0)
                    assert wav.is_file() and wav.stat().st_size > 44 + 4 * 48000 * 10, 'WAV capture too short'
                    print(f'PASS R164 complete original program natively: intro, title menu, OPTIONS + Sound Test, '
                          f'gameplay walk/fire/crouch; audio: driver program {prog}, {ym} YM + {psg} PSG writes, '
                          f'{int(nonsilent)/48000:.0f} s non-silent of {int(frames)/48000:.0f} s, device {dev}:', program)
                finally:
                    if proc.poll() is None:
                        proc.terminate(); proc.wait(timeout=5)
        x11.XCloseDisplay(disp)
        print('screenshots in', shots)
    finally:
        server.terminate(); server.wait(timeout=5)


if __name__ == '__main__':
    run()
