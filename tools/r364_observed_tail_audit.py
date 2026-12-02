#!/usr/bin/env python3
"""Conservative function graph of annotated tail transfers + observed computed JMPs.
Also records owner/caller evidence for the still-unseen sites. Does not establish
path feasibility, JSR recursion safety, or completeness of runtime destinations.
"""
import collections,json,re,sys
from pathlib import Path
src=Path(sys.argv[1]).read_text(); census=json.loads(Path(sys.argv[2]).read_text()); inv=json.loads(Path(sys.argv[3]).read_text())
pat=re.compile(r'^static void (f_[0-9A-F]+|r35[4-9]_[a-zA-Z0-9_]+)\(ZTCpu \*c(?:, unsigned entry)?\) \{(?:\n(.*?)^}|([^\n]*?)\})',re.M|re.S)
bodies={m[1]:m[2] if m[2] is not None else m[3] for m in pat.finditer(src)}
aliases={n:m[1] for n,b in bodies.items() if (m:=re.fullmatch(r'\s*(r35[6-9]_[a-zA-Z0-9_]+)\(c, 0x[0-9A-F]+U\);\s*',b))};aliases['f_001442']='r354_loop_body'
assert len(bodies)==2554 and all(n in bodies for n in aliases.values())
resolve=lambda n:aliases.get(n,n)
explicit=collections.defaultdict(set); direct=collections.defaultdict(set); owners=collections.defaultdict(set); contexts=collections.defaultdict(list)
for n,b in bodies.items():
 v=resolve(n);explicit[v];direct[v]
 for t in re.findall(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues into original entry [0-9A-F]+ \*/',b):explicit[v].add(resolve(t))
 for t in re.findall(r'PUSH32\(c,0x[0-9A-F]+U\); (f_[0-9A-F]+)\(c\)',b):direct[v].add(resolve(t))
 lines=b.splitlines()
 for i,line in enumerate(lines):
  m=re.search(r'module_dispatch\(c,tgt,0x([0-9A-F]+)U\)',line)
  if m:
   site=int(m[1],16);owners[site].add(v)
   contexts[site].append({'body':n,'nearby_generated_source':'\n'.join(lines[max(0,i-10):i+2])})
site_kind={int(s['pc'],16):s['kind'] for s in inv['sites']}; assert set(owners)==set(site_kind)
dispatch=src.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]
targets={int(a,16):resolve(b) for a,b in re.findall(r'case 0x([0-9A-F]+)U: (f_[0-9A-F]+)\(c\); return;',dispatch)}
assert len(targets)>2000
observed=collections.defaultdict(set); observed_calls=collections.defaultdict(set)
for item in census['edges']:
 a,b=int(item['site'],16),int(item['target'],16)
 dest=targets[b]; graph=observed if site_kind[a]=='JMP' else observed_calls
 for n in owners[a]:graph[n].add(dest)
def merge(*graphs):
 out=collections.defaultdict(set)
 for g in graphs:
  for v,ns in g.items():
   out[v].update(ns)
   for w in ns:out[w]
 return out
def cycles(edges):
 seen=set(); order=[]
 for root in sorted(edges):
  if root in seen:continue
  todo=[(root,False)]
  while todo:
   v,end=todo.pop()
   if end:order.append(v);continue
   if v in seen:continue
   seen.add(v);todo.append((v,True));todo.extend((w,False) for w in sorted(edges[v]))
 rev=collections.defaultdict(set)
 for v,ns in edges.items():
  for w in ns:rev[w].add(v)
 seen=set();groups=[]
 for root in reversed(order):
  if root in seen:continue
  todo=[root];group=[]
  while todo:
   v=todo.pop()
   if v in seen:continue
   seen.add(v);group.append(v);todo.extend(rev[v])
  if len(group)>1 or root in edges[root]:groups.append(sorted(group))
 return sorted(groups,key=lambda x:(-len(x),x))
reports={}
for name,graph in [('explicit_tail',merge(explicit)),('explicit_and_observed_indirect_jmp',merge(explicit,observed)),('explicit_tail_and_direct_guest_calls',merge(explicit,direct)),('explicit_tail_and_direct_and_observed_indirect_calls',merge(explicit,direct,observed,observed_calls))]:
 groups=cycles(graph);reports[name]={'nodes':len(graph),'edges':sum(map(len,graph.values())),'cyclic_groups':len(groups),'largest_group':max(map(len,groups),default=0),'groups':groups}
ledger=[]
for site_hex in census['unobserved_sites']:
 site=int(site_hex,16); funcs=owners[site];callers={v for v,ns in direct.items() if funcs&ns};incoming={v for v,ns in explicit.items() if funcs&ns};ledger.append({'site':site_hex,'kind':site_kind[site],'owners':sorted(funcs),'direct_call_predecessors':sorted(callers),'explicit_tail_predecessors':sorted(incoming),'contexts':contexts[site]})
print(json.dumps({'scope':'Function-level overapproximation of annotated tail transfers and observed indirect destinations; includes duplicated instruction bodies conservatively. Direct call edges only match PUSH32 + direct generated function syntax. R354 loop wrapper contracted as in R359. Does not model returns, interrupts, host callbacks, internal gotos, or unobserved indirect targets. A cycle is a candidate, not proof of a leak.', 'parsed_bodies':len(bodies),'aliases':len(aliases),'reports':reports,'unobserved_ledger':ledger},indent=2))
