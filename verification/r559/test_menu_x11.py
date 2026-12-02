import os,sys,time,tempfile,subprocess
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
exe,rom=[str(Path(p).resolve()) for p in sys.argv[1:3]]
d=display.Display();root=d.screen().root
with tempfile.TemporaryDirectory() as tmp:
 pth=Path(tmp);p=None
 def event(k,kind):xtest.fake_input(d,kind,d.keysym_to_keycode(XK.string_to_keysym(k)));d.sync()
 def key(k):event(k,X.KeyPress);time.sleep(.085);event(k,X.KeyRelease);time.sleep(.085)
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
  for i in range(22-row):key('Up')
 def log():return (pth/'log').read_text()
 try:
  with (pth/'log').open('w') as f:p=subprocess.Popen([exe,'--campaign','beyond','--rom',rom],cwd=tmp,env=dict(os.environ,ZT_NO_AUDIO='1'),stdout=f,stderr=f)
  w=wait(lambda:next((x for x in root.query_tree().children if 'Beyond Zero Tolerance' in (x.get_wm_name() or '')),None));w.configure(width=640,height=480);w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(2.5)
  key('Return');wait(lambda:'character selection' in title());time.sleep(2.5);key('Return');wait(lambda:'native campaign (experimental)' in title());time.sleep(1)
  menu_row(15);key('Return');[key('Down') for _ in range(6)];key('Return');key('Down');key('Return');time.sleep(.4)
  # A successful grant closed the menu. Save the actual campaign state.
  key('F5');wait(lambda:'Quicksaved' in title());assert (pth/'bzt_july_quicksave.dat').stat().st_size>65536
  event('Left',X.KeyPress);time.sleep(.8);event('Left',X.KeyRelease);time.sleep(.2)
  key('F9');wait(lambda:'Quickloaded' in title())
  menu_row(15);key('Return');[key('Down') for _ in range(7)];key('Return');key('Return');time.sleep(.4)
  # The item menu also closes on successful grant, so F5 must work again.
  key('F5');wait(lambda:log().count('BZT Quicksave: OK')>=2)
  menu_row(19);key('Return');key('Down');key('Return');wait(lambda:'native main menu' in title());time.sleep(1.5)
  key('F9');wait(lambda:'native campaign (experimental)' in title() and 'Quickloaded' in title())
  key('Escape');assert p.wait(timeout=8)==0;print(log());print('PASS live shared Give Weapon/Give Item menus, F5/F9 and quickload from restarted main menu')
 finally:
  if p and p.poll() is None:p.terminate();p.wait(timeout=5)
  d.close()
