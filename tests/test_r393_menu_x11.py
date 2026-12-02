#!/usr/bin/env python3
"""Launch a native new match from the actual host menu and return to host."""
import os,sys,time,subprocess,tempfile
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
rom,exe=map(lambda a:str(Path(a).resolve()),sys.argv[1:3]); d=display.Display(); p=None
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp);(root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n');(root/'zt_multiplayer.cfg').write_text('enabled=1\ndeathmatch=1\nlevel=0\nhumans=2\nbots=0\ncharacter0=0\ncharacter1=4\nscore_limit=0\ntime_limit=0\n')
    def window(preview=False):
        for w in d.screen().root.query_tree().children:
            n=w.get_wm_name() or ''
            if 'Zero Tolerance' in n and ('multiplayer preview' in n)==preview:return w
    def press(k):
        code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
        xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.12);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.15)
    def wait(pred,t=35):
        end=time.monotonic()+t
        while time.monotonic()<end:
            r=pred()
            if r:return r
            if p.poll() is not None:raise RuntimeError('host exited')
            time.sleep(.15)
        raise AssertionError('timed out')
    try:
        p=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=dict(os.environ,ZT_AUDIO_DEVICE='null'))
        w=wait(window);w.set_input_focus(X.RevertToParent,X.CurrentTime);w.configure(width=640,height=448);d.sync()
        time.sleep(.5);press('F12');time.sleep(.3)
        for _ in range(16):press('Down')
        press('Return');time.sleep(.2)
        press('Up');press('Up');press('Return');time.sleep(.4)
        press('Up');press('Up');press('Return')
        child=wait(lambda:window(True),40);time.sleep(1);child.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();press('Escape')
        wait(lambda:not window(True),15);assert p.poll() is None
        w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();press('Escape');press('F12');press('Escape');assert p.wait(timeout=12)==0
        print('PASS real host menu -> new match -> return -> clean exit',flush=True)
    finally:
        if p and p.poll() is None:p.terminate();p.wait(timeout=5)
        d.close()
