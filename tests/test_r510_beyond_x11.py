#!/usr/bin/env python3
"""Production X11 selector, native menu pixels, menu input and CFG."""
import os,sys,subprocess,tempfile,time,shutil
from pathlib import Path
from Xlib import X,XK,display,protocol
from Xlib.ext import xtest
from PIL import Image
exe,retail,big,june=map(lambda p:Path(p).resolve(),sys.argv[1:5]);d=display.Display()
with tempfile.TemporaryDirectory() as tmp:
 root=Path(tmp);target=root/exe.name;shutil.copy2(exe,target)
 (root/'retail.bin').symlink_to(retail);(root/'beyond.bin').symlink_to(big)
 (root/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n')
 env=dict(os.environ,ZT_AUDIO_DEVICE='null')
 def run(args):return subprocess.Popen([str(target)]+args,cwd=root,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 def find(name):return next((w for w in d.screen().root.query_tree().children if name in (w.get_wm_name() or '')),None)
 def wait(p,fn,seconds=15):
  end=time.monotonic()+seconds
  while time.monotonic()<end:
   assert p.poll() is None,p.communicate();v=fn()
   if v:return v
   time.sleep(.05)
  raise AssertionError('timeout')
 def focus(w):w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.05)
 def press(k):
  code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code;xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.07);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.07)
 def shot(w):
  g=w.get_geometry();data=w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff).data
  if isinstance(data,str):data=data.encode('latin1')
  return Image.frombytes('RGB',(g.width,g.height),data,'raw','BGRX')
 for rom,options in ((big,True),(june,False)):
  cfg=root/'zt_video.cfg';cfg.write_text('video.presentation_hz=60\nvideo.smooth_presentation=1\ndevelopment.movement_hz=15\nvideo.window_width=640\nvideo.window_height=448\n')
  ppm=root/'expected.ppm';subprocess.run([str(target),'--campaign','beyond','--rom',str(rom),'--dump-menu-frame',str(ppm)],cwd=root,env=env,check=True,capture_output=True)
  native=Image.open(ppm).convert('RGB');expected=native.resize((640,448),Image.Resampling.NEAREST)
  p=run([] if options else ['--campaign','beyond','--rom',str(rom)])
  try:
   if options:
    w=wait(p,lambda:find('Select Campaign'));focus(w);press('Down');press('Return')
   w=wait(p,lambda:find('native main menu'));focus(w);wait(p,lambda:shot(w).tobytes()==expected.tobytes());assert not find('Select Campaign')
   w.configure(width=800,height=560);d.sync();expected2=Image.new('RGB',(800,560));expected2.putdata([native.getpixel((x*320//800,y*224//560)) for y in range(560) for x in range(800)]);wait(p,lambda:shot(w).size==(800,560) and shot(w).tobytes()==expected2.tobytes());wait(p,lambda:'video.window_width=800' in cfg.read_text() and 'video.window_height=560' in cfg.read_text());assert 'video.smooth_presentation=1' in cfg.read_text()
   if options:press('Down');assert shot(w).tobytes()!=expected2.tobytes()
   press('Return');wait(p,lambda:find('Options selected' if options else 'Start selected'));press('Escape');assert p.wait(timeout=10)==0;print(p.communicate()[1].decode().strip());print('PASS native menu X11 pixels 286720 + 448000; selection, resize and CFG:',rom.name)
  finally:
   if p.poll() is None:p.terminate();p.wait(timeout=10)
 p=run([])
 try:
  w=wait(p,lambda:find('Select Campaign'));focus(w);press('Return');v=wait(p,lambda:find('original game'));assert not find('Select Campaign');v.send_event(protocol.event.ClientMessage(window=v,client_type=d.intern_atom('WM_PROTOCOLS'),data=(32,[d.intern_atom('WM_DELETE_WINDOW'),X.CurrentTime,0,0,0])));d.sync();assert p.wait(timeout=15)==0;print('PASS retail frontend unaffected')
 finally:
  if p.poll() is None:p.terminate();p.wait(timeout=10)
 d.close()
