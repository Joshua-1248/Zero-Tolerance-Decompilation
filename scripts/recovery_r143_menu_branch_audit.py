#!/usr/bin/env python3
"""Report source-backed direct callees of original $0C6520 menu graphics.

No executable code/ROM bytes are generated. Use the R91 reference assembly
for a repeatable dependency inventory and keep future unresolved externals
visible. Original disassembly is developer-supplied, not in the release.
"""
import argparse
import json
import re
from pathlib import Path

P = argparse.ArgumentParser()
P.add_argument('--asm', type=Path, required=True,
               help='Original R91 asm/jit_cluster_18_0c6520_r64_decoded.asm')
P.add_argument('--out', type=Path, default=Path('reports/R143_MENU_GRAPHICS_DEPENDENCIES.json'))
args = P.parse_args()
if not args.asm.is_file():
    P.error('Cannot read requested original 68000 assembly')
text = args.asm.read_text()
entries = []
for line in text.splitlines():
    m = re.search(r'; ([0-9A-Fa-f]{6}):', line)
    if not m:
        continue
    caller = int(m.group(1), 16)
    if not (0xC6520 <= caller <= 0xC6684):
        continue
    if not re.search(r'\bjsr\b|\bbsr\b', line, re.I):
        continue
    callee = re.search(r'\bloc_([0-9A-Fa-f]{6})\b', line)
    if not callee:
        callee = re.search(r'\b0x([0-9A-Fa-f]+)\b', line)
    entries.append(dict(caller=f'0x{caller:06X}',
                        callee=f'0x{int(callee.group(1),16):06X}' if callee else 'indirect',
                        instruction=line.split(';', 1)[0].strip()))
unique = sorted({e['callee'] for e in entries})
obj = dict(entrance='0x0C6520', analyzed_region='0x0C6520..0x0C6684',
           calls=len(entries), unique_direct_targets=unique, sites=entries,
           warning='Static direct calls only; indirect, runtime, and nested calls require separate traces.')
args.out.parent.mkdir(parents=True, exist_ok=True)
args.out.write_text(json.dumps(obj, indent=2)+'\n')
md=args.out.with_suffix('.md')
md.write_text('# R143 original menu graphics dependency sweep\n\n'
              'Current native startup blocker: `0x0C6520`. This is the original '
              'menu controller graphics asset builder, not a complete title loop.\n\n'
              +f'Analyzed original assembly range `0x0C6520..0x0C6684`, containing '
              +f'**{len(entries)}** direct subroutine call sites to '
              +f'**{len(unique)}** distinct targets.\n\n'
              +'| Callsite | Direct target |\n|---|---|\n'
              +''.join(f"| `{e['caller']}` | `{e['callee']}` |\n" for e in entries)
              +'\nThis is not complete reachability: nested helpers, RAM callbacks, and '
              'runtime-specific branches must be validated against original execution.\n')
print(f'R143 audit: {len(entries)} callsites; {len(unique)} unique targets; report {args.out}')
