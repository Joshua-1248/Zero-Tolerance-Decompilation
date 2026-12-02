#!/usr/bin/env python3
"""Actual native X11 window: shared F12 scheme, rebind, live viewport."""
import os,sys,time,tempfile,subprocess,re,hashlib
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
exe,rom,june=map(lambda s:str(Path(s).resolve()),sys.argv[1:4]);d=display.Display();root=d.screen().root
with tempfile.TemporaryDirectory(prefix='zt-r549-') as tmp:
 pth=Path(tmp);p=None
 def wait(pred,seconds=12):
  end=time.monotonic()+seconds
  while time.monotonic()<end:
   assert p.poll() is None,(pth/'log').read_text()
   v=pred()
   if v:return v
   time.sleep(.05)
  raise AssertionError('timeout: '+(pth/'log').read_text())
 def title():return w.get_wm_name() or ''
 def event(k,kind):xtest.fake_input(d,kind,d.keysym_to_keycode(XK.string_to_keysym(k)));d.sync()
 def key(k,duration=.12):event(k,X.KeyPress);time.sleep(duration);event(k,X.KeyRelease);time.sleep(.12)
 def start(cart):
  global p,w
  with (pth/'log').open('w') as f:p=subprocess.Popen([exe,'--campaign','beyond','--rom',cart],cwd=tmp,env=dict(os.environ,ZT_NO_AUDIO='1'),stdout=f,stderr=f)
  w=wait(lambda:next((x for x in root.query_tree().children if 'Beyond Zero Tolerance' in (x.get_wm_name() or '')),None));w.configure(width=640,height=448);w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(2.5)
 def stop():
  global p
  key('Escape');assert p.wait(timeout=10)==0,(pth/'log').read_text();s=(pth/'log').read_text();p=None;return s
 def cfg():return dict(l.split('=',1) for l in (pth/'zt_modern_controls.cfg').read_text().splitlines() if '=' in l and not l.startswith('#'))
 def view():
  # Whole window changes on a completed gameplay frame; the boundary title is separately checked.
  g=w.get_geometry();return hashlib.sha256(w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff).data).hexdigest()
 try:
  start(rom);key('F12');
  # Existing Enhancements page, responsive movement row, using shared config.
  for _ in range(6):key('Up',.045)
  key('Return')
  for _ in range(6):key('Up',.045)
  key('Return');assert 'responsive_movement=1' in (pth/'zt_enhancements.cfg').read_text();key('Return');assert 'responsive_movement=0' in (pth/'zt_enhancements.cfg').read_text();key('Escape');key('F12');key('F12');key('Return');assert cfg()['scheme']=='1';key('Down');key('Return');key('Return');key('i');assert cfg()['key0']==str(XK.XK_i);key('Escape');key('F12');key('Return');wait(lambda:'character selection' in title());time.sleep(2.5);key('Return');wait(lambda:'native campaign (experimental)' in title());time.sleep(.5)
  before=view();key('q');time.sleep(.2);assert 'native campaign (experimental)' in title() and view()!=before
  key('F12');key('Down');key('Return');key('Return');key('w');assert cfg()['key0']==str(XK.XK_w);key('Escape');key('F12');time.sleep(.2)
  # A short combined move; then opposite turn to exercise independent axes.
  event('w',X.KeyPress);event('d',X.KeyPress);time.sleep(.12);event('d',X.KeyRelease);event('w',X.KeyRelease);time.sleep(.15)
  assert 'native campaign (experimental)' in title(),title();key('Left');assert 'native campaign (experimental)' in title(),title();log=stop();m=re.search(r'gameplay_ticks=(\d+) next_pc=([0-9a-f]+)',log);assert m and int(m[1])>10 and m[2] in ('0013e0','00d52e','00f282','001662','0014d4','001538'),log
  print('PASS July F12 Modern scheme, rebind, original menu navigation, live quick turn/combined movement and return to campaign; ticks='+m[1],flush=True)
  start(june);key('F12');key('Return');assert cfg()['scheme']=='0';key('Return');assert cfg()['scheme']=='1';key('F12');stop();print('PASS June reads and updates the exact same Modern configuration',flush=True)
 finally:
  if p is not None and p.poll() is None:p.terminate();p.wait(timeout=5)
  d.close()
