import sys, os, re, collections
sys.setrecursionlimit(100000)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dw
D = dw.load(os.path.dirname(os.path.abspath(__file__)))
TAGS = {"DW_TAG_structure_type": "struct", "DW_TAG_union_type": "union", "DW_TAG_enumeration_type": "enum"}
RESERVED_TYPEDEFS = set()
# ---- canonical naming for aggregates
canon = {}   # (kind,name) -> DIE (definition)
tagname = {} # die off -> tag string
typedef_of_anon = {}
for d in D.values():
    if d.tag == "DW_TAG_typedef":
        t = d.attrs.get("DW_AT_type")
        if isinstance(t, int) and t in D and D[t].tag in TAGS and D[t].name() is None:
            typedef_of_anon.setdefault(t, d.name())
def agg_tag(d):
    if d.off in tagname: return tagname[d.off]
    n = d.name()
    if n is None:
        tn = typedef_of_anon.get(d.off)
        n = ("__anon_" + tn) if tn else ("__anon_%x" % d.off)
    tagname[d.off] = n
    return n
def is_def(d): return "DW_AT_declaration" not in d.attrs
for d in D.values():
    if d.tag in TAGS and is_def(d):
        k = (TAGS[d.tag], agg_tag(d))
        if k not in canon: canon[k] = d
enum_sig = {}
def esig(d): return tuple(c.name() for c in d.children if c.tag == "DW_TAG_enumerator")
for d in sorted(D.values(), key=lambda x: (x.name() is None, x.off)):
    if d.tag == "DW_TAG_enumeration_type" and is_def(d):
        enum_sig.setdefault(esig(d), d)
def resolve_agg(d):
    if d.tag == "DW_TAG_enumeration_type" and is_def(d):
        return enum_sig.get(esig(d), d)
    k = (TAGS[d.tag], agg_tag(d)); return canon.get(k, d)
# ---- size/alignment
def T(off): return D[off] if isinstance(off, int) else None
def strip(d):
    while d is not None and d.tag in ("DW_TAG_typedef", "DW_TAG_const_type", "DW_TAG_volatile_type", "DW_TAG_restrict_type"):
        d = T(d.attrs.get("DW_AT_type"))
    return d
def arr_dims(d):
    dims = []
    for c in d.children:
        if c.tag == "DW_TAG_subrange_type":
            if "DW_AT_count" in c.attrs: dims.append(c.attrs["DW_AT_count"])
            elif "DW_AT_upper_bound" in c.attrs: dims.append(c.attrs["DW_AT_upper_bound"] + 1)
            else: dims.append(0)
    return dims
def size_of(d):
    d0 = d; d = strip(d)
    if d is None: return 0
    if d.tag in TAGS: d = resolve_agg(d); return d.attrs.get("DW_AT_byte_size", 0)
    if d.tag == "DW_TAG_base_type": return d.attrs["DW_AT_byte_size"]
    if d.tag in ("DW_TAG_pointer_type", "DW_TAG_subroutine_type"): return 8
    if d.tag == "DW_TAG_array_type":
        n = 1
        for x in arr_dims(d): n *= x
        return n * size_of(T(d.attrs["DW_AT_type"]))
    return 0
def align_of(d):
    d = strip(d)
    if d is None: return 1
    if d.tag in ("DW_TAG_base_type", "DW_TAG_pointer_type", "DW_TAG_enumeration_type"):
        return max(1, min(8, size_of(d)))
    if d.tag == "DW_TAG_array_type": return align_of(T(d.attrs["DW_AT_type"]))
    if d.tag in ("DW_TAG_structure_type", "DW_TAG_union_type"):
        d = resolve_agg(d); a = 1
        for m in d.children:
            if m.tag == "DW_TAG_member": a = max(a, align_of(T(m.attrs["DW_AT_type"])))
        return a
    return 1
# ---- rendering
BASEMAP = {"_Bool": "_Bool", "long unsigned int": "unsigned long long", "long int": "long long", "unsigned long": "unsigned long long", "long": "long long", "long signed int": "long long"}
def ident(n):
    return n
