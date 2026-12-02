#!/usr/bin/env python3
"""Real X11 input: shared persistent setup across both prototypes and retail."""
import os,sys,time,tempfile,subprocess
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
exe,july,june,retail=map(lambda x:str(Path(x).resolve()),sys.argv[1:5])
d=display.Display();root=d.screen().root
with tempfile.TemporaryDirectory(prefix='r542-') as tmp:
 pth=Path(tmp);proc=None;win=None
 (pth/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n')
 (pth/'zt_multiplayer.cfg').write_text('enabled=0\nlevel=16\nhumans=2\nbots=0\nscore_limit=0\ntime_limit=0\n')
 def cfg():return dict(l.split('=',1) for l in (pth/'zt_multiplayer.cfg').read_text().splitlines())
 def wait(pred,seconds=30):
  end=time.monotonic()+seconds
  while time.monotonic()<end:
   if proc.poll() is not None:raise AssertionError(f'exited {proc.returncode}: '+(pth/'log').read_text())
   v=pred()
   if v:return v
   time.sleep(.05)
  raise AssertionError('timeout: '+(pth/'log').read_text()[-2000:])
 def key(k,n=1):
  code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code
  for _ in range(n):
   xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.045)
   xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.05)
 def start(rom):
  global proc,win
  with (pth/'log').open('w') as f:proc=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=dict(os.environ,ZT_NO_AUDIO='1'),stdout=f,stderr=f)
  win=wait(lambda:next((w for w in root.query_tree().children if 'Zero Tolerance' in (w.get_wm_name() or '')),None))
  win.configure(width=960,height=600);win.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.6)
 def stop():
  global proc
  key('Escape');assert proc.wait(timeout=10)==0,(pth/'log').read_text();proc=None;time.sleep(.2)
 def enter_setup(enable=False):
  key('F12');key('Up',6);key('Return');key('Up',3)
  if enable:key('Return');assert cfg()['enabled']=='1'
  key('Down');key('Return');time.sleep(.15)
 try:
  if '--retail-only' not in sys.argv:
   start(july);enter_setup(True);key('Right');assert cfg()['deathmatch']=='1';key('Down');before=cfg();key('Right');key('Return');assert cfg()==before,'prototype changed retail map ID';key('Down');key('Right');assert cfg()['humans']=='3';key('Left');assert cfg()['humans']=='2';key('Down',2);key('Return');key('Right');assert cfg()['bots']=='1';key('Escape');key('Down',6);key('Return');key('Return');key('Left');assert cfg()['spy_key0_0']==str(XK.XK_Left);key('Escape');key('Down');before=cfg();key('Return');assert cfg()==before;assert 'Multiplayer' not in win.get_wm_name();key('F12');stop();print('PASS July: shared setup, bot edit, spycam arrow binding, level/launch guards',flush=True)
   start(june);enter_setup();key('Right');assert cfg()['deathmatch']=='0';assert cfg()['bots']=='1' and cfg()['spy_key0_0']==str(XK.XK_Left);key('Down',4);key('Return');key('Left');assert cfg()['bots']=='0';key('Escape');key('F12');stop();print('PASS June: loaded July configuration, edited same file, clean exit',flush=True)
  else:
   (pth/'zt_multiplayer.cfg').write_text('enabled=1\ndeathmatch=0\nlevel=16\nhumans=2\nbots=0\nscore_limit=0\ntime_limit=0\nspy_key0_0=65361\n')
  start(retail);enter_setup();assert cfg()['deathmatch']=='0';key('Right');assert cfg()['deathmatch']=='1';key('Up',2);key('Return');wait(lambda:'Multiplayer' in (win.get_wm_name() or ''),40);assert cfg()['level']=='16';key('F12');wait(lambda:'MP F12 OPEN' in (pth/'log').read_text());key('Up',5);key('Return');wait(lambda:(pth/'zt_audio.cfg').exists());assert 'muted=1' in (pth/'zt_audio.cfg').read_text();key('F12');wait(lambda:'MP F12 CLOSED' in (pth/'log').read_text());key('Escape');wait(lambda:'original game' in (win.get_wm_name() or ''));assert 'MP MODE END' in (pth/'log').read_text();key('F12');stop();print('PASS retail: inherited prototype setup, live multiplayer F12 and mute, returned to same window',flush=True)
 finally:
  if proc is not None and proc.poll() is None:proc.terminate();proc.wait(timeout=5)
  d.close()
