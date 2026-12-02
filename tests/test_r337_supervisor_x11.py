#!/usr/bin/env python3
"""R337: verify built-in supervision from a real R324 save.
Requires Xvfb, X11, Xtst and xwininfo. The source save is read-only.
Requires the original reported save, not distributed in this package.
"""
import ctypes as C
import hashlib
import os
import signal
import resource
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time


def run(rom, executable, save, mode):
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    scenario="matched"
    assert mode in ("kill","segv","x11","term")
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
            key(ord('w'),True);key(ord('f'),True)
            time.sleep(3)
            key(ord('w'),False);key(ord('f'),False)
            s=session(); assert 'revision=R337\n' in s
            process_file,=game_dir.glob('zt_process_*.log')
            pid=int(re.search(r'game_pid=(0x[0-9a-f]+)',process_file.read_text()).group(1),16)
            assert pid!=proc.pid
            assert int(re.findall(r'frame_level=(0x[0-9a-f]+)',s)[-1],16)==32
            assert int(re.findall(r'cheats_mask=(0x[0-9a-f]+)',s)[-1],16)==23
            assert not list(p.glob('zt_*log'))
            assert not list(game_dir.glob('zt_crash_*'))
            if mode=='x11': server.terminate();server.wait(timeout=5)
            elif mode=='term': proc.terminate()
            else: os.kill(pid,signal.SIGKILL if mode=='kill' else signal.SIGSEGV)
            code=proc.wait(timeout=10)
            report=process_file.read_text()
            assert 'event=game_terminated' in report and 'peak_rss_kib=' in report
            assert 'flight_recorder_begin' in report and 'flight_recorder_end' in report
            frames=re.findall(r'frame_vblank=(0x[0-9a-f]+)',report)
            assert len(frames)>=20, len(frames)
            assert len(frames)<=128
            assert int(frames[-1],16)>32852
            assert re.findall(r'cheats_mask=(0x[0-9a-f]+)',report)[-1].endswith('17')
            assert int(re.findall(r'frame_irq_pc=(0x[0-9a-f]+)',report)[-1],16)>0
            assert re.findall(r'player_xy=(0x[0-9a-f]+)',report)
            if mode=='x11':
                assert code!=0 and 'exit_status=' in report,report[:500]
            else:
                sig={'kill':9,'segv':11,'term':15}[mode]
                assert code==128+sig and int(re.search(r'termination_signal=(0x[0-9a-f]+)',report).group(1),16)==sig
            if mode in ('segv','term'):
                native,=game_dir.glob('zt_crash_*_native.log')
                text=native.read_text()
                assert 'memory_maps_begin' in text and 'memory_maps_end' in text
                assert 'host_stack_pointer=' in text and 'flight_recorder_begin' in text
            if mode=='kill':assert not list(game_dir.glob('zt_crash_*'))
            assert (p/'zt_quicksave.dat').read_bytes()==save.read_bytes()
            print(f'PASS {Path(executable).name} {mode}: code={code} frames={len(frames)} last_vblank={int(frames[-1],16)} no_clip=off; logs beside executable; save unchanged',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=3)
            except subprocess.TimeoutExpired: proc.kill(); proc.wait()
        if d and server.poll() is None: x.XCloseDisplay(d)
        if server.poll() is None: server.terminate(); server.wait()


if __name__ == '__main__':
    if len(sys.argv)!=5: raise SystemExit('usage: test_r337_supervisor_x11.py RETAIL_ROM EXECUTABLE REPORTED_SAVE kill|segv|x11|term')
    run(*sys.argv[1:])
