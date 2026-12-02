#!/usr/bin/env python3
"""X11/XTest integration smoke test. Uses a private exact ROM/save, not fixtures."""
import ctypes as C
import os, re, select, subprocess, sys, time
x=C.CDLL('libX11.so.6'); xt=C.CDLL('libXtst.so.6')
x.XOpenDisplay.argtypes=[C.c_char_p]; x.XOpenDisplay.restype=C.c_void_p
x.XStringToKeysym.argtypes=[C.c_char_p]; x.XStringToKeysym.restype=C.c_ulong
x.XKeysymToKeycode.argtypes=[C.c_void_p,C.c_ulong]; x.XKeysymToKeycode.restype=C.c_ubyte
x.XFlush.argtypes=[C.c_void_p]; x.XCloseDisplay.argtypes=[C.c_void_p]
xt.XTestFakeKeyEvent.argtypes=[C.c_void_p,C.c_uint,C.c_int,C.c_ulong]
if len(sys.argv)!=4: raise SystemExit('usage: test_r400_gameplay_x11.py executable rom save (under Xvfb)')
d=x.XOpenDisplay(None); assert d
p=subprocess.Popen([sys.argv[1],"--multiplayer-runtime",sys.argv[2],sys.argv[3],'2','0','dm','180'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,bufsize=1)
def key(name,pressed):
    code=x.XKeysymToKeycode(d,x.XStringToKeysym(name.encode())); assert code
    assert xt.XTestFakeKeyEvent(d,code,pressed,0); x.XFlush(d)
try:
    deadline=time.monotonic()+20
    while time.monotonic()<deadline:
        if not select.select([p.stdout],[],[],0.5)[0]:
            if p.poll() is not None: break
            continue
        line=p.stdout.readline(); print(line,end='',flush=True)
        if line.startswith('PREVIEW READY'): break
    else: raise AssertionError('preview did not start')
    assert line.startswith('PREVIEW READY'), 'preview did not open'
    for name in ('w','Up','space','Return','F1','F2'):key(name,1)
    time.sleep(.28)
    for name in ('w','Up','space','Return','F1','F2'):key(name,0)
    for _ in range(5):
        key('F5',1);time.sleep(.14);key('F5',0);time.sleep(.14)
    out,_=p.communicate(timeout=25);print(out,end='');assert p.returncode==0
    m=re.search(r'ticks=(\d+) movement_ticks=(\d+) weapon_sound_ticks=(\d+) moved_mask=([0-9a-f]+) fired_mask=([0-9a-f]+) spy_mask=([0-9a-f]+)',out)
    assert m and int(m[1])==180 and int(m[2])>0 and int(m[3])>0 and int(m[4],16)==3 and int(m[5],16)==3 and int(m[6],16)==3,m.groups() if m else out
    assert 'map_zoom=-5,0,0,0' in out,out
    print('PASS both independent keyboard profiles moved/fired, both Spycam bindings switched, and P1 zoomed to 32x32 independently of P2')
finally:
    for name in ('w','Up','space','Return','F1','F2'):key(name,0)
    if p.poll() is None:p.kill();p.wait()
    x.XCloseDisplay(d)
