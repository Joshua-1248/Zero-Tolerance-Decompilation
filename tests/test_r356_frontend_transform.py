#!/usr/bin/env python3
"""Verify fusion by reversing only the host control-flow edits."""
import re,sys,hashlib
from pathlib import Path
old,new=map(lambda x:Path(x).read_text(),sys.argv[1:])
pat=re.compile(r'^static void (f_[0-9A-F]+)\(ZTCpu \*c\) \{\n(.*?)^}',re.M|re.S)
start=new.index('static void r356_frontend(ZTCpu *c, unsigned entry) {')
end=new.index('\nstatic void f_000976(ZTCpu *c) { r356_frontend',start)
block=new[start:end]
parts=re.split(r'^E_(f_[0-9A-F]+):\n',block,flags=re.M)
assert len(parts)==47
bodies={m[1]:m[2] for m in pat.finditer(old)}
count=0
for i in range(1,len(parts),2):
    n,b=parts[i:i+2]
    if i==len(parts)-2:
        assert b.endswith('}'); b=b[:-1]
    b=re.sub(r'\b'+n+r'_([LT]_[0-9A-F]+)\b',r'\1',b)
    def restore(m):
        global count
        count+=1
        return f'{m[1]}(c); return; /* flow continues into original entry {m[1][2:]} */'
    b=re.sub(r'goto E_(f_[0-9A-F]+); /\* R356: same guest tail transfer \*/',restore,b)
    assert b==bodies[n],n
restored=new[:start]+new[end+1:]
for n in parts[1::2]:
    wrapper=f'static void {n}(ZTCpu *c) {{ r356_frontend(c, 0x{n[2:]}U); }}'
    assert restored.count(wrapper)==1
    restored=restored.replace(wrapper,f'static void {n}(ZTCpu *c) {{\n'+bodies[n]+'}')
assert restored==old
assert count==32
print('PASS reversible transform: 23 bodies, 32 internal tail edges, all other source identical')
print('baseline SHA256='+hashlib.sha256(old.encode()).hexdigest())
