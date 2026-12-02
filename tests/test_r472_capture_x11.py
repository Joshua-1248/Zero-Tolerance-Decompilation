#!/usr/bin/env python3
"""Production frontend: same process/window, actual keyboard play, repeat mode entry."""
import os,sys,time,subprocess,tempfile,re,shutil
from pathlib import Path
from Xlib import X,XK,display
assets=os.environ.get("ZT_TEST_HD_PACK")
from Xlib.ext import xtest
rom,exe,replay=map(lambda a:str(Path(a).resolve()),sys.argv[1:4]); d=display.Display(); p=None
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp);exe=str(shutil.copy2(exe,root/Path(exe).name));(root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\nsmooth_automap=1\nremove_vertical_striping=1\n');(root/'zt_multiplayer.cfg').write_text('enabled=1\ndeathmatch=1\nlevel=0\nhumans=2\nbots=0\ncharacter0=0\ncharacter1=4\nscore_limit=0\ntime_limit=0\nspy_key0_0=65470\nspy_key1_0=65471\n')
    if assets:
        (root/'hi_res_textures').symlink_to(Path(assets).resolve(),target_is_directory=True)
        with (root/'zt_enhancements.cfg').open('a') as f:f.write('window_resolution_3d=1\nsmooth_gradients=1\nremove_checkerboarding=1\nhigh_resolution_hud=1\n')
        (root/'zt_video.cfg').write_text('video.smooth_presentation=1\nvideo.presentation_hz=120\n')
    (root/'zt_modern_controls.cfg').write_text('scheme=1\nkey8=103\n')
    def windows():
        return [w for w in d.screen().root.query_tree().children if 'Zero Tolerance' in (w.get_wm_name() or '')]
    def key(k,down):
        code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
        xtest.fake_input(d,X.KeyPress if down else X.KeyRelease,code);d.sync()
    def press(k):
        key(k,1);time.sleep(.08);key(k,0);time.sleep(.08)
    def wait(pred,t=40):
        end=time.monotonic()+t
        while time.monotonic()<end:
            r=pred()
            if r:return r
            if p.poll() is not None:raise RuntimeError('host exited')
            time.sleep(.10)
        raise AssertionError('timed out')
    def procs():
        ids=[]
        for proc in Path('/proc').glob('[0-9]*'):
            try:
                if os.path.samefile(proc/'exe',exe):ids.append(int(proc.name))
            except OSError:pass
        return sorted(ids)
    def logs():return (root/'console.log').read_text(errors='replace')
    def ready(n):return logs().count('MP MODE READY')>=n
    try:
        with (root/'console.log').open('w') as capture:
            p=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=dict(os.environ,ZT_AUDIO_DEVICE='null',ZT_MP_RENDER_CAPTURE='1'),stdout=capture,stderr=subprocess.STDOUT)
        w=wait(lambda:next(iter(windows()),None));wid=w.id;w.set_input_focus(X.RevertToParent,X.CurrentTime);w.configure(width=1648,height=895);d.sync()
        time.sleep(.5);before=procs();assert before
        press('F12');time.sleep(.3)
        for _ in range(16):press('Down')
        press('Return');time.sleep(.2);press('Up');press('Up');press('Return');time.sleep(.4);press('Up');press('Up');press('Return')
        for n in (1,2):
            wait(lambda: "Multiplayer" in (w.get_wm_name() or ""));assert [z.id for z in windows()]==[wid];assert procs()==before,(before,procs())
            assert 'Multiplayer' in w.get_wm_name();print('same window',hex(wid),'same processes',before,'match',n,flush=True)
            w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync()
            for k in ('w','Up','g','Return','F1','F2'):key(k,1)
            time.sleep(2.0 if assets else 1.0)
            for k in ('w','Up','g','Return','F1','F2'):key(k,0)
            if n==1:
                time.sleep(.2)
                press('F10');wait(lambda:'MP RENDER CAPTURE OK' in logs());cap=next(root.glob('zt_mp_render_capture.*'))
                assert (cap/'submitted.ppm').read_bytes().startswith(b'P6\n1648 895\n255\n')
                assert (cap/'native-composite.ppm').read_bytes().startswith(b'P6\n640 224\n255\n')
                for i in range(2):
                    assert (cap/f'viewer{i}-raster.bin').stat().st_size==10240
                    assert (cap/f'viewer{i}-raw.ppm').read_bytes().startswith(b'P6\n320 224\n255\n')
                    assert (cap/f'viewer{i}-cram.bin').stat().st_size==128
                    assert (cap/f'viewer{i}-scene-ram.bin').stat().st_size==65536
                    subprocess.run([replay,rom,str(cap),str(i)],check=True)
                info=(cap/'info.txt').read_text();assert 'full_upload='+str(int('ZT_MP_FULL_UPLOAD' in os.environ)) in info
                assert 'server_pixel_differences=0' in info,info
                assert (cap/'submitted.ppm').read_bytes()==(cap/'server.ppm').read_bytes()
                print('PASS exact submitted/native capture and both disk-replayed viewer scenes',flush=True)
                def shot():return w.get_image(0,0,1648,895,X.ZPixmap,0xffffffff).data
                press('F12');wait(lambda:'MP F12 OPEN' in logs());time.sleep(.3)
                menu=shot();time.sleep(.2);assert shot()==menu, 'menu changed while paused'
                # Mute from the real host menu and verify persisted setting.
                for _ in range(4):press('Up')
                press('Return');wait(lambda:(root/'zt_audio.cfg').exists());assert 'muted=1' in (root/'zt_audio.cfg').read_text()
                press('F12');wait(lambda:'MP F12 CLOSED' in logs());time.sleep(.3);assert shot()!=menu
                print('PASS F12 menu visible, host setting persisted, returned to match',flush=True)
                for _ in range(5):press('F5')
                w.configure(width=800,height=600);d.sync();time.sleep(.2)
            press('Escape');wait(lambda:logs().count('MP MODE END')>=n);wait(lambda:'original game' in (w.get_wm_name() or ''))
            assert [z.id for z in windows()]==[wid];assert procs()==before
            if n==1:press('Return')
        out=logs();
        if assets:assert 'MP HD VIEW 0' in out and 'MP HD VIEW 1' in out, 'missing HD view completion'
        print('\n'.join(l for l in out.splitlines() if 'MP MODE ' in l or 'MP AUDIO' in l or 'MP HD' in l or 'R284 HD HUD' in l),flush=True)
        ends=re.findall(r'MP MODE END ticks=(\d+) moved=([0-9a-f]+) fired=([0-9a-f]+)',out)
        assert len(ends)==2,ends
        for e in ends:assert int(e[0])>0 and int(e[1],16)==3 and int(e[2],16)==3,e
        press('F12');press('Escape');assert p.wait(timeout=12)==0
        print('PASS menu -> two in-process matches -> same window -> clean exit',flush=True)
    except Exception:
        print(logs()[-10000:],flush=True);raise
    finally:
        if p and p.poll() is None:p.terminate();p.wait(timeout=5)
        d.close()
