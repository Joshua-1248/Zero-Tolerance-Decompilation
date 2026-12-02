#!/usr/bin/env python3
"""Real X11 input and readback from July gameplay after moving, then sustained turning."""
import os, sys, time, tempfile, subprocess, re, hashlib
from pathlib import Path
from Xlib import X, XK, display
from Xlib.ext import xtest
exe,rom=map(lambda s:str(Path(s).resolve()),sys.argv[1:3]); d=display.Display();root=d.screen().root
with tempfile.TemporaryDirectory(prefix='zt-r550-') as tmp:
 pth=Path(tmp);(pth/'zt_modern_controls.cfg').write_text('scheme=1\n');(pth/'zt_enhancements.cfg').write_text('quick_kick=1\n');p=None
 def title():return w.get_wm_name() or ''
 def wait(pred,seconds=12):
  end=time.monotonic()+seconds
  while time.monotonic()<end:
   assert p.poll() is None,(pth/'log').read_text();v=pred()
   if v:return v
   time.sleep(.04)
  raise AssertionError('timeout: '+(pth/'log').read_text())
 def event(k,kind):xtest.fake_input(d,kind,d.keysym_to_keycode(XK.string_to_keysym(k)));d.sync()
 def key(k,duration=.12):event(k,X.KeyPress);time.sleep(duration);event(k,X.KeyRelease);time.sleep(.12)
 def live():assert p.poll() is None and 'native campaign (experimental)' in title(),(title(),(pth/'log').read_text())
 def snap():
  g=w.get_geometry();return w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff).data
 try:
  with (pth/'log').open('w') as f:p=subprocess.Popen([exe,'--campaign','beyond','--rom',rom],cwd=tmp,env=dict(os.environ,ZT_NO_AUDIO='1'),stdout=f,stderr=f)
  w=wait(lambda:next((x for x in root.query_tree().children if 'Beyond Zero Tolerance' in (x.get_wm_name() or '')),None));w.configure(width=1280,height=896);w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(2.5)
  key('Return');wait(lambda:'character selection' in title());time.sleep(2.5);key('Return');wait(lambda:'native campaign (experimental)' in title());time.sleep(1.2)
  # Avoid the known pickup cell: move toward starting wall, then release
  # movement and turn both ways. These runs previously hit $CE68.
  key('w',.8);live();event('Left',X.KeyPress)
  images=set()
  for _ in range(45):
   time.sleep(.075);live();pixels=snap();assert any(pixels), 'black frame';images.add(hashlib.sha256(pixels).digest())
  event('Left',X.KeyRelease);time.sleep(.25);live();event('Right',X.KeyPress)
  for _ in range(45):
   time.sleep(.075);live();pixels=snap();assert any(pixels), 'black frame';images.add(hashlib.sha256(pixels).digest())
  event('Right',X.KeyRelease);time.sleep(.25);live();assert len(images)>12,len(images)
  # Verify the overlay is not an opaque black frame and controls continue.
  key('v');live();key('F12');time.sleep(.15);assert any(snap());key('F12');live()
  key('Escape');assert p.wait(timeout=10)==0,(pth/'log').read_text();s=(pth/'log').read_text();print(s.strip());assert 'gameplay stopped:' not in s
  m=re.search(r'gameplay_ticks=(\d+)',s);assert m and int(m[1])>100,s
  print(f'PASS live X11 movement then sustained opposite turns; 90 nonblack sampled frames, {len(images)} distinct images, F12 and Quick Kick input; ticks={m[1]}',flush=True)
 finally:
  if p is not None and p.poll() is None:p.terminate();p.wait(timeout=5)
  d.close()
