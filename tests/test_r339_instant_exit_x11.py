#!/usr/bin/env python3
"""R339: verify built-in supervision from a real R324 save.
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
    assert mode in ("kill","segv","x11","term","stall","zero","protocol","clean")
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
            if mode in ('zero','protocol'):
                injector=p/'inject.so'
                subprocess.run(['gcc','-shared','-fPIC',str(Path(__file__).with_name('r339_instant_exit_inject.c')),'-o',str(injector),'-ldl','-lX11'],check=True)
                env.update(LD_PRELOAD=str(injector),ZT_TEST_EXIT_TRIGGER=str(p/'trigger'),ZT_TEST_EXIT_MODE=mode)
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
            s=session(); assert ('revision='+os.environ.get('ZT_EXPECT_REVISION','R339')+'\n') in s
            process_file,=game_dir.glob('zt_process_*.log')
            pid=int(re.search(r'game_pid=(0x[0-9a-f]+)',process_file.read_text()).group(1),16)
            assert pid!=proc.pid
            assert int(re.findall(r'frame_level=(0x[0-9a-f]+)',s)[-1],16)==32
            assert int(re.findall(r'cheats_mask=(0x[0-9a-f]+)',s)[-1],16)==23
            assert not list(p.glob('zt_*log'))
            assert not list(game_dir.glob('zt_crash_*'))
            if mode=='stall':
                def wait_marker(marker,timeout):
                    until=time.monotonic()+timeout
                    while time.monotonic()<until:
                        report=process_file.read_text()
                        if marker in report and "flight_recorder_end" in report.split(marker)[-1]: return
                        assert proc.poll() is None,state()[-2000:]
                        time.sleep(.2)
                    raise AssertionError(f'missing {marker}')
                press(0xffc9);time.sleep(12)
                assert 'event=f12_paused' in session()
                assert 'event=possible_host_stall' not in process_file.read_text()
                print('PASS 12 seconds paused: no false stall',flush=True)
                wait_marker('event=supervisor_checkpoint',35)
                check=process_file.read_text().split('event=supervisor_checkpoint')[-1]
                assert 'VmRSS:' in check and 'Threads:' in check and 'last_game_event=f12_paused' in check
                print('PASS live checkpoint contains paused state and resources',flush=True)
                press(0xffc9);time.sleep(1)
                assert 'event=f12_resumed' in session()
                os.kill(pid,signal.SIGSTOP)
                try:
                    wait_marker('event=possible_host_stall',14)
                    text=process_file.read_text().split('event=possible_host_stall')[-1]
                    assert 'thread_waits_end' in text and 'flight_recorder_end' in text and 'State:\tT' in text,text[:1000]
                    assert proc.poll() is None
                    print('PASS stopped game: stall report contains resources, thread waits and flight history',flush=True)
                finally: os.kill(pid,signal.SIGCONT)
                wait_marker('event=host_progress_resumed',8)
                print('PASS resumed game detected',flush=True)
                os.kill(pid,signal.SIGSEGV)
            elif mode=='clean': press(0xff1b)
            elif mode in ('zero','protocol'): (p/'trigger').touch()
            elif mode=='x11': server.terminate();server.wait(timeout=5)
            elif mode=='term': proc.terminate()
            else: os.kill(pid,signal.SIGKILL if mode=='kill' else signal.SIGSEGV)
            code=proc.wait(timeout=10)
            report=process_file.read_text()
            assert 'event=game_terminated' in report and 'peak_rss_kib=' in report
            assert 'flight_recorder_begin' in report and 'flight_recorder_end' in report
            final=report.split('event=game_terminated')[-1]
            frames=re.findall(r'frame_vblank=(0x[0-9a-f]+)',final)
            assert len(frames)>=(1 if mode=='clean' else 20), len(frames)
            assert len(frames)<=512
            assert int(frames[-1],16)>32852
            assert re.findall(r'cheats_mask=(0x[0-9a-f]+)',report)[-1].endswith('17')
            assert int(re.findall(r'frame_irq_pc=(0x[0-9a-f]+)',report)[-1],16)>0
            assert re.findall(r'player_xy=(0x[0-9a-f]+)',report)
            assert 'process_report_complete' in final and 'child_stderr_tail_end' in final
            if mode=='clean':
                assert code==0 and 'termination_class=clean_main_return' in final and len(frames)==1
                assert 'main_finish_marker=0x0000000000000001' in final
            elif mode in ('zero','protocol'):
                assert len(frames)>128 and 'termination_class=exit_without_main_finish' in final
                assert 'R339_TEST: instant exit stderr marker' in final
                assert 'main_finish_marker=0x0000000000000000' in final
                if mode=='zero': assert code==0
                else: assert code!=0 and 'X11 protocol error:' in final and 'last_game_event=x11_protocol_error' in final
            elif mode=='x11':
                assert 'last_game_event=x11_io_error' in final and 'termination_class=exit_without_main_finish' in final
                assert code!=0 and 'exit_status=' in report,report[:500]
            else:
                sig={'kill':9,'segv':11,'term':15,'stall':11}[mode]
                assert code==128+sig and int(re.search(r'termination_signal=(0x[0-9a-f]+)',report).group(1),16)==sig
            if mode in ('segv','term','stall'):
                native,=game_dir.glob('zt_crash_*_native.log')
                text=native.read_text()
                assert 'memory_maps_begin' in text and 'memory_maps_end' in text
                assert 'host_stack_pointer=' in text and 'flight_recorder_begin' in text
                assert 'host_rax=' in text and 'host_r15=' in text and 'host_efl=' in text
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
    if len(sys.argv)!=5: raise SystemExit('usage: test_r339_instant_exit_x11.py RETAIL_ROM EXECUTABLE REPORTED_SAVE kill|segv|x11|term|stall|zero|protocol|clean')
    run(*sys.argv[1:])
