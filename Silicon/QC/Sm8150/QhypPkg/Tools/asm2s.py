# Turn hyp.elf assembly regions into reassemblable GNU as source with symbols.
import sys, struct, re
from capstone import *
from capstone.arm64 import *
ELF = sys.argv[1]
d = open(ELF, 'rb').read()
shoff, = struct.unpack_from('<Q', d, 0x28); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x3a)
secs = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * shentsize) for i in range(shnum)]
shstr = secs[shstrndx][4]
def sname(s): o = shstr + s[0]; return d[o:d.index(b'\0', o)].decode()
syms = {}; allsyms = []
for s in secs:
    if s[1] == 2:
        strt = secs[s[6]]
        for j in range(s[5] // 24):
            n, info, oth, shn, val, size = struct.unpack_from('<IBBHQQ', d, s[4] + j * 24)
            no = strt[4] + n; nm = d[no:d.index(b'\0', no)].decode(errors='replace')
            if val and nm and not nm.startswith('$'):
                allsyms.append((val, size, nm, info & 0xf, info >> 4))
def good(nm): return '$$' not in nm and nm not in ('__main',)
for val, size, nm, t, b in sorted(allsyms, key=lambda x: (not good(x[2]), x[4] != 1, x[0])):
    syms.setdefault(val, nm.replace('.', '_').replace('$$', '_'))
import collections
_cnt = collections.Counter(syms.values())
for _a in list(syms):
    if _cnt[syms[_a]] > 1: syms[_a] = '%s_%x' % (syms[_a], _a)
def v2o(a):
    for s in secs:
        if s[1] != 8 and s[3] <= a < s[3] + s[5] and s[3]: return s[4] + a - s[3]
sorted_syms = sorted((v, sz, n) for v, sz, n, t, b in allsyms if good(n))
import bisect
starts = [x[0] for x in sorted_syms]
def symexpr(v):
    if v in syms: return syms[v]
    i = bisect.bisect_right(starts, v) - 1
    if i >= 0:
        a, sz, n = sorted_syms[i]
        if a < v < a + max(sz, 1) and (0x85710000 <= v < 0x85A00000): return '%s+0x%x' % (n.replace('.', '_'), v - a)
    return None
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); md.detail = True; md.skipdata = True
regions = [tuple(int(x, 16) for x in r.split('-')) for r in sys.argv[2:]]
insns = []
for a, e in regions:
    o = v2o(a)
    insns += list(md.disasm(d[o:o + (e - a)], a))
# pass 1: literal pools and branch targets
lits = {}; targets = set(); dataloads = {}
for ins in insns:
    if ins.id == 0: continue
    m = re.match(r'^(\w+), #(0x[0-9a-f]+)$', ins.op_str)
    if ins.mnemonic in ('ldr', 'ldrsw') and m and ins.op_str.count(',') == 1:
        la = int(m.group(2), 16); w = 8 if m.group(1).startswith('x') and ins.mnemonic == 'ldr' else 4
        if any(ra <= la < re_ for ra, re_ in regions): lits[la] = w
        else: dataloads[ins.address] = la
    if ins.mnemonic in ('b', 'bl', 'cbz', 'cbnz', 'tbz', 'tbnz', 'adr') or ins.mnemonic.startswith('b.'):
        mm = re.search(r'#(0x[0-9a-f]+)$', ins.op_str)
        if mm: targets.add(int(mm.group(1), 16))
inlit = set()
for la, w in lits.items():
    for k in range(w): inlit.add(la + k)
def lab(a):
    if a in syms: return syms[a]
    return 'L_%x' % a
out = []
adrp = {}
for ins in insns:
    a = ins.address
    if a in syms or a in targets: out.append('%s:' % lab(a))
    if a in inlit:
        if a in lits:
            w = lits[a]; v = int.from_bytes(d[v2o(a):v2o(a) + w], 'little')
            out.append('  // literal 0x%x = 0x%x' % (a, v))
        continue
    VEC = 0x85758000 <= a < 0x85758900
    if VEC and (a - 0x85758000) % 0x80 == 0:
        out.append('  .balign 0x80')
    if ins.id == 0 or ins.mnemonic == 'udf':
        w = int.from_bytes(ins.bytes, 'little')
        if VEC or w == 0: continue
        out.append('  .inst 0x%08x  // QHYP-REVIEW: data in code' % w); continue
    if VEC and out and out[-1].strip() == 'nop' and False: pass
    t = ins.op_str; mn = ins.mnemonic
    m = re.match(r'^(\w+), #(0x[0-9a-f]+)$', t)
    if mn in ('ldr', 'ldrsw') and m and int(m.group(2), 16) in lits:
        la = int(m.group(2), 16); w = lits[la]
        v = int.from_bytes(d[v2o(la):v2o(la) + w], 'little')
        se = symexpr(v) if (0x85700000 <= v < 0x85A00000) else None
        out.append('  %s %s, =%s' % (mn, m.group(1), se if se else '0x%x' % v)); continue
    if a in dataloads:
        la = dataloads[a]; se = symexpr(la) or ('0x%x' % la)
        out.append('  adrp     %s, %s' % (m.group(1).replace('w', 'x', 1) if m.group(1).startswith('w') else m.group(1), se))
        out.append('  %-8s %s, [%s, :lo12:%s]' % (mn, m.group(1), m.group(1).replace('w', 'x', 1) if m.group(1).startswith('w') else m.group(1), se)); continue
    if mn == 'adrp':
        mm = re.match(r'^(\w+), #(0x[0-9a-f]+)$', t); adrp[mm.group(1)] = int(mm.group(2), 16)
        out.append('  // adrp %s, 0x%x (resolved at use)' % (mm.group(1), int(mm.group(2), 16)))
        out.append('  adrp %s, ADRP_%x' % (mm.group(1), a)); continue
    mm = re.search(r'#(0x[0-9a-f]+)$', t)
    if mm and (mn in ('b', 'bl', 'cbz', 'cbnz', 'tbz', 'tbnz', 'adr') or mn.startswith('b.')):
        tg = int(mm.group(1), 16)
        t = t[:mm.start()] + lab(tg)
    out.append('  %-8s %s' % (mn, t))
# second pass: resolve adrp + add/ldr :lo12:
txt = '\n'.join(out)
print(txt)
