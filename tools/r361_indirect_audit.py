#!/usr/bin/env python3
"""Inventory original register-indirect transfers in the generated R359 CPU.
Verifies instruction opcodes and JSR return addresses, not runtime targets.
"""
import collections, hashlib, json, re, sys
from pathlib import Path
src=Path(sys.argv[1]).read_text(); rom=Path(sys.argv[2]).read_bytes()
assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
last=None; sites={}; instances=collections.Counter()
for line in src.splitlines():
    m=re.search(r'STEP\(c,0x([0-9A-F]+)U,',line)
    if m:last=int(m[1],16)
    if 'module_dispatch(c,tgt)' not in line:continue
    m=re.search(r'tgt=c->a\[(\d)\];(?: PUSH32\(c,0x([0-9A-F]+)U\);)? module_dispatch\(c,tgt\)',line)
    assert m and last is not None, line
    reg=int(m[1]); ret=int(m[2],16) if m[2] else None
    kind='JSR' if ret is not None else 'JMP'
    assert int.from_bytes(rom[last:last+2],'big')==(0x4e90 if ret is not None else 0x4ed0)+reg,hex(last)
    assert ret is None or ret==last+2,hex(last)
    item=(kind,reg,ret)
    assert last not in sites or sites[last]==item
    sites[last]=item;instances[kind]+=1
counts=collections.Counter((k,r) for k,r,_ in sites.values())
print(json.dumps({'instances':dict(instances),'unique_sites':len(sites),'unique_by_kind_register':{f'{k} (A{r})':n for (k,r),n in sorted(counts.items())},'sites':[{'pc':f'{p:06X}','kind':k,'areg':r,'return':None if t is None else f'{t:06X}'} for p,(k,r,t) in sorted(sites.items())], 'scope':'Generated source sites only; ROM opcode/return-address verification, not dynamic target reachability.'},indent=2))
