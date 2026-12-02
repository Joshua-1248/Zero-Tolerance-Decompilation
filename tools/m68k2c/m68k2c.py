#!/usr/bin/env python3
"""Static 68000 -> C reconstruction tool for Zero Tolerance (Genesis).

Produces C source that mirrors original ROM routines instruction-for-instruction
with explicit 68000 register/flag/memory semantics.  The generated C never reads
ROM *code* at run time (ROM data tables are read from the user's own ROM image
through c->rom, exactly like the rest of the port).  Offline research tool; its
output is committed as reviewed source.
"""
import re, sys, json, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rd

SZ = {'b': 1, 'w': 2, 'l': 4}
# ZT_M68K2C_NO_ASM=1: omit the per-instruction disassembly comments (for a
# public source release; the private hand-off keeps them for review).
NO_ASM = os.environ.get('ZT_M68K2C_NO_ASM') == '1'
_CYC = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'cycles68000.bin'), 'rb').read()

def base_cycles(i):
    """68000 base timing for the instruction at i (fixed part only)."""
    a, n, mn, ops = i
    op = (rd.rom[a] << 8) | rd.rom[a + 1]
    c = _CYC[op]
    if mn.startswith('muls') or mn.startswith('mulu'): c = 54 + (4 if '@' in ops else 0)
    elif mn.startswith('divs'): c = 140 + (4 if '@' in ops else 0)
    elif mn.startswith('divu'): c = 126 + (4 if '@' in ops else 0)
    if c == 0: c = 8
    return c
REG = re.compile(r'^%([da])([0-7])$')