def render(off, decl=""):
    d = T(off)
    if d is None: return ("void " + decl).strip()
    t = d.tag
    if t == "DW_TAG_base_type": return (BASEMAP.get(d.name(), d.name()) + " " + decl).strip()
    if t == "DW_TAG_typedef": return (ident(d.name()) + " " + decl).strip()
    if t in TAGS: return ("%s %s %s" % (TAGS[t], agg_tag(resolve_agg(d)), decl)).strip()
    if t == "DW_TAG_const_type": return render(d.attrs.get("DW_AT_type"), ("const " + decl).strip()) if False else _cv(d, "const", decl)
    if t == "DW_TAG_volatile_type": return _cv(d, "volatile", decl)
    if t == "DW_TAG_restrict_type": return render(d.attrs.get("DW_AT_type"), decl)
    if t == "DW_TAG_pointer_type":
        inner = T(d.attrs.get("DW_AT_type"))
        nd = "*" + decl
        if inner is not None and inner.tag in ("DW_TAG_array_type", "DW_TAG_subroutine_type"): nd = "(" + nd + ")"
        return render(d.attrs.get("DW_AT_type"), nd)
    if t == "DW_TAG_array_type":
        return render(d.attrs["DW_AT_type"], decl + "".join("[%d]" % x if x else "[]" for x in arr_dims(d)))
    if t == "DW_TAG_subroutine_type":
        ps = []
        for c in d.children:
            if c.tag == "DW_TAG_formal_parameter": ps.append(render(c.attrs.get("DW_AT_type")))
            elif c.tag == "DW_TAG_unspecified_parameters": ps.append("...")
        if ps == ["..."]: ps = []
        if not ps: ps = ["void"] if d.attrs.get("DW_AT_prototyped") else []
        return render(d.attrs.get("DW_AT_type"), "%s(%s)" % (decl, ", ".join(ps)))
    return "/*?%s*/ void %s" % (t, decl)
def _cv(d, q, decl):
    inner = T(d.attrs.get("DW_AT_type"))
    if inner is not None and inner.tag == "DW_TAG_pointer_type":
        return render(d.attrs.get("DW_AT_type"), (q + " " + decl).strip())
    return q + " " + render(d.attrs.get("DW_AT_type"), decl)
# ---- emission with dependency ordering
out = []; done = set(); inprog = set(); enumerators = set(); typedef_done = {}
def need_complete(off):
    d = T(off)
    while d is not None:
        if d.tag in ("DW_TAG_const_type", "DW_TAG_volatile_type", "DW_TAG_restrict_type"):
            d = T(d.attrs.get("DW_AT_type")); continue
        if d.tag == "DW_TAG_typedef": emit_typedef(d); return
        if d.tag == "DW_TAG_array_type": d = T(d.attrs.get("DW_AT_type")); continue
        if d.tag in TAGS: emit_agg(resolve_agg(d)); return
        return
def need_names(off):
    # pointer/function: only names needed (typedefs must exist)
    d = T(off)
    while d is not None:
        if d.tag == "DW_TAG_typedef": emit_typedef(d, False); return
        if d.tag == "DW_TAG_subroutine_type":
            need_names(d.attrs.get("DW_AT_type"))
            for c in d.children:
                if c.tag == "DW_TAG_formal_parameter": need_names(c.attrs.get("DW_AT_type"))
            return
        if d.tag in TAGS:
            if d.tag == "DW_TAG_enumeration_type": emit_agg(resolve_agg(d))
            return
        if d.tag == "DW_TAG_array_type": deps(d.attrs.get("DW_AT_type")); return
        d = T(d.attrs.get("DW_AT_type"))
def strip_cv(d):
    while d is not None and d.tag in ("DW_TAG_const_type", "DW_TAG_volatile_type", "DW_TAG_restrict_type"):
        d = T(d.attrs.get("DW_AT_type"))
    return d
