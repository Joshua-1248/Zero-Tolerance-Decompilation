from pathlib import Path
import hashlib,sys
r,b=map(lambda p:Path(p).read_bytes(),sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
left,right=r[0x131e8:0x1329a],b[0x1be0c:0x1bebe]
diffs=[i for i in range(0,len(left),2) if left[i:i+2]!=right[i:i+2]]
assert len(left)==len(right)==178 and len(diffs)==31
assert r[0xd7c0:0xd7dc]==b[0xdfe4:0xe000]
assert b[0x149f0:0x149f8]==bytes([0xec,0xed,0xee,0xef,0xf4,0xf5,0xf6,0xf7])
assert [b[a+2+int.from_bytes(b[a+2:a+4],'big',signed=True)] for a in range(0x14a40,0x14a98,2) if b[a:a+2]==b'\x1a\x3a']==[0xec,0xf4,0xed,0xf5,0xee,0xf6,0xef,0xf7]
print('PASS exact retail and July ROM SHA-256; scheduler 178 bytes each, 31 different words; shared distance 28/28 identical bytes; 8 trigger codes')
