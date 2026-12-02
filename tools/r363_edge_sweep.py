#!/usr/bin/env python3
"""Compare R363 retail runs and merge observed indirect edges with R362 census."""
import collections, json, pathlib, re, sys
root=pathlib.Path(__file__).resolve().parents[1]
logs=pathlib.Path(sys.argv[1]); source=pathlib.Path(sys.argv[2]).read_text()
inv=json.loads((root/'verification/r361/indirect_sites.json').read_text())
sites={int(x['pc'],16):x['kind'] for x in inv['sites']}
body=source.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]
targets={int(x,16) for x in re.findall(r'case 0x([0-9A-F]+)U:',body)}
prior=json.loads((root/'verification/r362/observed_edges.json').read_text())
old=collections.Counter({(int(e['site'],16),int(e['target'],16)):e['count_per_compiler'] for e in prior['edges']})
assert all(a in sites and b in targets and n>0 for (a,b),n in old.items())
combined=old.copy(); suites={}; summaries={}
for name,labels in [('floor',[f'{i:02x}' for i in range(48)]),('intro',[str(i) for i in range(5)])]:
    counts=collections.Counter(); minima={}; results=[]
    for label in labels:
        counters=[]; states=[]
        for cc in ('gcc','clang'):
            prefix=logs/(f'{cc}-{label}' if name=='floor' else f'intro-{cc}-{label}')
            assert prefix.with_suffix('.exit').read_text().strip()=='0',prefix
            state=prefix.with_suffix('.log').read_text().strip()
            assert state.startswith('PASS ') and '\n' not in state,state
            status,free=state.rsplit(' min_free=',1);states.append(status)
            free=int(free); assert free>128*1024
            minima[cc]=min(minima.get(cc,free),free)
            edges=collections.Counter()
            for line in prefix.with_suffix('.edges').read_text().splitlines():
                m=re.fullmatch(r'EDGE ([0-9A-F]{6}) ([0-9A-F]{6}) (\d+)',line)
                if not m: continue
                a,b,n=int(m[1],16),int(m[2],16),int(m[3]);assert a in sites and b in targets and n>0,(prefix,line)
                edges[a,b]+=n
            assert edges,prefix
            counters.append(edges)
        assert counters[0]==counters[1],(name,label,'edge divergence')
        assert states[0]==states[1],(name,label,'state divergence')
        counts.update(counters[0]);results.append({'case':label,'state':states[0],'edges':len(counters[0]),'transfers':sum(counters[0].values())})
    summaries[name]={'cases':len(labels),'distinct_sites':len({a for a,b in counts}),'distinct_edges':len(counts),'transfers_per_compiler':sum(counts.values()),'minimum_free_bytes':minima,'new_sites_vs_r362':len({a for a,b in counts}-{a for a,b in old}),'new_edges_vs_r362':len(counts.keys()-old.keys()),'cases_detail':results}
    combined.update(counts);suites[name]=counts
obs={a for a,b in combined}; new=suites['floor']+suites['intro']
report={'scope':'R362 historical census plus R363 controlled 48-slot selection and five full-intro roster scenarios; ordinary pad inputs after selection. Both compilers exactly agree per scenario. No synthetic dispatch fixture included. Not a complete reachability proof.', 'suites':summaries, 'new_transfers_per_compiler':sum(new.values()), 'cumulative_transfers_per_compiler':sum(combined.values()),'unique_observed_sites':len(obs),'unique_observed_edges':len(combined),'new_sites_vs_r362':len(obs-{a for a,b in old}),'new_edges_vs_r362':len(combined.keys()-old.keys()),'total_sites':len(sites),'observed_by_kind':dict(collections.Counter(sites[a] for a in obs)),'unobserved_sites':[f'{a:06X}' for a in sorted(sites.keys()-obs)],'edges':[{'site':f'{a:06X}','target':f'{b:06X}','count_per_compiler':n} for (a,b),n in sorted(combined.items())]}
print(json.dumps(report,indent=2))
