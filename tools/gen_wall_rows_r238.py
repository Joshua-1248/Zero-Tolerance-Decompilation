#!/usr/bin/env python3
"""Derive original scaler source addressing from unchanged translated instructions."""
import pathlib,re
root=pathlib.Path(__file__).resolve().parents[1]
s=(root/'src/native_view_r158_gen.c').read_text()
d={}
for p in (r'/\* (?:00)?([0-9A-F]{4}): (.*?) \*/',r'L_00([0-9A-F]{4}): /\* (.*?) \*/'):
    for a,b in re.findall(p,s):d[int(a,16)]=b
base,end=0x48a8,0x7e9e
out=bytearray((end-base)//2+1)
last_load=None
for a,b in sorted(d.items()):
    if not base<=a<=end:continue
    m=re.fullmatch(r'moveb %a([12])@(?:\((\d+)\)|(\+))?,%(d0|a0@)',b)
    if m and m[4]=='d0':last_load=(int(m[1]),int(m[2] or 0),bool(m[3]));continue
    if not (b.startswith('moveb ') and b.endswith(',%a0@') and not b.startswith('moveb %a5')):continue
    if m:reg,disp,post=int(m[1]),int(m[2] or 0),False;check=False
    else:
        assert b in ('moveb %d0,%a0@','moveb %a3@(0,%d0:w),%a0@'),(hex(a),b)
        assert last_load is not None
        reg,disp,post=last_load;check=True
    delta=disp-int(post)
    assert -1<=delta<=31
    out[(a-base)//2]=1+(reg-1)*34+delta+1+(128 if check else 0)
assert sum(x!=0 for x in out)==2146
(root/'src/native_wall_rows_r238.inc').write_text('/* R238: source address descriptor, generated from original scaler code. */\n'+''.join('    '+','.join(str(x) for x in out[i:i+24])+',\n' for i in range(0,len(out),24)))
