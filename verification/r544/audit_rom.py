#!/usr/bin/env python3
"""Verify private ROM identities and the common code/relocated operands used by R543."""
import hashlib, pathlib, sys
r,j=(pathlib.Path(p).read_bytes() for p in sys.argv[1:])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(j).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
def compare(a,b,n,expected):
    diffs={i:(int.from_bytes(r[a+i:a+i+2],'big'),int.from_bytes(j[b+i:b+i+2],'big')) for i in range(0,n,2) if r[a+i:a+i+2]!=j[b+i:b+i+2]}
    assert diffs==expected,(a,b,diffs)
    print(f'PASS retail ${a:06X}, July ${b:06X}, {n} bytes, {len(diffs)} relocated words')
compare(0x108d6,0x113ea,0x110,{2:(0x904a,0x9080),6:(0x9052,0x9088),**{i:(0xe4b0,0xe49f) for i in (0x3a,0x6c,0x9a,0xcc,0xfe)}})
compare(0xecea,0xf840,0x4c,{})
compare(0xecc0,0xf816,0x22,{2:(0x8e28,0x8e50),10:(0x8e2c,0x8e54),12:(0x8e04,0x8e12),16:(0x8e2e,0x8e56),18:(0x8e00,0x8e0e),22:(0x8e30,0x8e58),24:(0x8e02,0x8e10),28:(0x8e32,0x8e5a),30:(0x8e1a,0x8e28)})
compare(0x744,0x744,0x56,{})
for pc,hexbytes in [(0x1750,'4eb90000f8384eb90000f8164eb90000aefa4eb90001498a'),(0xaefa,'47ee8ef0b7ee8eec66024e75'),(0x1768,'206e803eb1fc00ff004467064228fffb6004429842982c08283c00ff00449c84e24e2a3c0000b8006100efb2206e803620bcffffffff'),(0x17f4,'4eb90009761a0c6e001e8df06500fbde')]:
    data=bytes.fromhex(hexbytes); assert j[pc:pc+len(data)]==data,hex(pc); print(f'PASS July ${pc:06X}: {len(data)} exact bytes')
print('PASS verified original ROM identities and selected code spans; not an emulator differential trace')
# R544: shared queue consumer, only the original Z80 call addresses differ.
assert r[0x7a0:0x7ec]==j[0x7a0:0x7ec]
print('PASS shared retail/July DMA queue consumer body $7A0..$7EB')
for a,b,h in [(0x14a8,0x1662,'df9466b168aa66b9ba07d42c2ca2170f5249a8328b9dc6b37f10a4e9522c0cf7'),(0x1395a,0x139d0,'38b8b2e95ca7cb8ce6f6c232e2ddb8ce3e39adcc42f971157500587d146f538d'),(0x13844,0x138b8,'b14c812916621e6b1a02729c0a4153668538fd7bcefcaf8a7eacc7f695c6c7d7')]:
 assert hashlib.sha256(j[a:b]).hexdigest()==h
 print(f'PASS July ${a:06X}..${b-1:06X} source fingerprint')
assert j[0x12a26:0x12a68].hex()=='0c2e00ff9087660a4a6e908e6704516e908e302e908e322e8e52d041322e8e50d2414242142e9086e54a227b20164a6edec4670c2f2e803e4e912d5f803e4e754ed1'
assert j[0x136b0:0x136c0].hex()=='00e90f00a4ef00da00e90f00acef0146'
print('PASS original idle dispatcher and unarmed sprite descriptors')
