#!/usr/bin/env python3
from pathlib import Path
import sys, hashlib
r,b=map(lambda p:Path(p).read_bytes(),sys.argv[1:])
assert len(r)==2097152 and len(b)==3145728
print('retail SHA256',hashlib.sha256(r).hexdigest(),'July SHA256',hashlib.sha256(b).hexdigest())
def same(a,z,n,patch):
 x,y=r[a:a+n],b[z:z+n];t=bytearray(x)
 for i,old,new in patch:
  assert x[i:i+2]==bytes.fromhex(old) and y[i:i+2]==bytes.fromhex(new)
  t[i:i+2]=bytes.fromhex(new)
 assert t==y
 print(f'${a:X} / ${z:X}: {n} bytes, {sum(v==w for v,w in zip(x,y))} identical, {len(patch)} adjusted words')
same(0x7f92,0x78bc,402,[(2,'b926','e24a'),(6,'e126','0a4a'),(14,'e226','0b4a')])
same(0xbb4e,0xc268,66,[(2,'8e12','8e20'),(10,'fbc6','24ea'),(24,'c42c','b63c'),(28,'e208','d478'),(32,'916e','91b4'),(36,'8e1a','8e28'),(42,'329a','bebe'),(46,'e1f6','d466'),(50,'916e','91b4'),(54,'8e1a','8e28'),(58,'c40a','b61a'),(64,'329a','bebe')])
same(0xbb90,0xc2aa,256,[])
for pc,target in [(0xc27e,0x78bc),(0xc282,0x96fc),(0xc294,0x96fc),(0xc2a0,0x78bc)]:
 assert b[pc:pc+2]==b'\x61\x00' and pc+2+int.from_bytes(b[pc+2:pc+4],'big',signed=True)==target
assert b[0x96fc:0x9706].hex()=='47ee91c84a6e91c66746' and b[0x974c:0x974e].hex()=='4e75'
print('PASS both branch orders, empty queue return, and actor-entry jump')
same(0xb9a6,0xc0b4,20,[(2,'8e00','8e0e'),(8,'8dec','8dfa'),(12,'8e02','8e10'),(18,'8dee','8dfc')])
same(0xb9bc,0xc0ca,20,[(2,'8e00','8e0e'),(8,'8dec','8dfa'),(12,'8e02','8e10'),(18,'8dee','8dfc')])
assert b[0xc08c:0xc092].hex()=='4a6edec46722' and b[0xc0c6:0xc0ca].hex()=='8dfc613e'
assert b[0x1bebe:0x1bec8].hex()=='3e2ea83a660460000084'
assert b[0x1bf4a:0x1bf56].hex()=='266e91b0b7fc00ff10e86742'
assert b[0x1bf98:0x1bfa0].hex()=='4a6ea84066024e75'
assert b[0x1394:0x139a].hex()=='4eb90000c08c'
print('PASS camera offset runs with rotation flag clear, empty actor renderer return to wrapper and caller')
