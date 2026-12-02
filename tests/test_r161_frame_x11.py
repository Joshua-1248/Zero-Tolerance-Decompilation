#!/usr/bin/env python3
"""Real X11 integration of resize, aspect/pillarbox, scaled F12 and scheme.
Uses the user's private retail cartridge; does not save or distribute it.
"""
import ctypes
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time


def run():
    if len(sys.argv)!=3:
        raise SystemExit('usage: test_r159_window_controls_x11.py ORIGINAL_ROM BINARY')
    rom,exe=map(lambda x: str(Path(x).resolve()),sys.argv[1:])
    assert Path(rom).is_file()
    assert shutil.which('Xvfb') and shutil.which('xwininfo')
    n=next(i for i in range(150,200) if not Path(f'/tmp/.X11-unix/X{i}').exists())
    disp=f':{n}'
    env=dict(os.environ,DISPLAY=disp, ZT_R163_STAGED_FRONTEND='1', ZT_NO_AUDIO='1')
    server=subprocess.Popen(['Xvfb',disp,'-screen','0','3000x1700x24','-nolisten','tcp'],
                            stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    xlib=ctypes.CDLL('libX11.so.6')
    xtst=ctypes.CDLL('libXtst.so.6')
    xlib.XOpenDisplay.argtypes=[ctypes.c_char_p];xlib.XOpenDisplay.restype=ctypes.c_void_p
    xlib.XResizeWindow.argtypes=[ctypes.c_void_p,ctypes.c_ulong,ctypes.c_uint,ctypes.c_uint]
    xlib.XSetInputFocus.argtypes=[ctypes.c_void_p,ctypes.c_ulong,ctypes.c_int,ctypes.c_ulong]
    xlib.XKeysymToKeycode.argtypes=[ctypes.c_void_p,ctypes.c_ulong];xlib.XKeysymToKeycode.restype=ctypes.c_uint
    xtst.XTestFakeKeyEvent.argtypes=[ctypes.c_void_p,ctypes.c_uint,ctypes.c_int,ctypes.c_ulong]
    xlib.XFlush.argtypes=[ctypes.c_void_p]
    xlib.XCloseDisplay.argtypes=[ctypes.c_void_p]
    xlib.XSync.argtypes=[ctypes.c_void_p,ctypes.c_int]
    # XImage layout from X11/Xlib.h; no image-manipulation utility needed.
    class XImage(ctypes.Structure):
        _fields_=[('width',ctypes.c_int),('height',ctypes.c_int),
          ('xoffset',ctypes.c_int),('format',ctypes.c_int),
          ('data',ctypes.c_void_p),('byte_order',ctypes.c_int),
          ('bitmap_unit',ctypes.c_int),('bitmap_bit_order',ctypes.c_int),
          ('bitmap_pad',ctypes.c_int),('depth',ctypes.c_int),
          ('bytes_per_line',ctypes.c_int),('bits_per_pixel',ctypes.c_int),
          ('red_mask',ctypes.c_ulong),('green_mask',ctypes.c_ulong),
          ('blue_mask',ctypes.c_ulong),('obdata',ctypes.c_void_p),
          ('create_image',ctypes.c_void_p),('destroy_image',ctypes.c_void_p),
          ('get_pixel',ctypes.c_void_p),('put_pixel',ctypes.c_void_p),
          ('sub_image',ctypes.c_void_p),('add_pixel',ctypes.c_void_p)]
    xlib.XGetImage.argtypes=[ctypes.c_void_p,ctypes.c_ulong,ctypes.c_int,
         ctypes.c_int,ctypes.c_uint,ctypes.c_uint,ctypes.c_ulong,ctypes.c_int]
    xlib.XGetImage.restype=ctypes.POINTER(XImage)
    try:
        time.sleep(.5)
        d=xlib.XOpenDisplay(disp.encode());assert d
        try:
            with tempfile.TemporaryDirectory() as tmp:
                Path(tmp,'Zero Tolerance.bin').symlink_to(rom)
                proc=subprocess.Popen([exe,'--rom',rom],cwd=tmp,env=env,
                    stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
                try:
                    def find():
                        t=subprocess.check_output(['xwininfo','-root','-tree'],env=env,text=True)
                        l=next((line for line in t.splitlines() if
                                'Zero Tolerance - original Genesis' in line),None)
                        return int(re.search(r'0x[0-9a-f]+',l).group(),16) if l else None
                    w=None
                    for _ in range(90):
                        if proc.poll() is not None:break
                        w=find()
                        if w:break
                        time.sleep(.1)
                    assert w,f'{exe}: no original frontend window'
                    xlib.XSetInputFocus(d,w,2,0)
                    xlib.XResizeWindow(d,w,1280,720)
                    xlib.XFlush(d)
                    time.sleep(.4)
                    def capture(name,width=1280,height=720):
                        xlib.XSync(d,0)
                        img=xlib.XGetImage(d,w,0,0,width,height,ctypes.c_ulong(-1).value,2)
                        assert img and img.contents.bits_per_pixel==32
                        width=img.contents.width
                        height=img.contents.height
                        stride=img.contents.bytes_per_line
                        pixels=ctypes.string_at(img.contents.data,stride*height)
                        close_image=ctypes.CFUNCTYPE(ctypes.c_int,ctypes.c_void_p)(img.contents.destroy_image)
                        close_image(img)
                        class View:
                            size=(width,height)
                            def getpixel(self,pos):
                                x,y=pos
                                assert 0<=x<width and 0<=y<height
                                i=y*stride+x*4
                                value=int.from_bytes(pixels[i:i+4],'little')
                                return ((value>>16)&255,(value>>8)&255,value&255)
                        return View()
                    frame=capture('resized.png')
                    assert frame.size==(1280,720),frame.size
                    # 640:448 aspect -> 1028x720, bars ~126 px on both sides.
                    assert max(frame.getpixel((5,360)))==0,frame.getpixel((5,360))
                    assert max(frame.getpixel((1275,360)))==0,frame.getpixel((1275,360))
                    assert any(max(frame.getpixel((x,y)))>30
                          for x in range(200,1050,50) for y in range(100,670,50)), 'resized original game content blank'
                    # R160 full-sweep: exercise the user's 2560x1440 target,
                    # portrait resizing, and round trips during original intro.
                    # These are presentation-only operations: no ROM state edits.
                    for rw,rh in ((2560,1440),(900,1400),(320,224),
                                  (640,448),(1280,720)):
                        xlib.XResizeWindow(d,w,rw,rh)
                        xlib.XSync(d,0)
                        time.sleep(.32)
                        resized=capture('resize_stress',rw,rh)
                        assert resized.size==(rw,rh)
                        if (rw,rh)==(2560,1440):
                            assert resized.getpixel((5,720))==(0,0,0)
                            assert resized.getpixel((2555,720))==(0,0,0)
                            assert any(max(resized.getpixel((x,y)))>30
                                 for x in range(450,2050,110)
                                 for y in range(210,1280,110)), '1440p game image blank'
                        if (rw,rh)==(900,1400):
                            assert resized.getpixel((450,5))==(0,0,0)
                            assert resized.getpixel((450,1395))==(0,0,0)
                            assert any(max(resized.getpixel((x,y)))>30
                                for x in range(80,820,80)
                                for y in range(500,890,70)), 'portrait image blank'
                    def press(sym):
                        k=xlib.XKeysymToKeycode(d,sym)
                        xtst.XTestFakeKeyEvent(d,k,1,0);xlib.XFlush(d)
                        time.sleep(.075)
                        xtst.XTestFakeKeyEvent(d,k,0,0);xlib.XFlush(d)
                        time.sleep(.075)
                    press(0xFFC9) # F12
                    time.sleep(.25)
                    overlay=capture('f12.png')
                    # Scaled F12 menu should cover center, with pillarbox bars.
                    assert overlay.getpixel((5,360))==(0,0,0)
                    assert overlay.getpixel((1275,360))==(0,0,0)
                    assert overlay.getpixel((200,100))!=frame.getpixel((200,100)), 'F12 menu not scaled with game'
                    press(0xFF0D) # switch Original to Modern
                    conf=Path(tmp,'zt_modern_controls.cfg')
                    assert conf.is_file() and 'scheme=1' in conf.read_text()
                    press(0xFFC9) # close
                    press(0xFF0D) # intro skip -> original character selection
                    def wait_title(title):
                        for _ in range(95):
                            if proc.poll() is not None:return False
                            tree=subprocess.run(['xwininfo','-root','-tree'],env=env,
                                                text=True,capture_output=True).stdout
                            if title in tree:return True
                            time.sleep(.12)
                        return False
                    assert wait_title('original character selection'),'character selection failed'
                    press(0xFF0D) # choose character -> original game
                    assert wait_title('original game (native R158)'),'native gameplay failed'
                    def hold(sym,seconds):
                        k=xlib.XKeysymToKeycode(d,sym)
                        xtst.XTestFakeKeyEvent(d,k,1,0);xlib.XFlush(d)
                        time.sleep(seconds)
                        xtst.XTestFakeKeyEvent(d,k,0,0);xlib.XFlush(d)
                        time.sleep(.1)
                    # Modern supplies independent signed movement targets to the
                    # original motion routine; fire still uses Genesis B.
                    hold(0x0077,.5) # W move forward
                    hold(0x0061,.5) # A dedicated strafe left
                    hold(0x0066,.4) # F dedicated fire
                    hold(0x0020,.4) # Space dedicated jump
                    assert proc.poll() is None,'game crashed after Modern input'
                    ingame=capture('game_resized.png')
                    assert ingame.getpixel((5,360))==(0,0,0)
                    assert ingame.getpixel((1275,360))==(0,0,0)
                    # Open the R160 Enhancements submenu after gameplay and
                    # verify settings persist without touching the game RAM.
                    press(0xFFC9) # F12
                    for _ in range(16):press(0xFF54) # down to Enhancements
                    press(0xFF0D)
                    press(0xFF0D) # R161: enable 15-Hz frame stabilization
                    press(0xFF54);press(0xFF54) # stripe option
                    press(0xFF0D)
                    press(0xFF54) # gradient option
                    press(0xFF0D)
                    enh=Path(tmp,'zt_enhancements.cfg')
                    assert enh.is_file(), 'Enhancements not saved'
                    assert 'stabilize_frame_rate=1' in enh.read_text()
                    assert 'remove_vertical_striping=1' in enh.read_text()
                    assert 'smooth_gradients=1' in enh.read_text()
                    press(0xFF1B) # back to host controls
                    press(0xFFC9) # close F12
                    assert proc.poll() is None,'game crashed using Enhancements'
                    press(0xFF1B) # exit
                    out,err=proc.communicate(timeout=25)
                    assert proc.returncode==0,(out[-700:],err[-1500:])
                    assert 'R158 original game running natively' in err,err[-1500:]
                    print('PASS R161 X11 stabilize + resize + F12 + Modern gameplay',Path(exe).name)
                finally:
                    if proc.poll() is None:
                        proc.terminate();proc.wait(timeout=5)
        finally:xlib.XCloseDisplay(d)
    finally:server.terminate();server.wait(timeout=5)

if __name__=='__main__':run()
