#!/usr/bin/env python3
"""ROM-free supervisor regression; launcher never drains saturated stderr."""
import fcntl
import os
from pathlib import Path
import re
import resource
import shutil
import signal
import socket
import subprocess
import sys
import tempfile

resource.setrlimit(resource.RLIMIT_CORE,(0,0))

def run(exe, transport, mode):
    with tempfile.TemporaryDirectory() as tmp:
        local=Path(tmp)/'fixture';shutil.copy2(exe,local)
        if transport=='pipe':
            read,write=os.pipe();objects=[]
        elif transport=='socket':
            a,b=socket.socketpair();read,write=a.fileno(),b.fileno();objects=[a,b]
        else:
            read=None;write=os.open(Path(tmp)/'console.log',os.O_WRONLY|os.O_CREAT,0o600);objects=[]
        original=fcntl.fcntl(write,fcntl.F_GETFL)
        if read is not None:
            fcntl.fcntl(write,fcntl.F_SETFL,original|os.O_NONBLOCK)
            try:
                while True:os.write(write,b'P'*4096)
            except BlockingIOError:pass
            fcntl.fcntl(write,fcntl.F_SETFL,original)
        proc=subprocess.Popen([local,mode],stderr=write,stdout=subprocess.DEVNULL,start_new_session=True)
        try:
            assert proc.wait(timeout=12)=={'kill':137,'segv':139,'zero':0,'clean':0}[mode]
            assert fcntl.fcntl(write,fcntl.F_GETFL)==original,'inherited launcher flags changed'
            log,=Path(tmp).glob('zt_process_*.log');s=log.read_text()
            assert 'process_report_complete' in s
            assert 'termination_class='+{'kill':'signal','segv':'signal','zero':'exit_without_main_finish','clean':'clean_main_return'}[mode] in s
            assert 'R340 LAST STDERR MARKER' in s
            dropped=int(re.search(r'console_mirror_dropped_bytes=(0x[0-9a-f]+)',s)[1],16)
            assert (dropped>0)==(read is not None),(transport,dropped)
            count=s.count('frame_vblank=');assert count==(1 if mode=='clean' else 512),count
            if mode=='segv':assert list(Path(tmp).glob('zt_crash_*.log'))
            print(f'PASS {transport} {mode}: dropped mirror={dropped}, frames={count}',flush=True)
        finally:
            if proc.poll() is None:os.killpg(proc.pid,signal.SIGKILL);proc.wait()
            if objects:
                for obj in objects:obj.close()
            else:
                os.close(write)
                if read is not None:os.close(read)

if __name__=='__main__':
    for transport in ('pipe','socket','file'):
        for mode in ('zero','kill','segv','clean'):run(Path(sys.argv[1]).resolve(),transport,mode)
