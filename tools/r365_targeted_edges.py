#!/usr/bin/env python3
"""Merge only completed paired R365 fixtures into R364's observed census."""
import collections,json,pathlib,re,sys
root=pathlib.Path(__file__).resolve().parents[1]
logs=pathlib.Path(sys.argv[1]); source=pathlib.Path(sys.argv[2]).read_text()
old_data=json.loads((root/'verification/r364/observed_edges.json').read_text())
inv=json.loads((root/'verification/r361/indirect_sites.json').read_text())
sites={int(x['pc'],16) for x in inv['sites']}
body=source.split('static void module_dispatch(ZTCpu *c, uint32_t tgt, uint32_t site) {',1)[1].split('\n}',1)[0]
targets={int(x,16) for x in re.findall(r'case 0x([0-9A-F]+)U:',body)}
old=collections.Counter({(int(e['site'],16),int(e['target'],16)):e['count_per_compiler'] for e in old_data['edges']}); new=collections.Counter(); detail=[]
for label in ['combat','traversal-00','traversal-02','traversal-15','traversal-20','traversal-22']:
    counts=[]; outputs=[]
    for cc in ('gcc','clang'):
        p=logs/f'{cc}-{label}'; assert p.with_suffix('.exit').read_text().strip()=='0',p
        out=p.with_suffix('.log').read_text(); outputs.append(out); count=collections.Counter()
        for line in p.with_suffix('.edges').read_text().splitlines():
            m=re.fullmatch(r'EDGE ([0-9A-F]{6}) ([0-9A-F]{6}) (\d+)',line)
            assert m,line
            a,b,n=int(m[1],16),int(m[2],16),int(m[3]); assert a in sites and b in targets and n>0,line
            count[a,b]+=n
        assert count,p; counts.append(count)
    assert counts[0]==counts[1] and outputs[0]==outputs[1],label
    output=outputs[0]
    if label=='combat':
        assert 'mode=0 sequences=16 replay_heads=128' in output and 'mode=1 sequences=76 replay_heads=608' in output
        assert 'quantity_changes=58 removals=1 scroll_changes=35' in output
        metrics={'replay_sequences':92,'replay_heads':736}
    else:
        assert output.count('LIVE slot=')==2
        poses=[l for l in output.splitlines() if l.startswith('slot=')];assert poses and all(' bad=0 ' in l for l in poses)
        metrics={'scratch_poses':len(poses),'live_poses':2}
    new.update(counts[0]);detail.append({'case':label,'transfers':sum(counts[0].values()),'unique_edges':len(counts[0]),**metrics})
combined=old+new; obs={a for a,b in combined}; oldsites={a for a,b in old}
print(json.dumps({'scope':'R362–R365 cumulative census; R365 adds deterministic combat replay with controlled inventory fixture and five traversal maps with controlled camera poses. Failed slot 10 prerequisite excluded. No exhaustive gameplay or all-target proof.','cases':detail,'transfers_per_compiler':sum(new.values()),'new_sites':[f'{a:06X}' for a in sorted(obs-oldsites)],'new_edges':len(combined.keys()-old.keys()),'unique_observed_sites':len(obs),'unique_observed_edges':len(combined),'cumulative_transfers_per_compiler':sum(combined.values()),'unobserved_sites':[f'{a:06X}' for a in sorted(sites-obs)],'edges':[{'site':f'{a:06X}','target':f'{b:06X}','count_per_compiler':n} for (a,b),n in sorted(combined.items())]},indent=2))
