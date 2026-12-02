import re,sys
from pathlib import Path
sys.path.insert(0,'tools')
from r359_tail_groups import GROUPS,PAT
old,new=[Path(x).read_text() for x in sys.argv[1:]]
bodies={m[1]:m[2] for m in PAT.finditer(old)}
for label,addresses,expected in reversed(GROUPS):
    names=['f_'+a for a in addresses.split()]; fn='r359_'+label
    start=new.index(f'static void {fn}(ZTCpu *c, unsigned entry) {{')
    end=new.index(f'\nstatic void {names[0]}(ZTCpu *c) {{ {fn}',start)
    parts=re.split(r'^E_(f_[0-9A-F]+):\n',new[start:end],flags=re.M)
    assert parts[1::2]==names; count=0
    for i in range(1,len(parts),2):
        n,b=parts[i:i+2]
        if i==len(parts)-2: assert b.endswith('}'); b=b[:-1]
        b=re.sub(r'\b'+n+r'_([LT]_[0-9A-F]+)\b',r'\1',b)
        b,k=re.subn(r'goto E_(f_([0-9A-F]+)); /\* R359: same guest tail transfer \*/',r'\1(c); return; /* flow continues into original entry \2 */',b);count+=k
        assert b==bodies[n],n
    assert count==expected
    new=new[:start]+new[end+1:]
    for n in names:
        wrapper=f'static void {n}(ZTCpu *c) {{ {fn}(c, 0x{n[2:]}U); }}'
        assert new.count(wrapper)==1
        new=new.replace(wrapper,f'static void {n}(ZTCpu *c) {{\n'+bodies[n]+'}')
assert old==new
print('PASS reversible transform: 64 bodies, 72 transfers, all other generated source identical')
