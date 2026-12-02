#!/usr/bin/env python3
"""Offline BZT relocation audit. No ROM bytes are emitted; only offsets, sizes and hashes.
Spans are candidate matches, not proof of callers, RAM semantics or ROM-data references.
Run from any directory, providing the three original ROM paths.
"""
import argparse, collections, csv, hashlib, json, re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
P=argparse.ArgumentParser(); P.add_argument('retail',type=Path); P.add_argument('prototype',type=Path); P.add_argument('june',type=Path); P.add_argument('--out',type=Path,default=Path(__file__).parent); args=P.parse_args()
roms=[p.read_bytes() for p in (args.retail,args.prototype,args.june)]
expected=[(2097152,'02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'),(3145728,'8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'),(2097152,'1e7edd0cd1273e15eeb7054cd95c3413f1ff4b5db2472343c390d433328eb762')]
for b,(n,h) in zip(roms,expected):
    if len(b)!=n or hashlib.sha256(b).hexdigest()!=h: P.error('ROM does not match expected fingerprint')
zt,*bzt=roms
out=args.out;out.mkdir(parents=True,exist_ok=True)
# Look for complete byte spans at any even address. An ambiguity remains an ambiguity.
def match(rom,s):
    pos=rom.find(s); found=[]
    while pos!=-1:
        if not pos&1: found.append(pos)
        if len(found)>1:return 'ambiguous'
        pos=rom.find(s,pos+1)
    return f'{found[0]:06X}' if found else 'not-found'
rows=[]
for name in ('native_game_r158_gen.c','native_view_r158_gen.c'):
    src=(ROOT/'src'/name).read_text()
    for m in re.finditer(r'^static void f_([0-9A-F]+)\(ZTCpu \*c\) \{\n(.*?)^\}',src,re.S|re.M):
        entry=int(m[1],16);body=m[2]
        steps=sorted(set(int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U,',body)))
        if not steps: rows.append([name,f'{entry:06X}',0,'no-steps','not-audited','not-audited','']);continue
        a,b=steps[0],steps[-1]+2
        kind='instruction-span-only'
        if a==entry and zt[b-2:b]==b'\x4e\x75' and not re.search(r'\bf_[0-9A-F]+\(|module_dispatch|%pc|zt_r|FAULT|return; /\*|PUSH|POP',body):kind='rts-ended-leaf-candidate'
        if a!=entry or b-a<8 or b-a>65536 or b>len(zt):
            rows.append([name,f'{entry:06X}',max(0,b-a),'span-not-eligible','not-audited','not-audited','']);continue
        sig=zt[a:b]; locs=[match(r,sig) for r in bzt]
        rows.append([name,f'{entry:06X}',b-a,kind,*locs,hashlib.sha256(sig).hexdigest()])
with (out/'m68k_relocation_candidates.tsv').open('w') as f:
    w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(['retail_module','retail_entry','span_bytes','scope','prototype_3m','june_23','retail_span_sha256']);w.writerows(rows)
summary={'indexed_entries':len(rows),'scope_counts':dict(collections.Counter(r[3] for r in rows))}
for i,label in ((4,'prototype_3m'),(5,'june_23')):
    summary[label]=dict(collections.Counter('unique' if re.fullmatch('[0-9A-F]{6}',r[i]) else r[i] for r in rows))
summary['unique_in_both']=sum(all(re.fullmatch('[0-9A-F]{6}',r[i]) for i in (4,5)) for r in rows)
summary['leaf_candidates_unique_in_both']=sum(r[3]=='rts-ended-leaf-candidate' and all(re.fullmatch('[0-9A-F]{6}',r[i]) for i in (4,5)) for r in rows)
# Specific complete, manually scoped comparisons.
spans=[('reset common prefix',0x200,0x690,0x200,0x200),('controller probe',0x8f8,0x976,0x8f8,0x8f8),('RNG update',0xa5c,0xa86,0xa46,0xa46),('VDP data table A',0x2272,0x2298,0x2154,0x2122),('VDP data table B',0x2298,0x22be,0x217a,0x2148),('Z80 sound driver',0x58f78,0x5a804,0x2a470,0x5eb68),('Z80 initialization stub',0x2c4,0x2ea,0x2c4,0x2c4)]
with (out/'verified_spans.tsv').open('w') as f:
    w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(['description','retail','bytes','prototype_3m','june_23','sha256']);
    for name,a,b,x,y in spans:
        s=zt[a:b];assert s==bzt[0][x:x+len(s)]==bzt[1][y:y+len(s)]
        w.writerow([name,f'{a:06X}',len(s),f'{x:06X}',f'{y:06X}',hashlib.sha256(s).hexdigest()])
summary['verified_specific_spans']=len(spans)
(out/'comparison_summary.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary,indent=2))
