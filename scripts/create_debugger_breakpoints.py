#!/usr/bin/env python3
"""Generate passive breakpoint commands for the real 22 original ROM sites."""
import json
from pathlib import Path
root = Path(__file__).resolve().parents[1]
items = json.loads((root/'data/remaining_22_sites.json').read_text())['remaining_sites']
pcs = sorted({int(i['pc'], 16) for i in items})
assert len(pcs) == 22
(root/'data/blastem_22_breakpoints.txt').write_text(''.join(f'breakpoint 0x{pc:06X}\n' for pc in pcs))
(root/'data/mame_22_breakpoints.cmd').write_text(''.join(f'bpset {pc:06X}\n' for pc in pcs))
print('Generated 22 non-invasive breakpoint commands for both emulators.')
