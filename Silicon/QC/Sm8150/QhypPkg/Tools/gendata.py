# Generate C definitions (with initializers) for every DWARF global of hyp.elf.
import sys, os, re, struct, bisect, collections, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.setrecursionlimit(100000)
import dw
H = os.path.dirname(os.path.abspath(__file__))
D = dw.load(H)
exec(open(os.path.join(H, "dw2h.py")).read().split("# ---- emission")[0].split("import dw\n")[1].replace("D = dw.load(os.path.dirname(os.path.abspath(__file__)))", ""))
ELF = sys.argv[1]; OUT = sys.argv[2]
d = open(ELF, "rb").read()
shoff, = struct.unpack_from("<Q", d, 0x28); shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x3a)
secs = [struct.unpack_from("<IIQQQQIIQQ", d, shoff + i * shentsize) for i in range(shnum)]
shstr = secs[shstrndx][4]
def secname(s): o = shstr + s[0]; return d[o:d.index(b"\0", o)].decode()
LOADED = [(s[3], s[3] + s[5], s[1] != 8, s[4], secname(s)) for s in secs if s[3]]
def secof(a):
    for lo, hi, prog, fo, nm in LOADED:
        if lo <= a < hi: return (lo, hi, prog, fo, nm)
def rd(a, n):
    s = secof(a)
    if not s or not s[2]: return b"\0" * n
    o = s[3] + a - s[0]; return d[o:o + n]
