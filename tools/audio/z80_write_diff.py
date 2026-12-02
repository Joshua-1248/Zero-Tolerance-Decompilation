#!/usr/bin/env python3
"""R164: compare the native Z80 YM2612/PSG write trace (ZT_Z80_TRACE) with a
reference trace of the same original program captured from real-hardware-
accurate execution (research harness format: "frame mclk_in_frame ADDR VAL pc=").

usage: z80_write_diff.py reference.txt native.txt [max_frames]
Reports value/order mismatches and the timing offset distribution.  Neither
trace is distributed (both are derived from the user's ROM)."""
import sys, statistics
FRAME = 896040
ref_path, nat_path = sys.argv[1], sys.argv[2]
maxf = int(sys.argv[3]) if len(sys.argv) > 3 else 1 << 60
ref = []
for l in open(ref_path):
    f = l.split()
    fr, ad = int(f[0]), int(f[2], 16)
    if fr >= maxf: break
    if 0x4000 <= ad <= 0x4003: ref.append(('Y%d' % (ad & 3), f[3].upper(), fr * FRAME + int(f[1])))
    elif ad == 0x7F11: ref.append(('P', f[3].upper(), fr * FRAME + int(f[1])))
nat = []
for l in open(nat_path):
    f = l.split()
    if f[0] == 'Y': nat.append(('Y' + f[2], f[3].upper(), int(f[1]) * 15))
    else: nat.append(('P', f[2].upper(), int(f[1]) * 15))
n = min(len(ref), len(nat))
bad = [i for i in range(n) if ref[i][:2] != nat[i][:2]]
print('reference writes %d native writes %d compared %d mismatches %d' % (len(ref), len(nat), n, len(bad)))
for i in bad[:10]:
    print('  #%d ref %s=%s native %s=%s' % (i, ref[i][0], ref[i][1], nat[i][0], nat[i][1]))
if n:
    off = [nat[i][2] - ref[i][2] for i in range(n)]
    base = off[0]
    rel = [o - base for o in off]
    print('offset of first write %.2f frames; drift after alignment: min %+d max %+d median %+d master clocks'
          % (base / FRAME, min(rel), max(rel), statistics.median(rel)))
    # local spacing agreement: inter-write intervals
    dr = [(nat[i][2]-nat[i-1][2]) - (ref[i][2]-ref[i-1][2]) for i in range(1, n)]
    within = sum(1 for d in dr if abs(d) <= 15 * 8)
    print('inter-write interval agreement within 8 Z80 T: %d/%d' % (within, len(dr)))
sys.exit(1 if bad else 0)
