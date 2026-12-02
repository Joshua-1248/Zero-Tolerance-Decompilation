#!/usr/bin/env python3
"""Compare the R359 and R360 retail traversal probe logs."""
from pathlib import Path
import re
import sys
from collections import Counter

root = Path(sys.argv[1])
metrics = ('valid', 'wall', 'unowned', 'clip', 'matched', 'bad', 'unknown', 'covered', 'changed', 'edge')
totals = [Counter(), Counter()]
poses = Counter()
for slot in range(48):
    def read(v):
        return (root / f'{v}-{slot:02x}.log').read_text().splitlines()
    old, new, clang = read('baseline_gcc'), read('traversal_gcc'), read('traversal_clang')
    assert new == clang, (slot, 'compiler divergence')
    def rows(lines):
        return [dict(re.findall(r'(\w+)=([\w-]+)', line), where=line.split()[2]) for line in lines if line.startswith('slot=')]
    a, b = rows(old), rows(new)
    assert len(a) == len(b), slot
    for x, y in zip(a, b):
        assert all(x[k] == y[k] for k in ('slot', 'class', 'where', 'x', 'y', 'angle', 'raster')), (slot, x, y)
        assert y['bad'] == y['unknown'] == '0', (slot, y)
        assert int(y['matched']) <= int(y['wall']), (slot, y)
        for k in ('valid', 'wall', 'covered'):
            assert int(y[k]) >= int(x[k]), (slot, k, x, y)
        for counter, row in zip(totals, (x, y)):
            counter.update({k: int(row[k]) for k in metrics})
        poses[slot//16, y['where']] += 1
assert sum(poses.values()) == 432, poses
print('All 48 slots; 432 unchanged raster hashes; GCC/Clang logs identical.')
for (world, where), n in sorted(poses.items()):
    print(f'world={world} {where}: {n} poses')
for k in metrics:
    print(f'{k}: R359={totals[0][k]} R360={totals[1][k]} delta={totals[1][k]-totals[0][k]}')
assert totals[1]['wall'] > totals[0]['wall'] and totals[1]['clip'] > 0
