from pathlib import Path
import sys,hashlib
b=Path(sys.argv[1]).read_bytes(); w=lambda p:int.from_bytes(b[p:p+2],'big'); l=lambda p:int.from_bytes(b[p:p+4],'big'); signed=lambda x:x if x<32768 else x-65536
print(hashlib.sha256(b).hexdigest())
rows=[]
for h in range(0,81,2):
 a=l(0x3d60+h*2); filler=l(0x3d60+328+h*2)
 assert filler==0x4130+2*h and b[filler:0x41d2]==bytes.fromhex('109d5848')*((80-h)//2)+bytes.fromhex('4e75')
 if h==0: assert a==0x4090 and b[a:0x4130]==bytes.fromhex('109d5848')*40; rows.append([]);continue
 p=a; q=[0,0]; out=[]; d0=None; prefix=b[p:p+6]==bytes.fromhex('266f00044e93')
 if prefix:p+=6
 else:
  for _ in range((80-h)//2):assert b[p:p+4]==bytes.fromhex("109d5848");p+=4
 while True:
  x=w(p);p+=2
  if x==0x109d:
   assert not prefix and len(out)==h and w(p)==0x5848;p+=2
  elif x in (0x1091,0x1092,0x1099,0x109a,0x10a9,0x10aa):
   i=(x&7)-1; idx=q[i]
   if x in (0x10a9,0x10aa):idx+=signed(w(p));p+=2
   out.append(i*32+idx)
   if x in (0x1099,0x109a):q[i]+=1
  elif x in (0x1019,0x101a):i=(x&7)-1;d0=i*32+q[i];q[i]+=1
  elif x==0x1080:assert d0 is not None;out.append(d0)
  elif x in (0x5449,0x544a):q[(x&7)-1]+=2
  elif x in (0x43e9,0x45ea):q[(x&7)-1]+=signed(w(p));p+=2
  elif x==0x5848:pass
  elif x==0x4bed:
   assert w(p)==h;p+=2
   if prefix:assert b[p:p+6]==bytes.fromhex('266f00084ed3');p+=6
   else:
    for _ in range((80-h)//2):assert b[p:p+4]==bytes.fromhex("109d5848");p+=4
    assert w(p)==0x4e75;p+=2
   break
  else:raise ValueError(hex(p-2),hex(x),h)
 assert len(out)==h and all(0<=x<32 for x in out[:h//2]) and all(32<=x<64 for x in out[h//2:]) and q==[0,0],(h,q,out)
 assert prefix or h in (76,78,80), h
 rows.append(out)
 print(h,hex(a),hex(p),hashlib.sha256(b[a:p]).hexdigest())
text='/* Generated offline from July BZT normal-mode callback instruction spans.\n * Each byte identifies A1[0..31] or A2[0..31] via index 32..63.\n * No ROM instruction fetch or decoder in the production path. */\nstatic const uint8_t bzt_normal_rows[41][80]={\n'
text+='\n'.join(' {'+(','.join(map(str,r)) or '0')+'},' for r in rows)+'\n};\n'
Path(sys.argv[2]).write_text(text)
