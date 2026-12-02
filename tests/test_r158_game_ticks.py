#!/usr/bin/env python3
"""R158 tick-by-tick game-state differential against original-ROM execution.

usage: test_r158_game_ticks.py RUNNER ROM GAMEDIR
GAMEDIR (private capture, tools/reference_harness) holds start2.full (the
machine state at the original $0E10 BSR $102C) and emu_NNN_in.ram (work RAM
at every other $1442 main-loop head, no input).  The native reconstruction is
run from the same state with no input; work RAM is compared at the same
main-loop pass numbers.

Accepted differences, with reasons:
  $FF0000-1, $FF08CC-D, $FF2916-7  VBlank-driven counters (CPU-time model phase)
  $FF0006-9                        RNG state: the original stirs it 10,000x from
                                   the HV counter during level start
  $FFEF00-$FFFFFF                  stack residue (interrupt frames)
Everything else, including the 10,240-byte 3D raster, must match exactly.
"""
import glob, os, subprocess, sys, tempfile

runner, rom, gamedir = sys.argv[1:4]
emu = sorted(glob.glob(os.path.join(gamedir, 'emu_*_in.ram')))
assert emu, 'no original-ROM tick captures'
allowed = set(range(0x0000, 0x0002)) | {0x08CC, 0x08CD, 0x2916, 0x2917} | set(range(0x0006, 0x000A))
with tempfile.TemporaryDirectory() as tmp:
    script = os.path.join(tmp, 'script.txt')
    open(script, 'w').write('0 -\n')
    env = dict(os.environ, ZT_TICK_DUMP=os.path.join(tmp, 'n'))
    r = subprocess.run([runner, rom, os.path.join(gamedir, 'start2.full'), os.path.join(tmp, 'f'),
                        str(12 * len(emu) + 120), script], env=env, capture_output=True, text=True)
    assert r.returncode == 0, r.stdout + r.stderr
    worst = 0; compared = 0; raster_bad = 0
    for k, path in enumerate(emu):
        nat = os.path.join(tmp, 'n_t%04d.ram' % (2 * k))
        if not os.path.exists(nat):
            break
        a = open(path, 'rb').read()[:65536]; b = open(nat, 'rb').read()
        bad = [i for i in range(0xEF00) if a[i] != b[i] and i not in allowed]
        raster_bad += sum(1 for i in range(0x3926, 0x6126) if a[i] != b[i])
        worst = max(worst, len(bad)); compared += 1
        if bad:
            print('tick %d: %d unexplained differences, first %s' % (2 * k, len(bad), ' '.join('$FF%04X' % i for i in bad[:8])))
    ok = compared >= len(emu) - 2 and worst == 0 and raster_bad == 0
    print('%s R158 game ticks vs original ROM: %d main-loop passes compared, raster differences %d, '
          'unexplained RAM differences %d' % ('PASS' if ok else 'FAIL', compared, raster_bad, worst))
    sys.exit(0 if ok else 1)
