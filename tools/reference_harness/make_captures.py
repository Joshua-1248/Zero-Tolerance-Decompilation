#!/usr/bin/env python3
"""Write the R158 reference-capture scripts for tools/reference_harness/zthar.

usage: make_captures.py OUTDIR
Then run:  for s in OUTDIR/*/s_*.txt; do zthar ROM $s; done
(run inside OUTDIR so the relative output paths resolve).
"""
import os
import random
import sys

out = sys.argv[1] if len(sys.argv) > 1 else 'captures'
for d in ('cov', 'game', 'cmp', 'fuzz'):
    os.makedirs(os.path.join(out, d), exist_ok=True)

# Reach gameplay of a given level selector from power-on: 600 idle frames,
# START taps through the intro/character select, level forced at $1062.
def boot(sel):
    lines = ['pokeat 1062 FF28FC %X 1 1' % sel, 'wait 600']
    for _ in range(10):
        lines += ['tap S', 'wait 100']
    return lines

random.seed(158)
moves = ['L', 'R', 'U', 'D', 'UL', 'UR', 'DL', 'DR', 'B', 'UB', 'C', 'A']
for sel in range(0x30):
    lines = boot(sel) + ['wait 60', 'save cov/l%02X.st' % sel]
    for k in range(10):
        lines += ['hold %s %d' % (random.choice(moves), random.randint(6, 40)),
                  'snap B9A6 16D4 1 cov/l%02X_k%02d' % (sel, k), 'wait 10']
    open(os.path.join(out, 'cov', 's_%02X.txt' % sel), 'w').write('\n'.join(lines) + '\n')

# Tick-by-tick comparison: state at $0E10, then RAM at every $1442 head.
lines = ['fullat E10 game/start2', 'snap 1442 1442 300 game/emu', 'wait 600']
for _ in range(9):
    lines += ['tap S', 'wait 100']
lines += ['hold S 4', 'runto E10 400', 'wait 1500']
open(os.path.join(out, 'game', 's_ticks.txt'), 'w').write('\n'.join(lines) + '\n')

# Compositor comparison (needs cov/lXX.st from the cov scripts first).
lines = []
for n, sel in enumerate((0x00, 0x05, 0x13, 0x24, 0x1A, 0x08)):
    lines += ['load cov/l%02X.st' % sel, 'hold U 40', 'hold L 12', 'wait 3',
              'shot cmp/c%d.ppm' % n, 'fullnow cmp/c%d' % n]
open(os.path.join(out, 'cmp', 's_cmp.txt'), 'w').write('\n'.join(lines) + '\n')

# Indirect-target discovery by randomized play.
random.seed(1994)
fmoves = ['U', 'U', 'U', 'UB', 'B', 'L', 'R', 'UL', 'UR', 'D', 'A', 'C', 'UC', 'UA', 'LB', 'RB', 'S']
for sel in range(0x30):
    lines = ['load cov/l%02X.st' % sel]
    for _ in range(220):
        m = random.choice(fmoves)
        lines += ['tap S', 'wait 30', 'tap S'] if m == 'S' else ['hold %s %d' % (m, random.randint(4, 30))]
    lines += ['inddump fuzz/ind.txt']
    open(os.path.join(out, 'fuzz', 's_%02X.txt' % sel), 'w').write('\n'.join(lines) + '\n')
print('capture scripts written under', out)
