#!/usr/bin/env python3
"""Merge completed mixed-input cases, verifying both compiler traces and states."""
import collections,json,pathlib,re,sys
root=pathlib.Path(__file__).resolve().parents[1]; logs=pathlib.Path(sys.argv[1]); source=pathlib.Path(sys.argv[2]).read_text()
inv=json.loads((root/'verification/r361/indirect_sites.json').read_text()); sites={int(x['pc'],16):x['kind'] for x in inv['sites']}
body=source.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]
targets={int(x,16) for x in re.findall(r'case 0x([0-9A-F]+)U:',body)}
prior=json.loads((root/'verification/r363/observed_edges.json').read_text()); old=collections.Counter({(int(e['site'],16),int(e['target'],16)):e['count_per_compiler'] for e in prior['edges']}); new=collections.Counter(); minima={}; cases=[]; failed=[]; missing=[]
for slot in range(48):
 for mode in range(2):
  label=f'{slot:02x}-{mode}'; paths=[logs/f'{cc}-{label}' for cc in ('gcc','clang')]
  if not all(p.with_suffix('.exit').exists() for p in paths):missing.append(label);continue
  rc=[p.with_suffix('.exit').read_text().strip() for p in paths]
  if rc!=['0','0']:failed.append({'case':label,'exit_codes':rc});continue
  counts=[]; states=[]
  for cc,p in zip(('gcc','clang'),paths):
   state=p.with_suffix('.log').read_text().strip(); assert state.startswith('PASS ') and '\n' not in state,state
   state,free=state.rsplit(' min_free=',1);states.append(state);free=int(free);assert free>128*1024;minima[cc]=min(minima.get(cc,free),free)
   assert f'slot={slot:02x} expanded={mode} vblanks=1200 ' in state
   assert f'inventory_frames={1200 if mode else 0} ' in state
   edges=collections.Counter()
   for line in p.with_suffix('.edges').read_text().splitlines():
    m=re.fullmatch(r'EDGE ([0-9A-F]{6}) ([0-9A-F]{6}) (\d+)',line)
    if not m:continue
    a,b,n=int(m[1],16),int(m[2],16),int(m[3]);assert a in sites and b in targets and n>0,(p,line);edges[a,b]+=n
   assert edges,p;counts.append(edges)
  assert counts[0]==counts[1],(label,'edge divergence');assert states[0]==states[1],(label,'state divergence');new.update(counts[0]);cases.append({'case':label,'state':states[0],'transfers':sum(counts[0].values()),'unique_edges':len(counts[0])})
combined=old+new;obs={a for a,b in combined}; oldsites={a for a,b in old}
print(json.dumps({'scope':'R362-R363 historical census plus R364 mixed-input fixtures. Controlled roster selector only; 1200 VBlanks of ordinary pad inputs thereafter. No complete campaign or all-target proof.', 'cases':len(cases),'missing':missing,'failed':failed,'vblanks_per_compiler':1200*len(cases),'transfers_per_compiler':sum(new.values()),'minimum_free_bytes':minima,'new_sites':[f'{a:06X}' for a in sorted(obs-oldsites)],'new_edges':len(combined.keys()-old.keys()),'unique_observed_sites':len(obs),'unique_observed_edges':len(combined),'cumulative_transfers_per_compiler':sum(combined.values()),'unobserved_sites':[f'{a:06X}' for a in sorted(sites.keys()-obs)],'cases_detail':cases,'edges':[{'site':f'{a:06X}','target':f'{b:06X}','count_per_compiler':n} for (a,b),n in sorted(combined.items())]},indent=2))
