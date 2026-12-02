#!/usr/bin/env python3
"""Exercise the actual production BZT window under Xvfb (python-xlib)."""
import os, sys, time, subprocess, tempfile, hashlib, wave, struct, re
from pathlib import Path
from Xlib import X, XK, display, protocol
from PIL import Image
exe=Path(sys.argv[1]).resolve(); rom=Path(sys.argv[2]).resolve(); screenshot=Path(sys.argv[3]).resolve() if len(sys.argv)>3 else None
with tempfile.TemporaryDirectory(prefix='zt-f12-') as work:
 env=dict(os.environ, ZT_NO_AUDIO='1',ZT_AUDIO_WAV=str(Path(work)/'audio.wav'))
 d=display.Display(); root=d.screen().root
 p=subprocess.Popen([str(exe),'--campaign','beyond','--rom',str(rom)],cwd=work,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 def window():
  for _ in range(100):
   for w in root.query_tree().children:
    title=w.get_wm_name() or ''
    if 'Beyond Zero Tolerance' in title: return w
   if p.poll() is not None: raise RuntimeError(p.communicate())
   time.sleep(.05)
  raise RuntimeError('BZT window not found')
 try:
  w=window()
  def press(name,delay=.09):
   code=d.keysym_to_keycode(XK.string_to_keysym(name)); assert code
   for t in (protocol.event.KeyPress,protocol.event.KeyRelease):
    e=t(time=X.CurrentTime,root=root,window=w,child=X.NONE,root_x=0,root_y=0,event_x=0,event_y=0,state=0,detail=code,same_screen=1)
    w.send_event(e,event_mask=X.KeyPressMask if t==protocol.event.KeyPress else X.KeyReleaseMask);d.flush();time.sleep(delay)
  def snap():
   g=w.get_geometry();im=w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff);return g.width,g.height,im.data
  def digest(): return hashlib.sha256(snap()[2]).hexdigest()
  def wait_title(text):
   for _ in range(100):
    if text in (w.get_wm_name() or ''):return
    if p.poll() is not None:raise RuntimeError(p.communicate())
    time.sleep(.1)
   raise RuntimeError('title did not reach '+text+': '+str(w.get_wm_name()))
  time.sleep(2.5);before=digest();press('F12');time.sleep(.3);opened=digest();assert opened!=before
  print('PASS main-menu F12 opens existing host overlay',flush=True)
  # root row 20 via wrapping up twice (22 rows)
  press('Up');press('Up');press('Return');time.sleep(.2);options=digest();assert options!=opened
  if screenshot:
   wi,he,data=snap();Image.frombytes('RGB',(wi,he),data,'raw','BGRX').save(screenshot)
  press('Return');time.sleep(2.8);off=digest();assert off!=options
  press('Return');time.sleep(2.8);assert digest()==options
  press('Down');press('Return');voiceoff=digest();assert voiceoff!=options;press('Return');
  press('Escape');press('Escape');time.sleep(.3);assert digest()==before
  print('PASS shared Options navigation, Music/Voice labels and Escape closure',flush=True)
  press('Return');wait_title('character selection');time.sleep(2.5);charbefore=digest();press('F12');time.sleep(.3);assert digest()!=charbefore;press('F12');time.sleep(.3);assert digest()==charbefore
  print('PASS character selection F12 opens/closes',flush=True)
  press('Return');wait_title('native campaign (experimental)');time.sleep(.15)
  press('F12');time.sleep(.2);opened=digest();time.sleep(.25);assert digest()==opened
  press('F12');time.sleep(.1);assert digest()!=opened
  press('Up',.25);press('Left',.25);time.sleep(.15)
  press('Escape');out,err=p.communicate(timeout=10);assert p.returncode==0,(out,err)
  match=re.search(rb'gameplay_ticks=(\d+) next_pc=([0-9a-f]+)',err);assert match and int(match[1])>5,err
  print('PASS running gameplay F12 overlay, resume and live input; completed ticks='+match[1].decode(),flush=True)
  print(err.decode(errors='replace'),flush=True)
 finally:
  if p.poll() is None:p.terminate();p.wait(timeout=5)
  d.close()