def deps(off, names_only=False):
    d = T(off)
    while d is not None:
        if d.tag == "DW_TAG_pointer_type": need_names(d.attrs.get("DW_AT_type")); return
        if d.tag == "DW_TAG_subroutine_type": need_names(d.off); return
        if d.tag == "DW_TAG_typedef": emit_typedef(d, complete=not names_only); return
        if d.tag in TAGS:
            if not names_only or d.tag == "DW_TAG_enumeration_type": emit_agg(resolve_agg(d))
            return
        d = T(d.attrs.get("DW_AT_type"))
EDK2_NAMES = {"UINT8","UINT16","UINT32","UINT64","INT8","INT16","INT32","INT64","UINTN","INTN","BOOLEAN","CHAR8","CHAR16","VOID","RETURN_STATUS","PHYSICAL_ADDRESS","GUID"}
VA = {"va_list", "__va_list", "__gnuc_va_list"}
def emit_typedef(d, complete=False):
    n = d.name()
    if n.startswith("__builtin"): return
    if n in EDK2_NAMES: return
    if n in VA:
        if n not in typedef_done:
            typedef_done[n] = d.off; out.append("typedef __builtin_va_list %s;" % n)
        return
    tgt = strip_cv(T(d.attrs.get("DW_AT_type")))
    if complete:
        if tgt is not None and tgt.tag in TAGS: emit_agg(resolve_agg(tgt))
        elif tgt is not None and tgt.tag == "DW_TAG_typedef": emit_typedef(tgt, True)
        elif tgt is not None and tgt.tag == "DW_TAG_array_type": deps(tgt.off)
    if n in typedef_done: return
    typedef_done[n] = d.off
    if tgt is not None and tgt.tag == "DW_TAG_enumeration_type": emit_agg(resolve_agg(tgt))
    elif tgt is not None and tgt.tag in TAGS: pass
    else: deps(d.attrs.get("DW_AT_type"), names_only=not complete)
    out.append("typedef %s;" % render(d.attrs.get("DW_AT_type"), n))
def anon_type(m):
    if m.name(): return None
    t = strip_cv(T(m.attrs.get("DW_AT_type")))
    if t is not None and t.tag in ("DW_TAG_structure_type", "DW_TAG_union_type") and t.name() is None and t.off not in typedef_of_anon:
        return t
    return None
def anon_inline(t, ind="  "):
    ls = []
    for c in t.children:
        if c.tag != "DW_TAG_member": continue
        bs = c.attrs.get("DW_AT_bit_size")
        ls.append(ind + "  %s%s;" % (member_decl(c, c.name() or ("__u%x" % c.off), ind + "  "), (" : %d" % bs) if bs else ""))
    return TAGS[t.tag] + " {" + chr(10) + chr(10).join(ls) + chr(10) + ind + "  }"
def member_decl(m, mn, ind="  "):
    at = anon_type(m)
    if at is not None:
        return anon_inline(at, ind)
    return render(m.attrs.get("DW_AT_type"), mn)
