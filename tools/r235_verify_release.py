#!/usr/bin/env python3
"""Verify original source inventory and object-to-executable view routine coverage.

The historical reference, if supplied, is the unpacked user R230 directory.
No source or binary modification; no inference of behavior from size alone.
"""
import argparse
from collections import Counter, defaultdict
import hashlib
from pathlib import Path
import subprocess
import re


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def originals(root):
    return sorted([p.relative_to(root) for p in (root/('src/original_c' if (root/'src/original_c').is_dir() else 'original_c')).rglob('*') if p.is_file()] +
                  [Path('src')/name for name in ('native_game_r158_gen.c', 'native_view_r158_gen.c', 'native_z80_r164_gen.c')])


def symbols(path, prefix='f_'):
    found = defaultdict(Counter)
    for line in subprocess.check_output(['nm', '-S', '--defined-only', str(path)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 4 and fields[2] in ('t', 'T') and fields[3].startswith(prefix):
            found[fields[3]][int(fields[1], 16)] += 1
    return found


def check_subset(obj, binary, prefix='f_'):
    expected, actual = symbols(obj, prefix), symbols(binary, prefix)
    assert expected, f'no original routines in {obj}'
    missing = {n: counts - actual.get(n, Counter()) for n, counts in expected.items() if counts - actual.get(n, Counter())}
    assert not missing, f'{obj} not represented in {binary}: {missing}'
    return sum(map(lambda c: sum(c.values()), expected.values()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--reference', type=Path)
    args = parser.parse_args()
    root, ref = args.root, args.reference
    inv = originals(root)
    assert len(inv) == 62, f'original source inventory changed: {len(inv)}'
    print(f'Original recovered/generated inventory: {len(inv)} files')
    if ref:
        assert inv == originals(ref), 'reference original inventory differs'
        for path in inv:
            assert digest(root/path) == digest(ref/path), f'original source differs: {path}'
        absent = [str(p.relative_to(ref)) for p in ref.rglob('*') if p.is_file() and not (root/p.relative_to(ref)).is_file()]
        assert not absent, f'reference files missing: {absent}'
        print(f'PASS all {len(inv)} original source files byte-identical; no reference archive file removed')
    for path in inv:
        print(f'{digest(root/path)}  {path}')
    print('View profile:')
    print((root/'build/.r235-view-profile').read_text(), end='')
    for compiler, exe in (('gcc', 'zt_pc'), ('clang', 'zt_pc_clang')):
        binary = root/'build'/exe
        o1 = root/'build'/f'{compiler}_native_view_r158_gen.o'
        o0 = root/'build'/f'r235_view_o0_{compiler}.o'
        count = check_subset(o1, binary)
        current = symbols(binary)
        print(f'PASS {compiler} -O1 view object: {count} original-address symbols represented in release executable')
        game = root/'build'/f'{compiler}_native_game_r208_adapted.o'
        z80 = root/'build'/f'{compiler}_native_z80_r164_gen.o'
        print(f'PASS {compiler} host-adapted original game object: {check_subset(game, binary)} original-address symbols represented in release executable; SHA256 {digest(game)}')
        print(f'PASS {compiler} generated Z80 object: {check_subset(z80, binary, "zt_z80_")} Z80 symbols represented in release executable; SHA256 {digest(z80)}')
        print(f'{exe}: {binary.stat().st_size} bytes, SHA256 {digest(binary)}, {len(current)} distinct original-address names')
        print(f'{o1.name}: {o1.stat().st_size} bytes SHA256 {digest(o1)}')
        print(f'{o0.name}: {o0.stat().st_size} bytes SHA256 {digest(o0)}')
        if ref:
            old = ref/exe
            old_symbols = symbols(old)
            assert current.keys() == old_symbols.keys(), f'{compiler}: distinct original-address routine names differ'
            reference_count = check_subset(o0, old)
            print(f'PASS {compiler} -O0 object: {reference_count} original-address symbol sizes exactly represented in R230 executable')
            print(f'PASS {compiler} distinct original routine names unchanged ({len(current)})')
            print(f'{exe} historical R230: {old.stat().st_size} bytes SHA256 {digest(old)}')
        version = subprocess.check_output([str(binary.resolve()), '--version'], text=True).strip()
        expected = re.search(r'puts\("Zero Tolerance RE #\d+ (R\d+)"\)', (root/'src/main.c').read_text())
        assert expected and expected.group(1) == version.split()[-1], version
        print(version)
    print('PASS R235 original-source and compiled view-object provenance audit')


if __name__ == '__main__':
    main()
