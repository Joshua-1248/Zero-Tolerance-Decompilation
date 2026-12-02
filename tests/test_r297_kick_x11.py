#!/usr/bin/env python3
"""Retail-ROM Quick Kick live GUI test.
Requires Pillow, Xvfb, X11, Xtst and xwininfo. Uses original ROM-derived complete kick references.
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
    env = dict(os.environ, DISPLAY=display, ZT_AUDIO_DEVICE='null', ZT_RENDER_PROFILE='1')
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
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nwindow_resolution_3d=0\nstabilize_frame_rate=1\nremove_vertical_striping=0\nsmooth_gradients=0\nhigh_resolution_textures=2\nquick_kick=1\n')
            root=p/'hi_res_textures/hud/whole'
            refs=root/'reference/weapons_full'; refs.mkdir(parents=True)
            dest=root/'weapons_full';dest.mkdir()
            src=Path(__file__).resolve().parents[1]/'hi_res_textures/hud/whole'
            shutil.copyfile(src/'weapons_full/frames.txt',dest/'frames.txt')
            for name in ('unarmed_punch','unarmed_punch_transition','handgun','handgun_attack','shotgun','shotgun_attack'):
                shutil.copyfile(src/'reference/weapons_full'/f'{name}.png',refs/f'{name}.png')
                Image.new('RGBA',(1254,257),(233,17,199,255) if name.startswith('unarmed') else (17,233,91,255)).save(dest/f'{name}.png')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\nvideo.smooth_presentation=0\n')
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
            time.sleep(.4) # wait until the X11 window is mapped before focusing
            x.XSetInputFocus(d, win, 2, 0); x.XResizeWindow(d, win, 1280, 896); x.XSync(d, 0)
            time.sleep(2)
            for _ in range(40):
                if '($1442) reached' in state() or proc.poll() is not None: break
                press(0xff0d); time.sleep(.85)
            assert '($1442) reached' in state(), state()[-3000:]
            def wait_for(pred):
                for _ in range(100):
                    assert proc.poll() is None, state()[-2000:]
                    if pred(): return
                    time.sleep(.1)
                raise AssertionError(state()[-2000:])
            def tap(sym):
                press(sym,.075); time.sleep(.10)
            time.sleep(1.2)
            # Exact original sprite samples, with native SAT coordinates.
            import struct
            source=Path(rom).read_bytes()
            refs=Path(__file__).resolve().parents[1]/'hi_res_textures/hud/whole/reference/weapons_full'
            templates=[]
            for j in range(3):
                sy,sz,attr,sx=struct.unpack_from('>4H',source,0x121b2+8*j)
                art=Image.open(refs/('unarmed_punch.png' if j==1 else 'unarmed_punch_transition.png')).convert('RGBA')
                if attr&0x800:art=art.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
                if attr&0x1000:art=art.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
                samples=[((160-art.width//2+ax)*4+2,(sy-128+ay)*4+2,(233,17,199)) for ay in range(art.height) for ax in range(art.width) if (c:=art.getpixel((ax,ay)))[3] and 40<=sy-128+ay<120]
                assert samples
                templates.append(samples)
            def matches(im):
                im=im.convert('RGB')
                return [sum(im.getpixel((x,y))==c for x,y,c in samples)/len(samples) for samples in templates]
            base=ImageGrab.grab(bbox=(0,0,1280,896),xdisplay=display).convert('RGB')
            assert max(matches(base))<0.9
            green=(17,233,91)
            overlap=sum(base.getpixel((x,y))==green for x,y,c in templates[1])
            assert overlap>0, overlap
            assert overlap<len(templates[1])
            templates=[[(x,y,green if base.getpixel((x,y))==green else c) for x,y,c in samples] for samples in templates]
            found=False;best=0.0
            # The animation can last only a few original ticks. Retry the
            # key edge if screenshot acquisition misses the extended frame.
            for attempt in range(3):
                key(ord('v'),True)
                for _ in range(55):
                    assert proc.poll() is None,state()[-1000:]
                    frame=ImageGrab.grab(bbox=(0,0,1280,896),xdisplay=display)
                    scores=matches(frame)
                    if scores[1]>max(.95,best):
                        best=scores[1];frame.save(output);found=True
                    elif found and max(scores)<.9:break
                    time.sleep(.012)
                key(ord('v'),False)
                if found:break
                time.sleep(.85)
            assert found,(best,state()[-2000:])
            time.sleep(.85)
            assert max(matches(ImageGrab.grab(bbox=(0,0,1280,896),xdisplay=display)))<.9
            print('PASS live centered HD kick behind equipped HD gun; overlap samples',overlap,'extended-frame match',best,flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=4: raise SystemExit('usage: test_r291_kick_x11.py RETAIL_ROM EXECUTABLE OUTPUT_PNG')
    run(*sys.argv[1:])
