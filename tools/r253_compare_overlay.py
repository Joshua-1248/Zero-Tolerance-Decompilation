#!/usr/bin/env python3
"""Compare R253 against the exact R252 source in its previous release ZIP."""
from pathlib import Path
import subprocess as sp
import os
import sys
import tempfile
import zipfile

root = Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='zt_r253_') as d:
    work = Path(d)
    with zipfile.ZipFile(sys.argv[1]) as archive:
        names = [n for n in archive.namelist() if n.endswith('/src/native_window3d_r176.c')]
        assert len(names) == 1
        prefix = names[0].rsplit('/src/', 1)[0]
        assert 'R252' in archive.read(prefix + '/src/main.c').decode()
        assert archive.read(prefix + '/src/native_present_r158.h') == (root/'src/native_present_r158.h').read_bytes()
        (work/'reference.c').write_bytes(archive.read(names[0]))
    for cc in ('gcc', 'clang'):
        if os.environ.get('ZT_CC') and cc != os.environ['ZT_CC']:
            continue
        print(cc, flush=True)
        flags = ['-O2', '-g', '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-Isrc', '-Isrc/original_c', '-ffunction-sections', '-fdata-sections']
        if os.environ.get('ZT_SANITIZE') == '1':
            flags += ['-O1', '-fsanitize=address,undefined', '-fno-omit-frame-pointer']
        obj = work/'reference.o'
        sp.run([cc, *flags, '-c', str(work/'reference.c'), '-o', str(obj)], cwd=root, check=True)
        symbols = sp.check_output(['nm', '-g', '--defined-only', str(obj)], text=True)
        (work/'symbols').write_text(''.join(f'{line.split()[2]} r252_ref_{line.split()[2]}\n' for line in symbols.splitlines() if len(line.split()) == 3))
        sp.run(['objcopy', '--redefine-syms=' + str(work/'symbols'), str(obj)], check=True)
        exe = work/'test'
        sp.run([cc, *flags, '-DR252_REFERENCE', 'tests/test_r253_actor_coordinates.c', 'src/native_window3d_r176.c', str(obj), '-Wl,--gc-sections', '-lm', '-o', str(exe)], cwd=root, check=True)
        sp.run([str(exe)], check=True)
