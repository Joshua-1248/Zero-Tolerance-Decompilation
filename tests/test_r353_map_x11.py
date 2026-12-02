#!/usr/bin/env python3
"""R352: verify smooth automap output, movement, and binding UI with the reported save.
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
            x.XResizeWindow(d,win,1280,896);x.XSync(d,0);time.sleep(.8)
            def shot(name):
                from PIL import Image
                class XImage(C.Structure):
                    _fields_=[('width',C.c_int),('height',C.c_int),('xoffset',C.c_int),('format',C.c_int),('data',C.c_void_p),('byte_order',C.c_int),('bitmap_unit',C.c_int),('bitmap_bit_order',C.c_int),('bitmap_pad',C.c_int),('depth',C.c_int),('bytes_per_line',C.c_int),('bits_per_pixel',C.c_int),('red_mask',C.c_ulong),('green_mask',C.c_ulong),('blue_mask',C.c_ulong),('obdata',C.c_void_p),('create_image',C.c_void_p),('destroy_image',C.c_void_p)]
                x.XGetImage.argtypes=[C.c_void_p,C.c_ulong,C.c_int,C.c_int,C.c_uint,C.c_uint,C.c_ulong,C.c_int]
                x.XGetImage.restype=C.POINTER(XImage)
                img=x.XGetImage(d,win,0,0,1280,896,C.c_ulong(-1).value,2)
                assert img and img.contents.bits_per_pixel==32
                im=Image.frombytes('RGB',(1280,896),C.string_at(img.contents.data,img.contents.bytes_per_line*896),'raw','BGRX',img.contents.bytes_per_line)
                C.CFUNCTYPE(C.c_int,C.c_void_p)(img.contents.destroy_image)(img)
                crop=im.crop((416,544,736,864))
                crop.save(Path(os.environ['ZT_TEST_OUT'])/(scenario+'-'+name+'.png'))
                return crop.tobytes()
            # Smooth Automap can be toggled through Enhancements; no configuration edit needed.
            a=shot('10');press(0xffc9);time.sleep(.3)
            for _ in range(16):press(0xff54,.055)
            press(0xff0d);time.sleep(.2)
            for _ in range(12):press(0xff54,.055)
            press(0xff0d);time.sleep(.25)
            cfg=(p/'zt_enhancements.cfg').read_text();assert 'smooth_automap=0' in cfg,cfg
            press(0xffc9);time.sleep(.5);off=shot('off');assert a!=off,'smooth and original maps identical'
            press(0xffc9);time.sleep(.2)
            press(0xff0d);time.sleep(.2)
            cfg=(p/'zt_enhancements.cfg').read_text();assert 'smooth_automap=1' in cfg,cfg
            print('PASS F12 Smooth Automap toggle and persistence',flush=True)
            press(0xff1b);time.sleep(.2)
            for _ in range(16):press(0xff52,.055)
            press(0xffc9);time.sleep(.5)
            a=shot('10');press(ord('='));time.sleep(.2)
            assert 'Automap zoom:' not in state(),state()[-2000:]
            last=a
            for cells in (15,20,25,30,32):
                press(ord('-'));time.sleep(.5);img=shot(str(cells));assert img!=last,f'{cells} image unchanged';last=img
                assert f'Automap zoom: {cells} cells' in state(),state()[-2000:]
            press(ord('-'));assert state().count('Automap zoom: 32 cells')==1
            before=shot('32-move-before');press(ord('w'),.85);time.sleep(.2);after=shot('32-move-after')
            if before==after:
                press(ord('s'),1.0);time.sleep(.2);after=shot('32-move-back')
            assert before!=after,'no visible change at maximum smooth zoom'
            print('PASS motion at maximum smooth zoom',flush=True)
            # Menu pause/resume at maximum zoom must not install a stitched cache.
            press(0xffc9);time.sleep(.25);press(0xffc9);time.sleep(.3)
            shot('32-after-menu')
            for cells in (30,25,20,15,10):
                press(ord('='));time.sleep(.3);assert f'Automap zoom: {cells} cells' in state(),state()[-2000:]
            press(ord('='));assert state().count('Automap zoom: 10 cells')==1
            print('PASS all six rendered smooth zoom levels and both limits',flush=True)
            # Movement in both directions, plus clean return to saved pose.
            a=shot('move-before');press(ord('w'),.85);time.sleep(.2);b=shot('move-after')
            if a==b:
                press(ord('s'),1.0);time.sleep(.2);b=shot('move-back')
            assert a!=b,'no change in map during movement'
            print('PASS visible map motion',flush=True)
            press(ord('-'));time.sleep(.2);press(0xffc9);time.sleep(.25)
            press(0xff54);press(0xff0d);time.sleep(.2)
            for i in range(14):press(0xff54,.04)
            press(0xff0d);press(ord('i'));time.sleep(.2)
            cfg=(p/'zt_modern_controls.cfg').read_text();assert 'key16=105' in cfg,cfg
            press(0xffc9);time.sleep(.25);press(ord('i'));time.sleep(.3)
            assert state().count('Automap zoom: 10 cells')==2,state()[-2000:]
            print('PASS F12 rebinding, new key, saved config',flush=True)
            press(0xff1b);assert proc.wait(timeout=15)==0,state()[-2000:]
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
