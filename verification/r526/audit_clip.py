#!/usr/bin/env python3
"""Verify the original span clip and mode selector, and relocate test-only references."""
import hashlib, json, re, sys
from pathlib import Path
r,b=(Path(p).read_bytes() for p in sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
root=Path(__file__).parent
layouts=[('clip',0xccb6,0xccf2,0x82e,{0xccba:0x8e90,0xccc4:0x8e94,0xcccc:0x8e92,0xccd4:0x8e8e,0xccda:0x8e8e,0xcce0:0x8e8e,0xcce8:0x8e92,0xccf0:0x8e92},{-29082:-29040,-29078:-29036,-29080:-29038,-29084:-29042}),('mode',0xce0a,0xce28,0x82a,{0xce0c:0x91b8,0xce10:0x02b0,0xce14:0x8e28,0xce18:0x036a,0xce1c:0x9094,0xce22:0x9096,0xce26:0x0108},{-28302:-28232,-29158:-29144,-28578:-28524,-28576:-28522})]
out={}
for name,start,end,delta,expected,offsets in layouts:
 actual={p:int.from_bytes(b[p+delta:p+delta+2],'big') for p in range(start,end,2) if r[p:p+2]!=b[p+delta:p+delta+2]};assert actual==expected,(name,actual)
 ref=(root/f'retail_{name}_reference.inc').read_text()
 pcs=sorted({int(p,16) for p in re.findall(r'STEP\(c,0x([0-9A-F]+)U,',ref)}|{end}); assert pcs[0]==start
 exact=sum(r[p:q]==b[p+delta:q+delta] for p,q in zip(pcs,pcs[1:]))
 # Each changed operand and branch word independently confirmed above.
 new=re.sub(r'STEP\(c,0x([0-9A-F]+)U,',lambda m:f'STEP(c,0x{int(m[1],16)+delta:X}U,',ref)
 new=re.sub(r'\(uint32_t\)\((-\d+)\)',lambda m:f'(uint32_t)({offsets.get(int(m[1]),int(m[1]))})',new)
 (root/f'july_{name}_reference.inc').write_text(new)
 out[name]={'retail_start':hex(start),'july_start':hex(start+delta),'bytes':end-start,'instruction_count':len(pcs)-1,'exact_instructions':exact,'changed_words':{hex(k):hex(v) for k,v in actual.items()}}
print(json.dumps(out,indent=2))
