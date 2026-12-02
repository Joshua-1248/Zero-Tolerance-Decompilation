"""Offline verification only: compare every projection word to retail ROM,
then extract the retained instruction-by-instruction retail C reference.
The ten displacements are relocated by changing reference A6, not code.
"""
from pathlib import Path
import sys, hashlib
retail=Path(sys.argv[1]).read_bytes(); beyond=Path(sys.argv[2]).read_bytes()
assert hashlib.sha256(beyond).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
assert hashlib.sha256(retail).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
expected={0xca4e,0xca52,0xcace,0xcad4,0xcb64,0xcb68,0xcbfa,0xcbfe,0xccac,0xccb0}
differences=set()
for a in range(0xca4c,0xccb6,2):
    x=int.from_bytes(retail[a:a+2],'big'); y=int.from_bytes(beyond[a+0x82e:a+0x830],'big')
    if x!=y:
        assert a in expected and y-x==0x2a
        differences.add(a)
assert differences==expected
assert beyond[0xd276:0xd27a]==bytes.fromhex('4bfa026c')
Path(sys.argv[3]).write_text(Path('tests/r519_retail_projection_reference.c').read_text())
print('PASS 618 original instruction bytes, ten +0x2a displacement relocations; independent pre-R520 retail reference')
