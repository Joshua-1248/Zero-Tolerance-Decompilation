"""Recursive-descent 68000 disassembly using GNU objdump, for offline RE.
Builds instruction map reachable from given entry points (static only;
indirect jumps reported)."""
import subprocess, re, sys, json
import os
ROM = os.environ.get('ZT_ROM', '/home/claude/work/roms/4fca4c94-Zero_Tolerance.bin')
rom = open(ROM, 'rb').read()
_cache = {}
LINE = re.compile(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s*\t(\S+)\s*(.*)$')

def dis_window(addr, n=0x80):
    out = subprocess.run(['m68k-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'm68k:68000',
                          '--start-address=0x%x' % addr, '--stop-address=0x%x' % (addr + n), ROM],
                         capture_output=True, text=True).stdout
    res = []
    CONT = re.compile(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s*$')
    for l in out.splitlines():
        m = LINE.match(l)
        if m:
            a = int(m.group(1), 16)
            nbytes = len(m.group(2).split()) * 2
            res.append([a, nbytes, m.group(3), m.group(4).strip()])
            continue
        m = CONT.match(l)
        if m and res:
            res[-1][1] += len(m.group(2).split()) * 2
    # the final instruction of a window may be truncated by the stop address
    if res and res[-1][0] + 10 > addr + n: res.pop()
    return [tuple(r) for r in res]

def insn(addr):
    if addr in _cache: return _cache[addr]
    for (a, n, mn, ops) in dis_window(addr):
        if a not in _cache: _cache[a] = (a, n, mn, ops)
        if mn in ('rts', 'rte', 'jmp') or mn.startswith('bra'):
            break  # bytes after an unconditional transfer may be data
    if addr not in _cache:
        raise Exception('cannot decode at %06X' % addr)
    return _cache[addr]

BR = re.compile(r'^(b(?:ra|sr|hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le)[swl]?|db\w+|jmp|jsr)$')

def targets(i):
    a, n, mn, ops = i
    last = ops.split(',')[-1]
    m = re.match(r'^%pc@\((0x[0-9a-f]+)\)$', ops.strip())
    if m: return int(m.group(1), 16)          # PC-relative direct JSR/JMP
    m = re.search(r'0x([0-9a-f]+)$', ops)
    t = int(m.group(1), 16) if m and not '%' in last else None
    return t

def explore(entries):
    seen = {}; work = list(entries); calls = set(); indirect = []
    while work:
        a = work.pop()
        while a not in seen:
            i = insn(a); seen[a] = i
            ad, n, mn, ops = i
            nxt = ad + n
            if mn in ('rts', 'rte', 'rtr'):
                break
            if mn.startswith('jmp') or mn.startswith('bra'):
                t = targets(i)
                if t is None: indirect.append(ad)
                else: work.append(t)
                break
            if mn.startswith('jsr') or mn.startswith('bsr'):
                t = targets(i)
                if t is None: indirect.append(ad)
                else: calls.add(t); work.append(t)
            elif BR.match(mn):
                t = targets(i)
                if t is not None: work.append(t)
            a = nxt
    return seen, calls, indirect

if __name__ == '__main__':
    entries = [int(x, 16) for x in sys.argv[1:]]
    seen, calls, ind = explore(entries)
    mns = {}
    for a, i in seen.items(): mns[i[2]] = mns.get(i[2], 0) + 1
    print('instructions', len(seen), 'calls', sorted('%06X' % c for c in calls))
    print('indirect', ['%06X %s %s' % (x, seen[x][2], seen[x][3]) for x in ind])
    print(sorted(mns.items(), key=lambda x: -x[1]))
    json.dump({'%06X' % a: i for a, i in seen.items()}, open('/tmp/rd.json', 'w'))
