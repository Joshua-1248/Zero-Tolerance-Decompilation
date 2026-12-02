#!/usr/bin/env python3
"""Check the original call order and wait branches against privately supplied ROMs."""
import hashlib, pathlib, sys
retail,july=[pathlib.Path(p).read_bytes() for p in sys.argv[1:]]
for label,data,size,expected in [('retail',retail,2097152,'02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'),('July',july,3145728,'8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0')]:
    digest=hashlib.sha256(data).hexdigest(); assert len(data)==size and digest==expected,(label,digest); print(label,size,digest)
for start,hexbytes in [(0x1744,'4eb90000c08c4eb90000f2164eb90000f8384eb90000f8164eb90000aefa4eb90001498a'),(0xd520,'4a6e8002670e0c6e00408e9265064a6e800266fa'),(0xf282,'4a6e800266fa600000d0'),(0xc258,'362edec2d76e8e9e0c6e00808e9e6fd6'),(0xf520,'5b456100fd685a45610001862d4a803e4e75')]:
    expected=bytes.fromhex(hexbytes);assert july[start:start+len(expected)]==expected; print(f'PASS ${start:06X}..${start+len(expected)-1:06X}: {expected.hex()}')
