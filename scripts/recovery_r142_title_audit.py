#!/usr/bin/env python3
"""Audit the authentic $29DA five-slot menu callbacks and remaining borders.

Original R43 menu graphics and R44 level/status selection are DISTINCT flows.
No cartridge bytes, emulators or executable fixtures are required.
"""
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CB = re.compile(r'\bCB\(0x([0-9A-Fa-f]+)u?\)')
CASE = re.compile(r'\bcase\s+0x([0-9A-Fa-f]+)u?\s*:')


def audit():
    src = ROOT / 'src/original_c/menu_graphics_r43.c'
    host = ROOT / 'src/native_original_startup.c'
    bridge = {int(x, 16) for x in CASE.findall(host.read_text())}
    sites = []
    for no, line in enumerate(src.read_text().splitlines(), 1):
        for m in CB.finditer(line):
            addr = int(m.group(1), 16)
            sites.append({'pc': f'0x{addr:06X}', 'source_line': no,
                          'bridge_present': addr in bridge})
    unique = len({s['pc'] for s in sites})
    implemented = len({s['pc'] for s in sites if s['bridge_present']})
    missing = [s for s in sites if not s['bridge_present']]
    result = {
        'revision': 'R142',
        'source': 'src/original_c/menu_graphics_r43.c',
        'entry': '0x0029DA',
        'related_input_routine': '0x0C6362',
        'distinct_from': 'src/original_c/startup_menu_r44.c at 0x002CEC (level/status selection)',
        'unique_callback_targets': unique,
        'implemented_unique_targets': implemented,
        'missing_unique_targets': unique - implemented,
        'total_callback_occurrences': len(sites),
        'first_unimplemented_callback': missing[0]['pc'] if missing else None,
        'callbacks': sites,
        'critical_blockers': [
            '0x001D46 dispatches to further original 68000 menu-selection/graphics state handlers',
            'Original VDP tile/plane/sprite compositor and native screen presentation unfinished',
            '0x0C6362 original menu input transitions and Z80/YM2612/PSG timing unfinished',
            'Gameplay scheduler, AI, firing, and damage unfinished'],
        'limitations': [
            'A native callback entry only verifies an isolated bridge, not full program parity.',
            'Startup uses recovered $BF2 register staging; prior cartridge boot steps are incomplete.',
            'No emulator/static recompiler used as runtime. Cartridge not embedded.'],
    }
    return result


def main():
    report = audit()
    dest = ROOT / 'reports'
    dest.mkdir(exist_ok=True)
    (dest / 'R142_REAL_TITLE_CALLBACKS.json').write_text(json.dumps(report, indent=2) + '\n')
    lines = ['# R142 — authentic five-slot title/menu dependency audit', '',
             f"Recovered entry: `{report['entry']}`; input controller `{report['related_input_routine']}`.",
             'Distinct from R44 `$002CEC`, which is a level/status selection screen.', '',
             f"Unique targets: {report['unique_callback_targets']}; bridged: {report['implemented_unique_targets']}; outstanding: {report['missing_unique_targets']}.",
             f"Actual next startup boundary: **`{report['first_unimplemented_callback']}`**.", '',
             '| Occurrence | Original PC | Native bridge | Source line |',
             '|---:|---|---|---:|']
    for i, s in enumerate(report['callbacks'], 1):
        lines.append(f"| {i} | `{s['pc']}` | {'Present' if s['bridge_present'] else 'Missing'} | {s['source_line']} |")
    lines += ['', '## Important gaps', ''] + [f'- {s}' for s in report['critical_blockers']]
    lines += ['', '**Original cartridge remains required at runtime.** This report contains no cartridge data.', '']
    (dest / 'R142_REAL_TITLE_CALLBACKS.md').write_text('\n'.join(lines))
    print(f"R142 real-title audit: {report['implemented_unique_targets']}/{report['unique_callback_targets']} unique callbacks bridged; next {report['first_unimplemented_callback']}")


if __name__ == '__main__':
    main()
