#!/usr/bin/env python3
"""Exercise original title/options and supplementary host-only menu, using retail ROM."""
import os,sys,time,subprocess,tempfile,shutil
from pathlib import Path
from Xlib import X,XK,display
from Xlib.ext import xtest
from PIL import Image

def run(rom,exe,out):
    rom,exe,out=map(lambda x:Path(x).resolve(),(rom,exe,out));out.mkdir(parents=True,exist_ok=True)
    num=next(n for n in range(230,260) if not Path(f'/tmp/.X11-unix/X{n}').exists());name=f':{num}'
    server=subprocess.Popen(['Xvfb',name,'-screen','0','1280x960x24','-nolisten','tcp'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    proc=d=None
    try:
        time.sleep(.5);os.environ["XAUTHORITY"]="/dev/null";d=display.Display(name)
        with tempfile.TemporaryDirectory(prefix='zt_r370_') as tmp:
            p=Path(tmp); bin=p/exe.name;shutil.copy2(exe,bin)
            (p/'zt_enhancements.cfg').write_text('skip_intro_parts=1\n')
            (p/'zt_video.cfg').write_text('video.presentation_hz=60\n')
            with (out/'live.log').open('w') as log:
                proc=subprocess.Popen([str(bin),'--rom',str(rom)],cwd=p,env=dict(os.environ,DISPLAY=name,ZT_AUDIO_DEVICE='null'),stdout=log,stderr=log)
                win=None
                for _ in range(100):
                    for w in d.screen().root.query_tree().children:
                        if 'Zero Tolerance' in (w.get_wm_name() or ''):win=w;break
                    if win:break
                    time.sleep(.1)
                assert win
                time.sleep(.4);win.set_input_focus(X.RevertToParent,X.CurrentTime);win.configure(width=640,height=448);d.sync()
                def press(k,hold=.12):
                    code=d.keysym_to_keycode(XK.string_to_keysym(k));assert code,k
                    xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(hold);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.12)
                def img():
                    g=win.get_geometry();raw=win.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff)
                    return Image.frombytes('RGB',(g.width,g.height),raw.data,'raw','BGRX')
                def snapshot(n):img().save(out/(n+'.png'))
                def cfg():return dict(line.split('=',1) for line in (p/'zt_multiplayer.cfg').read_text().splitlines())
                def hint():return img().getpixel((10,425))==(16,24,32)
                # Enable the enhancement through F12, not a pre-written setting.
                press('F12');time.sleep(.3)
                for _ in range(16):press('Down',.045)
                press('Return');time.sleep(.2);snapshot('enhancements')
                # last 3 rows are toggle, options and Back; wrap from row 0.
                for _ in range(3):press('Up',.045)
                press('Return');assert cfg()['enabled']=='1',cfg();press('Down');press('Return');time.sleep(.3);snapshot('setup_coop')
                press('Right');assert cfg()['deathmatch']=='1';press('Down');press('Right');assert cfg()['level']=='1';press('Down');press('Right');assert cfg()['humans']=='3';press('Down');press('Down');press('Return');press('Right');assert cfg()['bots']=='1';press('Down');press('Right');assert cfg()['character4']=='0';snapshot('bots');press('Escape');snapshot('setup_deathmatch')
                for _ in range(4):press('Down',.045)
                press('Return');snapshot('spycam_bindings');press('Return');press('i');assert cfg()['spy_key0_0']=='105',cfg()
                press('Down');press('Return');press('i');assert cfg()['spy_key0_1']=='0';press('o');assert cfg()['spy_key0_1']=='111'
                press('Down');press('Return');press('i');assert cfg()['spy_key1_0']=='0';press('u');assert cfg()['spy_key1_0']=='117'
                press('Down');press('Return');press('w');assert cfg()['spy_key1_1']=='0';press('Escape');press('Delete');assert cfg()['spy_key1_1']=='0'
                press('Tab');snapshot('spycam_gamepad');press('Escape');press('Escape');press('F12')
                print('PASS Spycam keyboard rebinding, duplicate rejection, gameplay conflict, pad column and cancel',flush=True)
                print('PASS F12 enable, configuration, bots and persistence',flush=True)
                # Wait for the retail title, recognized by supplementary strip.
                for _ in range(130):
                    if hint():break
                    time.sleep(.2)
                assert hint(),'title entry not detected';snapshot('title')
                press('F2');time.sleep(.4);snapshot('title_setup');press('Right');assert cfg()['deathmatch']=='0';press('Escape');time.sleep(.3);assert hint();print('PASS title F2 entry and return',flush=True)
                press('Down');time.sleep(.3);press('Return');time.sleep(1.5);snapshot('options')
                assert hint(),'options entry not detected';press('F2');time.sleep(.4);snapshot('options_setup');press('Right');assert cfg()['deathmatch']=='1';press('Escape');time.sleep(.3);assert hint();print('PASS original options F2 entry and return',flush=True)
                press('Escape');assert proc.wait(timeout=10)==0
                print('PASS clean shutdown',flush=True)
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try:proc.wait(timeout=3)
            except subprocess.TimeoutExpired:proc.kill();proc.wait()
        if d:d.close()
        server.terminate();server.wait()
if __name__=='__main__':run(*sys.argv[1:])