# ELF symbols
esyms = []
for s in secs:
    if s[1] == 2:
        strt = secs[s[6]]
        for j in range(s[5] // 24):
            n, info, oth, shn, val, size = struct.unpack_from("<IBBHQQ", d, s[4] + j * 24)
            no = strt[4] + n; nm = d[no:d.index(b"\0", no)].decode(errors="replace")
            typ = info & 0xf
            if typ in (1, 2) and val: esyms.append((val, size, nm, typ))
FUNCS = {v: nm for v, sz, nm, t in esyms if t == 2}
# DWARF variables
vars_ = []
for x in D.values():
    if x.tag != "DW_TAG_variable": continue
    loc = x.attrs.get("DW_AT_location")
    if not (isinstance(loc, str) and "DW_OP_addr" in loc): continue
    a = int(re.search(r"DW_OP_addr 0x([0-9a-f]+)", loc).group(1), 16)
    vars_.append((a, x))
vars_.sort(key=lambda t: t[0])
ELFNAME = {}
for v_, sz_, nm_, t_ in esyms:
    if t_ == 1: ELFNAME.setdefault(v_, nm_.replace(".", "_"))
def cname(x):
    loc_ = x.attrs.get("DW_AT_location")
    a_ = int(re.search(r"DW_OP_addr 0x([0-9a-f]+)", loc_).group(1), 16)
    if a_ in ELFNAME: return ELFNAME[a_]
    n = x.name()
    if x.parent is not None and x.parent.tag in ("DW_TAG_subprogram", "DW_TAG_lexical_block"):
        p = x.parent
        while p.tag != "DW_TAG_subprogram": p = p.parent
        n = "%s_%s" % (p.name(), n)
    return n
# address index: variables + objects + funcs
idx = []
for a, x in vars_: idx.append((a, max(1, size_of(T(x.attrs.get("DW_AT_type")))), cname(x), x))
known = {a for a, *_ in idx}
for v, sz, nm, t in esyms:
    if v not in known: idx.append((v, max(sz, 1), nm, None))
idx.sort(key=lambda t: t[0]); starts = [t[0] for t in idx]
def cstr_at(a):
    s = secof(a)
    if not s or not s[2]: return None
    o = s[3] + a - s[0]; e = d.find(b"\0", o)
    if e < 0 or e - o > 4096: return None
    b = d[o:e]
    if all(32 <= c < 127 or c in (9, 10, 13) for c in b): return b.decode()
    return None
def cesc(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t") + '"'
unresolved = []; refs = []; cur_cu = [None]; elfonly = collections.OrderedDict()
def ptr_expr(v, ptype, owner):
    if v == 0: return "0"
    tgt = strip(T(ptype.attrs.get("DW_AT_type"))) if ptype is not None else None
    if v in FUNCS and (tgt is None or tgt.tag == "DW_TAG_subroutine_type" or True) and secof(v) and secof(v)[4].startswith(("HYP_CODE", "EL2", "LOW", "CMMU", "HYPENTRY", ".text")):
        if v in FUNCS: return "(void *)%s" % FUNCS[v] if tgt is None or tgt.tag != "DW_TAG_subroutine_type" else FUNCS[v]
    i = bisect.bisect_right(starts, v) - 1
    if i >= 0:
        a, sz, nm, x = idx[i]
        if a <= v < a + sz or (v == a):
            off = v - a
            refs.append((cur_cu[0], nm))
            if x is None and nm not in FUNCS.values():
                elfonly.setdefault(nm, (a, sz, tgt, cur_cu[0]))
            if off == 0: return "&%s" % nm
            # array element?
            if x is not None:
                xt = strip(T(x.attrs.get("DW_AT_type")))
                if xt is not None and xt.tag == "DW_TAG_array_type":
                    es = size_of(T(xt.attrs["DW_AT_type"]))
                    if es and off % es == 0 and len(arr_dims(xt)) == 1: return "&%s[%d]" % (nm, off // es)
            return "(void *)((unsigned char *)&%s + 0x%x)" % (nm, off)
    s = cstr_at(v)
    if s is not None and (tgt is None or (tgt.tag == "DW_TAG_base_type" and "char" in (tgt.name() or ""))):
        return cesc(s)
    if s is not None: return "(void *)%s" % cesc(s)
    unresolved.append((owner, hex(v)))
    return "(void *)0x%xULL" % v
def initv(t, a, owner, depth=0):
    """returns initializer string for object of type DIE t at address a"""
    t0 = t; t = strip(t)
    if t is None: return "0"
    sz = size_of(t)
    raw = rd(a, sz) if sz else b""
    if t.tag in ("DW_TAG_base_type", "DW_TAG_enumeration_type"):
        enc = t.attrs.get("DW_AT_encoding", "")
        v = int.from_bytes(raw, "little", signed=("signed" in str(enc) and "unsigned" not in str(enc)))
        if t.tag == "DW_TAG_enumeration_type":
            v = int.from_bytes(raw, "little", signed=False)
            for c in resolve_agg(t).children:
                if c.tag == "DW_TAG_enumerator" and c.attrs.get("DW_AT_const_value") == v and c.name() in enumerators_ok: return c.name()
            return "0x%x" % v if v > 9 else str(v)
        if "float" in str(enc):
            return repr(struct.unpack("<f" if sz == 4 else "<d", raw)[0])
        if v < 0: return str(v)
        return ("0x%x" % v if v > 9 else str(v)) + ("ULL" if sz == 8 and v > 0x7fffffff else "")
    if t.tag == "DW_TAG_pointer_type":
        return ptr_expr(int.from_bytes(raw, "little"), t, owner)
    if t.tag == "DW_TAG_subroutine_type": return "0"
    if t.tag == "DW_TAG_array_type":
        dims = arr_dims(t); et = T(t.attrs["DW_AT_type"]); es = size_of(et)
        if len(dims) > 1:
            # treat as array of sub-arrays
            sub = dims[1:]; n = dims[0]; stride = sz // n if n else 0
            items = [init_subarr(et, sub, a + i * stride, owner, depth) for i in range(n)]
        else:
            n = dims[0]
            se = strip(et)
            if se is not None and se.tag == "DW_TAG_base_type" and es == 1 and "char" in (se.name() or ""):
                b = raw.rstrip(b"\0")
                if b and all(32 <= c < 127 or c in (9, 10) for c in b) and len(b) < n: return cesc(b.decode())
            items = [initv(et, a + i * es, owner, depth + 1) for i in range(n)]
        while items and items[-1] in ("0", "{0}", "{ 0 }"): items.pop()
        if not items: return "{0}"
        return wrap(items, depth)
    if t.tag in ("DW_TAG_structure_type", "DW_TAG_union_type"):
        t = resolve_agg(t)
        if not any(raw): return "{0}"
        mems = [m for m in t.children if m.tag == "DW_TAG_member"]
        if t.tag == "DW_TAG_union_type":
            best = max(mems, key=lambda m: size_of(T(m.attrs.get("DW_AT_type"))))
            return "{ .%s = %s }" % (best.name(), initv(T(best.attrs["DW_AT_type"]), a, owner, depth + 1))
        items = []
        for m in mems:
            mo = m.attrs.get("DW_AT_data_member_location", 0)
            if not isinstance(mo, int): mo = 0
            mt = T(m.attrs.get("DW_AT_type"))
            bs = m.attrs.get("DW_AT_bit_size")
            if bs is not None:
                if "DW_AT_data_bit_offset" in m.attrs: bo = m.attrs["DW_AT_data_bit_offset"]
                else:
                    bsz = m.attrs.get("DW_AT_byte_size", size_of(mt))
                    bo = mo * 8 + bsz * 8 - m.attrs.get("DW_AT_bit_offset", 0) - bs
                v = (int.from_bytes(rd(a, sz), "little") >> bo) & ((1 << bs) - 1)
                if v: items.append(".%s = 0x%x" % (m.name(), v))
                continue
            iv = initv(mt, a + mo, owner, depth + 1)
            if iv not in ("0", "{0}"):
                if m.name(): items.append(".%s = %s" % (m.name(), iv))
                elif iv.startswith("{") and iv.endswith("}"): items.append(iv[1:-1].strip())
                else: items.append(iv)
        if not items: return "{0}"
        return wrap(items, depth)
    return "0"
def init_subarr(et, dims, a, owner, depth):
    es = size_of(et)
    if len(dims) == 1:
        items = [initv(et, a + i * es, owner, depth + 1) for i in range(dims[0])]
    else:
        stride = es
        for x in dims[1:]: stride *= x
        items = [init_subarr(et, dims[1:], a + i * stride, owner, depth + 1) for i in range(dims[0])]
    while items and items[-1] in ("0", "{0}"): items.pop()
    return wrap(items, depth) if items else "{0}"
def wrap(items, depth):
    one = "{ " + ", ".join(items) + " }"
    if len(one) < 100 and "\n" not in one: return one
    ind = "  " * (depth + 1)
    return "{\n" + ",\n".join(ind + i.replace("\n", "\n  ") for i in items) + "\n" + "  " * depth + "}"
# enumerator names valid in the generated header
enumerators_ok = set()
for s_ in open(sys.argv[3]).read().splitlines():
    m = re.match(r"\s+(\w+) = ", s_)
    if m: enumerators_ok.add(m.group(1))
# per-CU emission
percu = collections.OrderedDict(); seen = set(); globals_h = []; fwd = collections.OrderedDict()
def cuname(x): return x.cu.name().split("/b/trustzone_images/")[-1]
# pass 1: collect cross-CU references
var_cu = {}
for a, x in vars_:
    if x.attrs.get("DW_AT_declaration"): continue
    var_cu.setdefault(cname(x), cuname(x))
for a, x in vars_:
    if x.attrs.get("DW_AT_declaration"): continue
    cur_cu[0] = cuname(x); t = T(x.attrs.get("DW_AT_type")); s_ = secof(a)
    if s_ and s_[2]: initv(t, a, cname(x))
promote = {nm for c, nm in refs if nm in var_cu and var_cu[nm] != c}
unresolved.clear()
for a, x in vars_:
    if x.attrs.get("DW_AT_declaration"): continue
    nm = cname(x)
    key = (nm, a)
    if key in seen: continue
    seen.add(key)
    t = T(x.attrs.get("DW_AT_type"))
    ext = bool(x.attrs.get("DW_AT_external")) or nm in promote
    cur_cu[0] = cuname(x)
    s = secof(a); sn = s[4] if s else "?"
    decl = render(x.attrs.get("DW_AT_type"), nm)
    if s and s[2]:
        iv = initv(t, a, nm)
    else: iv = None
    st = "" if ext else "static "
    line = "/* 0x%x %s */\n%s%s%s;" % (a, sn, st, decl, (" = " + iv) if iv not in (None, "0", "{0}") else "")
    percu.setdefault(cuname(x), []).append(line)
    if not ext: fwd.setdefault(cuname(x), []).append("static %s;" % decl)
    if ext: globals_h.append("extern %s;" % decl)
# ELF-only objects referenced from data: define them from the pointee type
done_e = set()
while True:
    todo = [(k, v) for k, v in elfonly.items() if k not in done_e]
    if not todo: break
    for nm, (a, sz, et, cu) in todo:
        done_e.add(nm); cur_cu[0] = cu
        es = size_of(et) if et is not None and et.tag != "DW_TAG_subroutine_type" else 0
        if not es or sz % es:
            items = [str(b) for b in rd(a, sz)]
            while items and items[-1] == "0": items.pop()
            line = "/* 0x%x ELF-only, %d bytes */" % (a, sz) + chr(10) + "static const unsigned char %s[%d] = %s;" % (nm, sz, wrap(items, 0) if items else "{0}")
            fdecl = "static const unsigned char %s[%d];" % (nm, sz)
        else:
            n = sz // es
            items = [initv(et, a + i * es, nm, 1) for i in range(n)]
            while items and items[-1] in ("0", "{0}"): items.pop()
            decl = render(et.off, "%s[%d]" % (nm, n))
            line = "/* 0x%x ELF-only, %d x %d bytes */" % (a, n, es) + chr(10) + "static %s = %s;" % (decl, wrap(items, 0) if items else "{0}")
            fdecl = "static %s;" % decl
        percu.setdefault(cu, []).append(line); fwd.setdefault(cu, []).append(fdecl)
os.makedirs(OUT, exist_ok=True)
for cu, lines in percu.items():
    open(os.path.join(OUT, cu.replace("/", "__") + ".data.c"), "w").write("\n".join(fwd.get(cu, [])) + "\n\n" + "\n\n".join(lines) + "\n")
open(os.path.join(OUT, "_globals.h"), "w").write("\n".join(globals_h) + "\n")
open(os.path.join(OUT, "_unresolved.txt"), "w").write("\n".join("%s %s" % u for u in unresolved) + "\n")
print(len(seen), "vars;", len(unresolved), "unresolved pointers")
