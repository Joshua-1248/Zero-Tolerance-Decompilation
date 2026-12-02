#!/usr/bin/env python3
"""Verify the shared native tail against both supplied original cartridges."""
from pathlib import Path
import re,json,hashlib,sys
r=Path(sys.argv[1]).read_bytes();b=Path(sys.argv[2]).read_bytes()
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
txt=Path(__file__).with_name('retail_tail_reference.inc').read_text()
pcs=[int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U',txt)]+[0xcf2a]; diffs=[]; matches=0
for p,q in zip(pcs,pcs[1:]):
 bp=p+(0x82a if p<0xcf00 else 0x828);bq=q+(0x82a if q<0xcf00 else 0x828);rb=r[p:q];bb=b[bp:bq]
 if rb==bb:matches+=len(rb);continue
 if p==0xcefa:assert rb==bytes.fromhex('227c0012ef26') and bb==bytes.fromhex('226ebd38')
 elif p in (0xcec0,0xcedc):assert rb[0]==bb[0] and rb[1]==bb[1]+2
 else:assert len(rb)==len(bb)==4 and rb[:2]==bb[:2] and int.from_bytes(bb[2:],'big')==int.from_bytes(rb[2:],'big')+42,(hex(p),rb.hex(),bb.hex())
 diffs.append(dict(retail=hex(p),bzt=hex(bp),retail_bytes=rb.hex(),bzt_bytes=bb.hex()))
print(json.dumps(dict(retail_sha256=hashlib.sha256(r).hexdigest(),bzt_sha256=hashlib.sha256(b).hexdigest(),retail_bytes=0xcf2a-0xceb4,bzt_bytes=0xd752-0xd6de,identical_bytes_in_identical_instructions=matches,instructions=len(pcs)-1,relocations=diffs),indent=2))
