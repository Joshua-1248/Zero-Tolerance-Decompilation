#!/usr/bin/env python3
"""R164 static Z80 -> C reconstruction of the original Zero Tolerance sound
driver and the Genesis Z80 init stub.

usage: ZT_ROM=rom z80tc.py config.json out.c

config: {"programs": [{"name": "driver", "rom": "58F78", "size": "188C",
          "roots": ["0000","0038"], "extra_roots_file": "executed.txt",
          "smc": {"02B7": ["18","C9","D9","00"], ...}}, ...]}

Every original instruction becomes one labelled C block in a single re-entrant
function per program (see src/native_z80_r164.h).  Self-modified addresses are
reconstructed as runtime dispatch over pre-translated variants of the bytes the
original driver writes there.  The ROM supplies the program bytes at generation
time; the generated C contains code, not the byte image.
"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import z80dec

ROM = open(os.environ['ZT_ROM'], 'rb').read()
G8 = {'a': 'z->a', 'b': 'z->b', 'c': 'z->c', 'd': 'z->d', 'e': 'z->e', 'h': 'z->h', 'l': 'z->l',
      '(hl)': 'zt_z80_rd(z,HL)', 'ixh': '((uint8_t)(z->ix>>8))', 'ixl': '((uint8_t)z->ix)',
      'iyh': '((uint8_t)(z->iy>>8))', 'iyl': '((uint8_t)z->iy)'}
def S8(r, e):
    if r in ('a', 'b', 'c', 'd', 'e', 'h', 'l'): return 'z->%s=(uint8_t)(%s);' % (r, e)
    if r == '(hl)': return 'zt_z80_wr(z,HL,(uint8_t)(%s));' % e
    xy = r[:2]
    if r.endswith('h'): return 'z->%s=(uint16_t)((z->%s&0x00FFu)|((unsigned)(uint8_t)(%s)<<8));' % (xy, xy, e)
    return 'z->%s=(uint16_t)((z->%s&0xFF00u)|(uint8_t)(%s));' % (xy, xy, e)
G16 = {'bc': 'BC', 'de': 'DE', 'hl': 'HL', 'sp': 'z->sp', 'ix': 'z->ix', 'iy': 'z->iy', 'af': 'AF'}
def S16(r, e):
    if r in ('sp', 'ix', 'iy'): return 'z->%s=(uint16_t)(%s);' % (r, e)
    hi, lo = {'bc': ('b', 'c'), 'de': ('d', 'e'), 'hl': ('h', 'l'), 'af': ('a', 'f')}[r]
    return '{uint16_t v_=(uint16_t)(%s); z->%s=(uint8_t)(v_>>8); z->%s=(uint8_t)v_;}' % (e, hi, lo)
COND = {'nz': '!(z->f&ZF_Z)', 'z': '(z->f&ZF_Z)', 'nc': '!(z->f&ZF_C)', 'c': '(z->f&ZF_C)',
        'po': '!(z->f&ZF_P)', 'pe': '(z->f&ZF_P)', 'p': '!(z->f&ZF_S)', 'm': '(z->f&ZF_S)'}
def XA(xy, d): return '(uint16_t)(z->%s+(%d))' % (xy, d)

class Prog:
    def __init__(self, cfg):
        self.name = cfg['name']
        self.base = int(cfg['rom'], 16); self.size = int(cfg['size'], 16)
        self.image = ROM[self.base:self.base + self.size] + bytes(0x2000 - self.size) if self.size < 0x2000 else ROM[self.base:self.base + 0x2000]
        self.roots = [int(x, 16) for x in cfg['roots']]
        if cfg.get('extra_roots_file') and os.path.exists(cfg['extra_roots_file']):
            for l in open(cfg['extra_roots_file']):
                a = int(l.split()[0], 16)
                if a < self.size: self.roots.append(a)
        self.smc = {int(k, 16): sorted(set(int(v, 16) for v in vs) | {self.image[int(k, 16)]})
                    for k, vs in cfg.get('smc', {}).items()}
        # index displacements the original driver rewrites at run time
        # (e.g. "ld ($1618),a" patching "ld a,(ix+d)"): read from RAM at run time
        self.dyn_disp = {int(k, 16) for k in cfg.get('dyn_disp', [])}

    def mem_for(self, assign):
        return lambda a: assign.get(a, self.image[a & 0x1FFF])

    def variants(self, a):
        """[(key, insn)] for the instruction starting at a."""
        window = [s for s in range(a, a + 4) if s in self.smc]
        if not window:
            return [(None, z80dec.decode(self.mem_for({}), a))]
        out = []
        def rec(i, assign):
            if i == len(window):
                ins = z80dec.decode(self.mem_for(assign), a)
                used = tuple(assign[s] for s in window if s < a + ins.size)
                key = tuple(sorted((s, assign[s]) for s in window if s < a + ins.size))
                if all(k != key for k, _ in out): out.append((key, ins))
                return
            for v in self.smc[window[i]]:
                assign[window[i]] = v; rec(i + 1, assign)
            del assign[window[i]]
        rec(0, {})
        return out

    def explore(self):
        self.code = {}            # addr -> [(key, insn)]
        work = list(self.roots)
        while work:
            a = work.pop()
            if a in self.code or a >= 0x2000: continue
            vs = self.variants(a); self.code[a] = vs
            for key, ins in vs:
                nxt = (a + ins.size) & 0xFFFF
                k = ins.kind
                if k in ('jp', 'jr'): work.append(ins.target)
                elif k in ('jpc', 'jrc', 'djnz', 'callc', 'call', 'rst'):
                    work.append(ins.target); work.append(nxt)
                elif k in ('ret', 'reti', 'jpind', 'halt'):
                    if k == 'halt': work.append(nxt)
                else: work.append(nxt)
                if ins.ops[0] == 'block': work.append(nxt)

    # ------------------------------------------------------------------ emit
    def emit_insn(self, a, ins, L):
        o = ins.ops; k = o[0]; nxt = (a + ins.size) & 0xFFFF
        # control flow is classified by the decoder's kind (jr and jr cc share ops)
        if ins.kind in ('jr', 'jrc', 'jp', 'jpc', 'djnz', 'call', 'callc', 'ret', 'retc', 'reti', 'rst', 'halt'): k = ins.kind
        t_taken, t_not = ins.t
        E = L.append
        E('    z->t+=%d; /* %s */' % (t_taken, ins.text))
        def goto(t): return 'goto L_%04X;' % t
        if k == 'nop': pass
        elif k == 'exaf': E('    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}')
        elif k == 'exx':
            for r in 'bcdehl': E('    {uint8_t t_=z->%s;z->%s=z->%s_;z->%s_=t_;}' % (r, r, r, r))
        elif k == 'exdehl': E('    {uint8_t t_=z->d;z->d=z->h;z->h=t_; t_=z->e;z->e=z->l;z->l=t_;}')
        elif k == 'djnz':
            E('    z->b=(uint8_t)(z->b-1u); if(z->b) %s z->t-=%d;' % (goto(ins.target), t_taken - t_not)); return False
        elif k == 'jr' or k == 'jp':
            E('    ' + goto(ins.target)); return True
        elif k in ('jrc', 'jpc'):
            E('    if(%s) %s' % (COND[ins.cond], goto(ins.target)))
            if t_taken != t_not: E('    z->t-=%d;' % (t_taken - t_not))
        elif k == 'call':
            E('    zt_z80_push(z,0x%04Xu); %s' % (nxt, goto(ins.target))); return True
        elif k == 'callc':
            E('    if(%s){ zt_z80_push(z,0x%04Xu); %s } z->t-=%d;' % (COND[ins.cond], nxt, goto(ins.target), t_taken - t_not))
        elif k == 'rst':
            E('    zt_z80_push(z,0x%04Xu); %s' % (nxt, goto(ins.target))); return True
        elif k == 'ret':
            E('    z->pc=zt_z80_pop(z); goto dispatch;'); return True
        elif k == 'reti':
            E('    z->iff1=z->iff2; z->pc=zt_z80_pop(z); goto dispatch;'); return True
        elif k == 'retc':
            E('    if(%s){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=%d;' % (COND[ins.cond], t_taken - t_not))
        elif k == 'jpind':
            E('    z->pc=%s; goto dispatch;' % G16[o[1]]); return True
        elif k == 'halt':
            E('    if(z->t < z->until && !(z->iff1 && z->t < z->int_until)) z->t = z->int_until > z->t && z->int_until < z->until ? z->int_until : z->until;')
            E('    z->halted=1; %s' % goto(a)); return True
        elif k == 'ld16i': E('    ' + S16(o[1], '0x%04Xu' % o[2]))
        elif k == 'add16': E('    ' + S16(o[1], 'zt_z80_add16(z,%s,%s)' % (G16[o[1]], G16[o[2]])))
        elif k == 'st8': E('    zt_z80_wr(z,%s,z->a);' % G16[o[1]])
        elif k == 'st8abs': E('    zt_z80_wr(z,0x%04Xu,z->a);' % o[1])
        elif k == 'st16': E('    zt_z80_wr16(z,0x%04Xu,%s);' % (o[1], G16[o[2]]))
        elif k == 'ld8m': E('    z->a=zt_z80_rd(z,%s);' % G16[o[2]])
        elif k == 'ld8abs': E('    z->a=zt_z80_rd(z,0x%04Xu);' % o[2])
        elif k == 'ld16m': E('    ' + S16(o[1], 'zt_z80_rd16(z,0x%04Xu)' % o[2]))
        elif k == 'incdec16': E('    ' + S16(o[2], '%s%s1u' % (G16[o[2]], '-' if o[1] else '+')))
        elif k == 'incdec8':
            fn = 'zt_z80_dec8' if o[1] else 'zt_z80_inc8'
            if o[2] == '(hl)': E('    {uint16_t a_=HL; zt_z80_wr(z,a_,%s(z,zt_z80_rd(z,a_)));}' % fn)
            else: E('    ' + S8(o[2], '%s(z,%s)' % (fn, G8[o[2]])))
        elif k == 'ld8i': E('    ' + S8(o[1], '0x%02Xu' % o[2]))
        elif k == 'misc':
            y = o[1]
            E('    ' + [
                '{unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|c_); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}',
                '{unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|(c_<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}',
                '{unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}',
                '{unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}',
                'zt_z80_daa(z);',
                'z->a=(uint8_t)~z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|ZF_H|ZF_N|(z->a&(ZF_X|ZF_Y)));',
                'z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|ZF_C|(z->a&(ZF_X|ZF_Y)));',
                'z->f=(uint8_t)(((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|((z->f&ZF_C)?ZF_H:0u)|(z->a&(ZF_X|ZF_Y)))^ZF_C);'][y])
        elif k == 'ld8':
            E('    ' + S8(o[1], G8[o[2]]))
        elif k == 'alu': E('    zt_z80_alu(z,%d,%s);' % (o[1], G8[o[2]]))
        elif k == 'alui': E('    zt_z80_alu(z,%d,0x%02Xu);' % (o[1], o[2]))
        elif k == 'pop': E('    ' + S16(o[1], 'zt_z80_pop(z)'))
        elif k == 'push': E('    zt_z80_push(z,%s);' % G16[o[1]])
        elif k == 'ldsp': E('    z->sp=%s;' % G16[o[1]])
        elif k == 'exsp':
            E('    {uint16_t t_=zt_z80_rd16(z,z->sp); zt_z80_wr16(z,z->sp,%s); %s}' % (G16[o[1]], S16(o[1], 't_')))
        elif k == 'di': E('    z->iff1=z->iff2=0;')
        elif k == 'ei': E('    z->iff1=z->iff2=1; z->ei_delay=1;')
        elif k == 'outn' or k == 'outc': E('    /* Genesis Z80 I/O space is unconnected */')
        elif k == 'inn': E('    z->a=0xFFu;')
        elif k == 'inc_':
            E('    { uint8_t v_=0xFFu; z->f=(uint8_t)((z->f&ZF_C)|zt_z80_szp(v_)); %s }' % (S8(o[1], 'v_') if o[1] != '(hl)' else ''))
        elif k == 'rot':
            if o[2] == '(hl)': E('    {uint16_t a_=HL; zt_z80_wr(z,a_,zt_z80_rot(z,%d,zt_z80_rd(z,a_)));}' % o[1])
            else: E('    ' + S8(o[2], 'zt_z80_rot(z,%d,%s)' % (o[1], G8[o[2]])))
        elif k == 'bit': E('    zt_z80_bit(z,%d,%s);' % (o[1], G8[o[2]]))
        elif k in ('res', 'set'):
            op = '&(uint8_t)~(1u<<%d)' % o[1] if k == 'res' else '|(1u<<%d)' % o[1]
            if o[2] == '(hl)': E('    {uint16_t a_=HL; zt_z80_wr(z,a_,(uint8_t)(zt_z80_rd(z,a_)%s));}' % op)
            else: E('    ' + S8(o[2], '%s%s' % (G8[o[2]], op)))
        elif k == 'adcsbc16': E('    ' + S16('hl', 'zt_z80_adc16(z,HL,%s,%d)' % (G16[o[2]], 1 if o[1] == 0 else 0)))
        elif k == 'neg': E('    {uint8_t v_=z->a; z->a=0; (void)zt_z80_sub8f(z,v_,0,1);}')
        elif k == 'im': E('    z->im=%d;' % o[1])
        elif k == 'edmisc':
            y = o[1]
            E('    ' + ['z->i=z->a;', 'z->r=z->a;',
                       'z->a=z->i; z->f=(uint8_t)((z->f&ZF_C)|(zt_z80_szp(z->a)&~ZF_P)|(z->iff2?ZF_P:0u));',
                       'z->a=(uint8_t)((z->r&0x80u)|((uint8_t)z->t&0x7Fu)); z->f=(uint8_t)((z->f&ZF_C)|(zt_z80_szp(z->a)&~ZF_P)|(z->iff2?ZF_P:0u));',
                       '{uint8_t m_=zt_z80_rd(z,HL); zt_z80_wr(z,HL,(uint8_t)((z->a<<4)|(m_>>4))); z->a=(uint8_t)((z->a&0xF0u)|(m_&0x0Fu)); z->f=(uint8_t)((z->f&ZF_C)|zt_z80_szp(z->a));}',
                       '{uint8_t m_=zt_z80_rd(z,HL); zt_z80_wr(z,HL,(uint8_t)((m_<<4)|(z->a&0x0Fu))); z->a=(uint8_t)((z->a&0xF0u)|(m_>>4)); z->f=(uint8_t)((z->f&ZF_C)|zt_z80_szp(z->a));}',
                       '', ''][y])
        elif k == 'block':
            n = o[1]
            step = '+1u' if n[2] in 'i' or n in ('ldi', 'ldir', 'cpi', 'cpir', 'ini', 'inir', 'outi', 'otir') else '-1u'
            if n.startswith('ld'):
                E('    { uint8_t v_=zt_z80_rd(z,HL); zt_z80_wr(z,DE,v_); %s %s %s' % (S16('hl', 'HL' + step), S16('de', 'DE' + step), S16('bc', 'BC-1u')))
                E('      {unsigned n_=(unsigned)v_+z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_C))|(BC?ZF_P:0u)|(n_&ZF_X)|((n_<<4)&ZF_Y));} }')
                if n.endswith('r'): E('    if(BC){ %s } z->t-=5;' % goto(a))
            elif n.startswith('cp'):
                E('    { uint8_t v_=zt_z80_rd(z,HL); unsigned c_=z->f&ZF_C; (void)zt_z80_sub8f(z,v_,0,0); %s %s z->f=(uint8_t)((z->f&~(ZF_P|ZF_C))|(BC?ZF_P:0u)|c_); }' % (S16('hl', 'HL' + step), S16('bc', 'BC-1u')))
                if n.endswith('r'): E('    if(BC && !(z->f&ZF_Z)){ %s } z->t-=5;' % goto(a))
            else:
                E('    /* %s: Genesis Z80 I/O unconnected */ %s z->b=(uint8_t)(z->b-1u);' % (n, S16('hl', 'HL' + step)))
                if n.endswith('r'): E('    if(z->b){ %s } z->t-=5;' % goto(a))
        elif k == 'rotx':
            _, y, xy, d, copy = o
            E('    {uint16_t a_=%s; uint8_t r_=zt_z80_rot(z,%d,zt_z80_rd(z,a_)); zt_z80_wr(z,a_,r_); %s}' % (XA(xy, d), y, S8(copy, 'r_') if copy else ''))
        elif k == 'bitx':
            _, y, xy, d = o
            E('    zt_z80_bit(z,%d,zt_z80_rd(z,%s));' % (y, XA(xy, d)))
        elif k in ('resx', 'setx'):
            _, y, xy, d, copy = o
            op = '&(uint8_t)~(1u<<%d)' % y if k == 'resx' else '|(1u<<%d)' % y
            E('    {uint16_t a_=%s; uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)%s); zt_z80_wr(z,a_,r_); %s}' % (XA(xy, d), op, S8(copy, 'r_') if copy else ''))
        elif k == 'incdec8x':
            _, dec, xy, d = o
            E('    {uint16_t a_=%s; zt_z80_wr(z,a_,%s(z,zt_z80_rd(z,a_)));}' % (XA(xy, d), 'zt_z80_dec8' if dec else 'zt_z80_inc8'))
        elif k == 'st8xi': E('    zt_z80_wr(z,%s,0x%02Xu);' % (XA(o[1], o[2]), o[3]))
        elif k == 'ld8x': E('    ' + S8(o[1], 'zt_z80_rd(z,%s)' % XA(o[2], o[3])))
        elif k == 'st8x': E('    zt_z80_wr(z,%s,%s);' % (XA(o[1], o[2]), G8[o[3]]))
        elif k == 'alux': E('    zt_z80_alu(z,%d,zt_z80_rd(z,%s));' % (o[1], XA(o[2], o[3])))
        else:
            raise Exception('emit %s' % (k,))
        if ins.kind in ('jp', 'jr', 'ret', 'reti', 'jpind', 'rst', 'call', 'halt'): return True
        E('    goto L_%04X;' % nxt) if nxt not in self.order_next.get(a, ()) else None
        return False

    def emit(self, C):
        self.explore()
        addrs = sorted(self.code)
        self.order_next = {}
        fn = 'zt_z80_run_%s' % self.name
        C.append('/* ---- original Z80 program "%s": ROM $%06X..$%06X, %d instruction addresses ---- */' %
                 (self.name, self.base, self.base + self.size - 1, len(addrs)))
        C.append('void %s(ZTZ80 *z) {' % fn)
        C.append('dispatch:')
        C.append('    switch(z->pc) {')
        for a in addrs: C.append('    case 0x%04X: goto L_%04X;' % (a, a))
        C.append('    default: z->fault=1; z->fault_pc=z->pc; z->fault_info=0xD15u; return;')
        C.append('    }')
        for a in addrs:
            vs = self.code[a]
            C.append('L_%04X:' % a)
            C.append('    CHK(0x%04Xu);' % a)
            if vs[0][0] is None or all(not key for key, _ in vs):
                L = []; self.emit_insn(a, vs[0][1], L)
                dd = [d for d in self.dyn_disp if a < d < a + vs[0][1].size]
                if dd:
                    d = dd[0]; disp = self.image[d]; disp = disp - 256 if disp > 127 else disp
                    pat = '+(%d))' % disp
                    n = sum(x.count(pat) for x in L)
                    assert n >= 1, ('dyn_disp not found', hex(a), L)
                    L = [x.replace(pat, '+(int8_t)z->ram[0x%04X])' % d) for x in L]
                    L.insert(0, '    /* displacement byte $%04X is rewritten by the original driver */' % d)
                C.extend(L)
                continue
            # self-modified site: dispatch on the bytes currently in RAM
            sites = sorted({s for key, _ in vs for s, _v in key})
            C.append('    /* self-modified by the original driver: %s */' % ', '.join('$%04X' % s for s in sites))
            C.append('    {')
            for idx, (key, ins) in enumerate(vs):
                cond = ' && '.join('z->ram[0x%04X]==0x%02X' % (s, v) for s, v in key)
                C.append('    if(%s) {' % cond)
                L = []; self.emit_insn(a, ins, L); C.extend('    ' + x for x in L)
                C.append('    }')
            C.append('    z->fault=1; z->fault_pc=0x%04X; z->fault_info=0x5EC; return; }' % a)
        if 0x38 not in self.code:
            C.append('L_0038: /* this program never enables the INT; reaching here is a fault */')
            C.append('    z->fault=1; z->fault_pc=0x0038; z->fault_info=0x1E7; return;')
        C.append('}')
        # identification: compare RAM at instruction bytes with the user's ROM
        C.append('int zt_z80_is_%s(const uint8_t *ram, const uint8_t *rom, uint32_t rom_len) {' % self.name)
        C.append('    static const uint16_t ranges[][2] = {')
        rngs = []
        for a in addrs:
            for key, ins in self.code[a]:
                for b in range(a, a + ins.size):
                    if b not in self.smc and b not in self.dyn_disp and b < self.size: rngs.append(b)
        rngs = sorted(set(rngs)); spans = []
        for b in rngs:
            if spans and spans[-1][1] == b: spans[-1][1] = b + 1
            else: spans.append([b, b + 1])
        for s, e in spans: C.append('        {0x%04X,0x%04X},' % (s, e))
        C.append('    };')
        C.append('    if(rom_len < 0x%Xu) return 0;' % (self.base + self.size))
        C.append('    for(unsigned i=0;i<sizeof ranges/sizeof ranges[0];i++)')
        C.append('        for(unsigned a=ranges[i][0];a<ranges[i][1];a++) if(ram[a]!=rom[0x%Xu+a]) return 0;' % self.base)
        C.append('    return 1;')
        C.append('}')
        return len(addrs)

def main():
    cfg = json.load(open(sys.argv[1]))
    C = ['/* Zero Tolerance (Genesis) original Z80 programs reconstructed as',
         ' * register-level C by tools/z80tc/z80tc.py (R164).  Every block is one',
         ' * original Z80 instruction (address and mnemonic in the comment); the',
         ' * function is re-entrant at instruction boundaries (CHK). */',
         '#include "native_z80_r164.h"',
         '#define BC ((uint16_t)((z->b<<8)|z->c))',
         '#define DE ((uint16_t)((z->d<<8)|z->e))',
         '#define HL ((uint16_t)((z->h<<8)|z->l))',
         '#define AF ((uint16_t)((z->a<<8)|z->f))',
         '/* Instruction boundary: stop at the virtual-time target, or accept the',
         ' * VBlank INT (IM 1 -> RST $38, 13 T) when enabled and asserted. */',
         '#define CHK(pc_) do { if(z->t >= z->until){ z->pc=(pc_); return; } \\',
         '    if(z->iff1 && !z->ei_delay && z->t < z->int_until){ z->halted=0; z->iff1=z->iff2=0; \\',
         '        zt_z80_push(z,(pc_)); z->t+=13; z->int_until=0; goto L_0038; } z->ei_delay=0; } while(0)',
         '']
    total = 0
    for p in cfg['programs']:
        pr = Prog(p)
        total += pr.emit(C)
    open(sys.argv[2], 'w').write('\n'.join(C) + '\n')
    print('Z80 programs', len(cfg['programs']), 'instruction addresses', total)

if __name__ == '__main__':
    main()
