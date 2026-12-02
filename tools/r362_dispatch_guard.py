#!/usr/bin/env python3
"""Annotate register-indirect transfers with exact guest sites; preserve STEP/PUSH and switch bodies."""
from pathlib import Path
import re,sys
src=Path(sys.argv[1]).read_text()
old='static void module_dispatch(ZTCpu *c, uint32_t tgt)'
new='static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site)'
check='\n    extern int zt_r362_dispatch_guard(ZTCpu *, uint32_t, uint32_t);\n    if(!zt_r362_dispatch_guard(c,tgt,site))return;'
assert src.count(old)==2
lines=[]; last=None; count=0; sites=set()
for line in src.splitlines(keepends=True):
    m=re.search(r'STEP\(c,0x([0-9A-F]+)U,',line)
    if m:last=int(m[1],16)
    if 'module_dispatch(c,tgt)' in line:
        assert last is not None and re.search(r'tgt=c->a\[\d\];',line),line
        line=line.replace('module_dispatch(c,tgt)',f'module_dispatch(c,tgt,0x{last:X}U)')
        count+=1;sites.add(last)
    lines.append(line)
assert count==269 and len(sites)==179,(count,len(sites))
out=''.join(lines).replace(old,new).replace(new+' {',new+' {'+check)
undo=re.sub(r'module_dispatch\(c,tgt,0x[0-9A-F]+U\)', 'module_dispatch(c,tgt)',out).replace(check,'').replace(new,old)
assert undo==src
Path(sys.argv[2]).write_text(out)
print(f'PASS reversible source: {count} transfers, {len(sites)} unique guest sites')
