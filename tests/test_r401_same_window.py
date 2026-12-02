#!/usr/bin/env python3
"""Production frontend: same process/window, actual keyboard play, repeat mode entry."""
import os,sys,time,subprocess,tempfile,re,shutil
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
rom,exe=map(lambda a:str(Path(a).resolve()),sys.argv[1:3]); d=display.Display(); p=None
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp);exe=str(shutil.copy2(exe,root/Path(exe).name));(root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n');(root/'zt_multiplayer.cfg').write_text('enabled=1\ndeathmatch=1\nlevel=0\nhumans=2\nbots=0\ncharacter0=0\ncharacter1=4\nscore_limit=0\ntime_limit=0\nspy_key0_0=65470\nspy_key1_0=65471\n')
    def windows():
        return [w for w in d.screen().root.query_tree().children if 'Zero Tolerance' in (w.get_wm_name() or '')]
    def key(k,down):
        code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
        xtest.fake_input(d,X.KeyPress if down else X.KeyRelease,code);d.sync()
    def press(k):
        key(k,1);time.sleep(.12);key(k,0);time.sleep(.15)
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
    def logs():return '\n'.join(x.read_text(errors='replace') for x in root.glob('zt_session*.log'))
    def ready(n):return logs().count('PREVIEW READY')>=n
    try:
        p=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=dict(os.environ,ZT_AUDIO_DEVICE='null'))
        w=wait(lambda:next(iter(windows()),None));wid=w.id;w.set_input_focus(X.RevertToParent,X.CurrentTime);w.configure(width=960,height=540);d.sync()
        time.sleep(.5);before=procs();assert before
        press('F12');time.sleep(.3)
        for _ in range(16):press('Down')
        press('Return');time.sleep(.2);press('Up');press('Up');press('Return');time.sleep(.4);press('Up');press('Up');press('Return')
        for n in (1,2):
            wait(lambda:ready(n));assert [z.id for z in windows()]==[wid];assert procs()==before,(before,procs())
            assert 'Multiplayer' in w.get_wm_name();print('same window',hex(wid),'same processes',before,'match',n,flush=True)
            w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync()
            for k in ('w','Up','space','Return','F1','F2'):key(k,1)
            time.sleep(.32)
            for k in ('w','Up','space','Return','F1','F2'):key(k,0)
            if n==1:
                for _ in range(5):press('F5')
                w.configure(width=800,height=600);d.sync();time.sleep(.2)
            press('Escape');wait(lambda:logs().count('PREVIEW END')>=n);wait(lambda:'original game' in (w.get_wm_name() or ''))
            assert [z.id for z in windows()]==[wid];assert procs()==before
            if n==1:press('Return')
        out=logs();print('\n'.join(l for l in out.splitlines() if 'PREVIEW ' in l or 'MP AUDIO' in l),flush=True)
        ends=re.findall(r'PREVIEW END ticks=(\d+) movement_ticks=(\d+) weapon_sound_ticks=(\d+) moved_mask=([0-9a-f]+) fired_mask=([0-9a-f]+) spy_mask=([0-9a-f]+) map_zoom=([^\n]+)',out)
        assert len(ends)==2,ends
        for e in ends:assert int(e[0])>0 and int(e[1])>0 and int(e[2])>0 and int(e[3],16)==3 and int(e[4],16)==3 and int(e[5],16)==3,e
        assert ends[0][6]=='-5,0,0,0',ends
        press('Escape');press('F12');press('Escape');assert p.wait(timeout=12)==0
        print('PASS menu -> two in-process matches -> same window -> clean exit',flush=True)
    except Exception:
        print(logs()[-10000:],flush=True);raise
    finally:
        if p and p.poll() is None:p.terminate();p.wait(timeout=5)
        d.close()
