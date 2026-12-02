#!/usr/bin/env python3
"""Fuse only the R355 frontend SCC's explicit non-subroutine tail transfers.
Original instruction bodies, guest stack changes and real calls are unchanged.
"""
import re,sys
from pathlib import Path
names = ['f_'+x for x in '000976 000A00 000A04 000A0A 000A0E 000A22 000DA6 000DA8 000DAE 000DD2 000DDE 000E00 000E06 000E0A 000E10 000E22 000E34 000E40 000E44 000E48 000E56 000E5E 000E6C'.split()]
s=Path(sys.argv[1]).read_text()
pattern=re.compile(r'^static void (f_[0-9A-F]+)\(ZTCpu \*c\) \{\n(.*?)^}',re.M|re.S)
bodies={m[1]:m[2] for m in pattern.finditer(s) if m[1] in names}
assert len(bodies)==len(names)
edge=re.compile(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues into original entry [0-9A-F]+ \*/')
count=0
parts=['static void r356_frontend(ZTCpu *c, unsigned entry) {\n    switch(entry) {\n']
for n in names: parts.append(f'    case 0x{n[2:]}U: goto E_{n};\n')
parts.append('    default: FAULT(c, c->last_pc, 0x35600001u); return;\n    }\n')
for n in names:
    # Labels are function-local in the original and may repeat in other bodies.
    b=re.sub(r'\b([LT]_[0-9A-F]+)\b',lambda m:n+'_'+m[1],bodies[n])
    def replace(m):
        global count
        if m[1] not in names:return m[0]
        count+=1
        return 'goto E_'+m[1]+'; /* R356: same guest tail transfer */'
    b=edge.sub(replace,b)
    parts.append(f'E_{n}:\n'+b)
parts.append('}\n')
assert count==32, count
# All generated declarations already precede the first definition.
first=True
def rewrite(m):
    global first
    n=m[1]
    if n not in names:return m[0]
    prefix=''.join(parts) if first else ''
    first=False
    return prefix+f'static void {n}(ZTCpu *c) {{ r356_frontend(c, 0x{n[2:]}U); }}'
s=pattern.sub(rewrite,s)
assert not first
Path(sys.argv[2]).write_text(s)
print(f'R356 fused {len(names)} frontend entries, {count} internal explicit tail transfers')
