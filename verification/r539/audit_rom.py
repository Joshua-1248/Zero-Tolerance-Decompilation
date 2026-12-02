#!/usr/bin/env python3
import sys, hashlib
zt=open(sys.argv[1],'rb').read(); bzt=open(sys.argv[2],'rb').read()
assert hashlib.sha256(zt).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
print('retail',hashlib.sha256(zt).hexdigest(),'BZT',hashlib.sha256(bzt).hexdigest())
for name, a,b,n,words in [('vertical motion',0xdbe2,0xe4e6,88,16),('axis smoothing',0xdc9a,0xe5e4,118,15),('displacement prefix',0xdd10,0xe65a,150,20),('corner clipping',0xde3e,0xe866,880,8),('collision probe',0xe1b2,0xebe0,140,0),('direction pairs',0x8124,0x7a4e,2048,0)]:
    x=zt[a:a+n];y=bzt[b:b+n];changed=[(a+i,b+i,x[i:i+2].hex(),y[i:i+2].hex()) for i in range(0,n,2) if x[i:i+2]!=y[i:i+2]]
    print(f'{name}: retail ${a:06X}, July ${b:06X}, {n} bytes, {sum(i==j for i,j in zip(x,y))} identical bytes, {len(changed)} differing words')
    for xa,ya,xx,yy in changed: print(f'  ${xa:06X} {xx} -> ${ya:06X} {yy}')
    assert len(changed)==words,(name,len(changed),words)
# Collision/animation opcode evidence; BZT's steering block is deliberately not claimed identical.
assert bzt[0x15002:0x15020].hex()=='0c6e0000bc7067024e75522edda341eedda442470c2800ff000467000454'
assert bzt[0x15472:0x15480].hex()=='508852470c47001e6600fb9a4e75'
print('PASS exact inactive animation-loop boundaries; changed steering, lookahead, slowdown and window relocation remain variant-specific')
