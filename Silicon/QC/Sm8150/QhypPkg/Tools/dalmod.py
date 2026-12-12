# Decode the hypervisor OEM DAL property image from a devcfg.mbn (64-bit ELF).
import struct
def segments(d):
    phoff, = struct.unpack_from('<Q', d, 0x20); phentsize, phnum = struct.unpack_from('<HH', d, 0x36)
    for i in range(phnum):
        t, fl, off, va, pa, fsz, msz, al = struct.unpack_from('<IIQQQQQQ', d, phoff + i*phentsize)
        if t == 1: yield va, d[off:off+fsz]
def decode(path):
    d = open(path, 'rb').read()
    for base, seg in segments(d):
        if not (0x80000000 <= base < 0x90000000): continue
        r = try_decode(base, seg)
        if r: return r
def try_decode(base, seg):
    def q(a): return struct.unpack_from('<Q', seg, a - base)[0]
    def u(a): return struct.unpack_from('<I', seg, a - base)[0]
    def inseg(a): return base <= a < base + len(seg)
    def cs(a): o = a - base; return seg[o:seg.index(b'\0', o)].decode()
    soc, props = u(base), q(base + 8)
    if not inseg(props): return None
    pb, sp, ndev, devs = q(props), q(props+8), u(props+16), q(props+24)
    if not inseg(pb): return None
    blob_hdr = struct.unpack_from('<6I', seg, pb - base)
    ln, no, so, bo, uo, nd = blob_hdr
    if no != 0x20: return None
    blob = seg[pb-base:pb-base+ln]
    def nm(o): return blob[no+o:blob.index(b'\0', no+o)].decode()
    structs = []
    if sp:
        k = 0
        while True:
            sz, p = u(sp+16*k), q(sp+16*k+8)
            if not sz and not p: break
            structs.append((sz, p)); k += 1
    ends = sorted(set(p for _, p in structs) | {pb, sp, devs, base + len(seg)} | set(q(devs+0x28*k) for k in range(ndev)))
    def slen(p): return min(e for e in ends if e > p) - p
    devices = []
    dirs = [struct.unpack_from('<II', blob, 0x18 + 8*k) for k in range(nd)]
    for k in range(ndev):
        e = devs + 0x28*k
        devices.append(('str', cs(q(e)), u(e+8), u(e+12)))
    for did, off in dirs:
        devices.append(('id', did, None, off))
    out = []
    for kind, name, h, off in devices:
        props_ = []
        o = off
        while True:
            tn, = struct.unpack_from('<I', blob, o); o += 4
            if tn == 0xFF00FF00: break
            v, = struct.unpack_from('<I', blob, o); o += 4
            t = tn >> 24; n = nm(tn & 0x7fffff)
            if t == 0x02: props_.append((n, 'u32', v))
            elif t == 0x14:
                cnt, = struct.unpack_from('<I', blob, uo+v)
                props_.append((n, 'u32seq', list(struct.unpack_from('<%dI' % (cnt+1), blob, uo+v+4))))
            elif t == 0x12:
                sz, p = structs[v]; L = slen(p)
                props_.append((n, 'struct', (v, sz, list(struct.unpack_from('<%dI' % (L//4), seg, p-base)))))
            else: raise Exception('unsupported type %#x for %s' % (t, n))
        out.append((kind, name, h, props_))
    return dict(soc=soc, devices=out, nstructs=len(structs))
