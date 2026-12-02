#!/usr/bin/env python3
"""Check shared source routing and re-validate prior ROM relocation candidates.
Candidate exact spans are not automatically safe callable routines."""
from pathlib import Path
import csv, hashlib, json, re, sys
root=Path(__file__).resolve().parents[2]
retail,bzt=map(lambda p:Path(p).read_bytes(),sys.argv[1:3])
assert hashlib.sha256(retail).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(bzt).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
shared=(root/'src/native_shared_leaves_r520.h').read_text()
impl=set(re.findall(r'^static inline void zt_shared_([0-9A-F]{6})\(ZTCpu \*c,uint32_t entry\) \{',shared,re.M))
assert len(impl)==37 and not re.search(r'\bf_[0-9A-F]{6}\(',shared)
expected_interior={'00BFF0','00C000','00C010','00C400','00C600'}
legacy=set()
for n in ('bzt_render_leaves.c','bzt_engine_leaves.c','bzt_backported.c'):
 s=(root/'src/bzt'/n).read_text()
 assert not re.search(r'\bstatic\s+void\s+leaf_',s) and not re.search(r'\bSTEP\(',s)
 legacy.update(re.findall(r'\bzt_shared_([0-9A-F]{6})\b',s))
assert len(legacy)==32 and legacy|expected_interior==impl
wrappers={}
for n in ('native_game_r158_gen.c','native_view_r158_gen.c'):
 s=(root/'src'/n).read_text(); fs=dict(re.findall(r'^static void f_([0-9A-F]{6})\(ZTCpu \*c\) \{\n(.*?)^\}',s,re.M|re.S))
 for a in impl&fs.keys():assert fs[a].strip()==f'zt_shared_{a}(c,0x{int(a,16):X}U);',(n,a)
 wrappers[n]=len(impl&fs.keys())
assert wrappers=={'native_game_r158_gen.c':37,'native_view_r158_gen.c':13}
s=(root/'src/bzt/bzt_native.c').read_text()
for call in ('zt_controller_decode_8f8(a,b)','zt_controller_probe_8f8(bus,out)','zt_step_seed_a5c(seed)'):assert call in s
# Check historic relocation evidence on current user-supplied ROM, including source closure duplicate records.
path=root/'beyond_zero_tolerance/research/m68k_relocation_candidates.tsv'
rows=list(csv.DictReader(path.open(),delimiter='\t')); verified=[]; canonical={}
for r in rows:
 if not re.fullmatch(r'[0-9A-F]{6}',r['prototype_3m']):continue
 a,b,n=int(r['retail_entry'],16),int(r['prototype_3m'],16),int(r['span_bytes']); span=retail[a:a+n]
 assert len(span)==n and hashlib.sha256(span).hexdigest()==r['retail_span_sha256'] and bzt[b:b+n]==span,(a,b,n)
 key=(a,b,n); q={**r,'r520_status':'shared_body' if r['retail_entry'] in legacy and r['scope']=='rts-ended-leaf-candidate' else 'candidate_only'}
 verified.append(q)
 if key not in canonical or r['scope']=='rts-ended-leaf-candidate':canonical[key]=q
leaf=[r for r in canonical.values() if r['scope']=='rts-ended-leaf-candidate']
with (root/'verification/r520/july_exact_span_audit.tsv').open('w') as f:
 w=csv.DictWriter(f,fieldnames=verified[0].keys(),delimiter='\t',lineterminator='\n');w.writeheader();w.writerows(canonical.values())
result={'common_routine_bodies':len(legacy),'shared_interior_entries':len(expected_interior),'retail_wrappers':wrappers,'legacy_bzt_routine_implementations_remaining':0,'july_exact_span_records':len(verified),'unique_address_length_spans':len(canonical),'rts_leaf_candidates':len(leaf),'candidate_only_leaf_spans':sum(r['r520_status']=='candidate_only' for r in leaf),'note':'Exact spans are historical address/length candidates, not proof of callable semantics or completed functions. Large BZT renderer and host/game runtime remain to consolidate.'}
(root/'verification/r520/shared_audit.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
