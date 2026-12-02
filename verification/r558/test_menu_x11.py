import os,sys,time,tempfile,subprocess
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
exe,rom=[str(Path(p).resolve()) for p in sys.argv[1:3]]
d=display.Display();root=d.screen().root
with tempfile.TemporaryDirectory() as tmp:
 pth=Path(tmp);p=None
 def event(k,kind):xtest.fake_input(d,kind,d.keysym_to_keycode(XK.string_to_keysym(k)));d.sync()
 def key(k):event(k,X.KeyPress);time.sleep(.07);event(k,X.KeyRelease);time.sleep(.07)
 def wait(pred,seconds=15):
  end=time.monotonic()+seconds
  while time.monotonic()<end:
   assert p.poll() is None,(pth/'log').read_text();v=pred()
   if v:return v
   time.sleep(.05)
  raise AssertionError((pth/'log').read_text())
 def title():return w.get_wm_name() or ''
 def menu_row(row):
  key('F12')
  # 22 root rows with ZT_R401_IN_PROCESS.
  for i in range(22-row):key('Up')
 def text(name):return (pth/name).read_text()
 try:
  with (pth/'log').open('w') as f:p=subprocess.Popen([exe,'--campaign','beyond','--rom',rom],cwd=tmp,env=dict(os.environ,ZT_NO_AUDIO='1'),stdout=f,stderr=f)
  w=wait(lambda:next((x for x in root.query_tree().children if 'Beyond Zero Tolerance' in (x.get_wm_name() or '')),None));w.configure(width=640,height=480);w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(2.5)
  menu_row(14);key('Right');assert 'video.presentation_hz=75' in text('zt_video.cfg'),text('zt_video.cfg');key('Up');key('Return');assert 'video.smooth_presentation=0' in text('zt_video.cfg');key('Return');assert 'video.smooth_presentation=1' in text('zt_video.cfg');key('F12')
  menu_row(16);key('Return');key('Return');assert 'stabilize_frame_rate=1' in text('zt_enhancements.cfg');key('F12')
  menu_row(15);key('Return');key('Down');key('Return');assert 'infinite_ammo=1' in text('zt_cheats.cfg');key('F12')
  menu_row(18);key('Return');key('Return');assert (pth/'zt_preferences.cfg').exists();key('F12')
  key('Return');wait(lambda:'character selection' in title());time.sleep(2.5);key('Return');wait(lambda:'native campaign (experimental)' in title());time.sleep(1)
  menu_row(16);key('Return');key('Down');key('Down');key('Return');assert 'remove_vertical_striping=1' in text('zt_enhancements.cfg')
  for i in range(7):key('Down')
  key('Return');assert 'remove_checkerboarding=1' in text('zt_enhancements.cfg');key('F12');time.sleep(.6)
  menu_row(15);key('Return');key('Down');key('Down');key('Down');key('Return');assert 'no_clip=1' in text('zt_cheats.cfg');key('F12')
  event('Up',X.KeyPress);time.sleep(1.5);event('Up',X.KeyRelease);time.sleep(.4);assert 'native campaign (experimental)' in title()
  menu_row(15);key('Return');key('Down');key('Down');key('Down');key('Return');assert 'no_clip=0' in text('zt_cheats.cfg');key('F12')
  menu_row(19);key('Return');key('Down');key('Return');wait(lambda:'native main menu' in title());time.sleep(1)
  key('Escape');assert p.wait(timeout=8)==0;print(text('log'));print('PASS live F12 rate, Smooth Presentation, Stabilize Frame Rate, Infinite Ammo, preference persistence, stripe and checkerboard filters, No-Clipping toggle and Return to Main Menu')
 finally:
  if p and p.poll() is None:p.terminate();p.wait(timeout=5)
  d.close()
