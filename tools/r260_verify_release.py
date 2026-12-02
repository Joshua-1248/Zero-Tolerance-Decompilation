#!/usr/bin/env python3
"""Verify original-source identity and retained CPU object hashes against R259."""
import hashlib
from pathlib import Path
import re
import sys
import tempfile
import zipfile
import subprocess
from r235_verify_release import originals, symbols, check_subset

root = Path(__file__).resolve().parent.parent
sha = lambda b: hashlib.sha256(b).hexdigest()
parent, historical = map(Path, sys.argv[1:3])
paths = originals(root)
assert len(paths) == 62
with tempfile.TemporaryDirectory() as d, zipfile.ZipFile(parent) as p, zipfile.ZipFile(historical) as h:
    pp = p.namelist()[0].split('/')[0] + '/'
    hp = h.namelist()[0].split('/')[0] + '/'
    old_names = [n[len(pp):] for n in p.namelist() if not n.endswith('/')]
    assert all((root / n).is_file() for n in old_names)
    print(f'PASS all {len(old_names)} parent files retained')
    for path in paths:
        current = (root/path).read_bytes()
        assert current == p.read(pp+path.as_posix()) == h.read(hp+path.as_posix()), path
        print(f'{sha(current)}  {path}')
    print('PASS 62 recovered/generated original files byte-identical to R259 and R230')
    old_log = p.read(pp+'R259_PROVENANCE_LOG.txt').decode()
    for cc,exe in [('gcc','zt_pc'),('clang','zt_pc_clang')]:
        target = root/'build'/exe
        old = Path(d)/exe
        old.write_bytes(p.read(pp+exe))
        assert symbols(target) == symbols(old), f'{cc}: original routine symbols or sizes differ'
        print(f'PASS {cc}: {len(symbols(target))} distinct original routine names and all sizes identical to R259')
        for module in ('native_game_r208_adapted','native_view_r158_gen','native_z80_r164_gen'):
            obj=root/'build'/f'{cc}_{module}.o'
            digest=sha(obj.read_bytes())
            pattern=rf'PASS {obj.name}: exact R258 SHA256 ([0-9a-f]{{64}})'
            assert digest == re.search(pattern,old_log).group(1), obj
            count=check_subset(obj,target,'zt_z80_' if 'z80' in module else 'f_')
            print(f'PASS {obj.name}: exact R259 SHA256 {digest}; {count} emitted routine symbols retained')
        version=subprocess.check_output([str(target),'--version'],text=True).strip()
        assert version.endswith('R260'),version
        print(f'{exe}: {target.stat().st_size} bytes, previous {old.stat().st_size}, SHA256 {sha(target.read_bytes())}; {version}')
print('PASS R260 source and original CPU object provenance')
