#!/usr/bin/env python3
"""Rebuild tools/m68k2c/game_r158.json: the entry points of the original play
routine closure, including every computed JSR/JMP target.

usage: ZT_ROM=/path/rom build_game_cfg.py [fuzz/ind.txt ...] > game_r158.json

Target sources (all from the ROM itself, plus optional reference-play logs):
  * ROM pointer tables used by computed JSR/JMP sites (scalers $4392..$4622,
    sprite columns $F142, tile property handlers $923A, $B51A, $113F4, $A30A,
    $E420, $11D0C, $12A98, $135FC, $1C54C, $CB390)
  * actor-type descriptors stored to $FF26F2 (think/draw/aux pointers)
  * immediate pointers stored into actor records at +14/+18/+22/+26
  * observed targets from tools/reference_harness 'inddump' logs
"""
import json, os, re, subprocess, sys

ROM = os.environ.get('ZT_ROM')
if not ROM:
    sys.exit('set ZT_ROM')
rom = open(ROM, 'rb').read()
L = lambda a: int.from_bytes(rom[a:a + 4], 'big')
dis = subprocess.run(['m68k-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'm68k:68000',
                      '--start-address=0x200', '--stop-address=0x40000', ROM],
                     capture_output=True, text=True).stdout.splitlines()
ent = set()
def add(v):
    if 0x200 <= v < 0x100000 and v % 2 == 0: ent.add(v)
# Originally unobserved Bridge 2 actor callback, reached during R159
# crouch/attack replay; verified retail ROM entry $0117C4.
add(0x117C4)
for path in sys.argv[1:]:
    for line in open(path):
        add(int(line.split()[1], 16))
descs = {int(m.group(1)) for l in dis for m in [re.search(r'movel #(\d+),%fp@\(-22798\)', l)] if m}
for d in descs:
    for off in range(0, 36, 4):
        v = L(d + off)
        if v < 0x60000: add(v)
for l in dis:
    m = re.search(r'movel #(\d+),%a[0-6]@\((14|18|22|26)\)', l)
    if m: add(int(m.group(1)))
def table(base, n):
    for i in range(n): add(L(base + 4 * i))
def table_auto(base, maxn):
    for i in range(maxn):
        v = L(base + 4 * i)
        if not (0x200 <= v < 0x100000 and v % 2 == 0): break
        add(v)
for a in range(0x4392, 0x4622, 4): add(L(a))
table(0xF142, 81); table_auto(0x923A, 256); table(0xB51A, 62); table(0x113F4, 40)
table(0xA30A, max(rom[0xA20A:0xA20A + 256])); table(0xE420, 0x83); table_auto(0x11D0C, 64)
table(0x12A98, 15); table_auto(0x135FC, 64); table(0x1C54C, 27); table_auto(0xCB390, 256)
cfg = {"prefix": "zt_r158_game",
       "entries": sorted({"102C", "1442", "AA2", "BAC", "B9A6"} | {"%X" % e for e in ent}),
       "public": ["102C", "1442", "AA2", "BAC", "B9A6"],
       "ranges": [["4766", "48A8"]],
       "indirect_jmp": {k: ["CCB6", "D5CE", "CA46"] for k in ("CAD6", "CB6A", "CC00", "CCB2")},
       "indirect_call": {}, "skip": {}, "return_at": ["1442"]}
json.dump(cfg, sys.stdout, indent=1)
