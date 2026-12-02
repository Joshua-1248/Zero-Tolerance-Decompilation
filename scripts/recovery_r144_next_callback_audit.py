#!/usr/bin/env python3
"""Catalog the next original main-menu palette/state transfer at $01F85E.

Reads the user-provided original R91 disassembly. The resulting dependency
report contains only control-flow locations: no executable ROM data.
"""
import argparse
import json
import re
from pathlib import Path

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--asm',required=True,type=Path)
p.add_argument('--out',type=Path,default=Path('reports/R144_NEXT_MENU_CALLBACK.json'))
a=p.parse_args()
if not a.asm.is_file():p.error('the original R91 helper disassembly is unavailable')
start,end=0x01F85E,0x01F938
calls=[];branches=[];lines=[]
for line in a.asm.read_text().splitlines():
    m=re.search(r';\s*([0-9A-Fa-f]{6}):',line)
    if not m:continue
    pc=int(m.group(1),16)
    if not start<=pc<end:continue
    lines.append(pc)
    target=re.search(r'loc_([0-9A-Fa-f]{6})',line)
    if not target:continue
    operation=re.search(r'^\s*([a-zA-Z.]+)\b',line)
    op=operation.group(1).lower() if operation else ''
    if op.startswith(('jsr','bsr')):calls.append({'site':f'{pc:06X}','target':target.group(1).upper(),'op':op})
    elif op.startswith(('b','dbf')):branches.append({'site':f'{pc:06X}','target':target.group(1).upper(),'op':op})
report={
 'scope':'Original 68000 $01F85E-$01F937 menu palette/state transfer path',
 'purpose':'Dependency triage, not proof of runtime execution or completed behavior',
 'instructions_in_recovered_listing':len(lines),
 'direct_calls':calls,
 'branch_sites':branches,
 'bounded_native_status':'UNIMPLEMENTED; original code loops through palette/state comparisons and waits for source frame handshake',
 'next_hardware_dependencies':['Original $01F5FE frame-counter wait',
                               'Original $01F648 palette transfer',
                               'VDP CRAM command/data writes',
                               'Frame-by-frame palette transition scheduling'],
 'release_policy':'No cartridge bytes embedded in report; final engine remains native C'
}
a.out.parent.mkdir(parents=True,exist_ok=True)
a.out.write_text(json.dumps(report,indent=2)+'\n')
print(f"Audited {len(lines)} instructions, {len(calls)} direct calls, {len(branches)} branch sites -> {a.out}")
