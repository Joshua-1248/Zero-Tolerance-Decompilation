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
