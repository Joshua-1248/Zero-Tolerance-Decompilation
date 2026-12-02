from pathlib import Path
import hashlib,zipfile,zlib
root=Path.cwd()
base=Path('/mnt/data/ZeroTolerance_RE17_R500_COMPLETE_SOURCE_GCC_CLANG_NO_ROM.zip')
out=base.with_name('ZeroTolerance_RE17_R501_COMPLETE_SOURCE_GCC_CLANG_NO_ROM.zip')
expected={'README.md','new/multiplayer/zt_mp_boot.c','new/multiplayer/zt_mp_boot.h','new/multiplayer/zt_mp_mode.c','src/main.c','tests/test_r495_mp_region.c','tests/test_r498_roster_exhaustion.c','zt_pc','zt_pc_clang'}
romhash='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
with zipfile.ZipFile(base) as b:
    old={i.filename.split('/',1)[1]:i for i in b.infolist()}
    changes={p for p,i in old.items() if not i.is_dir() and ((root/p).stat().st_size!=i.file_size or zlib.crc32((root/p).read_bytes())!=i.CRC)}
    assert changes==expected, changes
    for p,i in old.items():
        if not i.is_dir() and (p.startswith("original_c/") or "generated" in p.lower()): assert b.read(i)==(root/p).read_bytes(),p
    log=root/'verification/r501/package-integrity.txt'
    log.write_text(f'Baseline entries: {len(old)}\nMissing entries: 0\nChanged entries (all intended):\n'+'\n'.join(sorted(changes))+'\nAll other baseline files CRC-identical, including original/generated source.\n'+''.join(f'{hashlib.sha256((root/p).read_bytes()).hexdigest()}  {p}\n' for p in ['zt_pc','zt_pc_clang']))
    add=['R501_STATUS.md','START_HERE_R501.md']+[str(p.relative_to(root)) for p in sorted((root/'tests').glob('test_r501_*.c'))]+[str(p.relative_to(root)) for p in sorted((root/'verification/r501').rglob('*')) if p.is_file()]
    with zipfile.ZipFile(out,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=5) as z:
        for p in sorted(set(old)|set(add)):
            z.write(root/p,'ZeroTolerance_RE17_R501/'+p)
with zipfile.ZipFile(out) as z:
    assert z.testzip() is None
    new={i.filename.split('/',1)[1]:i for i in z.infolist()}
    assert set(old)<=set(new)
    assert {p for p,i in old.items() if (i.CRC,i.file_size)!=(new[p].CRC,new[p].file_size)}==expected
    for p in ['zt_pc','zt_pc_clang']:
        assert new[p].external_attr>>16 & 0o111
        assert hashlib.sha256(z.read(new[p])).digest()==hashlib.sha256((root/p).read_bytes()).digest()
    for p,i in new.items():
        if i.file_size==2097152: assert hashlib.sha256(z.read(i)).hexdigest()!=romhash
    print(f'PASS: {len(new)} entries, {len(old)} retained, {len(new)-len(old)} added, {out.stat().st_size} bytes, ZIP CRC OK, executables exact and executable, full ROM absent')
