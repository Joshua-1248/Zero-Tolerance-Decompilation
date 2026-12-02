#!/usr/bin/env python3
"""Zero Tolerance native-C recovery triage. No emulator or ROM bytes required.

Produces a deterministic, auditable status ledger for the original title/menu
callbacks rather than rebuilding one callback just to discover the next one.
Run: python3 scripts/recovery_pipeline.py [--asm-dir R91/asm] [--run-tests]
"""
import argparse
import hashlib
import json
import re
import subprocess
from pathlib import Path

EXPECTED_SHA = '02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
CALL = re.compile(r'\bCALL\(\s*0x([0-9A-Fa-f]+)u?\s*\)')
CASE = re.compile(r'\bcase\s+0x([0-9A-Fa-f]+)u?\s*:')
ORIGINAL_TARGET = re.compile(r'\b(?:loc_|L)([0-9A-Fa-f]{5,6})\b')
ASM_LOC = re.compile(r'^\s*(?:loc_|L)([0-9A-Fa-f]{5,6}):')
ASM_ADDRESS = re.compile(r';\s*([0-9A-Fa-f]{6}):')
ASM_CALL = re.compile(r'^\s*(?:jsr|bsr(?:s|w|l|\.s|\.w|\.l)?|jbsr)\s+(.+?)(?:\s*;|$)',re.I)


def sha_file(path):
    h=hashlib.sha256()
    with path.open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''): h.update(b)
    return h.hexdigest()


def source_callbacks(path):
    result={}
    for lineno,line in enumerate(path.read_text().splitlines(),1):
        for match in CALL.finditer(line):
            pc=int(match.group(1),16)
            result.setdefault(pc,[]).append(lineno)
    return result


def asm_index(asm_dir):
    found={}
    direct_calls=[]
    if not asm_dir or not asm_dir.is_dir(): return found,direct_calls
    for f in sorted(asm_dir.glob('*.asm')):
        here=None
        for line_no,line in enumerate(f.read_text(errors='replace').splitlines(),1):
            m=ASM_LOC.match(line)
            if m:
                here=int(m.group(1),16)
                if here not in found: found[here]={'file':f.name,'line':line_no}
            d=ASM_ADDRESS.search(line)
            src=int(d.group(1),16) if d else here
            c=ASM_CALL.match(line)
            if c and src is not None:
                # The original disassembly records relative and direct target labels.
                t=ORIGINAL_TARGET.search(c.group(1))
                if t:
                    direct_calls.append({'from':src,'to':int(t.group(1),16),'asm':f.name,'line':line_no})
    return found,direct_calls


def verify_original_c(working,reference):
    originals=list(sorted((working/'src/original_c').glob('*.[ch]')))
    info={'source_count':len(originals),'available_reference':bool(reference and reference.is_dir())}
    if not reference or not reference.is_dir(): return info
    reference_c=reference/'c'
    if not reference_c.is_dir(): reference_c=reference/'original_c'
    if not reference_c.is_dir(): reference_c=reference/'src/original_c'
    missing=[]; changed=[];matched=[]
    for p in originals:
        rp=reference_c/p.name
        if not rp.exists(): missing.append(p.name)
        elif sha_file(p)==sha_file(rp): matched.append(p.name)
        else: changed.append(p.name)
    info.update(matched=len(matched),missing=missing,modified=changed)
    return info


def scan(working,asm_dir,reference_dir):
    original=working/'src/original_c'/'startup_menu_r44.c'
    bridge=working/'src'/'native_original_startup.c'
    assert original.is_file() and bridge.is_file(), 'run from an extracted R139 native source directory'
    callbacks=source_callbacks(original)
    implemented={int(v,16) for v in CASE.findall(bridge.read_text())}
    full_text=original.read_text()
    startup_part=full_text.split('int zt44_startup_menu(',1)[1]
    startup_calls=[int(v,16) for v in CALL.findall(startup_part)]
    first_missing=next((pc for pc in startup_calls if pc not in implemented),None)
    labels,edges=asm_index(asm_dir)
    ledger=[]
    for pc,lines in sorted(callbacks.items(),key=lambda x:x[1][0]):
        ref=labels.get(pc)
        ledger.append({'address':f'0x{pc:06X}', 'first_source_line':lines[0],
                       'source_calls':len(lines),
                       'native_bridge':('implemented_subroutine' if pc in implemented else 'UNIMPLEMENTED'),
                       'assembly_listing':ref or None})
    missing=[r for r in ledger if r['native_bridge']=='UNIMPLEMENTED']
    # Rank the startup path by occurrence, not by ROM address.
    status={
        'project':'Zero Tolerance (Genesis) native-C reverse engineering',
        'revision':'R141 recovery accelerator',
        'scope':'original R44 title/menu startup; not a playable frontend',
        'recovered_menu_c_file':str(original.relative_to(working)),
        'total_unique_original_callback_targets':len(ledger),
        'native_bridge_implemented_unique_targets':len(ledger)-len(missing),
        'unimplemented_unique_targets':len(missing),
        'first_unimplemented_static_startup_call':(f'0x{first_missing:06X}' if first_missing is not None else None),
        'calls':ledger,
        'asm_index':{'asm_files':len(list(asm_dir.glob('*.asm'))) if asm_dir and asm_dir.is_dir() else 0,
                     'labeled_addresses':len(labels),'direct_call_edges':len(edges)},
        'original_file_integrity':verify_original_c(working,reference_dir),
        'verification':{'native_ROM_free_tests':'NOT RUN by this scan',
                        'retail_ROM_differential':"NOT RUN without user-supplied original ROM"},
        'notes':['Listing labels prove disassembly candidates, NOT runtime execution.',
                 'Unimplemented callbacks are not automatically safe to stub.',
                 'A function represented in recovered C may still lack VDP/host integration.',
                 'Genesis emulator and Ghidra are analysis/test tools ONLY; final runtime stays native C.']}
    return status


