#!/usr/bin/env python3
from pathlib import Path
import re,json,hashlib,sys
r=Path(sys.argv[1]).read_bytes();b=Path(sys.argv[2]).read_bytes()
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
pcs=[int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U',Path(__file__).with_name('retail_setup_reference.inc').read_text())]+[0xce0a]
def offset(p):return p+(0x82c if p<=0xcdec else 0x82a)
diffs=[];identical=0
for p,q in zip(pcs,pcs[1:]):
 rb=r[p:q]; bb=b[offset(p):offset(q)]
 if rb==bb:identical+=len(rb);continue
 if p==0xcdec:assert rb.hex()=='227c0012ef26' and bb.hex()=='226ebd38'
 elif p==0xcdb2:assert rb.hex()=='6356' and bb.hex()=='6354'
 elif p==0xcdcc:assert rb.hex()=='6700003c' and bb.hex()=='6700003a'
 else:
  assert len(rb)==len(bb) and rb[:2]==bb[:2] and len(rb) in (4,6)
  assert all(int.from_bytes(bb[i:i+2],'big')==int.from_bytes(rb[i:i+2],'big')+42 for i in range(2,len(rb),2)),(hex(p),rb.hex(),bb.hex())
 diffs.append(dict(retail=hex(p),bzt=hex(offset(p)),retail_bytes=rb.hex(),bzt_bytes=bb.hex()))
print(json.dumps(dict(retail_bytes=pcs[-1]-pcs[0],bzt_bytes=offset(pcs[-1])-offset(pcs[0]),instructions=len(pcs)-1,identical_instruction_bytes=identical,relocations=diffs),indent=2))
