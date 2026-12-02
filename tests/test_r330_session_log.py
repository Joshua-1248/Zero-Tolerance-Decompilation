#!/usr/bin/env python3
"""Actual release process, executable-relative logs with a different cwd."""
import ctypes as C, re, os, pathlib, resource, shutil, signal, subprocess, sys, tempfile, time
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
rom=pathlib.Path(sys.argv[1]).resolve()
for binary in sys.argv[2:]:
    with tempfile.TemporaryDirectory(prefix='zt-r330-test-') as tmp:
        root=pathlib.Path(tmp); bindir=root/'game'; cwd=root/'other';bindir.mkdir();cwd.mkdir()
        exe=bindir/pathlib.Path(binary).name;shutil.copy2(binary,exe)
        env={**os.environ,'ZT_AUDIO_DEVICE':'null'}
        display=next(f':{n}' for n in range(290,350) if not pathlib.Path(f'/tmp/.X11-unix/X{n}').exists());env['DISPLAY']=display
        server=subprocess.Popen(['Xvfb',display,'-screen','0','800x600x24','-nolisten','tcp'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        try:
            time.sleep(.5)
            for mode in ['missing_rom','normal','segv','term','kill','x11_loss']:
                before=set(bindir.glob('zt_session_*.log'));crashes=set(bindir.glob('zt_crash_*.log'))
                if mode=='missing_rom':
                    result=subprocess.run([str(exe),'--rom',str(root/'missing.bin')],cwd=cwd,env=env,capture_output=True,timeout=10)
                    assert result.returncode!=0
                else:
                    with (root/'stderr.txt').open('w') as err:
                        game=subprocess.Popen([str(exe),'--rom',str(rom)],cwd=cwd,env=env,stdout=subprocess.DEVNULL,stderr=err)
                        try:
                            for _ in range(150):
                                time.sleep(.1)
                                logs=set(bindir.glob('zt_session_*.log'))-before
                                if logs and 'R164: complete original program running natively from reset' in (root/'stderr.txt').read_text():break
                                assert game.poll() is None,(root/'stderr.txt').read_text()
                            else:raise AssertionError('no startup')
                            time.sleep(2.4)
                            log=next(iter(logs));text=log.read_text()
                            assert 'event=heartbeat' in text and 'stage=0x0000000000000003' in text,text
                            if mode=='normal':
                                tree=subprocess.check_output(['xwininfo','-root','-tree'],env=env,text=True)
                                win=int(re.search(r'0x[0-9a-f]+',next(line for line in tree.splitlines() if 'Zero Tolerance' in line)).group(),16)
                                x=C.CDLL('libX11.so.6');xt=C.CDLL('libXtst.so.6')
                                x.XOpenDisplay.argtypes=[C.c_char_p];x.XOpenDisplay.restype=C.c_void_p
                                x.XSetInputFocus.argtypes=[C.c_void_p,C.c_ulong,C.c_int,C.c_ulong]
                                x.XKeysymToKeycode.argtypes=[C.c_void_p,C.c_ulong];x.XKeysymToKeycode.restype=C.c_uint
                                x.XSync.argtypes=[C.c_void_p,C.c_int];x.XCloseDisplay.argtypes=[C.c_void_p]
                                xt.XTestFakeKeyEvent.argtypes=[C.c_void_p,C.c_uint,C.c_int,C.c_ulong]
                                d=x.XOpenDisplay(display.encode());assert d
                                x.XSetInputFocus(d,win,2,0);x.XSync(d,0)
                                key=x.XKeysymToKeycode(d,0xff1b)
                                xt.XTestFakeKeyEvent(d,key,1,0);x.XSync(d,0);time.sleep(.15)
                                xt.XTestFakeKeyEvent(d,key,0,0);x.XSync(d,0);x.XCloseDisplay(d)
                            elif mode=='x11_loss':server.terminate();server.wait(timeout=5)
                            else:game.send_signal({'segv':signal.SIGSEGV,'term':signal.SIGTERM,'kill':signal.SIGKILL}[mode])
                            rc=game.wait(timeout=10)
                            if mode=='normal':assert rc==0,rc
                            elif mode!='x11_loss':assert rc==-{'segv':signal.SIGSEGV,'term':signal.SIGTERM,'kill':signal.SIGKILL}[mode],rc
                            else:assert rc!=0,rc
                        finally:
                            if game.poll() is None:game.kill();game.wait()
                logs=set(bindir.glob('zt_session_*.log'))-before;assert len(logs)==1
                log=next(iter(logs));text=log.read_text();assert 'revision=R330\n' in text and 'event=startup' in text
                assert not list(cwd.glob('zt_session_*.log')) and not list(cwd.glob('zt_crash_*.log'))
                if mode=='normal':assert 'event=escape_exit' in text and 'event=normal_exit' in text,text
                if mode=='missing_rom':assert 'event=error_exit' in text,text
                if mode=='kill':assert 'event=normal_exit' not in text and 'event=fatal_signal' not in text,text
                if mode in ('segv','term'):
                    assert 'event=fatal_signal' in text,text
                    new=set(bindir.glob('zt_crash_*.log'))-crashes;assert len(new)==1
                    assert 'revision=R330\n' in next(iter(new)).read_text()
                if mode=='x11_loss':assert 'event=exit_without_main_result' in text or 'event=error_exit' in text,text
                print(f'{exe.name}: {mode} PASS ({log.stat().st_size} bytes; executable directory only)',flush=True)
        finally:
            if server.poll() is None:server.terminate();server.wait(timeout=5)
