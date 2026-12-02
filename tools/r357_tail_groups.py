#!/usr/bin/env python3
"""Bound explicit host tail transfers in two independently reviewed SCCs."""
import re,sys
from pathlib import Path
GROUPS=[('text', '000422 000424 000430 000432',4),('animation','0023D8 0023F0 0023F2 0023FC 002400',7)]
PAT=re.compile(r'^static void (f_[0-9A-F]+)\(ZTCpu \*c\) \{\n(.*?)^}',re.M|re.S)
EDGE=re.compile(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues into original entry [0-9A-F]+ \*/')
def transform(s):
    for label,addresses,expected in GROUPS:
        names=['f_'+a for a in addresses.split()]; bodies={m[1]:m[2] for m in PAT.finditer(s) if m[1] in names}; assert len(bodies)==len(names)
        # R537 has already unified this SCC with BZT in a bounded common
        # loop. Accept only the exact five audited split-entry wrappers.
        if label == 'animation' and any('zt_shared_frame_anim_loop' in b for b in bodies.values()):
            assert all(bodies[n] == f'    zt_shared_frame_anim_loop(c,0x23D2U,{int(n[2:],16)-0x23d2},1);\n' for n in names)
            print('animation: five existing R537 shared bounded wrappers preserved')
            continue
        fn='r357_'+label; count=0
        parts=[f'static void {fn}(ZTCpu *c, unsigned entry) {{\n    switch(entry) {{\n']
        parts += [f'    case 0x{n[2:]}U: goto E_{n};\n' for n in names]
        parts.append('    default: FAULT(c, c->last_pc, 0x35700001u); return;\n    }\n')
        for n in names:
            b=re.sub(r'\b([LT]_[0-9A-F]+)\b',lambda m:n+'_'+m[1],bodies[n])
            def repl(m):
                nonlocal count
                if m[1] not in names:return m[0]
                count+=1
                return 'goto E_'+m[1]+'; /* R357: same guest tail transfer */'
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
