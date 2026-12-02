#!/usr/bin/env python3
"""Check complete cardinal instruction blocks across both genuine ROMs."""
import hashlib,json,struct,sys
from pathlib import Path
r,b=(Path(p).read_bytes() for p in sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
def w(x,p):return struct.unpack_from('>H',x,p)[0]
def dest(x,p):return p+2+struct.unpack_from('>h',x,p+2)[0]
starts=[(0xbcd6,0xc3f0),(0xbdfe,0xc528),(0xbd6a,0xc48c),(0xbe8e,0xc5c0)]
faces=[(0xc8a8,0xc910,0xc748),(0xc8a8,0xc97c,0xc788),(0xc97c,0xc842,0xc70e),(0xc842,0xc910,0xc7c4)]
bfaces=[(0xd016,0xd082,0xcea6),(0xd016,0xd0f2,0xceea),(0xd0f2,0xcfac,0xce68),(0xcfac,0xd082,0xcf2a)]
result=[]
for i,(p,q) in enumerate(starts):
 first=0x2a if i&1 else 0x2e;scan=first+10;hit=scan+22;record=hit+6;tail=record+32
 # Same sequence up to the extra BZT pointer write. Every differing
 # operand must be one of the known relocated RAM words or BSR targets.
 bbounds=[0x8e5c,0x8e60,0x8e5e,0x8e62]
 # derive retail bounds from known displacements, not from expected output
 rbounds=[(-29132)&65535,(-29128)&65535,(-29130)&65535,(-29126)&65535]
 fixes={6:(0x8e12,0x8e20),first+6:(rbounds[i],bbounds[i]),hit+2:((-29064)&65535,0x8ea2),record+2:((-29064)&65535,0x8ea2),record+6:((-29178)&65535,0x8e14),record+12:((-29176)&65535,0x8e16),record+24:((-3130)&65535,0x1cea),record+30:((-29076)&65535,0x8e96)}
 # Short branches to the scan-tail or RTS move because BZT inserts a write
 # and expands two conditional word branches into inverted short + BRA.W.
 branches={first+8:tail+30,scan+2:tail+20,scan+8:tail+20,scan+20:tail+20,hit+4:tail+30}
 for off,rt in branches.items():
  assert (r[p+off]&0xf0)==0x60 and r[p+off]==b[q+off]
  assert off+2+struct.unpack_from('b',r,p+off+1)[0]==rt
  assert off+2+struct.unpack_from('b',b,q+off+1)[0]==rt+8
 for off in (36,scan+16):
  assert w(r,p+off)==w(b,q+off)==0x6100
  assert dest(r,p+off)==0x9226 and dest(b,q+off)==0x8b50
 for off in range(0,tail,2):
  if off in fixes:
   assert (w(r,p+off),w(b,q+off))==fixes[off],(i,hex(off),hex(w(r,p+off)),hex(w(b,q+off)),fixes[off])
  elif off not in branches and off not in (38,scan+18):assert w(r,p+off)==w(b,q+off),(i,hex(off),hex(w(r,p+off)),hex(w(b,q+off)))
 assert b[q+tail:q+tail+4]==bytes.fromhex('2d48bd5e')
 for k in range(2):
  ro=p+tail+8*k;bo=q+tail+4+10*k
  assert r[ro:ro+4]==b[bo:bo+4] and w(r,ro+4)==0x6700 and w(b,bo+4)==0x6604 and w(b,bo+6)==0x6000
  assert dest(r,ro+4)==faces[i][k] and dest(b,bo+6)==bfaces[i][k]
 assert w(r,p+tail+16)==w(b,q+tail+24)==0x6000
 assert dest(r,p+tail+16)==faces[i][2] and dest(b,q+tail+24)==bfaces[i][2]
 ra=p+tail+20;ba=q+tail+28
 assert r[ra:ra+6]==b[ba:ba+6] and w(r,ra+6)==rbounds[i] and w(b,ba+6)==bbounds[i]
 assert r[ra+8]==b[ba+8] and w(r,ra+10)==w(b,ba+10)==0x4e75
 assert ra+10+struct.unpack_from('b',r,ra+9)[0]==p+scan
 assert ba+10+struct.unpack_from('b',b,ba+9)[0]==q+scan
 result.append(dict(direction=['north','east','south','west'][i],retail=hex(p),july=hex(q),retail_bytes=ra+12-p,july_bytes=ba+12-q,retail_rts=hex(ra+10),july_rts=hex(ba+10),july_face_targets=list(map(hex,bfaces[i]))))
print(json.dumps(result,indent=2))
