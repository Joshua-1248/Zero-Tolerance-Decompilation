#!/usr/bin/env python3
"""R160 Bridge 2 missing-indirect-callback regression, ROM data kept private.

R159 faulted at original indirect target $0117C4 at ~3842 VBlanks with
this deterministic controller sequence. R160 must reach 6000 VBlanks with
no native 68000 fault. User-owned ROM + private Bridge 2 start.full needed.

usage: python3 tests/test_r160_bridge_crab.py ROM BRIDGE2.full game-runner
"""
import random
import re
import subprocess
import sys
import tempfile
from pathlib import Path


def script():
    rng = random.Random(2167)  # R159 stress suite: level=2, case=8
    buttons = ['U', 'U', 'U', 'U', 'U', 'UB', 'L', 'R', 'UL', 'UR',
               'A', 'DA', 'DA', 'DA', 'C', 'B', 'UD', '']
    frame = 0
    rows = []
    while frame < 6000:
        chosen = rng.choice(buttons)
        duration = rng.randint(10, 160)
        rows.append(f'{frame} {chosen or "X"}\n')
        frame += duration
    return ''.join(rows)


def main():
    if len(sys.argv) != 4:
        raise SystemExit('usage: test_r160_bridge_crab.py ROM BRIDGE2.full RUNNER')
    rom, state, runner = (str(Path(x).resolve()) for x in sys.argv[1:])
    with tempfile.TemporaryDirectory(prefix='zt_bridge_crab_') as tmp:
        path = Path(tmp, 'attack_crouch.script')
        path.write_text(script())
        result = subprocess.run([runner, rom, state, str(Path(tmp, 'frame')),
                                 '6000', str(path)], text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                timeout=60)
        out = result.stdout + result.stderr
        assert result.returncode == 0, out
        assert re.search(r'status 1\b.*\bvblanks 6001\b.*\bfault 0\b', out), out
        print('PASS R160 Bridge 2 actor callback, 6000 VBlanks including crouch/contact: '
              + Path(runner).name)


if __name__ == '__main__':
    main()