def render_markdown(status):
    lines=['# Zero Tolerance native-C recovery accelerator',
           '', 'Scope: original Genesis title/menu. **Not a playable build.**', '',
           f"Recovered original C callbacks: **{status['total_unique_original_callback_targets']} unique**.",
           f"Native startup bridge cases: **{status['native_bridge_implemented_unique_targets']}**.",
           f"Unimplemented: **{status['unimplemented_unique_targets']}**.",
           '', '| Original 68000 address | Native bridge | R91 source listing | Original C line |',
           '|---|---|---|---|']
    for r in status['calls']:
        loc=r['assembly_listing']
        label=f"{loc['file']}:{loc['line']}" if loc else 'not in supplied index'
        lines.append(f"| {r['address']} | {r['native_bridge']} | {label} | {r['first_source_line']} |")
    lines+=['','## Automated procedure',
            '', '1. Trace original menu dependency targets together, not one at a time.',
            '2. Recover and verify bounded original 68000 behavior in native C.',
            '3. Use frame stepping and VDP snapshots in a reference debugger for real presentation state.',
            '4. Compare the native C state and rendered frames to original cartridge execution.',
            '5. Merge only verified source-backed functionality into the native engine.',
            '', f"The first outstanding original startup callback is `{status['first_unimplemented_static_startup_call']}`.",
            'The original ROM is *not* copied into the report or release archive.',
            '']
    return '\n'.join(lines)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path(__file__).resolve().parent.parent)
    parser.add_argument('--asm-dir',type=Path,help='Optional extracted R91 asm folder for source locations')
    parser.add_argument('--reference',type=Path,help='Optional original R91 reconstructed source root for integrity audit')
    parser.add_argument('--report-dir',type=Path,help='Output directory (default reports/)')
    parser.add_argument('--rom',type=Path,help='OPTIONAL private original ROM for hash verification only; never copied')
    parser.add_argument('--run-tests',action='store_true',help='Run GCC/Clang native ROM-independent tests')
    args=parser.parse_args()
    working=args.root.resolve()
    asm=args.asm_dir.resolve() if args.asm_dir else None
    reference=args.reference.resolve() if args.reference else None
    output=(args.report_dir or working/'reports').resolve()
    output.mkdir(parents=True,exist_ok=True)
    status=scan(working,asm,reference)
    if args.rom:
        p=args.rom.resolve()
        digest=sha_file(p)
        good=p.stat().st_size==2097152 and digest==EXPECTED_SHA
        status['verification']['private_ROM']={'valid':good,'size':p.stat().st_size,'sha256':digest}
        if not good: print('WARNING: supplied original ROM is not the required exact 2 MiB retail build')
    if args.run_tests:
        proc=subprocess.run(['make','-j4','all','test-native-raster'],cwd=working,
                            stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
        (output/'R141_TEST_LOG.txt').write_text(proc.stdout)
        status['verification']['native_ROM_free_tests']=('PASS' if proc.returncode==0 else 'FAIL')
        status['verification']['test_log']='R141_TEST_LOG.txt'
    (output/'R141_CALLBACK_LEDGER.json').write_text(json.dumps(status,indent=2)+'\n')
    (output/'R141_MENU_DEPENDENCY_REPORT.md').write_text(render_markdown(status))
    print(f"Original menu callbacks: {status['total_unique_original_callback_targets']} unique, "
          f"{status['native_bridge_implemented_unique_targets']} in startup bridge; "
          f"{status['unimplemented_unique_targets']} pending")
    print(f"Next original startup blocker: {status['first_unimplemented_static_startup_call']}")
    print('Reports:',output)
    if args.run_tests: print('GCC/Clang ROM-free tests:',status['verification']['native_ROM_free_tests'])
    if args.run_tests and status['verification']['native_ROM_free_tests']!='PASS': return 1
    return 0

if __name__=='__main__': raise SystemExit(main())
