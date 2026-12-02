#!/usr/bin/env python3
"""RE5 smoke/regression: compile-native level loaders against exact original ROM."""
import hashlib
import pathlib
import subprocess
import sys
import tempfile

EXPECTED = "02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb"

def main():
    exe, rom = map(pathlib.Path, sys.argv[1:3])
    data = rom.read_bytes()
    assert len(data) == 2097152
    assert hashlib.sha256(data).hexdigest() == EXPECTED
    # Compare actual native-C reconstructed 32x32 maps against the corresponding
    # ORIGINAL ROM byte arrays, for EVERY level in all three world blocks.
    # The recovered copy routine moves 4096+2048+256 bytes before 16 maps.
    world_offsets = (0x15A10A, 0x160424, 0x16602C)
    for world, off in enumerate(world_offsets):
        for level in range(16):
            p = subprocess.run([str(exe.resolve()), "--rom", str(rom.resolve()),
                                "--world", str(world), "--level", str(level),
                                "--dump-grid"],
                               capture_output=True, text=True, check=True)
            assert "copied=22800 bytes" in p.stdout, p.stdout
            assert "Unsupported hardware reads=0 writes=0" in p.stdout, p.stdout
            assert "NOT playable" in p.stdout, p.stdout
            grid = [line.split() for line in p.stdout.splitlines() if len(line.split()) == 32]
            assert len(grid) == 32 and all(len(row) == 32 for row in grid)
            actual = bytes(int(tile, 16) for row in grid for tile in row)
            orig_start = off + 4096 + 2048 + 256 + level * 1024
            expected = data[orig_start : orig_start + 1024]
            assert actual == expected, (world, level, "native map differs from ROM")
            if world == 1 and level == 0:
                assert "cell=680, x=0x0880 y=0x1580, found=1" in p.stdout
    # CLI regression: leading zeroes are decimal, explicit hex stays valid,
    # and negative signs must not silently pass as level zero.
    for text, value in (("08", 8), ("09", 9), ("0x0f", 15), ("0X0A", 10)):
        p = subprocess.run([str(exe.resolve()), "--rom", str(rom.resolve()),
                            "--world", "01", "--level", text],
                           capture_output=True, text=True, check=True)
        assert f"world=1 level={value} " in p.stdout, (text, p.stdout)
    for text in ("-0", "+0", "0x", " 1", "16", "017"):
        bad_arg = subprocess.run([str(exe.resolve()), "--rom", str(rom.resolve()),
                                  "--level", text], capture_output=True, text=True)
        assert bad_arg.returncode == 2, (text, bad_arg.returncode)
    # Never write test artifacts beside the user's original ROM: that
    # directory may be read-only, shared, or already contain user data.
    with tempfile.TemporaryDirectory(prefix="zt_wrong_rom_") as scratch:
        mutated = pathlib.Path(scratch) / "mutated_test_rom.bin"
        modified = bytearray(data)
        modified[123] ^= 1
        mutated.write_bytes(modified)
        bad = subprocess.run([str(exe.resolve()), "--rom", str(mutated.resolve())],
                             capture_output=True, text=True)
        assert bad.returncode != 0
        assert "SHA-256 mismatch" in bad.stderr
    print("PASS", exe, "48/48 exact-ROM native map copies, rooftop spawn and wrong-ROM rejection")

if __name__ == "__main__":
    main()
