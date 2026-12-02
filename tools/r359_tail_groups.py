#!/usr/bin/env python3
"""Bound explicit host tail transfers in the 20 remaining explicit-tail SCCs."""
import re,sys
from pathlib import Path
GROUPS=[('group_0007e0', '0007E0 0007EA', 2), ('group_00113e', '00113E 001144', 2), ('group_001d00', '001D00 001D04 001D08 001D14', 5), ('group_002032', '002032 002040 002050 002060', 4), ('group_002e4e', '002E4E 002F08 002F12 002F22 002F30 002F3C', 7), ('group_002ff2', '002FF2 003000 003010 003012 003022 003034 00303C 003040 003042 003044', 10), ('group_009ef0', '009EF0 009F00', 2), ('group_00b3f0', '00B3F0 00B46E', 2), ('group_00bb30', '00BB30 00BB46', 2), ('group_00ce32', '00CE32 00CE66 00CEEE 00CF00', 6), ('group_00d000', '00D000 00D00E', 2), ('group_00eb96', '00EB96 00EBA8', 2), ('group_00f000', '00F000 00F004', 2), ('group_00f074', '00F074 00F080 00F088', 5), ('group_00f0f0', '00F0F0 00F0F2', 2), ('group_00f118', '00F118 00F122 00F132', 4), ('group_0132e8', '0132E8 013300', 2), ('group_01343c', '01343C 013440', 2), ('group_016614', '016614 016646', 2), ('group_016724', '016724 01672A 016730 016732 01674C 016756', 7)]
PAT=re.compile(r'^static void (f_[0-9A-F]+)\(ZTCpu \*c\) \{\n(.*?)^}',re.M|re.S)
EDGE=re.compile(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues into original entry [0-9A-F]+ \*/')
def transform(s):
    for label,addresses,expected in GROUPS:
        names=['f_'+a for a in addresses.split()]; bodies={m[1]:m[2] for m in PAT.finditer(s) if m[1] in names}; assert len(bodies)==len(names)
        if label == 'group_00eb96' and all('zt_automap_actor_marker_r534' in b for b in bodies.values()):
            print(f'{label}: already consolidated in shared marker routine'); continue
        fn='r359_'+label; count=0
        parts=[f'static void {fn}(ZTCpu *c, unsigned entry) {{\n    switch(entry) {{\n']
        parts += [f'    case 0x{n[2:]}U: goto E_{n};\n' for n in names]
        parts.append('    default: FAULT(c, c->last_pc, 0x35900001u); return;\n    }\n')
        for n in names:
            b=re.sub(r'\b([LT]_[0-9A-F]+)\b',lambda m:n+'_'+m[1],bodies[n])
            def repl(m):
                nonlocal count
                if m[1] not in names:return m[0]
                count+=1
                return 'goto E_'+m[1]+'; /* R359: same guest tail transfer */'
            parts.append(f'E_{n}:\n'+EDGE.sub(repl,b))
        parts.append('}\n'); assert count==expected,(label,count)
        first=True
        def rewrite(m):
            nonlocal first
            n=m[1]
            if n not in names:return m[0]
            prefix=''.join(parts) if first else ''; first=False
            return prefix+f'static void {n}(ZTCpu *c) {{ {fn}(c, 0x{n[2:]}U); }}'
        s=PAT.sub(rewrite,s);assert not first
        print(f'{label}: {len(names)} bodies, {count} transfers')
    return s
if __name__=='__main__':Path(sys.argv[2]).write_text(transform(Path(sys.argv[1]).read_text()))
