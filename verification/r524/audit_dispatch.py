#!/usr/bin/env python3
"""Verify the dispatcher against both original cartridges; derive a test-only relocated pre-R524 C reference."""
from pathlib import Path
import hashlib, re, json, sys, struct
r,b=(Path(p).read_bytes() for p in sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
ref=Path(__file__).with_name('retail_dispatch_reference.inc').read_text()
pcs=sorted({int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U',ref)}|{0xceb4})
changes={}; identical=0
for p,q in zip(pcs,pcs[1:]):
 a=r[p:q];z=b[p+0x82a:q+0x82a]
 if a==z:identical+=len(a)
 else:changes[p]=z.hex()
assert changes=={0xce2c:'bbfc00ff8b4a',0xce4e:'266e8ed4'}
assert len(pcs)-1==48 and identical==130
rt=[struct.unpack_from('>I',r,0x4436+i*4)[0] for i in range(82)]
jt=[struct.unpack_from('>I',b,0x3d60+i*4)[0] for i in range(82)]
assert all(a-z==0x6d6 for a,z in zip(rt,jt))
# Include the relocated normal-dispatch stack return address; canonical
# callback internal execution is shared, not duplicated in production.
new=re.sub(r'STEP\(c,0x([0-9A-F]+)U,',lambda m:f'STEP(c,0x{int(m[1],16)+0x82a:X}U,',ref)
new=new.replace('0xFF6226U','0xFF8B4AU').replace('(uint32_t)(-29014)','(uint32_t)(-28972)').replace('PUSH32(c,0xCE66U)','PUSH32(c,0xD690U)')
Path(__file__).with_name('july_dispatch_reference.inc').write_text(new)
print(json.dumps({'retail_range':['0xce28','0xceb4'],'july_range':['0xd652','0xd6de'],'instruction_count':len(pcs)-1,'exact_instructions':46,'exact_bytes':identical,'total_bytes':140,'differences':{hex(k):v for k,v in changes.items()},'relocated_callback_table_entries':len(rt),'callback_relocation':hex(0x6d6),'note':'Normal callback and close-range span output independently tested; reference dispatch test uses a stub for the indirect callback to compare orchestration state.'},indent=2))
