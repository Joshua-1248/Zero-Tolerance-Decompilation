#!/usr/bin/env python3
"""R164 whole-ROM code-entry discovery for the m68k2c reconstruction.

R158 built the original-game closure from tables, actor descriptors and
observed play; R160 then found a valid callback ($0117C4) it had missed.
This tool removes that class of gap.  It treats every 32-bit big-endian value
in the ROM that points at an even address as a candidate code pointer, and
keeps a candidate only if recursive descent from it (fast Capstone decode)
reaches nothing but valid 68000 instructions and terminates (RTS/RTE/JMP/BRA
into validated code) without running into data.  Accepted candidates join
the configured entries; unused ones only cost compile time.

usage: ZT_ROM=rom discover.py base_cfg.json > out_cfg.json
"""
import json, os, sys
import capstone
from capstone import m68k as M

ROM = os.environ['ZT_ROM']
rom = open(ROM, 'rb').read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_000)
md.detail = True
_cache = {}
BAD_MN = {'illegal', 'trap', 'trapv', 'stop', 'reset', 'chk', 'tas', 'abcd', 'sbcd', 'nbcd',
          'movep', 'rtr', 'link.l', 'bkpt', 'linea', 'linef'}

def dec(a):
    if a in _cache: return _cache[a]
    r = None
    if 0 <= a < len(rom) - 1 and a % 2 == 0:
        for i in md.disasm(rom[a:a + 12], a, 1):
            r = (i.size, i.mnemonic, i.op_str, i)
    _cache[a] = r
    return r

def branch_target(ins):
    for op in ins.operands:
        if op.type == M.M68K_OP_BR_DISP:
            return ins.address + 2 + op.br_disp.disp
        if op.type == M.M68K_OP_MEM and op.address_mode in (M.M68K_AM_ABSOLUTE_DATA_LONG, M.M68K_AM_ABSOLUTE_DATA_SHORT):
            return op.imm & 0xFFFFFF
        if op.type == M.M68K_OP_MEM and op.address_mode == M.M68K_AM_PCI_DISP:
            return ins.address + 2 + op.mem.disp
    return None

def valid_func(entry, limit=6000):
    """Recursive descent of one function body (calls are not followed)."""
    seen = set(); work = [entry]; n = 0
    while work:
        a = work.pop()
        while a not in seen:
            if not (0x200 <= a < len(rom)) or a % 2: return False
            d = dec(a)
            if d is None: return False
            size, mn, ops, ins = d
            base = mn.split('.')[0]
            if base in BAD_MN or mn.startswith('.'): return False
            seen.add(a); n += 1
            if n > limit: return False
            if base in ('rts', 'rte'): break
            if base in ('jmp', 'bra'):
                t = branch_target(ins)
                if t is not None: work.append(t)
                break
            if base.startswith('b') and base not in ('btst', 'bset', 'bclr', 'bchg', 'bsr') or base.startswith('db'):
                t = branch_target(ins)
                if t is not None: work.append(t)
            a += size
    return True

def main():
    cfg = json.load(open(sys.argv[1]))
    have = set(int(x, 16) for x in cfg['entries'])
    lo_code, hi_code = 0x200, len(rom)
    cands = set()
    for off in range(0, len(rom) - 3, 2):
        v = int.from_bytes(rom[off:off + 4], 'big')
        if lo_code <= v < hi_code and v % 2 == 0 and v not in have:
            cands.add(v)
    ok = sorted(v for v in cands if valid_func(v))
    sys.stderr.write('candidates %d, valid code entries %d (already had %d)\n' % (len(cands), len(ok), len(have)))
    cfg['entries'] = sorted(set(cfg['entries']) | {'%X' % v for v in ok})
    json.dump(cfg, sys.stdout, indent=1)

if __name__ == '__main__':
    main()
