#!/usr/bin/env python3
"""R336: reproduce the reported crash from the user-provided R324 save.
Requires Xvfb, X11, Xtst and xwininfo. The source save is read-only.
Pass baseline (other cheats off) or matched (save-recorded cheats on).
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

            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nextended_inventory=1\nwindow_resolution_3d=1\nhigh_resolution_textures=0\nresponsive_movement=1\nstabilize_frame_rate=1\n')
            (p/'zt_modern_controls.cfg').write_text('scheme=1\n')
            (p/'zt_cheats.cfg').write_text('no_clip=0\ninvincibility=0\n' if scenario == 'baseline' else 'no_clip=0\ninvincibility=1\ninfinite_health=1\ninfinite_ammo=1\n')
            if scenario == 'matched':
                with (p/'zt_enhancements.cfg').open('a') as cfg: cfg.write('disable_player_knockback=1\n')
            (p/'zt_preferences.cfg').write_text('player_pain_sounds=0\n')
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
            shutil.copy2(save,p/'zt_quicksave.dat')
            press(0xffc6,.15)
            for _ in range(150):
                if 'loaded (fresh gameplay runtime)' in state() or proc.poll() is not None: break
                time.sleep(.1)
            assert 'loaded (fresh gameplay runtime)' in state(),state()[-3000:]
            print('PASS actual save loaded',flush=True)
            x.XResizeWindow(d,win,1920,1080);x.XSync(d,0)
            start=time.monotonic()
            patterns=[(),(ord('w'),),(ord('a'),),(ord('w'),),(ord('d'),),(ord('s'),),(ord('w'),0xffe1),(ord('d'),),(ord('w'),),(ord('s'),)] if scenario == 'baseline' else [(ord('f'),),(ord('w'),ord('f')),(ord('e'),),(ord('w'),),(ord('d'),ord('f')),(ord('r'),),(ord('w'),0xff53),(ord('f'),),(ord('s'),ord('f')),(ord('v'),)]
            for i in range(6):
                keys=patterns[i%len(patterns)]
                for k in keys:key(k,True)
                try:time.sleep(2.5)
                finally:
                    for k in keys:key(k,False)
                s=session(); status=Path(f'/proc/{proc.pid}/status').read_text() if proc.poll() is None else ''
                print(f'{time.monotonic()-start:.1f}s vblank={int(re.findall(r"last_vblank_low32=(0x[0-9a-f]+)",s)[-1],16)} level={int(re.findall(r"level_selector=(0x[0-9a-f]+)",s)[-1],16)} mask={re.findall(r"settings_mask=(0x[0-9a-f]+)",s)[-1]} rss={re.findall(r"VmRSS:.*",status)} threads={re.findall(r"Threads:.*",status)}',flush=True)
                if proc.poll() is not None or list(game_dir.glob('zt_crash_*')):
                    print(state()[-6000:],flush=True);print(s[-6000:],flush=True)
                    for f in game_dir.glob('zt_crash_*'):print(f.read_text(errors='replace'),flush=True)
                    raise RuntimeError(f'crash or exit {proc.poll()}')
            press(0xffc2,.15)
            for _ in range(150):
                if 'Quicksave/Quickload: saved' in state() or proc.poll() is not None:break
                time.sleep(.1)
            assert 'Quicksave/Quickload: saved' in state(),state()[-3000:]
            before=save.read_bytes(); after=(p/'zt_quicksave.dat').read_bytes()
            assert hashlib.sha256(after[:-32]).digest()==after[-32:]
            def get(data):
                base=data.index(0)+1+32+66677; ram=data[base:base+65536]
                w=lambda addr:int.from_bytes(ram[addr:addr+2],'big')
                return (ram[0x28fc],w(0xdec),w(0xdee),w(0x1032),tuple((w(0x1036+i*4),w(0x1038+i*4)) for i in range(5)))
            print('before',get(before),'after',get(after),flush=True)
            assert get(before)!=get(after)
            assert hashlib.sha256(save.read_bytes()).hexdigest()=='ccb6ef23f0a2271e6f75041293625ee86888182dc46ff4b16346e16054d7373e'
            print('PASS advanced game state saved again; user save unchanged',flush=True)

    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d: x.XCloseDisplay(d)
        server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=5: raise SystemExit('usage: test_r336_reported_save_x11.py RETAIL_ROM EXECUTABLE REPORTED_SAVE baseline|matched')
    run(*sys.argv[1:])
