#!/usr/bin/env python3
from pathlib import Path
import hashlib,sys
r,b=[Path(p).read_bytes() for p in sys.argv[1:3]]
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
for retail,july,length in [(0x133c0,0x1bfea,58),(0x133fa,0x1c024,108)]:
    diffs=[i for i in range(0,length,2) if r[retail+i:retail+i+2]!=b[july+i:july+i+2]]
    assert diffs==[2,6,10]
    assert [int.from_bytes(b[july+i:july+i+2],'big') for i in diffs]==[0xa842,0xa840,0xa840]
    print(f'PASS retail ${retail:X} / July ${july:X}: {length} bytes, only three relocated operand words')
assert b[0x1dc32:0x1dc78].hex()=='3d4590da3405362e8e28966e91b496680028c5c3ec8206420028226ebd44d2fc7e00303c0002902800386706e148e348d2c0426e90ce3005e4403800e24494443604e2439243'
assert b[0x1dc78:0x1dc7e].hex()=='4ef90000f8bc'
assert b[0x19716:0x19720].hex()=='0ca90001cbee0016661e'
assert b[0xf6de:0xf6e8].hex()=='30280004024000106746'
print('PASS impact dimensions/phase graphics dispatch; pre-input callback filter; automap actor status mask')
