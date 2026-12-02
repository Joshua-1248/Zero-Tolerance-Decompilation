#!/usr/bin/env python3
"""Verify ROM-authored direct ordinary-face return chain and ray-loop stride."""
import hashlib,json,struct,sys
from pathlib import Path
r,b=(Path(p).read_bytes() for p in sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
def w(data,p):return struct.unpack_from('>H',data,p)[0]
def rel(data,p):return p+2+struct.unpack_from('>h',data,p+2)[0]
assert w(b,0xc254)==0x6100 and rel(b,0xc254)==0xc3aa
assert b[0xc258:0xc268].hex()=='362edec2d76e8e9e0c6e00808e9e6fd6'
assert b[0xc266]==0x6f and 0xc268+struct.unpack_from('b',b,0xc267)[0]==0xc23e
assert r[0xbb1a:0xbb26].hex()=='546e8e740c6e00808e746fda'
assert r[0xbb42:0xbb4e].hex()=='526e8e740c6e00808e746fda'
faces={0xce68:0xcea2,0xcea6:0xcee6,0xceea:0xcf26,0xcf2a:0xcf6a}
# Each normal face ends with BRA.W into projection (no additional return address).
for f,p in faces.items():
 assert w(b,p)==0x6000 and rel(b,p)==0xd276,(hex(f),hex(p))
assert w(b,0xd276)==0x4bfa and rel(b,0xd276)==0xd4e4
assert w(b,0xd4e0)==0x4ed5 # JMP (A5), not JSR
exits=[0xc71a,0xc91e,0xcb22,0xcd26,0xd4e2,0xd4ec,0xd756]
for p in exits:assert w(b,p)==0x4e75
# Duplicate-hit branches land on quadrant RTS rather than redrawing the wall.
for p,dst in [(0xc7c6,0xc71a),(0xc7f6,0xc71a),(0xc9ca,0xc91e),(0xca2c,0xc91e),(0xcbce,0xcb22),(0xcbfe,0xcb22),(0xcdd2,0xcd26),(0xce34,0xcd26)]:
 assert w(b,p)==0x6700 and rel(b,p)==dst,(hex(p),hex(rel(b,p)))
print(json.dumps({'ray_call':'0xc254','ray_entry':'0xc3aa','return':'0xc258','normal_face_tail_branches':{hex(k):hex(v) for k,v in faces.items()},'projection_entry':'0xd276','projection_jump':'0xd4e0','ordinary_return_sites':[hex(x) for x in exits],'loop_stride_ram':'0xff5ec2','loop_exit':'0xc268','scope':'Ordinary direct-face and duplicate/bounds return sites only; no claim about nested neighbor, shape, special or cardinal branches.'},indent=2))
