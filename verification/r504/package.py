import pathlib, sys, zipfile, zlib, copy, hashlib
base=pathlib.Path(sys.argv[1]); out=pathlib.Path(sys.argv[2]); root='ZeroTolerance_RE17_R504/'
with zipfile.ZipFile(base) as old:
    originals={x.filename.split('/',1)[1]:x for x in old.infolist() if not x.is_dir()}
    files=set(originals)
    for pat in ('R504_STATUS.md','START_HERE_R504.md','tests/test_r504_*','new/multiplayer/zt_mp_dm_prompt.inc','verification/r504/*'):
        files.update(str(p) for p in pathlib.Path('.').glob(pat) if p.is_file() and p.name!='package-integrity.txt')
    assert all(pathlib.Path(p).is_file() for p in files)
    changed=[p for p in sorted(originals) if zlib.crc32(pathlib.Path(p).read_bytes())!=originals[p].CRC or pathlib.Path(p).stat().st_size!=originals[p].file_size]
    assert not any(p.startswith('original_c/') or ('_gen.' in p and p.startswith('src/')) for p in changed)
    for p in ('zt_pc','zt_pc_clang'):assert p in changed
    report=pathlib.Path('verification/r504/package-integrity.txt');files.add(str(report))
    report.write_text(f'Baseline entries: {len(originals)}\nMissing entries: 0\nNew entries: {len(files)-len(originals)}\nChanged entries (all intended):\n'+'\n'.join(changed)+'\nAll other baseline files CRC-identical, including protected original/generated source.\n'+pathlib.Path('verification/r504/executable-sha256.txt').read_text())
    with zipfile.ZipFile(out,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=5) as z:
        for p in sorted(files):
            if p in originals:
                info=copy.copy(originals[p]);info.filename=root+p;info.compress_type=zipfile.ZIP_DEFLATED
                z.writestr(info,pathlib.Path(p).read_bytes(),compresslevel=5)
            else:z.write(p,root+p)
    with zipfile.ZipFile(out) as z:
        assert z.testzip() is None
        assert len(z.infolist())==len(files)
        romhash='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
        assert not any(hashlib.sha256(z.read(x)).hexdigest()==romhash for x in z.infolist() if x.file_size==2097152)
        assert all(hashlib.sha256(z.read(root+p)).digest()==hashlib.sha256(pathlib.Path(p).read_bytes()).digest() for p in ('zt_pc','zt_pc_clang'))
        print('Archive entries:',len(z.infolist()),'New:',len(files)-len(originals),'bytes:',out.stat().st_size,'CRC test passed; executable hashes verified; retail ROM absent')
