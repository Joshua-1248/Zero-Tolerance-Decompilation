#!/usr/bin/env python3
"""ROM-free end-to-end CLI regression for native retail-ROM selection."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

if len(sys.argv) != 2:
    sys.exit("Usage: test_rom_cli.py /path/to/build/zt_pc[_clang]")
exe = Path(sys.argv[1]).resolve(strict=True)
with tempfile.TemporaryDirectory(prefix="zt_re6_rom_cli_") as root_str:
    root = Path(root_str)
    bin_dir = root / "game_dir"
    cwd_dir = root / "elsewhere"
    bin_dir.mkdir()
    cwd_dir.mkdir()
    launched = bin_dir / exe.name
    shutil.copy2(exe, launched)
    fake = bin_dir / "wrong_retail_data.bin"
    fake.write_bytes(b"wrong" * (2097152 // 5) + b"!?" )
    assert fake.stat().st_size == 2097152

    def run(*args):
        return subprocess.run([str(launched), *args], cwd=cwd_dir,
                              text=True, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, check=False)

    # No --rom: find in binary's folder; reject wrong SHA-256, not just extension.
    p = run()
    assert p.returncode == 4 and "No matching 1994 retail ROM" in p.stderr, p
    assert "Required SHA-256" in p.stderr

    # Explicit path must take precedence; the supplied wrong ROM gets hashed.
    p = run("--rom", str(fake))
    assert p.returncode == 4 and "ROM SHA-256 mismatch" in p.stderr, p
    assert "No matching 1994 retail ROM" not in p.stderr

    # Invalid options still behave like the old CLI (usage error, exit 2).
    p = run("--world", "4")
    assert p.returncode == 2 and "Usage:" in p.stderr, p

    # R136 interactive harness must still require the verified retail ROM.
    p = run("--play")
    assert p.returncode == 4 and "No matching 1994 retail ROM" in p.stderr, p

    # Make the exe directory empty: still report missing ROM, not cwd-dependent.
    fake.unlink()
    p = run()
    assert p.returncode == 4 and "No matching 1994 retail ROM" in p.stderr, p

print(f"PASS {exe.name}: five ROM-free executable CLI scenarios")
