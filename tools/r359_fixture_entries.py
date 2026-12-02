#!/usr/bin/env python3
"""Generate per-group original PC allowlists and symbol list for direct entry fixtures."""
import re,sys
from pathlib import Path
from r359_tail_groups import GROUPS,PAT
bodies={m[1]:m[2] for m in PAT.finditer(Path(sys.argv[1]).read_text())}
lines=[]; entries=[]; syms=[]
for label,addrs,_ in GROUPS:
    names=['f_'+a for a in addrs.split()];syms+=names
    pcs=sorted({int(p,16) for n in names for p in re.findall(r'STEP\(c,0x([0-9A-F]+)U,',bodies[n])})
    if label == 'group_00bb30':
        # R527/R530 moved these exact ray and restoration instructions.
        pcs=sorted(set(pcs)|{0xbb30,0xbb32,0xbb34,0xbb36,0xbb3a,0xbb42,0xbb46,0xbb6c,0xbb70,0xbb7e,0xbb82})
    if label == 'group_00ce32':
        # R522 moved the existing tail instructions into the shared header.
        shared=(Path(__file__).resolve().parent.parent/'src/native_shared_span_r522.h').read_text()
        pcs=sorted(set(pcs)|{int(p,16) for p in re.findall(r'STEP\(c,zt_span_pc_r522\(0x([0-9A-F]+)U,july\)',shared)})
    if label == 'group_00ce32':
        shared=(Path(__file__).resolve().parent.parent/'src/native_shared_dispatch_r524.h').read_text()
        pcs=sorted(set(pcs)|{int(p,16) for p in re.findall(r'STEP\(c,zt_dispatch_pc_r524\(0x([0-9A-F]+)U,july\)',shared)})
    if label == 'group_00eb96' and not pcs:
        shared=(Path(__file__).resolve().parent.parent/'src/native_shared_automap_r531.h').read_text().split('static inline void zt_automap_actor_marker_r534',1)[1]
        pcs=sorted({0xeb5a+int(p) for p in re.findall(r'STEP\(c,pc\+(\d+)u,',shared) if 0xeb5a+int(p)>=0xeb88})
    assert all(int(n[2:],16) in pcs for n in names),(label, names, pcs)
    lines.append('static const uint32_t pc_'+label+'[]={'+','.join(hex(p)+'u' for p in pcs)+'};')
    for n in names:
        lines.append('extern void '+n+'(ZTCpu *);')
        entries.append('{0x'+n[2:]+'u,'+n+',pc_'+label+',sizeof pc_'+label+'/sizeof pc_'+label+'[0]}')
lines.append('static const Entry entries[]={\n'+',\n'.join(entries)+'\n};')
Path(sys.argv[2]).write_text('\n'.join(lines)+'\n');Path(sys.argv[3]).write_text('\n'.join(syms)+'\n')
