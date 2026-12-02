#!/usr/bin/env python3
"""Optional Linux launcher: record the *child's* exit status, even for SIGKILL.
Place beside zt_pc and zt_pc_clang. The game's working directory is preserved.
No change to the game binary, configuration, ROM, or save data.
"""
import datetime
import os
from pathlib import Path
import signal
import subprocess
import sys
import time


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('zt_pc', 'zt_pc_clang'):
        print('Usage: python3 zt_diagnostic_launch.py zt_pc [game arguments]', file=sys.stderr)
        return 2
    exe = (Path(__file__).resolve().parent / sys.argv[1]).resolve(strict=True)
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime('%Y%m%dT%H%M%S.%fZ')
    path = exe.parent / f'zt_process_{stamp}-{os.getpid()}.log'
    # One file per launch, private by default; no alternative directory.
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_APPEND, 0o600)
    with os.fdopen(fd, 'w', buffering=1) as log:
        def record(message):
            log.write(f'[supervisor {datetime.datetime.now(datetime.timezone.utc).isoformat()}] {message}\n')
        record(f'event=launch executable={exe.name} cwd={os.getcwd()}')
        print(f'Zero Tolerance process diagnostic: {path}', flush=True)
        try:
            child = subprocess.Popen([str(exe), *sys.argv[2:]], stdout=log, stderr=log, start_new_session=True)
        except OSError as error:
            record(f'event=launch_failed error={error!r}')
            return 1
        record(f'child_pid={child.pid}')
        def forward(sig, _frame):
            # Avoid touching a reused PID; the unreaped child owns this PID.
            if child.returncode is None:
                try:
                    os.kill(child.pid, sig)
                except ProcessLookupError:
                    pass
        old_handlers = {sig: signal.signal(sig, forward) for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP)}
        try:
            while child.poll() is None:
                try:
                    status = Path(f'/proc/{child.pid}/status').read_text()
                    fields = {line.split(':',1)[0]: line.split(':',1)[1].strip() for line in status.splitlines() if ':' in line}
                    record('event=sample ' + ' '.join(f'{k}={fields.get(k,"unknown")}' for k in ('VmRSS','VmHWM','VmSize','Threads')))
                except OSError:
                    pass  # Process may have exited between poll and /proc read.
                try:
                    child.wait(timeout=2)
                except subprocess.TimeoutExpired:
                    pass
            code = child.wait()
            if code < 0:
                sig = -code
                try:
                    name = signal.Signals(sig).name
                except ValueError:
                    name = 'unknown'
                record(f'event=child_signal signal={sig} name={name} shell_status={128+sig}')
                return 128+sig
            record(f'event=child_exit status={code}')
            return code
        finally:
            for sig, old in old_handlers.items():
                signal.signal(sig, old)

if __name__ == '__main__':
    try:
        sys.exit(main())
    except OSError as exc:
        print(f'Zero Tolerance diagnostic launcher: {exc}', file=sys.stderr)
        sys.exit(1)