def emit_agg(d):
    if d.off in done or d.off in inprog: return
    kind = TAGS[d.tag]; name = agg_tag(d)
    inprog.add(d.off)
    if kind == "enum":
        sz = d.attrs.get("DW_AT_byte_size", 4)
        items = []
        for c in d.children:
            if c.tag != "DW_TAG_enumerator": continue
            en = c.name(); v = c.attrs.get("DW_AT_const_value")
            if en in enumerators: items.append("  /* dup %s = %s */" % (en, v)); continue
            enumerators.add(en); items.append("  %s = %s," % (en, v))
        under = {1: " : unsigned char", 2: " : unsigned short", 8: " : unsigned long long"}.get(sz, "")
        if sz == 4:
            vals = [c.attrs.get("DW_AT_const_value") for c in d.children if c.tag == "DW_TAG_enumerator"]
            if any(isinstance(v, int) and v > 0x7fffffff for v in vals): under = " : unsigned int"
        out.append("enum %s%s {\n%s\n};" % (name, under, "\n".join(items) if items else "  __%s_empty = 0," % name))
        done.add(d.off); inprog.discard(d.off); return
    mems = [m for m in d.children if m.tag == "DW_TAG_member"]
    for m in mems: deps(m.attrs.get("DW_AT_type"))
    size = d.attrs.get("DW_AT_byte_size", 0)
    lines = []; cur = 0; packed = False; pad = 0; bitbase = None
    asserts = []
    if kind == "struct":
        for m in mems:
            mt = m.attrs.get("DW_AT_type"); mo = m.attrs.get("DW_AT_data_member_location", 0)
            mn = m.name() or ("__u%x" % m.off)
            bs = m.attrs.get("DW_AT_bit_size")
            if bs is not None:
                lines.append("  %s : %d;" % (render(mt, mn), bs)); bitbase = True
                continue
            if not isinstance(mo, int): mo = 0
            al = align_of(T(mt)); natural = (cur + al - 1) // al * al
            if mo > cur and natural != mo:
                if natural > mo: packed = True
                if mo > cur and natural != mo:
                    lines.append("  unsigned char __pad%d[%d];" % (pad, mo - cur)); pad += 1
            elif natural > mo:
                packed = True
            lines.append("  %s;" % member_decl(m, mn))
            if m.name(): asserts.append("_Static_assert(__builtin_offsetof(struct %s, %s) == 0x%x, \"%s.%s\");" % (name, mn, mo, name, mn))
            cur = mo + size_of(T(mt))
        if not bitbase and size >= cur:
            al = align_of(d); nat = (cur + al - 1) // al * al
            if nat > size: packed = True
            if size > cur and nat != size: lines.append("  unsigned char __pad%d[%d];" % (pad, size - cur))
    else:
        for m in mems:
            mn = m.name() or ("__u%x" % m.off)
            bs = m.attrs.get("DW_AT_bit_size")
            lines.append("  %s%s;" % (member_decl(m, mn), (" : %d" % bs) if bs else ""))
    attr = ""
    if packed:
        k = 8
        while k > 1:
            ok = size % k == 0 if size else True
            for m in mems:
                mo = m.attrs.get("DW_AT_data_member_location", 0)
                if isinstance(mo, int) and m.attrs.get("DW_AT_bit_size") is None and mo % min(k, align_of(T(m.attrs.get("DW_AT_type")))) != 0: ok = False
            if ok and k <= align_of(d): break
            k //= 2
        attr = " __attribute__((packed, aligned(%d)))" % k
    out.append("%s %s {\n%s\n}%s;" % (kind, name, "\n".join(lines), attr))
    if size: out.append("_Static_assert(sizeof(%s %s) == 0x%x, \"%s\");" % (kind, name, size, name))
    out.extend(asserts)
    done.add(d.off); inprog.discard(d.off)
# forward decls
fwd = []
seen = set()
for (k, n), d in canon.items():
    if k in ("struct", "union") and (k, n) not in seen: seen.add((k, n)); fwd.append("%s %s;" % (k, n))
for d in D.values():
    if d.tag in TAGS and not is_def(d):
        k = (TAGS[d.tag], agg_tag(d))
        if k not in seen and k[0] != "enum": seen.add(k); fwd.append("%s %s;" % k)
for (k, n), d in canon.items(): emit_agg(resolve_agg(d))
for d in D.values():
    if d.tag == "DW_TAG_typedef": emit_typedef(d)
# C++-style tag aliases: the ported code names aggregates without the tag keyword
alias = []
idents = set(typedef_done) | {d.name() for d in D.values() if d.tag in ("DW_TAG_subprogram", "DW_TAG_variable") and d.name()}
for (k, n), d in canon.items():
    if n.startswith("__anon_") or n in idents: continue
    alias.append("typedef %s %s %s;" % (k, n, n)); idents.add(n)
for sig, d in enum_sig.items():
    n = agg_tag(d)
    if n.startswith("__anon_") or n in idents: continue
    alias.append("typedef enum %s %s;" % (n, n)); idents.add(n)
out.append(chr(10).join(alias))
with open(sys.argv[1], "w") as f:
    f.write("/* Generated from SC8180X hyp.elf DWARF by dw2h.py. Do not edit. */\n#ifndef QHYP_TYPES_H_\n#define QHYP_TYPES_H_\n\n")
    f.write("\n".join(fwd) + "\n\n" + "\n\n".join(out) + "\n\n#endif\n")
print(len(out), "decls")
