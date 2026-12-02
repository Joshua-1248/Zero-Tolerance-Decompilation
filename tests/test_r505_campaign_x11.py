#!/usr/bin/env python3
"""Production selector: Beyond diagnostics never enter retail, then native ZT launch."""
import os,sys,subprocess,tempfile,time,shutil
from pathlib import Path
from Xlib import X,XK,display,protocol
from Xlib.ext import xtest
exe,retail,beyond=map(lambda p:Path(p).resolve(),sys.argv[1:4]);d=display.Display()
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp);target=root/exe.name;shutil.copy2(exe,target)
    (root/'retail.bin').symlink_to(retail);(root/'beyond.bin').symlink_to(beyond)
    (root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n')
    p=subprocess.Popen([str(target)],cwd=root,env=dict(os.environ,ZT_AUDIO_DEVICE='null'),stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    def wait(predicate,seconds=30):
        end=time.monotonic()+seconds
        while time.monotonic()<end:
            assert p.poll() is None, p.communicate()
            v=predicate()
            if v:return v
            time.sleep(.05)
        raise AssertionError('timeout')
    def find(substr):
        return next((w for w in d.screen().root.query_tree().children if substr in (w.get_wm_name() or '')),None)
    def press(k):
        code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
        xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.08);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.08)
    def shot(w):
        g=w.get_geometry();return w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff).data
    try:
        w=wait(lambda:find('Select Campaign'));w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.2)
        first=shot(w);press('Down');second=shot(w);assert first!=second
        press('Return');third=shot(w);assert second!=third;assert find('Select Campaign').id==w.id;assert not find('original game')
        press('Up');press('Return');v=wait(lambda:find('original game'));assert not find('Select Campaign')
        v.send_event(protocol.event.ClientMessage(window=v,client_type=d.intern_atom('WM_PROTOCOLS'),data=(32,[d.intern_atom('WM_DELETE_WINDOW'),X.CurrentTime,0,0,0])));d.sync();assert p.wait(timeout=15)==0
        print('PASS actual X11 selector, keyboard navigation, Beyond diagnostic stays in selector, Zero Tolerance native frontend and clean exit')
    finally:
        if p.poll() is None:p.terminate();p.wait(timeout=10)
        d.close()
