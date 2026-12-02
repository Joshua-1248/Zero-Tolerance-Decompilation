#!/usr/bin/env python3
"""Generate the observer PC bitmap from the unchanged original view translation."""
import pathlib,re
root=pathlib.Path(__file__).resolve().parents[1]
s=(root/'src/native_view_r158_gen.c').read_text()
base,end=0x48a8,0x7e9e
bits=bytearray((end-base)//16+1)
pcs=set()
for pattern in (r'/\* (?:00)?([0-9A-F]{4}): (.*?) \*/',r'L_00([0-9A-F]{4}): /\* (.*?) \*/'):
    for pc,inst in re.findall(pattern,s):
        a=int(pc,16)
        if base<=a<=end and inst.startswith('moveb ') and inst.endswith(',%a0@') and not inst.startswith('moveb %a5'):
            pcs.add(a)
for a in pcs:
    bits[(a-base)//16]|=1<<(((a-base)//2)%8)
(root/'src/native_wall_trace_r206.inc').write_text('/* Original scaler wall-store PC bitset, even addresses $48A8..$7E9E.\n * Derived from original generated C MOVE.B source comments, excluding A5 floor copies. */\n'+''.join('    '+','.join(f'0x{x:02x}' for x in bits[i:i+16])+',\n' for i in range(0,len(bits),16)))
print(f'{len(pcs)} distinct store PCs')
