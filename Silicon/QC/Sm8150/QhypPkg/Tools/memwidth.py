# memwidth.py hyp.elf srcdir [--apply]
# Recover access widths of absolute MEMORY[] accesses (emitted as
# (*(volatile unsigned char *)0xADDRULL)) from the stock disassembly.
import sys, struct, re, os, collections
from capstone import *
from capstone.arm64 import *
ELF, SRC = sys.argv[1], sys.argv[2]
APPLY = '--apply' in sys.argv
d = open(ELF, 'rb').read()
shoff, = struct.unpack_from('<Q', d, 0x28); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x3a)
secs = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * shentsize) for i in range(shnum)]
funcs = {}
for s in secs:
    if s[1] == 2:
        for j in range(s[5] // 24):
            n, info, oth, shn, val, size = struct.unpack_from('<IBBHQQ', d, s[4] + j * 24)
            if (info & 0xf) == 2 and size: funcs[val] = size
def v2o(a):
    for s in secs:
        if s[1] != 8 and s[3] <= a < s[3] + s[5] and s[3]: return s[4] + a - s[3]
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); md.detail = True
cache = {}
def widths(fa):
    if fa in cache: return cache[fa]
    res = collections.defaultdict(set)
    size = funcs.get(fa)
    if not size: cache[fa] = None; return None
    o = v2o(fa); regs = {}
    def rn(r): return md.reg_name(r).replace('w', 'x', 1) if md.reg_name(r).startswith('w') else md.reg_name(r)
    for ins in md.disasm(d[o:o + size], fa):
        m = ins.mnemonic; ops = ins.operands
        memops = [op for op in ops if op.type == ARM64_OP_MEM]
        if memops and (m.startswith('ld') or m.startswith('st')):
            mo = memops[0]; base = rn(mo.mem.base) if mo.mem.base else None
            if base in regs and mo.mem.index == 0:
                pre = ins.writeback and len(ops) == (3 if m in ('ldp','stp','ldpsw') else 2)
                post = ins.writeback and not pre
                addr = regs[base] + (0 if post else mo.mem.disp)
                r0 = md.reg_name(ops[0].reg)
                if m.endswith('b') or m in ('ldrsb', 'ldurb', 'sturb'): w = 1
                elif m.endswith('h') or m in ('ldrsh',): w = 2
                elif m in ('ldrsw', 'ldpsw'): w = 4
                else: w = 4 if r0.startswith('w') else 8 if r0.startswith('x') else 0
                if w:
                    res[addr].add(w)
                    if m in ('ldp', 'stp', 'ldpsw'): res[addr + w].add(w)
            # writeback / load destinations invalidate
            for op in ops:
                if op.type == ARM64_OP_REG and (m.startswith('ld')): regs.pop(rn(op.reg), None)
            if ins.writeback and base: regs.pop(base, None)
            continue
        if not ops or ops[0].type != ARM64_OP_REG: continue
        dst = rn(ops[0].reg)
        imm = [op.imm for op in ops if op.type == ARM64_OP_IMM]
        if m in ('mov', 'movz') and len(ops) == 2 and ops[1].type == ARM64_OP_IMM:
            v = ops[1].imm
            if md.reg_name(ops[0].reg).startswith('w'): v &= 0xffffffff
            regs[dst] = v & 0xffffffffffffffff
        elif m == 'movk' and dst in regs and imm:
            sh = ops[1].shift.value if ops[1].shift.type else 0
            regs[dst] = (regs[dst] & ~(0xffff << sh)) | (imm[0] << sh)
        elif m == 'adrp' and imm: regs[dst] = imm[0]
        elif m == 'add' and len(ops) == 3 and ops[2].type == ARM64_OP_IMM and rn(ops[1].reg) in regs:
            sh = ops[2].shift.value if ops[2].shift.type else 0
            regs[dst] = regs[rn(ops[1].reg)] + (ops[2].imm << sh)
        elif m == 'sub' and len(ops) == 3 and ops[2].type == ARM64_OP_IMM and rn(ops[1].reg) in regs:
            sh = ops[2].shift.value if ops[2].shift.type else 0
            regs[dst] = regs[rn(ops[1].reg)] - (ops[2].imm << sh)
        elif m == 'orr' and len(ops) == 3 and md.reg_name(ops[1].reg) in ('xzr', 'wzr') and imm:
            regs[dst] = imm[0]
        elif m in ('bl', 'blr'):
            for r in list(regs):
                if r in ['x%d' % i for i in range(19)]: regs.pop(r)
        else:
            # any other instruction writing dst invalidates it (conservative)
            if m not in ('cmp', 'cmn', 'tst', 'b', 'cbz', 'cbnz', 'tbz', 'tbnz', 'ret', 'br') and not m.startswith('b.'):
                regs.pop(dst, None)
    cache[fa] = res; return res
TY = {1: 'unsigned char', 2: 'unsigned short', 4: 'unsigned int', 8: 'unsigned long long'}
pat = re.compile(r'\(\*\(volatile (unsigned char|unsigned short) \*\)0x([0-9A-Fa-f]+)ULL\)')
stats = collections.Counter(); unresolved = []
for root, _, files in os.walk(SRC):
    for f in files:
        if not f.endswith('.c'): continue
        p = os.path.join(root, f); lines = open(p, encoding='utf-8').read().split('\n'); fa = None; changed = False
        for i, l in enumerate(lines):
            mm = re.match(r'// Original: 0x([0-9a-f]+)', l)
            if mm: fa = int(mm.group(1), 16)
            def rep(m):
                global changed
                cur = m.group(1); a = int(m.group(2), 16)
                w = widths(fa) if fa else None
                ws = (w or {}).get(a)
                if not ws or len(ws) != 1:
                    unresolved.append('%s:%d 0x%x %s in fn %s' % (os.path.relpath(p, SRC), i + 1, a, sorted(ws) if ws else None, hex(fa) if fa else None))
                    stats['unresolved'] += 1; return m.group(0)
                t = TY[ws.pop() if False else next(iter(ws))]
                stats['same' if t == cur else 'fixed'] += 1
                if t != cur: changed = True
                return '(*(volatile %s *)0x%sULL)' % (t, m.group(2))
            nl = pat.sub(rep, l)
            if nl != l: lines[i] = nl; changed = True
        if changed and APPLY: open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines))
print(dict(stats))
print('\n'.join(unresolved))
