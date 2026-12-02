#!/usr/bin/env python3
"""Convert a research-harness pad script (wait/tap/hold) into the
"frame BUTTONS" script read by tests/test_r158_game_run.c."""
import sys
f = 0; out = []
for l in open(sys.argv[1]):
    p = l.split()
    if not p: continue
    if p[0] == 'wait': out.append((f, '-')); f += int(p[1])
    elif p[0] == 'tap': out.append((f, p[1])); out.append((f + 4, '-')); f += 12
    elif p[0] == 'hold': out.append((f, p[1])); f += int(p[2]); out.append((f, '-'))
for a, b in out: print(a, b)
print(f, '-')
sys.stderr.write('frames %d\n' % f)
