"""R164 Zilog Z80 decoder for the static Z80 -> C reconstruction tool.

decode(mem, addr) -> Insn(addr, size, text, kind, target, cond, tstates)
  kind: 'seq' | 'jp' | 'jpc' | 'jr' | 'jrc' | 'djnz' | 'call' | 'callc' | 'ret'
        | 'retc' | 'reti' | 'rst' | 'jpind' | 'halt'
  tstates: (taken, not_taken) for conditional flow, else (t, t).
Covers the documented Z80 set plus the undocumented forms games use
(IXH/IXL/IYH/IYL, SLL, DD/FD CB with register copy).  Timing from the
Zilog Z80 user manual."""
from collections import namedtuple

Insn = namedtuple('Insn', 'addr size text kind target cond t ops')
R8 = ['b', 'c', 'd', 'e', 'h', 'l', '(hl)', 'a']
R16 = ['bc', 'de', 'hl', 'sp']
R16AF = ['bc', 'de', 'hl', 'af']
CC = ['nz', 'z', 'nc', 'c', 'po', 'pe', 'p', 'm']
ALU = ['add a,', 'adc a,', 'sub ', 'sbc a,', 'and ', 'xor ', 'or ', 'cp ']
ROT = ['rlc', 'rrc', 'rl', 'rr', 'sla', 'sra', 'sll', 'srl']

def s8(v): return v - 256 if v >= 128 else v

def decode(mem, a):
    """mem: callable(addr)->byte."""
    b = lambda i: mem((a + i) & 0xFFFF)
    w = lambda i: b(i) | (b(i + 1) << 8)
    op = b(0)
    if op in (0xDD, 0xFD):
        return decode_index(mem, a, 'ix' if op == 0xDD else 'iy')
    if op == 0xCB:
        o = b(1); x, y, z = o >> 6, (o >> 3) & 7, o & 7
        r = R8[z]; t = 15 if z == 6 else 8
        if x == 0: txt = '%s %s' % (ROT[y], r); ops = ('rot', y, r)
        elif x == 1: txt = 'bit %d,%s' % (y, r); ops = ('bit', y, r); t = 12 if z == 6 else 8
        elif x == 2: txt = 'res %d,%s' % (y, r); ops = ('res', y, r)
        else: txt = 'set %d,%s' % (y, r); ops = ('set', y, r)
        return Insn(a, 2, txt, 'seq', None, None, (t, t), ops)
    if op == 0xED:
        return decode_ed(mem, a)
    x, y, z = op >> 6, (op >> 3) & 7, op & 7
    p, q = y >> 1, y & 1
    S = lambda size, txt, ops, t, kind='seq', tgt=None, cond=None: Insn(a, size, txt, kind, tgt, cond, t if isinstance(t, tuple) else (t, t), ops)
    if x == 0:
        if z == 0:
            if y == 0: return S(1, 'nop', ('nop',), 4)
            if y == 1: return S(1, "ex af,af'", ('exaf',), 4)
            d = s8(b(1)); tgt = (a + 2 + d) & 0xFFFF
            if y == 2: return S(2, 'djnz $%04X' % tgt, ('djnz',), (13, 8), 'djnz', tgt)
            if y == 3: return S(2, 'jr $%04X' % tgt, ('jr',), 12, 'jr', tgt)
            return S(2, 'jr %s,$%04X' % (CC[y - 4], tgt), ('jr',), (12, 7), 'jrc', tgt, CC[y - 4])
        if z == 1:
            if q == 0: return S(3, 'ld %s,$%04X' % (R16[p], w(1)), ('ld16i', R16[p], w(1)), 10)
            return S(1, 'add hl,%s' % R16[p], ('add16', 'hl', R16[p]), 11)
        if z == 2:
            if q == 0:
                if p == 0: return S(1, 'ld (bc),a', ('st8', 'bc', 'a'), 7)
                if p == 1: return S(1, 'ld (de),a', ('st8', 'de', 'a'), 7)
                if p == 2: return S(3, 'ld ($%04X),hl' % w(1), ('st16', w(1), 'hl'), 16)
                return S(3, 'ld ($%04X),a' % w(1), ('st8abs', w(1), 'a'), 13)
            if p == 0: return S(1, 'ld a,(bc)', ('ld8m', 'a', 'bc'), 7)
            if p == 1: return S(1, 'ld a,(de)', ('ld8m', 'a', 'de'), 7)
            if p == 2: return S(3, 'ld hl,($%04X)' % w(1), ('ld16m', 'hl', w(1)), 16)
            return S(3, 'ld a,($%04X)' % w(1), ('ld8abs', 'a', w(1)), 13)
        if z == 3:
            return S(1, '%s %s' % ('inc' if q == 0 else 'dec', R16[p]), ('incdec16', q, R16[p]), 6)
        if z in (4, 5):
            r = R8[y]
            return S(1, '%s %s' % ('inc' if z == 4 else 'dec', r), ('incdec8', z - 4, r), 11 if r == '(hl)' else 4)
        if z == 6:
            r = R8[y]
            return S(2, 'ld %s,$%02X' % (r, b(1)), ('ld8i', r, b(1)), 10 if r == '(hl)' else 7)
        return S(1, ['rlca', 'rrca', 'rla', 'rra', 'daa', 'cpl', 'scf', 'ccf'][y], ('misc', y), 4)
    if x == 1:
        if op == 0x76: return S(1, 'halt', ('halt',), 4, 'halt')
        rd, rs = R8[y], R8[z]
        return S(1, 'ld %s,%s' % (rd, rs), ('ld8', rd, rs), 7 if '(hl)' in (rd, rs) else 4)
    if x == 2:
        r = R8[z]
        return S(1, '%s%s' % (ALU[y], r), ('alu', y, r), 7 if r == '(hl)' else 4)
    # x == 3
    if z == 0: return S(1, 'ret %s' % CC[y], ('retc',), (11, 5), 'retc', None, CC[y])
    if z == 1:
        if q == 0: return S(1, 'pop %s' % R16AF[p], ('pop', R16AF[p]), 10)
        if p == 0: return S(1, 'ret', ('ret',), 10, 'ret')
        if p == 1: return S(1, 'exx', ('exx',), 4)
        if p == 2: return S(1, 'jp (hl)', ('jpind', 'hl'), 4, 'jpind')
        return S(1, 'ld sp,hl', ('ldsp', 'hl'), 6)
    if z == 2: return S(3, 'jp %s,$%04X' % (CC[y], w(1)), ('jpc',), 10, 'jpc', w(1), CC[y])
    if z == 3:
        if y == 0: return S(3, 'jp $%04X' % w(1), ('jp',), 10, 'jp', w(1))
        if y == 2: return S(2, 'out ($%02X),a' % b(1), ('outn', b(1)), 11)
        if y == 3: return S(2, 'in a,($%02X)' % b(1), ('inn', b(1)), 11)
        if y == 4: return S(1, 'ex (sp),hl', ('exsp', 'hl'), 19)
        if y == 5: return S(1, 'ex de,hl', ('exdehl',), 4)
        if y == 6: return S(1, 'di', ('di',), 4)
        if y == 7: return S(1, 'ei', ('ei',), 4)
    if z == 4: return S(3, 'call %s,$%04X' % (CC[y], w(1)), ('callc',), (17, 10), 'callc', w(1), CC[y])
    if z == 5:
        if q == 0: return S(1, 'push %s' % R16AF[p], ('push', R16AF[p]), 11)
        if p == 0: return S(3, 'call $%04X' % w(1), ('call',), 17, 'call', w(1))
    if z == 6: return S(2, '%s$%02X' % (ALU[y], b(1)), ('alui', y, b(1)), 7)
    if z == 7: return S(1, 'rst $%02X' % (y * 8), ('rst',), 11, 'rst', y * 8)
    raise ValueError('decode %04X %02X' % (a, op))

