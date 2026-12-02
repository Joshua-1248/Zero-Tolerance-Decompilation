#!/usr/bin/env python3
"""Actual production X11 client resize, config persistence, relaunch, shared MP window."""
import os,sys,subprocess,tempfile,time,shutil
from pathlib import Path
from Xlib import X,XK,display,protocol
from Xlib.ext import xtest
rom,exe=map(lambda x:str(Path(x).resolve()),sys.argv[1:3]);d=display.Display()
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp);exe=str(shutil.copy2(exe,root/Path(exe).name));cfg=root/'zt_video.cfg'
    cfg.write_text('video.presentation_hz=75\nvideo.smooth_presentation=1\ndevelopment.movement_hz=15\n')
    (root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n')
    (root/'zt_multiplayer.cfg').write_text('enabled=1\ndeathmatch=1\nlevel=0\nhumans=1\nbots=1\ncharacter0=0\ncharacter1=4\nscore_limit=0\ntime_limit=0\n')
    p=None;capture=None
    def settings():return dict(x.split('=',1) for x in cfg.read_text().splitlines() if '=' in x)
    def size(w):g=w.get_geometry();return g.width,g.height
    def wait(pred,seconds=35):
        until=time.monotonic()+seconds
        while time.monotonic()<until:
            if p.poll() is not None:raise RuntimeError('process exited')
            a=pred()
            if a:return a
            time.sleep(.05)
        raise AssertionError('timeout')
    def launch():
        global p,capture
        capture=(root/'console.log').open('a');p=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=dict(os.environ,ZT_AUDIO_DEVICE='null'),stdout=capture,stderr=subprocess.STDOUT)
        w=wait(lambda:next((w for w in d.screen().root.query_tree().children if 'Zero Tolerance' in (w.get_wm_name() or '')),None))
        wait(lambda:'original game' in (w.get_wm_name() or ''));w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();return w
    def close(w):
        w.send_event(protocol.event.ClientMessage(window=w,client_type=d.intern_atom('WM_PROTOCOLS'),data=(32,[d.intern_atom('WM_DELETE_WINDOW'),X.CurrentTime,0,0,0])))
        d.sync();assert p.wait(timeout=15)==0;capture.close()
    def check(w,ww,hh):
        assert size(w)==(ww,hh),size(w)
        wait(lambda:settings().get('video.window_width')==str(ww) and settings().get('video.window_height')==str(hh))
        assert settings()['video.presentation_hz']=='75' and settings()['video.smooth_presentation']=='1'
    def resize(w,ww,hh):w.configure(width=ww,height=hh);d.sync();wait(lambda:size(w)==(ww,hh));check(w,ww,hh)
    def press(k):
        code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
        xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.08);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.08)
    try:
        w=launch();check(w,640,448);resize(w,1001,701);resize(w,1111,777);close(w)
        w=launch();check(w,1111,777);wid=w.id
        press('F12');time.sleep(.3)
        for _ in range(16):press('Down')
        press('Return');time.sleep(.2);press('Up');press('Up');press('Return');time.sleep(.4);press('Up');press('Up');press('Return')
        wait(lambda:'Multiplayer' in (w.get_wm_name() or ''));assert w.id==wid
        resize(w,1277,719);press('Escape');wait(lambda:'original game' in (w.get_wm_name() or ''));check(w,1277,719);close(w)
        w=launch();check(w,1277,719);close(w)
        print('PASS default size, multiple live resizes, clean relaunch, in-match resize, same window return, second relaunch, video options preserved')
    except Exception:
        print((root/'console.log').read_text(errors='replace')[-5000:]);raise
    finally:
        if p and p.poll() is None:p.terminate();p.wait(timeout=5)
        if capture and not capture.closed:capture.close()
        d.close()
