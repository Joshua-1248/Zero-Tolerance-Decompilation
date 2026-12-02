#!/usr/bin/env python3
"""Record exact ROM instruction matches for the next consolidation boundaries.
No inferred or modified code is treated as executable coverage."""
from pathlib import Path
import re,json,hashlib,sys
r=Path(sys.argv[1]).read_bytes();b=Path(sys.argv[2]).read_bytes()
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
s=(Path(__file__).resolve().parents[2]/'src/native_view_r158_gen.c').read_text()
result=[]
for name,lo,hi in [('span_pointer_setup',0xcd06,0xcd70),('normal_and_close_range_dispatch',0xce28,0xceb4)]:
 def mapped(p):return p+(0x82e if name=='span_pointer_setup' and p<=0xcd12 else 0x82c if name=='span_pointer_setup' else 0x82a)
 source=Path(__file__).with_name('retail_pointer_reference.inc').read_text() if name=='span_pointer_setup' else ((Path(__file__).parent.parent/'r524/retail_dispatch_reference.inc').read_text() if (Path(__file__).parent.parent/'r524/retail_dispatch_reference.inc').exists() else s)
 pcs=sorted({int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U',source) if lo<=int(x,16)<hi}|{hi})
 diffs=[];matches=0;equal=0
 for p,q in zip(pcs,pcs[1:]):
  rb=r[p:q];bb=b[mapped(p):mapped(q)]
  if rb==bb:matches+=len(rb);equal+=1;continue
  diffs.append(dict(retail_pc=hex(p),bzt_pc=hex(mapped(p)),retail_bytes=rb.hex(),bzt_bytes=bb.hex()))
 expected={'span_pointer_setup':{0xcd06:'266e8e9a',0xcd12:'226ebd38',0xcd26:'41eee24a',0xcd2a:'302e8e8e',0xcd2e:'49ee0a4a',0xcd36:'4bee0b4a',0xcd5e:'3a2e8e92',0xcd62:'9a6e8e8e',0xcd68:'670001c0',0xcd6c:'6b0001bc'},'normal_and_close_range_dispatch':{0xce2c:'bbfc00ff8b4a',0xce4e:'266e8ed4'}}[name]
 assert {int(x['retail_pc'],16):x['bzt_bytes'] for x in diffs}==expected
 result.append(dict(name=name,retail_range=[hex(lo),hex(hi)],bzt_range=[hex(mapped(lo)),hex(mapped(hi))],retail_bytes=hi-lo,bzt_bytes=mapped(hi)-mapped(lo),instructions=len(pcs)-1,identical_instructions=equal,identical_instruction_bytes=matches,relocations=diffs,status='Shared in R523' if name=='span_pointer_setup' else 'ROM-confirmed correspondence; not integrated in R523'))
print(json.dumps(result,indent=2))