def decode_ed(mem, a):
    o = mem((a + 1) & 0xFFFF)
    w = mem((a + 2) & 0xFFFF) | (mem((a + 3) & 0xFFFF) << 8)
    x, y, z = o >> 6, (o >> 3) & 7, o & 7
    p, q = y >> 1, y & 1
    S = lambda size, txt, ops, t, kind='seq': Insn(a, size, txt, kind, None, None, t if isinstance(t, tuple) else (t, t), ops)
    if x == 1:
        if z == 0: return S(2, 'in %s,(c)' % R8[y], ('inc_', R8[y]), 12)
        if z == 1: return S(2, 'out (c),%s' % R8[y], ('outc', R8[y]), 12)
        if z == 2: return S(2, '%s hl,%s' % ('sbc' if q == 0 else 'adc', R16[p]), ('adcsbc16', q, R16[p]), 15)
        if z == 3:
            if q == 0: return S(4, 'ld ($%04X),%s' % (w, R16[p]), ('st16', w, R16[p]), 20)
            return S(4, 'ld %s,($%04X)' % (R16[p], w), ('ld16m', R16[p], w), 20)
        if z == 4: return S(2, 'neg', ('neg',), 8)
        if z == 5: return S(2, 'reti' if y == 1 else 'retn', ('reti',), 14, 'reti')
        if z == 6: return S(2, 'im %d' % [0, 0, 1, 2, 0, 0, 1, 2][y], ('im', [0, 0, 1, 2, 0, 0, 1, 2][y]), 8)
        if z == 7:
            names = ['ld i,a', 'ld r,a', 'ld a,i', 'ld a,r', 'rrd', 'rld', 'nop', 'nop']
            return S(2, names[y], ('edmisc', y), [9, 9, 9, 9, 18, 18, 8, 8][y])
    if x == 2 and z <= 3 and y >= 4:
        names = {(4, 0): 'ldi', (4, 1): 'cpi', (4, 2): 'ini', (4, 3): 'outi',
                 (5, 0): 'ldd', (5, 1): 'cpd', (5, 2): 'ind', (5, 3): 'outd',
                 (6, 0): 'ldir', (6, 1): 'cpir', (6, 2): 'inir', (6, 3): 'otir',
                 (7, 0): 'lddr', (7, 1): 'cpdr', (7, 2): 'indr', (7, 3): 'otdr'}
        n = names[(y, z)]
        t = (21, 16) if y >= 6 else 16
        return S(2, n, ('block', n), t)
    return S(2, 'nop*', ('nop',), 8)

