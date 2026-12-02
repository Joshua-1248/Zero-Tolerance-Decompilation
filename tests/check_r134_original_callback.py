#!/usr/bin/env python3
"""Verify the exact 80-copy callback instruction sequence in recovered R91 ASM.

Usage: python3 tests/check_r134_original_callback.py /path/to/ZeroTolerance_RE_R91/asm
No cartridge ROM is read or bundled.  This is a provenance/structure audit,
not execution of original 68000 code or an original-ROM differential test.
"""
import re
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} /path/to/R91/asm", file=sys.stderr)
        return 2
    asm = Path(sys.argv[1])
    decoded = {}
    for name in ("renderer_unrolled_byte_prefix_r65_decoded.asm",
                 "palette_byte_expand_r63_decoded.asm"):
        content = (asm / name).read_text(encoding="utf-8")
        found = re.findall(r"^\s*(moveb %a5@\+,%a0@|addqw #4,%a0|rts) ; "
                           r"([0-9A-Fa-f]{6}): ([0-9A-Fa-f]{4})\s*$",
                           content, re.MULTILINE)
        for mnemonic, addr, instruction in found:
            address = int(addr, 16)
            if 0x4766 <= address <= 0x48A6:
                if address in decoded:
                    print(f"FAIL duplicate original address {address:06X}", file=sys.stderr)
                    return 1
                decoded[address] = (mnemonic, instruction.upper())
    expected = {}
    for row in range(80):
        address = 0x4766 + row * 4
        expected[address] = ("moveb %a5@+,%a0@", "109D")
        expected[address + 2] = ("addqw #4,%a0", "5848")
    expected[0x48A6] = ("rts", "4E75")
    if decoded != expected:
        for address in sorted(set(decoded) | set(expected)):
            if decoded.get(address) != expected.get(address):
                print(f"FAIL {address:06X}: {decoded.get(address)} expected {expected.get(address)}",
                      file=sys.stderr)
                return 1
    print("PASS R134 recovered original $4766-$48A6: 160 instructions + RTS, 80 source-forward copies")
    return 0


if __name__ == "__main__":
    sys.exit(main())