class Gen:
    def __init__(self, cfg):
        self.cfg = cfg
        self.entries = set(cfg['entries'])
        H = lambda k: k if isinstance(k, int) else int(k, 16)
        self.indirect_jmp = {H(k): v for k, v in cfg.get('indirect_jmp', {}).items()}
        self.indirect_call = {H(k): v for k, v in cfg.get('indirect_call', {}).items()}
        self.skip = {H(k): H(v) for k, v in cfg.get('skip', {}).items()}
        self.stub = {H(k): v for k, v in cfg.get('stub', {}).items()}
        self.return_at = set(H(k) for k in cfg.get('return_at', []))
        self.hooks = {H(k): v for k, v in cfg.get('hook_at', {}).items()}
        cfg['optional'] = [H(k) for k in cfg.get('optional', [])]
        self.ret_used = False
        self.tmp = 0

    # ---------------------------------------------------------------- explore
    def body(self, entry, stops=frozenset()):
        seen = {}; work = [entry]; calls = set()
        while work:
            a = work.pop()
            while a not in seen:
                if a in self.return_at and a != entry:
                    seen[a] = ('ret', a); break
                if a != entry and a in stops:
                    seen[a] = ('tail', a); break
                if a in self.skip:
                    seen[a] = ('skip', self.skip[a]); work.append(self.skip[a]); break
                i = rd.insn(a); seen[a] = i
                ad, n, mn, ops = i
                nxt = ad + n
                if mn in ('rts', 'rte', 'rtr'): break
                if mn == 'jmp' or mn.startswith('bra'):
                    t = rd.targets(i)
                    if t is None:
                        for tt in self.indirect_jmp.get('%06X' % ad, self.indirect_jmp.get(ad, [])):
                            work.append(int(tt, 16) if isinstance(tt, str) else tt)
                    else: work.append(t)
                    break
                if mn in ('jsr', 'bsrw', 'bsrs', 'bsrl', 'bsr'):
                    t = rd.targets(i)
                    if t is not None: calls.add(t)
                    else:
                        for tt in self.indirect_call.get(ad, []):
                            calls.add(int(tt, 16) if isinstance(tt, str) else tt)
                elif rd.BR.match(mn):
                    t = rd.targets(i)
                    if t is not None: work.append(t)
                a = nxt
        return seen, calls

    def closure(self):
        todo = list(self.entries); done = {}
        optional = set(self.cfg.get('optional', []))
        self.dropped = []
        while todo:
            e = todo.pop()
            if e in done or e in self.stub: continue
            try:
                seen, calls = self.body(e)
                if e in optional:
                    self.cur = seen
                    for ad, i in seen.items():
                        if i[0] not in ('tail', 'ret', 'skip'): self.translate(i, seen)
            except Exception as ex:
                if e in optional:
                    self.dropped.append((e, str(ex))); continue
                raise
            done[e] = seen
            for c in calls:
                if e in optional and c not in self.entries: optional.add(c)
                if c not in done: todo.append(c)
        # R164: 'moveal (sp),An; jsr (An)' calls the caller's continuation.
        # Every return address of a call into such a function is an entry.
        tricky = set()
        for e, seen in done.items():
            for ad, i in seen.items():
                if i[0] in ('tail', 'ret', 'skip'): continue
                if i[2] == 'moveal' and i[3].startswith('%sp@,%a'):
                    n = rd.insn(ad + i[1])
                    if n[2] == 'jsr' and n[3] == '%' + i[3].split(',%')[1] + '@': tricky.add(e)
        added = True
        while added:
            added = False
            for e, seen in list(done.items()):
                for ad, i in seen.items():
                    if i[0] in ('tail', 'ret', 'skip'): continue
                    if i[2] in ('jsr', 'bsrw', 'bsrs', 'bsr', 'bsrl') and rd.targets(i) in tricky:
                        k = ad + i[1]
                        if k not in done:
                            seen2, calls2 = self.body(k); done[k] = seen2; added = True
                            for c in calls2:
                                if c not in done:
                                    s2, _ = self.body(c); done[c] = s2
        self.continuations = tricky
        # second pass: every function ends where another entry begins
        # (fall-through or branch there becomes a C tail call)
        stops = frozenset(done)
        self.funcs = {e: self.body(e, stops)[0] for e in done}
        return self.funcs

    # ---------------------------------------------------------------- operands
    def T(self):
        self.tmp += 1
        return 't%d' % self.tmp

    def parse_ea(self, s, size, pre):
        """Returns ('reg','d',n) / ('reg','a',n) / ('imm',val) / ('mem', addr_expr)
        and appends side-effect C statements needed BEFORE access to pre.
        Post-increment effects returned separately."""
        s = s.strip()
        m = REG.match(s)
        if m: return ('reg', m.group(1), int(m.group(2))), []
        if s in ('%fp',): return ('reg', 'a', 6), []
        if s in ('%sp',): return ('reg', 'a', 7), []
        if s == '%sr': return ('sr',), []
        if s == '%ccr': return ('ccr',), []
        if s.startswith('#'):
            v = s[1:]
            v = int(v, 16) if v.startswith('0x') or v.startswith('-0x') else int(v)
            return ('imm', v), []
        s = s.replace('%fp', '%a6').replace('%sp', '%a7')
        m = re.match(r'^%a([0-7])@$', s)
        if m: return ('mem', 'c->a[%s]' % m.group(1)), []
        m = re.match(r'^%a([0-7])@\+$', s)
        if m:
            n = int(m.group(1)); inc = 2 if (n == 7 and size == 1) else size
            t = self.T(); pre.append('uint32_t %s=c->a[%d];' % (t, n))
            return ('mem', t), ['c->a[%d]+=%d;' % (n, inc)]
        m = re.match(r'^%a([0-7])@-$', s)
        if m:
            n = int(m.group(1)); dec = 2 if (n == 7 and size == 1) else size
            pre.append('c->a[%d]-=%d;' % (n, dec))
            t = self.T(); pre.append('uint32_t %s=c->a[%d];' % (t, n))
            return ('mem', t), []
        m = re.match(r'^%a([0-7])@\((-?(?:0x)?[0-9a-f]+)\)$', s)
        if m:
            d = int(m.group(2), 0)
            return ('mem', '(c->a[%s]+(uint32_t)(%d))' % (m.group(1), d)), []
        m = re.match(r'^%a([0-7])@\((-?(?:0x)?[0-9a-f]+),%([da])([0-7]):([wl])\)$', s)
        if m:
            d = int(m.group(2), 0); idx = self.idx(m.group(3), m.group(4), m.group(5))
            return ('mem', '(c->a[%s]+(uint32_t)(%d)+%s)' % (m.group(1), d, idx)), []
        m = re.match(r'^%pc@\((0x[0-9a-f]+)\)$', s)
        if m: return ('mem', '0x%XU' % int(m.group(1), 16)), []
        m = re.match(r'^%pc@\((0x[0-9a-f]+),%([da])([0-7]):([wl])\)$', s)
        if m:
            idx = self.idx(m.group(2), m.group(3), m.group(4))
            return ('mem', '(0x%XU+%s)' % (int(m.group(1), 16), idx)), []
        m = re.match(r'^(0x[0-9a-f]+)$', s)
        if m: return ('mem', '0x%XU' % (int(m.group(1), 16) & 0xFFFFFF)), []
        raise Exception('EA? ' + s)

    def idx(self, r, n, sz):
        src = 'c->%s[%s]' % (r, n)
        return '(uint32_t)(int32_t)(int16_t)%s' % src if sz == 'w' else src

    def rd(self, ea, size):
        k = ea[0]
        if k == 'reg':
            r = 'c->%s[%d]' % (ea[1], ea[2])
            return {1: '(%s&0xFFU)', 2: '(%s&0xFFFFU)', 4: '%s'}[size] % r
        if k == 'imm':
            return '0x%XU' % (ea[1] & {1: 0xFF, 2: 0xFFFF, 4: 0xFFFFFFFF}[size])
        if k == 'mem':
            return 'RD%d(c,%s)' % (size * 8, ea[1])
        raise Exception('rd ' + str(ea))

    def wr(self, ea, size, val):
        k = ea[0]
        if k == 'reg':
            r = 'c->%s[%d]' % (ea[1], ea[2])
            if ea[1] == 'a':  # word writes to An sign-extend
                if size == 2: return '%s=(uint32_t)(int32_t)(int16_t)(%s);' % (r, val)
                return '%s=(uint32_t)(%s);' % (r, val)
            if size == 1: return '%s=(%s&0xFFFFFF00U)|((%s)&0xFFU);' % (r, r, val)
            if size == 2: return '%s=(%s&0xFFFF0000U)|((%s)&0xFFFFU);' % (r, r, val)
            return '%s=(uint32_t)(%s);' % (r, val)
        if k == 'mem':
            return 'WR%d(c,%s,%s);' % (size * 8, ea[1], val)
        raise Exception('wr ' + str(ea))

    # ---------------------------------------------------------------- split
    @staticmethod
    def split_ops(ops):
        out = []; depth = 0; cur = ''
        for ch in ops:
            if ch == '(': depth += 1
            if ch == ')': depth -= 1
            if ch == ',' and depth == 0: out.append(cur); cur = ''
            else: cur += ch
        if cur: out.append(cur)
        return out

    # ---------------------------------------------------------------- translate
    CC = {'hi': 'CC_HI(c)', 'ls': 'CC_LS(c)', 'cc': 'CC_CC(c)', 'cs': 'CC_CS(c)', 'ne': 'CC_NE(c)',
          'eq': 'CC_EQ(c)', 'vc': 'CC_VC(c)', 'vs': 'CC_VS(c)', 'pl': 'CC_PL(c)', 'mi': 'CC_MI(c)',
          'ge': 'CC_GE(c)', 'lt': 'CC_LT(c)', 'gt': 'CC_GT(c)', 'le': 'CC_LE(c)', 't': '1', 'f': '0',
          'ra': '1'}

    def lab(self, a):
        if a in self.return_at:
            self.ret_used = True
            return 'R_%06X' % a
        if a in self.cur and self.cur[a][0] == 'tail':
            return 'T_%06X' % a
        return 'L_%06X' % a

    def translate(self, i, fbody):
        a, n, mn, ops = i
        o = self.split_ops(ops) if ops else []
        self.tmp = 0
        L = []
        def emit(s): L.append(s)
        base = mn
        size = None
        m = re.match(r'^([a-z]+?)([bwl])$', mn)
        # mnemonics that end in letters that are not size
        special = {'bhi','bls','bcc','bcs','bne','beq','bvc','bvs','bpl','bmi','bge','blt','bgt','ble','bra','bsr',
                   'rts','nop','exg','swap','lea','pea','jmp','jsr','st','sf','shi','sls','scc','scs','sne','seq','dbf','dbra','linkw','unlk'}
        if mn not in special and m and not mn.startswith('db') and not (mn.startswith('b') and mn[1:3] in self.CC and len(mn) <= 4 and mn not in ('btst','bset','bclr','bchg')):
            base, size = m.group(1), SZ[m.group(2)]
        # branches
        bm = re.match(r'^b(ra|hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le)[swl]?$', mn)
        if bm:
            t = rd.targets(i)
            cc = self.CC[bm.group(1)]
            if cc == '1': emit('goto %s;' % self.lab(t))
            else:
                emit('if(%s) goto %s;' % (cc, self.lab(t)))
                emit('c->cycles+=%d; /* branch not taken */' % (-2 if mn.endswith('s') else 2))
            return L
        if re.match(r'^bsr[swl]?$', mn) or mn == 'jsr':
            t = rd.targets(i)
            if t is None:
                pre = []
                ea, post = self.parse_ea(o[0], 4, pre)
                assert ea[0] == 'mem'
                L += pre
                emit('{uint32_t tgt=%s; PUSH32(c,0x%XU); module_dispatch(c,tgt); if(c->fault) return; }' % (ea[1], a + n))
                return L
            if t in self.stub:
                emit('PUSH32(c,0x%XU); %s(c); c->a[7]+=4; if(c->fault) return;' % (a + n, self.stub[t]))
                return L
            emit('PUSH32(c,0x%XU); f_%06X(c); if(c->fault) return;' % (a + n, t))
            return L
        if mn == 'jmp':
            t = rd.targets(i)
            if t is not None:
                emit('goto %s;' % self.lab(t)); return L
            pre = []
            ea, post = self.parse_ea(o[0], 4, pre)
            L += pre
            cands = self.indirect_jmp.get(a, [])
            if not cands:
                # computed tail jump into an original entry point: the target's
                # RTS returns to our caller, exactly like the 68000 JMP.
                emit('{uint32_t tgt=%s; module_dispatch(c,tgt); return;}' % ea[1])
                return L
            emit('{uint32_t tgt=%s; switch(tgt){' % ea[1])
            for tt in cands:
                tt = int(tt, 16) if isinstance(tt, str) else tt
                emit('case 0x%XU: goto %s;' % (tt, self.lab(tt)))
            emit('default: FAULT(c,0x%XU,tgt); return;}}' % a)
            return L
        if mn == 'rts':
            emit('c->a[7]+=4; return;'); return L
        if mn == 'rte':
            emit('SR_SET(c,RD16(c,c->a[7])); c->a[7]+=6; return;'); return L
        if mn.startswith('db'):
            cc = mn[2:]
            cc = 'f' if cc in ('f', 'ra') else cc
            r = REG.match(o[0]); dn = int(r.group(2)); t = rd.targets(i)
            cond = self.CC[cc]
            emit('if(!(%s)){ uint16_t w=(uint16_t)(c->d[%d]-1); c->d[%d]=(c->d[%d]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto %s; c->cycles+=4; } else c->cycles+=2;' % (cond, dn, dn, dn, self.lab(t)))
            return L
        if re.match(r'^s(t|f|hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le)$', mn):
            cc = self.CC[mn[1:]]
            pre = []; ea, post = self.parse_ea(o[0], 1, pre); L += pre
            emit(self.wr(ea, 1, '((%s)?0xFFU:0U)' % cc)); L += post
            return L
        if mn == 'nop': return L
        if mn in ('linkw', 'link'):
            r = REG.match(o[0].replace('%fp', '%a6').replace('%sp', '%a7')); d = int(o[1][1:], 0)
            emit('PUSH32(c,c->a[%s]); c->a[%s]=c->a[7]; c->a[7]+=(uint32_t)(%d);' % (r.group(2), r.group(2), d))
            return L
        if mn == 'unlk':
            r = REG.match(o[0].replace('%fp', '%a6').replace('%sp', '%a7'))
            emit('c->a[7]=c->a[%s]; c->a[%s]=RD32(c,c->a[7]); c->a[7]+=4;' % (r.group(2), r.group(2)))
            return L
        if mn == 'exg':
            r1 = REG.match(o[0]); r2 = REG.match(o[1])
            emit('{uint32_t x=c->%s[%s]; c->%s[%s]=c->%s[%s]; c->%s[%s]=x;}' % (r1.group(1), r1.group(2), r1.group(1), r1.group(2), r2.group(1), r2.group(2), r2.group(1), r2.group(2)))
            return L
        if mn == 'swap':
            r = REG.match(o[0]); d = 'c->d[%s]' % r.group(2)
            emit('%s=(%s>>16)|(%s<<16); FLAGS_NZ(c,%s,4); c->v=0; c->cf=0;' % (d, d, d, d))
            return L
        if mn == 'lea':
            pre = []; ea, post = self.parse_ea(o[0], 4, pre); L += pre
            r = REG.match(o[1].replace('%fp', '%a6').replace('%sp', '%a7'))
            emit('c->a[%s]=(uint32_t)(%s);' % (r.group(2), ea[1]))
            return L
        if mn == 'pea':
            pre = []; ea, post = self.parse_ea(o[0], 4, pre); L += pre
            emit('{uint32_t v=(uint32_t)(%s); PUSH32(c,v);}' % ea[1]); return L
        if mn in ('btst', 'bset', 'bclr', 'bchg'):
            pre = []
            src, _ = self.parse_ea(o[0], 1, pre)
            dst, post = self.parse_ea(o[1], 1, pre)
            L += pre
            if dst[0] == 'reg':
                bit = '(%s&31U)' % (('0x%XU' % src[1]) if src[0] == 'imm' else 'c->d[%d]' % src[2])
                r = 'c->d[%d]' % dst[2]
                emit('{unsigned b=%s; c->z=((%s>>b)&1U)==0;' % (bit, r))
                if mn == 'bset': emit('%s|=1U<<b;' % r)
                if mn == 'bclr': emit('%s&=~(1U<<b);' % r)
                if mn == 'bchg': emit('%s^=1U<<b;' % r)
                emit('}')
            else:
                bit = '(%s&7U)' % (('0x%XU' % src[1]) if src[0] == 'imm' else 'c->d[%d]' % src[2])
                emit('{unsigned b=%s; uint32_t ad=%s; uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;' % (bit, dst[1]))
                if mn == 'bset': emit('WR8(c,ad,v|(1U<<b));')
                if mn == 'bclr': emit('WR8(c,ad,v&~(1U<<b));')
                if mn == 'bchg': emit('WR8(c,ad,v^(1U<<b));')
                emit('}')
            L += post
            return L
        if base in ('movem',):
            return self.movem(i, size, o, emit, L)
        if base == 'movep':
            r = REG.match(o[0])
            pre = []; dst, post = self.parse_ea(o[1], 4, pre); L += pre
            d = 'c->d[%s]' % r.group(2)
            if size == 4:
                emit('{uint32_t ad=%s; WR8(c,ad,(%s>>24)&0xFFU); WR8(c,ad+2,(%s>>16)&0xFFU); WR8(c,ad+4,(%s>>8)&0xFFU); WR8(c,ad+6,%s&0xFFU);}' % (dst[1], d, d, d, d))
            else:
                emit('{uint32_t ad=%s; WR8(c,ad,(%s>>8)&0xFFU); WR8(c,ad+2,%s&0xFFU);}' % (dst[1], d, d))
            return L
        if mn == 'moveq' or base == 'moveq':
            v = int(o[0][1:], 0) & 0xFF
            r = REG.match(o[1])
            emit('c->d[%s]=(uint32_t)(int32_t)(int8_t)0x%XU; FLAGS_NZ(c,c->d[%s],4); c->v=0; c->cf=0;' % (r.group(2), v, r.group(2)))
            return L
        if size is None:
            raise Exception('unsized %s %s at %06X' % (mn, ops, a))
        pre = []
        if base == 'move' and '%usp' in ops:
            # USP: the game never enters user mode; keep the value for MOVE USP,An
            if o[1].strip() == '%usp':
                r = REG.match(o[0].replace('%fp', '%a6').replace('%sp', '%a7'))
                emit('c->usp=c->%s[%s];' % (r.group(1), r.group(2)))
            else:
                r = REG.match(o[1].replace('%fp', '%a6').replace('%sp', '%a7'))
                emit('c->%s[%s]=c->usp;' % (r.group(1), r.group(2)))
            return L
        if base in ('move', 'movea'):
            if o[0].strip() == '%sr' or o[1].strip() in ('%sr', '%ccr'):
                # SR manipulation (interrupt masking) has no native meaning; keep CCR
                src, p1 = self.parse_ea(o[0], 2, pre)
                dst, p2 = self.parse_ea(o[1], 2, pre)
                L += pre
                if src[0] == 'sr':
                    emit(self.wr(dst, 2, 'SR_GET(c)'))
                else:
                    emit('SR_SET(c,%s);' % self.rd(src, 2))
                L += p1 + p2
                return L
            src, p1 = self.parse_ea(o[0], size, pre)
            # source side effects happen before destination EA calc
            sv = self.T(); pre.append('uint32_t %s=%s;' % (sv, self.rd(src, size)))
            pre += p1
            dst, p2 = self.parse_ea(o[1], size, pre)
            L += pre
            emit(self.wr(dst, size, sv))
            if not (dst[0] == 'reg' and dst[1] == 'a'):
                emit('FLAGS_NZ(c,%s,%d); c->v=0; c->cf=0;' % (sv, size))
            L += p2
            return L
        # unary ops
        if base in ('clr', 'tst', 'neg', 'not', 'ext', 'negx'):
            dst, p = self.parse_ea(o[0], size, pre); L += pre
            if base == 'clr':
                emit(self.wr(dst, size, '0U')); emit('c->n=0;c->z=1;c->v=0;c->cf=0;')
            elif base == 'tst':
                emit('FLAGS_NZ(c,%s,%d); c->v=0; c->cf=0;' % (self.rd(dst, size), size))
            elif base == 'not':
                v = self.T(); emit('uint32_t %s=~%s;' % (v, self.rd(dst, size))); emit(self.wr(dst, size, v))
                emit('FLAGS_NZ(c,%s,%d); c->v=0; c->cf=0;' % (v, size))
            elif base == 'neg':
                v = self.T(); emit('uint32_t %s=%s;' % (v, self.rd(dst, size)))
                r = self.T(); emit('uint32_t %s=SUB_FLAGS(c,0U,%s,%d,1);' % (r, v, size)); emit(self.wr(dst, size, r))
            elif base == 'ext':
                r = 'c->d[%d]' % dst[2]
                if size == 2: emit('%s=(%s&0xFFFF0000U)|((uint32_t)(int32_t)(int8_t)(%s&0xFFU)&0xFFFFU); FLAGS_NZ(c,%s,2);' % (r, r, r, r))
                else: emit('%s=(uint32_t)(int32_t)(int16_t)(%s&0xFFFFU); FLAGS_NZ(c,%s,4);' % (r, r, r))
                emit('c->v=0;c->cf=0;')
            else:
                raise Exception('negx')
            L += p
            return L
        # shifts
        if base in ('asl', 'asr', 'lsl', 'lsr', 'rol', 'ror', 'roxl', 'roxr'):
            if len(o) == 1:  # memory, by one
                dst, p = self.parse_ea(o[0], 2, pre); L += pre
                v = self.T(); emit('uint32_t %s=SHIFT_%s(c,%s,1U,2);' % (v, base.upper(), self.rd(dst, 2)))
                emit(self.wr(dst, 2, v)); L += p; return L
            cnt = o[0].strip()
            if cnt.startswith('#'): ce = '%dU' % int(cnt[1:], 0)
            else:
                ce = '(c->d[%s]&63U)' % REG.match(cnt).group(2)
                L.append('c->cycles+=2*(int64_t)%s;' % ce)
            dst, p = self.parse_ea(o[1], size, pre); L += pre
            v = self.T(); emit('uint32_t %s=SHIFT_%s(c,%s,%s,%d);' % (v, base.upper(), self.rd(dst, size), ce, size))
            emit(self.wr(dst, size, v)); L += p
            return L
        # mul/div (word sized)
        if base in ('muls', 'mulu', 'divs', 'divu'):
            src, p1 = self.parse_ea(o[0], 2, pre)
            sv = self.T(); pre.append('uint32_t %s=%s;' % (sv, self.rd(src, 2))); pre += p1
            r = REG.match(o[1]); L += pre
            emit('%s(c,&c->d[%s],%s,0x%XU); if(c->fault) return;' % (base.upper(), r.group(2), sv, a))
            return L
        # binary arithmetic/logic
        if base in ('add', 'adda', 'addi', 'addq', 'sub', 'suba', 'subi', 'subq', 'cmp', 'cmpa', 'cmpi',
                    'and', 'andi', 'or', 'ori', 'eor', 'eori', 'cmpm'):
            op = base.rstrip('aiq') if base not in ('and', 'andi', 'ori', 'or', 'eor', 'eori') else base.rstrip('i')
            if base in ('adda', 'suba', 'cmpa', 'cmpm'): op = base[:3]
            src, p1 = self.parse_ea(o[0], size, pre)
            sv = self.T(); pre.append('uint32_t %s=%s;' % (sv, self.rd(src, size))); pre += p1
            dst, p2 = self.parse_ea(o[1], size, pre)
            L += pre
            if o[1].strip() in ('%sr', '%ccr'):
                emit('SR_%s(c,%s);' % (op.upper(), sv)); return L
            isA = dst[0] == 'reg' and dst[1] == 'a'
            if isA:
                # address register: word source sign-extended, full 32-bit op, no flags (except cmpa)
                sx = '(uint32_t)(int32_t)(int16_t)%s' % sv if size == 2 else sv
                ar = 'c->a[%d]' % dst[2]
                if op == 'add': emit('%s+=%s;' % (ar, sx))
                elif op == 'sub': emit('%s-=%s;' % (ar, sx))
                elif op == 'cmp': emit('(void)SUB_FLAGS(c,%s,%s,4,0);' % (ar, sx))
                else: raise Exception('An op %s' % op)
                L += p2
                return L
            dv = self.T(); emit('uint32_t %s=%s;' % (dv, self.rd(dst, size)))
            if op == 'add':
                r = self.T(); emit('uint32_t %s=ADD_FLAGS(c,%s,%s,%d);' % (r, dv, sv, size)); emit(self.wr(dst, size, r))
            elif op == 'sub':
                r = self.T(); emit('uint32_t %s=SUB_FLAGS(c,%s,%s,%d,1);' % (r, dv, sv, size)); emit(self.wr(dst, size, r))
            elif op == 'cmp':
                emit('(void)SUB_FLAGS(c,%s,%s,%d,0);' % (dv, sv, size))
            elif op in ('and', 'or', 'eor'):
                sym = {'and': '&', 'or': '|', 'eor': '^'}[op]
                r = self.T(); emit('uint32_t %s=%s%s%s;' % (r, dv, sym, sv)); emit(self.wr(dst, size, r))
                emit('FLAGS_NZ(c,%s,%d); c->v=0; c->cf=0;' % (r, size))
            else:
                raise Exception('op ' + op)
            L += p2
            return L
        raise Exception('unhandled %06X %s %s' % (a, mn, ops))

    def movem(self, i, size, o, emit, L):
        a = i[0]
        regs_s, ea_s = o[0], o[1]
        to_mem = True
        if o[0].startswith('%') and ('@' in o[1] or o[1].startswith('0x')):
            regs_s, ea_s = o[0], o[1]; to_mem = True
        else:
            regs_s, ea_s = o[1], o[0]; to_mem = False
        regs = []
        for part in regs_s.split('/'):
            part = part.replace('%fp', '%a6').replace('%sp', '%a7')
            if '-' in part:
                x, y = part.split('-')
                rx = REG.match(x); ry = REG.match(y)
                ix = (0 if rx.group(1) == 'd' else 8) + int(rx.group(2))
                iy = (0 if ry.group(1) == 'd' else 8) + int(ry.group(2))
                regs += list(range(ix, iy + 1))
            else:
                r = REG.match(part); regs.append((0 if r.group(1) == 'd' else 8) + int(r.group(2)))
        regs = sorted(set(regs))
        emit('c->cycles+=%d; /* MOVEM per-register transfers */' % (len(regs) * (8 if size == 4 else 4)))
        def rn(k): return 'c->%s[%d]' % ('d' if k < 8 else 'a', k & 7)
        ea_s = ea_s.replace('%fp', '%a6').replace('%sp', '%a7')
        m = re.match(r'^%a([0-7])@-$', ea_s)
        if to_mem and m:
            an = int(m.group(1))
            for k in reversed(regs):
                emit('c->a[%d]-=%d; WR%d(c,c->a[%d],%s);' % (an, size, size * 8, an, rn(k) if size == 4 else '(%s&0xFFFFU)' % rn(k)))
            return L
        m2 = re.match(r'^%a([0-7])@\+$', ea_s)
        pre = []
        if m2:
            an = int(m2.group(1))
            for k in regs:
                if size == 4: emit('%s=RD32(c,c->a[%d]); c->a[%d]+=4;' % (rn(k), an, an))
                else: emit('%s=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[%d]); c->a[%d]+=2;' % (rn(k), an, an))
            return L
        ea, post = self.parse_ea(ea_s, size, pre)
        L += pre
        emit('{uint32_t ad=%s;' % ea[1])
        for k in regs:
            if to_mem: emit('WR%d(c,ad,%s); ad+=%d;' % (size * 8, rn(k) if size == 4 else '(%s&0xFFFFU)' % rn(k), size))
            else:
                if size == 4: emit('%s=RD32(c,ad); ad+=4;' % rn(k))
                else: emit('%s=(uint32_t)(int32_t)(int16_t)RD16(c,ad); ad+=2;' % rn(k))
        emit('}')
        L += post
        return L

    # ---------------------------------------------------------------- emit
    def gen(self, out_c, out_h, prefix):
        funcs = self.closure()
        H = ['/* Generated by tools/m68k2c.py from original ROM routines (see %s.c). */' % prefix,
             '#ifndef ZT_%s_H' % prefix.upper(), '#define ZT_%s_H' % prefix.upper(),
             '#include "native_m68k_rt_r158.h"']
        C = ['/* Zero Tolerance (Genesis) original 68000 routines, reconstructed as',
             ' * register-level C.  Generated by the project tool tools/m68k2c.py from the',
             ' * user-supplied retail ROM disassembly; every function is named after its',
             ' * original ROM entry address and every statement is annotated with the',
             ' * original instruction.  Verified against original-ROM execution by',
             ' * tests/test_r158_view_differential.c (see STATUS_R158.md). */',
             '#include "%s"' % os.path.basename(out_h), '#include <stdint.h>', '']
        for fn in sorted(set(self.hooks.values())):
            C.append('void %s(ZTCpu *c);' % fn)
        if prefix == 'zt_r158_game':
            C.insert(0, '#include "native_direct_controls_r160.h"')
        C.append('static void module_dispatch(ZTCpu *c, uint32_t tgt);')
        for e in sorted(funcs):
            C.append('static void f_%06X(ZTCpu *c);' % e)
        C.append('')
        for e in sorted(funcs):
            seen = funcs[e]
            C.append('static void f_%06X(ZTCpu *c) {' % e)
            C.append('    goto L_%06X;' % e)
            addrs = sorted(seen)
            bodies = {}
            self.cur = seen
            self.ret_used = False
            for ad in addrs:
                i = seen[ad]
                if i[0] in ('skip', 'tail', 'ret'): bodies[ad] = None; continue
                bodies[ad] = self.translate(i, seen)
            used = {e}
            for ad in addrs:
                if bodies[ad] is None:
                    if seen[ad][0] == 'skip': used.add(seen[ad][1])
                    continue
                for s_ in bodies[ad]:
                    for m_ in re.finditer(r'goto [LT]_([0-9A-F]{6})', s_): used.add(int(m_.group(1), 16))
            for ad in addrs:
                i = seen[ad]
                if i[0] == 'skip':
                    C.append('L_%06X: /* native: original busy-wait on VBlank/DMA flag skipped */ goto L_%06X;' % (ad, i[1]))
                    continue
                if i[0] == 'ret':
                    self.ret_used = True
                    C.append('    goto R_%06X; /* control reaches the main-loop head */' % ad)
                    continue
                if i[0] == 'tail':
                    C.append('%sf_%06X(c); return; /* flow continues into original entry %06X */' % (('T_%06X: ' % ad) if ad in used else '    ', ad, ad))
                    continue
                code = bodies[ad]
                if NO_ASM:
                    if ad in used: C.append('L_%06X:' % ad)
                elif ad in used: C.append('L_%06X: /* %s %s */' % (ad, i[2], i[3]))
                else: C.append('    /* %06X: %s %s */' % (ad, i[2], i[3]))
                # R160 host Modern controls enter at the *original* player
                # target-to-momentum boundary; avoid abusing Genesis A+direction.
                if ad in self.hooks:
                    C.append('    %s(c); if(c->fault) return; /* native host hook (see config) */' % self.hooks[ad])
                C.append('    { STEP(c,0x%XU,%d);' % (ad, base_cycles(i)))
                for s in code: C.append('    ' + s)
                C.append('    }')
                # fallthrough: if next sequential instruction not in body, it is an error
                nxt = ad + i[1]
                if nxt not in seen and i[2] not in ('rts',) and not i[2].startswith('bra') and i[2] != 'jmp':
                    C.append('    FAULT(c,0x%XU,0x%XU); return;' % (ad, nxt))
            for r in sorted(self.return_at):
                if self.ret_used and any(('R_%06X' % r) in x for x in C[-4000:]):
                    C.append('R_%06X: /* original main-loop head reached: end of one native tick */' % r)
                    C.append('    return; /* stack untouched: the loop head keeps the original frame */')
            C.append('}')
            C.append('')
        # dispatcher for indirect calls
        C.append('static void module_dispatch(ZTCpu *c, uint32_t tgt) {')
        C.append('    switch(tgt & 0xFFFFFFU) {')
        for e in sorted(funcs): C.append('    case 0x%XU: f_%06X(c); return;' % (e, e))
        C.append('    default: FAULT(c,0xFFFFFFU,tgt); return;')
        C.append('    }')
        C.append('}')
        for e in self.cfg.get('public', []):
            C.append('void %s_%06X(ZTCpu *c) { f_%06X(c); }' % (prefix, e, e))
            H.append('void %s_%06X(ZTCpu *c);' % (prefix, e))
        H.append('#endif')
        open(out_c, 'w').write('\n'.join(C) + '\n')
        open(out_h, 'w').write('\n'.join(H) + '\n')
        return funcs