def decode_index(mem, a, xy):
    b = lambda i: mem((a + i) & 0xFFFF)
    op = b(1)
    w = b(2) | (b(3) << 8)
    S = lambda size, txt, ops, t, kind='seq', tgt=None: Insn(a, size, txt, kind, tgt, None, t if isinstance(t, tuple) else (t, t), ops)
    XH, XL = xy + 'h', xy + 'l'
    def reg_sub(r):  # h/l -> ixh/ixl when no (hl) memory operand in the instruction
        return {'h': XH, 'l': XL}.get(r, r)
    if op == 0xCB:
        d = s8(b(2)); o = b(3); x, y, z = o >> 6, (o >> 3) & 7, o & 7
        m = '(%s%+d)' % (xy, d)
        copy = R8[z] if z != 6 else None
        if x == 0: return S(4, '%s %s' % (ROT[y], m), ('rotx', y, xy, d, copy), 23)
        if x == 1: return S(4, 'bit %d,%s' % (y, m), ('bitx', y, xy, d), 20)
        if x == 2: return S(4, 'res %d,%s' % (y, m), ('resx', y, xy, d, copy), 23)
        return S(4, 'set %d,%s' % (y, m), ('setx', y, xy, d, copy), 23)
    if op == 0x21: return S(4, 'ld %s,$%04X' % (xy, w), ('ld16i', xy, w), 14)
    if op == 0x22: return S(4, 'ld ($%04X),%s' % (w, xy), ('st16', w, xy), 20)
    if op == 0x2A: return S(4, 'ld %s,($%04X)' % (xy, w), ('ld16m', xy, w), 20)
    if op == 0x23: return S(2, 'inc %s' % xy, ('incdec16', 0, xy), 10)
    if op == 0x2B: return S(2, 'dec %s' % xy, ('incdec16', 1, xy), 10)
    if op in (0x09, 0x19, 0x29, 0x39):
        src = {0x09: 'bc', 0x19: 'de', 0x29: xy, 0x39: 'sp'}[op]
        return S(2, 'add %s,%s' % (xy, src), ('add16', xy, src), 15)
    if op == 0xE1: return S(2, 'pop %s' % xy, ('pop', xy), 14)
    if op == 0xE5: return S(2, 'push %s' % xy, ('push', xy), 15)
    if op == 0xE9: return S(2, 'jp (%s)' % xy, ('jpind', xy), 8, 'jpind')
    if op == 0xF9: return S(2, 'ld sp,%s' % xy, ('ldsp', xy), 10)
    if op == 0xE3: return S(2, 'ex (sp),%s' % xy, ('exsp', xy), 23)
    if op == 0x34 or op == 0x35:
        d = s8(b(2)); return S(3, '%s (%s%+d)' % ('inc' if op == 0x34 else 'dec', xy, d), ('incdec8x', op - 0x34, xy, d), 23)
    if op == 0x36:
        d = s8(b(2)); return S(4, 'ld (%s%+d),$%02X' % (xy, d, b(3)), ('st8xi', xy, d, b(3)), 19)
    x, y, z = op >> 6, (op >> 3) & 7, op & 7
    if x == 1 and op != 0x76:
        if z == 6:
            d = s8(b(2)); return S(3, 'ld %s,(%s%+d)' % (R8[y], xy, d), ('ld8x', R8[y], xy, d), 19)
        if y == 6:
            d = s8(b(2)); return S(3, 'ld (%s%+d),%s' % (xy, d, R8[z]), ('st8x', xy, d, R8[z]), 19)
        rd, rs = reg_sub(R8[y]), reg_sub(R8[z])
        return S(2, 'ld %s,%s' % (rd, rs), ('ld8', rd, rs), 8)
    if x == 2:
        if z == 6:
            d = s8(b(2)); return S(3, '%s(%s%+d)' % (ALU[y], xy, d), ('alux', y, xy, d), 19)
        return S(2, '%s%s' % (ALU[y], reg_sub(R8[z])), ('alu', y, reg_sub(R8[z])), 8)
    if x == 0 and z in (4, 5) and y in (4, 5):
        r = reg_sub(R8[y]); return S(2, '%s %s' % ('inc' if z == 4 else 'dec', r), ('incdec8', z - 4, r), 8)
    if x == 0 and z == 6 and y in (4, 5):
        r = reg_sub(R8[y]); return S(3, 'ld %s,$%02X' % (r, b(2)), ('ld8i', r, b(2)), 11)
    # prefix has no effect: execute the following opcode, +4 T
    i = decode(mem, (a + 1) & 0xFFFF)
    return Insn(a, i.size + 1, i.text, i.kind, i.target, i.cond, (i.t[0] + 4, i.t[1] + 4), i.ops)
