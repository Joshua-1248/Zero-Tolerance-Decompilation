#!/usr/bin/env python3
"""Audit explicit tail edges including all previously fused helpers. Not a full call graph."""
import json,re,sys
from pathlib import Path
from collections import defaultdict
src=Path(sys.argv[1]).read_text()
# Match single-line wrappers independently, so a wrapper cannot consume a later definition.
pat=re.compile(r'^static void (f_[0-9A-F]+|r35[4-9]_[a-zA-Z0-9_]+)\(ZTCpu \*c(?:, unsigned entry)?\) \{(?:\n(.*?)^}|([^\n]*?)\})',re.M|re.S)
edges=defaultdict(set); aliases={}; bodies={}
for m in pat.finditer(src):
 n=m[1]; b=m[2] if m[2] is not None else m[3];bodies[n]=b
 w=re.fullmatch(r'\s*(r35[6-9]_[a-zA-Z0-9_]+)\(c, 0x[0-9A-F]+U\);\s*',b)
 if w: aliases[n]=w[1]
# R354 is already a bounded continuation. Its remaining explicit entry call
# is conditional on no active loop and therefore excluded here.
aliases['f_001442']='r354_loop_body'
for n,b in bodies.items():
 v=aliases.get(n,n);edges[v]
 for t in re.findall(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues into original entry [0-9A-F]+ \*/',b):
  t=aliases.get(t,t);edges[v].add(t);edges[t]
seen=set();order=[]
for root in sorted(edges):
 if root in seen:continue
 todo=[(root,False)]
 while todo:
  v,finish=todo.pop()
  if finish:order.append(v);continue
  if v in seen:continue
  seen.add(v);todo.append((v,True));todo.extend((w,False) for w in sorted(edges[v]))
rev=defaultdict(set)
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
print(json.dumps(dict(parsed_definitions=len(bodies),aliases=len(aliases),nodes=len(edges),explicit_tail_edges=sum(map(len,edges.values())),candidate_cycles=sorted(groups),limit='Explicit annotated tail transfers only; genuine calls, dynamic dispatch, and unannotated control flow are not covered.'),indent=2))
