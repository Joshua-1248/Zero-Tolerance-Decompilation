#!/usr/bin/env python3
"""R335 live no-clip solid-tile observation using read-only quicksave RAM.
Requires Pillow, Xvfb, X11, Xtst and xwininfo. Captures are held only in memory.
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
from PIL import Image, ImageDraw, ImageGrab


def run(rom, executable, offset_helper):
    offset=int(subprocess.check_output([str(Path(offset_helper).resolve())],text=True))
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
            rom_bytes=Path(rom).read_bytes()
            rom_hash=hashlib.sha256(rom_bytes).digest()
            assert rom_hash.hex()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
            savepath=p/'zt_quicksave.dat'
            def capture():
                count=state().count('Quicksave/Quickload: saved')
                press(0xffc2,.12);wait_log('Quicksave/Quickload: saved',count)
                data=savepath.read_bytes()
                assert hashlib.sha256(data[:-32]).digest()==data[-32:]
                tagend=data.index(b'\0')+1
                assert data.startswith(b'ZTQUICK-R324-v1|') and data[tagend:tagend+32]==rom_hash
                ram=data[tagend+32+offset:tagend+32+offset+65536]
                assert len(ram)==65536
                def word(a):return int.from_bytes(ram[a:a+2],'big')
                floor=ram[0x28fc];local=word(0x1028);grid=int.from_bytes(ram[0x1024:0x1028],'big')
                assert 0<=floor<48 and 0<=local<16 and grid==0xff7cd6+1024*local
                x,y=word(0xdec),word(0xdee)
                assert 0x100<=x<=0x1eff and 0x100<=y<=0x1eff
                tile_id=ram[(grid&65535)+(y//256)*32+x//256]
                prop=ram[0x7bc6+tile_id]
                solid=rom_bytes[0xe23e+prop]==1
                print(f'capture floor={floor:02x} pose={x:04x},{y:04x} tile={tile_id:02x} prop={prop:02x} solid={int(solid)}',flush=True)
                return data, (floor,x,y), solid
            initial, initial_pose, initial_solid=capture()
            assert not initial_solid
            found=None
            for keycode in (ord('w'),ord('s'),ord('a'),ord('d')):
                if found:break
                savepath.write_bytes(initial)
                count=state().count('loaded (fresh gameplay runtime)')
                press(0xffc6,.12);wait_log('loaded (fresh gameplay runtime)',count);time.sleep(.2)
                for _ in range(18):
                    move((keycode,),.24);time.sleep(.15)
                    data,pose,solid=capture()
                    if solid and pose[0]==initial_pose[0]:
                        found=(data,pose);break
            assert found, 'no solid tile sampled; test does not prove inside-geometry rendering'
            saved,pose=found
            time.sleep(1.2);check()
            print('PASS occupied solid tile with combined renderer enhancements; game still running',flush=True)
            # Move away, then reload the inside-wall checkpoint from the same
            # real game window. The save is never patched or fabricated.
            move((ord('s'),),.7)
            savepath.write_bytes(saved)
            count=state().count('loaded (fresh gameplay runtime)')
            press(0xffc6,.12);wait_log('loaded (fresh gameplay runtime)',count)
            time.sleep(.4)
            _,reloaded_pose,reloaded_solid=capture()
            assert reloaded_solid and reloaded_pose[0]==pose[0],(pose,reloaded_pose)
            print('PASS reloaded inside solid geometry; original save checksum verified',flush=True)
            print(title()[1],flush=True)
            check()

    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=4: raise SystemExit('usage: test_r335_solid_tile_x11.py RETAIL_ROM EXECUTABLE RAM_OFFSET_HELPER')
    run(*sys.argv[1:])
