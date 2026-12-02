#!/usr/bin/env python3
"""Exercise native-port reload semantics with a private, temporary bad ROM.

The original commercial ROM is never shipped, overwritten or modified.
"""
import hashlib
import pathlib
import subprocess
import sys
import tempfile

EXPECTED = "02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb"

def main() -> int:
    if len(sys.argv) < 3:
        print("usage: run_lifecycle.py ORIGINAL_ROM TEST_EXECUTABLE ...", file=sys.stderr)
        return 2
    rom = pathlib.Path(sys.argv[1]).resolve()
    data = rom.read_bytes()
    if len(data) != 2097152 or hashlib.sha256(data).hexdigest() != EXPECTED:
        print("Original ROM does not match the expected retail version", file=sys.stderr)
        return 2
    with tempfile.TemporaryDirectory(prefix="zt_port_lifecycle_") as directory:
        invalid = pathlib.Path(directory) / "deliberately_invalid.bin"
        mutated = bytearray(data)
        mutated[123] ^= 1
        invalid.write_bytes(mutated)
        for executable in sys.argv[2:]:
            subprocess.run([str(pathlib.Path(executable).resolve()),
                            str(rom), str(invalid)], check=True)
    print("PASS native lifecycle tests; temporary bad ROM removed")
    return 0

if __name__ == "__main__":
    sys.exit(main())
