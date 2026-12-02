#!/usr/bin/env python3
"""Static audit of generated explicit tail-flow edges, not guest call/return proof."""
import re, sys, json
from collections import defaultdict
from pathlib import Path
edges=defaultdict(set); name=None
for line in Path(sys.argv[1]).read_text().splitlines():
    m=re.match(r'static void (f_[0-9A-F]+|r354_loop_body)\(ZTCpu \*c\) \{',line)
    if m: name=m[1]; edges[name]
    elif line=="}": name=None
    if name:
        for target in re.findall(r'(f_[0-9A-F]+)\(c\); return; /\* flow continues',line):
            edges[name].add(target); edges[target]
# Iterative Kosaraju, avoiding recursion limits for deep graphs.
seen=set(); order=[]
for root in sorted(edges):
    if root in seen: continue
    todo=[(root,False)]
    while todo:
        v,finish=todo.pop()
        if finish: order.append(v); continue
        if v in seen: continue
        seen.add(v); todo.append((v,True));todo.extend((w,False) for w in sorted(edges[v]))
rev=defaultdict(set)
for v,neighbors in edges.items():
    for w in neighbors: rev[w].add(v)
seen=set(); groups=[]
for root in reversed(order):
    if root in seen: continue
    todo=[root]; group=[]
    while todo:
        v=todo.pop()
        if v in seen: continue
        seen.add(v);group.append(v);todo.extend(rev[v])
    if len(group)>1 or root in edges[root]:groups.append(sorted(group))
print(json.dumps({'nodes':len(edges),'explicit_tail_edges':sum(map(len,edges.values())), 'candidate_cycles':sorted(groups), 'limit':'Static explicit generated tail-flow only; not proof of unbounded or reachable runtime recursion.'},indent=2))
