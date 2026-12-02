#!/usr/bin/env python3
"""Boot the actual release with retail ROM; deliver a controlled fatal signal.
This tests the real process's installed handler, not an organic gameplay fault.
"""
import os,pathlib,resource,shutil,signal,subprocess,sys,tempfile,time
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
rom=str(pathlib.Path(sys.argv[1]).resolve())
for executable in sys.argv[2:]:
    with tempfile.TemporaryDirectory(prefix='zt-r321-live-') as tmp:
        d=pathlib.Path(tmp);exe=d/pathlib.Path(executable).name;shutil.copy2(executable,exe)
        display=next(f':{n}' for n in range(250,290) if not pathlib.Path(f'/tmp/.X11-unix/X{n}').exists())
        env={**os.environ,'DISPLAY':display,'ZT_AUDIO_DEVICE':'null'}
        server=subprocess.Popen(['Xvfb',display,'-screen','0','800x600x24','-nolisten','tcp'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        game=None
        try:
            time.sleep(.5)
            with (d/'stderr.txt').open('w') as stderr:
                game=subprocess.Popen([str(exe),'--rom',rom],cwd=d,env=env,stdout=subprocess.DEVNULL,stderr=stderr)
                for i in range(150):
                    time.sleep(.1)
                    if 'R164: complete original program running natively from reset' in (d/'stderr.txt').read_text():break
                    assert game.poll() is None,(d/'stderr.txt').read_text()
                else:raise AssertionError((d/'stderr.txt').read_text())
                time.sleep(.6)
                assert not list(d.glob('zt_crash_*.log'))
                game.send_signal(signal.SIGSEGV)
                assert game.wait(timeout=10)==-signal.SIGSEGV
            files=list(d.glob('zt_crash_*_native.log'));assert len(files)==1
            text=files[0].read_text()
            assert 'revision=R321\n' in text and 'signal_name=SIGSEGV' in text
            assert 'stage=0x0000000000000003' in text
            assert 'last_game_pc=0x0000000000000000' not in text
            assert 'last_vblank_low32=0x0000000000000000' not in text
            assert 'compiler=' in text and 'executable_load_base=' in text
            assert str(files[0]) in (d/'stderr.txt').read_text()
            print(executable+': actual X11 release, retail boot, controlled SIGSEGV, game context report, fatal exit PASS')
            print(text)
        finally:
            if game and game.poll() is None:game.kill();game.wait()
            server.terminate();server.wait(timeout=5)
