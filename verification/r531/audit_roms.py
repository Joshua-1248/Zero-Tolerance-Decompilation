#!/usr/bin/env python3
"""Read-only exact-match audit of user-supplied ROMs. No extracted ROM data written."""
import collections, hashlib, json, sys
from pathlib import Path
r,b,u=[Path(x).read_bytes() for x in sys.argv[1:4]]
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
assert hashlib.sha256(u).hexdigest()=='605b57918ef6e7bbdbcc3ab9ca7e9b6c9b49e1aca21ee53d960c92f6037fbc76'
tiles=[r[0x12ef26+i*512:0x12ef26+(i+1)*512] for i in range(255)]
assert all(t in u for t in tiles)
matched=sum(t==u[0x12a6ce+i*512:0x12a6ce+(i+1)*512] for i,t in enumerate(tiles))
print('PASS ZTU all 255 retail wall tiles found verbatim; matching corresponding bank slots:',matched)
assert r[0x9124:0x9124+258]==u[0x91e6:0x91e6+258]==b[0x8a4e:0x8a4e+258]
assert r[0xe816:0xe868]==u[0xec8e:0xec8e+82]
print('PASS ZTU 129 ray angles, 82-byte retail automap prefix')
m=json.loads(Path('hi_res_textures/world/sprites/manifest.json').read_text()); offsets=collections.Counter()
for s in m['sprites']:
 a=s['rom_offset']; raw=r[a:a+512]; assert hashlib.sha256(raw).hexdigest()==s['source_sha256']; t=u.find(raw); assert t>=0; offsets[t-a]+=1
print('PASS ZTU all',len(m['sprites']),'catalogued packed 512-byte sprite tiles; relocations:',{hex(k):v for k,v in offsets.items()})
for name,data,lo,hi in [('retail',r,0xe816,0xe868),('July',b,0xf216,0xf28c),('ZTU',u,0xec8e,0xece0)]:
 print(name,'automap prefix',hex(lo),hex(hi),hashlib.sha256(data[lo:hi]).hexdigest())
# Exact instruction shapes of the two July axes, ignoring relocated operands.
assert b[0xf216:0xf22a].hex()=='343c1b000c6e0020bc7c6c08342ebc7c5b42e14a'
assert b[0xf24c:0xf260].hex()=='343c1b000c6e0020bc7e6c08342ebc7e5b42e14a'
assert b[0xf22a:0xf24c].hex()=='302e8dfa0c400500640a1600303c05001003600ab04265061600300210033d408df6'
assert b[0xf260:0xf282].hex()=='302e8dfc0c400500640a1600303c05001003600ab04265061600300210033d408df8'
assert b[0xf282:0xf28c].hex()=='4a6e800266fa600000d0'
print('PASS July dynamic dimension setup, coordinate clamp, transfer wait and branch $F35A')
# Underground uses the same five sequential copy loops and RAM destinations
# relocated by four bytes, with one directly referenced ZMAP data source.
assert u[0x119a:0x11a0]==bytes.fromhex('207c001736b2')
assert u[0x1736ae:0x1736b2]==b'ZMAP'
for i in range(5):
 a=0x10dc+14*i;t=0x11a0+14*i
 assert r[a:a+2]==u[t:t+2]==bytes.fromhex('43ee')
 assert int.from_bytes(u[t+2:t+4],'big')==int.from_bytes(r[a+2:a+4],'big')+4
 assert r[a+4:a+14]==u[t+4:t+14]
assert r.count(b'ZMAP')==3 and u.count(b'ZMAP')==1
print('PASS Underground staged map copy: all five retail loop bodies, same 22800-byte copy, destinations +4; ZMAP source $1736B2')
print('NOTE cartridge file size',len(u),'header ROM end',hex(int.from_bytes(u[0x1a4:0x1a8],'big')),'do not assume retail padding or unchanged pointers')
