#!/usr/bin/env python3
"""Guard the BZT source location without creating a separate engine."""
from pathlib import Path
import json, re
root=Path(__file__).resolve().parents[2]
assert not (root/'beyond_zero_tolerance'/'source').exists(), 'obsolete BZT source tree exists'
files=sorted(p.relative_to(root).as_posix() for p in (root/'src/bzt').glob('*') if p.suffix in ('.c','.h'))
assert files, 'missing BZT source'
for directory in ('src','new','original_c','inventory_re12','beyond_zero_tolerance'):
    for p in (root/directory).rglob('bzt_*'):
        if p.suffix in ('.c','.h','.inc'):
            assert p.is_relative_to(root/'src/bzt'), f'BZT source outside src/bzt: {p}'
make=(root/'Makefile').read_text()
for variable, suffix in [('R505_CAMPAIGN_SRC','.c'),('R505_CAMPAIGN_HDR','.h')]:
    line=re.search(rf'^{variable}\s*=.*$',make,re.M).group()
    actual=set(re.findall(r'src/bzt/[^\s]+',line))
    expected={p for p in files if p.endswith(suffix)}
    assert actual==expected,(variable,sorted(expected-actual),sorted(actual-expected))
old='beyond_zero_tolerance/'+'source'
for directory in ('src','new','tests','tools','scripts','verification'):
    for p in (root/directory).rglob('*'):
        if p.is_file() and p.suffix in ('.c','.h','.inc','.py','.sh'):
            assert old not in p.read_text(errors='replace'), f'obsolete build/test path: {p}'
assert old not in make
print(json.dumps({'status':'pass','bzt_c_files':sum(p.endswith('.c') for p in files),'bzt_headers':sum(p.endswith('.h') for p in files),'old_source_directory':False,'files':files,'scope':'Named BZT source and executable/test paths; semantic duplication still requires code review.'},indent=2))
