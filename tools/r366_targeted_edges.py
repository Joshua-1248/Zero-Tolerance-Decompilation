#!/usr/bin/env python3
"""Merge successful paired live fixtures; detached table fixture excluded."""
import collections,json,pathlib,re,sys,hashlib
root=pathlib.Path(__file__).resolve().parents[1]; logs=pathlib.Path(sys.argv[1]); src=pathlib.Path(sys.argv[2]).read_text(); rom=pathlib.Path(sys.argv[3]).read_bytes()
assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
old=json.loads((root/'verification/r365/observed_edges.json').read_text()); inv=json.loads((root/'verification/r361/indirect_sites.json').read_text()); sites={e['pc'] for e in inv['sites']}
body=src.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]; targets={f'{int(x,16):06X}' for x in re.findall(r'case 0x([0-9A-F]+)U:',body)}
o=collections.Counter({(e['site'],e['target']):e['count_per_compiler'] for e in old['edges']}); n=collections.Counter(); cases=[]
for label in ['password-match','password-mismatch']+['actors-'+x for x in ['00','02','15','20','22']]:
 a,b=[logs/f'{cc}-{label}' for cc in ['gcc','clang']]; assert a.with_suffix('.exit').read_text().strip()==b.with_suffix('.exit').read_text().strip()=='0'; out=a.with_suffix('.log').read_text(); assert out==b.with_suffix('.log').read_text(); assert a.with_suffix('.edges').read_bytes()==b.with_suffix('.edges').read_bytes()
 def read(p):
  r=collections.Counter()
  for line in p.with_suffix('.edges').read_text().splitlines():
   if line in ('Extended Inventory: companion restored before retail grants.','Extended Inventory: companion rejected; retail password remains available.'):continue
   m=re.fullmatch(r'EDGE ([0-9A-F]{6}) ([0-9A-F]{6}) (\d+)',line);assert m and m[1] in sites and m[2] in targets and int(m[3])>0,line;r[m[1],m[2]]+=int(m[3])
  return r
 c=read(a); assert c==read(b) and c;n.update(c);cases.append(dict(case=label,transfers=sum(c.values()),unique_edges=len(c)))
combined=o+n; observed={a for a,b in combined}; before={a for a,b in o};
print(json.dumps(dict(scope='Cumulative worker-observed R362–R366 fixtures, including controlled level selections; detached table tests excluded.',cases=cases,transfers_per_compiler=sum(n.values()),new_sites=sorted(observed-before),new_edges=len(combined.keys()-o.keys()),unique_observed_sites=len(observed),unique_observed_edges=len(combined),cumulative_transfers_per_compiler=sum(combined.values()),unobserved_sites=sorted(sites-observed),edges=[dict(site=a,target=b,count_per_compiler=k) for (a,b),k in sorted(combined.items())]),indent=2))
# Three contiguous pointer tables end at confirmed generated code entries.
# For the first two, valid table extent does not prove all runtime indices are bounded.
rows=[]
for site,base,count,end in [('0135EE',0x135fc,138,0x13824),('016B84',0x168da,138,0x16b02),('01C548',0x1c54c,27,0x1c5b8)]:
 assert base+count*4==end and f'{end:06X}' in targets
 vals=[f'{int.from_bytes(rom[base+i*4:base+i*4+4],"big"):06X}' for i in range(count)]; assert all(v in targets for v in vals)
 assert f'{int.from_bytes(rom[end:end+4],"big"):06X}' not in targets
 rows.append(dict(site=site,base=f'{base:06X}',end_exclusive=f'{end:06X}',entries=count,distinct_targets=len(set(vals)),targets=sorted(set(vals)),runtime_bound_proven=site=='01C548'))
for cc in ['gcc','clang']:
 assert (logs/f'{cc}-table.exit').read_text().strip()=='0'
 assert (logs/f'{cc}-table.log').read_text().endswith('PASS 138 synthetic dispatch lookups; stopped before executing target bodies\n')
assert (logs/'gcc-table.log').read_bytes()==(logs/'clang-table.log').read_bytes()
(logs/'rom_tables.json').write_text(json.dumps(dict(scope='ROM-backed candidate edges, separate from runtime census; detached synthetic $016B74 tests stop before target body. No claim of complete runtime bounds or behavior.',tables=rows,entries=sum(r['entries'] for r in rows),distinct_site_target_pairs=sum(r['distinct_targets'] for r in rows)),indent=2)+'\n')
