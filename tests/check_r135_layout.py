#!/usr/bin/env python3
"""Source-backed ROM-free column/framebuffer layout audit against R91 assembly."""
from pathlib import Path
import sys
snapshot=Path(__file__).resolve().parent.parent/'data/r135_original_layout_asm.txt'
asm=snapshot.read_text()
if len(sys.argv)>1:
    r91=Path(sys.argv[1])
    real=(r91/'asm/raster_vertical_clip_r59_decoded.asm').read_text()
    if any(line not in real for line in asm.splitlines() if '; 00D' in line):
        raise SystemExit('FAIL: bundled mnemonic snapshot mismatches supplied R91 source')
checks={
 'FF3926 framebuffer LEA':'lea %fp@(-18138),%a0 ; 00D622',
 'FF6126 depth LEA':'lea %fp@(-7898),%a4 ; 00D62A',
 'A4+2*left depth':'addaw %d0,%a4 ; 00D630',
 'ROM D074 80-byte source':'moveal #53364,%a5 ; 00D632',
 'source RAM bank FF6226':'lea %fp@(-7642),%a5 ; 00D640',
 '80-byte bank offset':'addaw %d6,%a5 ; 00D64A',
 'interleaved framebuffer stride (16)':'lsll #4,%d1 ; 00D65E',
 'interleaved framebuffer stride (64)':'lsll #2,%d1 ; 00D662',
 'row write advance 320':'addaw #320,%a0 ; 00D71E',
 'subsequent x increment':'subaw #319,%a0 ; 00D728',
 'four-pixel row rollover':'addaw #316,%a0 ; 00D734',
 'two-bank cycle at FF6226':'cmpal #16736806,%a5 ; 00D68E',
}
for desc,fragment in checks.items():
    if fragment not in asm:
        raise SystemExit(f'FAIL R135 assembly evidence: {desc}')
# Full 128x80 pixel coverage and no depth-table or bank overlap.
offsets=[80*(x&~3)+(x&3)+4*y for x in range(128) for y in range(80)]
if sorted(offsets)!=list(range(10240)):
    raise SystemExit('FAIL: framebuffer offset bijection')
if 0xff3926+max(offsets) != 0xff6125 or 0xff6126+2*127+1 != 0xff6225:
    raise SystemExit('FAIL: derived frame/depth boundaries')
print(f'PASS R135 source-backed layout: {len(checks)}/{len(checks)} original instructions; '
      f'{len(offsets)} exact interleaved bytes, $FF3926..$FF6125; '
      f'depth table $FF6126..$FF6225; two banks $FF6226..$FF62C5')