if __name__ == '__main__':
    cfg = json.load(open(sys.argv[1]))
    cfg['entries'] = [int(x, 16) for x in cfg['entries']]
    # pointer tables in ROM whose every entry is an original code entry
    romb = rd.rom
    for base, count in cfg.get('tables', {}).items():
        b = int(base, 16)
        for k in range(count):
            cfg['entries'].append(int.from_bytes(romb[b + 4 * k:b + 4 * k + 4], 'big'))
    # unrolled blocks entered at computed offsets: every instruction start
    for lo, hi in cfg.get('ranges', []):
        a = int(lo, 16); h = int(hi, 16)
        while a < h:
            i = rd.insn(a); cfg['entries'].append(a); a += i[1]
    cfg['entries'] = sorted(set(cfg['entries']))
    cfg['public'] = [int(x, 16) for x in cfg.get('public', [])]
    g = Gen(cfg)
    funcs = g.gen(sys.argv[2], sys.argv[3], cfg['prefix'])
    n = sum(len(v) for v in funcs.values())
    print('functions', len(funcs), 'instructions (with duplication)', n,
          'dropped optional', len(g.dropped), 'continuation functions', len(g.continuations))
    for e, why in g.dropped[:20]: print('  dropped %06X: %s' % (e, why[:80]))
