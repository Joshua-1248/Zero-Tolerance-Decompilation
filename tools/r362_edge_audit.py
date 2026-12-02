#!/usr/bin/env python3
"""Validate and summarize observed (not all possible) guest indirect destinations."""
import collections,json,re,sys
from pathlib import Path
inventory=json.loads(Path(sys.argv[1]).read_text()); source=Path(sys.argv[2]).read_text(); logs=Path(sys.argv[3]); sites={int(x['pc'],16):x['kind'] for x in inventory['sites']}
# These switch cases are generated from verified static entry points; the
# trace confirms observed target membership, not that all entries are reachable.
body=source.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]
targets={int(x,16) for x in re.findall(r'case 0x([0-9A-F]+)U:',body)}
results={}; combined=collections.Counter()
for scenario in ('soak','lifecycle'):
 counters=[]
 for cc in ('gcc','clang'):
  edges=collections.Counter()
  for line in (logs/f'{scenario}-{cc}.edges').read_text().splitlines():
   m=re.fullmatch(r'EDGE ([0-9A-F]{6}) ([0-9A-F]{6}) (\d+)',line)
   if not m:continue
   a,b,n=int(m[1],16),int(m[2],16),int(m[3]);assert a in sites and b in targets and n>0,(scenario,cc,line)
   edges[a,b]+=n
  assert edges
  counters.append(edges)
  results[f'{scenario}-{cc}']={'distinct_sites':len({a for a,b in edges}), 'distinct_edges':len(edges),'transfers':sum(edges.values())}
 assert counters[0]==counters[1],scenario
 combined.update(counters[0])
obs={a for a,b in combined}
report={'scope':'Observed original live worker edges in title/roster/gameplay/lifecycle tests only; both compiler traces exactly equal in each scenario. No synthetic reserve fixture included.','scenarios':results,'unique_observed_sites':len(obs),'unique_observed_edges':len(combined),'total_sites':len(sites),'observed_by_kind':dict(collections.Counter(sites[a] for a in obs)),'unobserved_sites':[f'{a:06X}' for a in sorted(sites.keys()-obs)],'edges':[{'site':f'{a:06X}','target':f'{b:06X}','count_per_compiler':n} for (a,b),n in sorted(combined.items())]}
print(json.dumps(report,indent=2))
