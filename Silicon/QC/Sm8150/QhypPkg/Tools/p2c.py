# Convert per-CU Hex-Rays pseudocode + generated data into QHYP C source files.
# usage: p2c.py <scratch base> <out Src dir> <hyp.elf>
import sys, os, re, glob, struct

B, OUT, ELF = sys.argv[1], sys.argv[2], sys.argv[3]
SPLIT = os.path.join(B, "split")
GD = os.path.join(B, "gendata")
NL = "\n"

types_h = open(os.path.join(B, "gen_types.h")).read()
known = set(re.findall(r"\b([A-Za-z_]\w*)\b", types_h))
known |= set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", open(os.path.join(GD, "_protos.h")).read()))
known |= set(re.findall(r"\b([A-Za-z_]\w*)\b", open(os.path.join(GD, "_globals.h")).read()))
for f in glob.glob(os.path.join(GD, "*.static_protos.h")) + glob.glob(os.path.join(GD, "*.data.c")):
    known |= set(re.findall(r"\b([A-Za-z_]\w*)\b", open(f).read()))

# IDA data declarations (types for objects that have no DWARF entry)
hdr_c = open(os.path.join(SPLIT, "_header.c"), encoding="utf-8").read()
func_part, data_part = hdr_c.split("// Data declarations", 1)
IDADECL = {}
for m in re.finditer(r"(?ms)^([A-Za-z_][^;\n]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?:=\s*.*?)?);(?: // \w+)?$", data_part):
    IDADECL.setdefault(m.group(2), m.group(1))
ARRAY_DECL = {n for n, dcl in IDADECL.items() if re.search(r"\b%s\s*\[" % re.escape(n), dcl)}

# ELF symbols
d = open(ELF, "rb").read()
shoff, = struct.unpack_from("<Q", d, 0x28)
shentsize, shnum, _ = struct.unpack_from("<HHH", d, 0x3a)
secs = [struct.unpack_from("<IIQQQQIIQQ", d, shoff + i * shentsize) for i in range(shnum)]
ELFSYM = {}
for s in secs:
    if s[1] == 2:
        strt = secs[s[6]]
        for j in range(s[5] // 24):
            n, info, oth, shn, val, size = struct.unpack_from("<IBBHQQ", d, s[4] + j * 24)
            no = strt[4] + n
            nm = d[no:d.index(b"\x00", no)].decode(errors="replace").replace(".", "_")
            if val:
                ELFSYM.setdefault(nm, val)

def addr_of(n):
    m = re.match(r"^(?:byte|word|dword|qword|unk|xmmword|off|stru|asc|loc)_([0-9A-F]+)$", n)
    if m:
        return int(m.group(1), 16)
    if n in ELFSYM:
        return ELFSYM[n]
    if ("_" + n) in ELFSYM:
        return ELFSYM["_" + n]
    return None

def is_ext(a):
    return a < 0x85710000 or a >= 0x85A00000

MMIO_T = {"byte": "unsigned char", "word": "unsigned short", "dword": "unsigned int",
          "qword": "unsigned long long", "unk": "unsigned char", "xmmword": "__uint128_t"}
CASTW = (r"(?:_BYTE|_WORD|_DWORD|_QWORD|unsigned __int8|unsigned __int16|unsigned int|unsigned __int64|"
         r"__int8|__int16|int|__int64|char|unsigned __int128|uint32|uint32_t|uint64|uint64_t|uint8|uint16)")
ASM = {"TLBI ALLE2": "tlbi alle2", "TLBI ALLE1": "tlbi alle1", "TLBI ALLE1IS": "tlbi alle1is",
       "TLBI VMALLE1": "tlbi vmalle1", "WFI": "wfi", "WFE": "wfe", "SEV": "sev"}

def conv_body(t, review):
    def m1(m):
        ty, a = m.group(1), int(m.group(3), 16)
        if not is_ext(a):
            return m.group(0)
        return "(*(volatile %s *)0x%XULL)" % (ty, a)
    t = re.sub(r"\*\(\s*(%s)\s*\*\)&(byte|word|dword|qword|unk|xmmword)_([0-9A-F]+)\b" % CASTW, m1, t)

    def m2(m):
        a = int(m.group(2), 16)
        if not is_ext(a):
            return m.group(0)
        return "((volatile void *)0x%XULL)" % a
    t = re.sub(r"&(byte|word|dword|qword|unk|xmmword|off|stru)_([0-9A-F]+)\b", m2, t)

    def m3(m):
        a = int(m.group(2), 16)
        if not is_ext(a):
            return m.group(0)
        ty = MMIO_T.get(m.group(1), "unsigned char")
        if m.group(0) in ARRAY_DECL:
            return "((volatile %s *)0x%XULL)" % (ty, a)
        return "(*(volatile %s *)0x%XULL)" % (ty, a)
    t = re.sub(r"\b(byte|word|dword|qword|unk|xmmword)_([0-9A-F]+)\b", m3, t)

    t = re.sub(r"\bunsigned __int(8|16|32|64|128)\b",
               lambda m: {"8": "unsigned char", "16": "unsigned short", "32": "unsigned int",
                          "64": "unsigned long long", "128": "__uint128_t"}[m.group(1)], t)
    t = re.sub(r"\b__int(8|16|32|64|128)\b",
               lambda m: {"8": "char", "16": "short", "32": "int", "64": "long long", "128": "__int128_t"}[m.group(1)], t)
    t = re.sub(r"\b__(fastcall|cdecl|stdcall)\s+", "", t)
    t = re.sub(r"\b__noreturn\b", "QHYP_NORETURN", t)
    # Nested anonymous register views (Union::$hash::$hash) are 32-bit
    # registers: access them through the union's raw member.
    ANON = r"[A-Za-z_]\w*(?:::\$[0-9A-F]{32})+"
    if re.search(ANON, t):
        nl = []
        for line in t.split("\n"):
            if re.search(ANON, line):
                line = re.sub(r"\(" + ANON + r"\s*\*\)", "(volatile unsigned int *)", line)
                line = re.sub(ANON + r"\s*\*", "volatile unsigned int *", line)
                line = re.sub(ANON, "unsigned int", line)
                line = re.sub(r"(->|\.)formatted(?:\.\w+)+", r"\1raw", line)
            nl.append(line)
        t = "\n".join(nl)
    t = re.sub(r"\b[A-Za-z_]\w*::([A-Za-z_]\w*)", r"\1", t)
    t = re.sub(r"\b([A-Za-z_]\w*?)_0\b", lambda m: m.group(1) if m.group(1) in known else m.group(0), t)

    def ma(m):
        ins = re.sub(r"\s+", " ", m.group(1).strip())
        if ins in ASM:
            return '__asm__ volatile ("%s" ::: "memory")' % ASM[ins]
        review.append("inline asm: " + ins)
        return '__asm__ volatile ("/* QHYP-REVIEW: %s */")' % ins.replace('"', "'")
    t = re.sub(r"__asm\s*\{([^}]*)\}", ma, t)
    t = re.sub(r"[ \t]*// (?:weak|idb)\s*$", "", t, flags=re.M)
    t = re.sub(r"(;)[ \t]*// [^\n]*$", r"\1", t, flags=re.M)
    return t

# prototypes of functions that have no DWARF entry (assembly), from IDA
asm_protos = []
for line in func_part.splitlines():
    line = line.strip()
    if not line or line.startswith("//") or not line.endswith(";"):
        continue
    m = re.search(r"\b([A-Za-z_]\w*)\s*\(", line)
    if not m or m.group(1) in known:
        continue
    asm_protos.append(conv_body(line, []))
with open(os.path.join(B, "asm_protos.h"), "w") as f:
    f.write(NL.join(asm_protos) + NL)
for line in asm_protos:
    m = re.search(r"\b([A-Za-z_]\w*)\s*\(", line)
    known.add(m.group(1))

def split_params(p):
    out, depth, cur = [], 0, ""
    for ch in p:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out

def load_protos(path):
    r = {}
    if not os.path.exists(path):
        return r
    for line in open(path):
        line = line.strip().rstrip(";")
        m = re.search(r"\b([A-Za-z_]\w*)\(", line)
        if m:
            r[m.group(1)] = line
    return r
PUBP = load_protos(os.path.join(GD, "_protos.h"))
for _k in list(PUBP):
    PUBP[_k] = PUBP[_k]

def dwarf_signature(sig, cu_protos):
    m = re.search(r"\b([A-Za-z_]\w*)\s*\(", sig)
    if not m:
        return sig
    name = m.group(1)
    proto = cu_protos.get(name) or PUBP.get(name)
    if not proto:
        return sig
    pm = re.search(re.escape(name) + r"\((.*)\)\s*$", proto)
    if not pm:
        return sig
    if "__noname" in proto:
        return sig
    noreturn = "QHYP_NORETURN " if "QHYP_NORETURN" in sig else ""
    return noreturn + proto

HDR = "/** @file\n  QHYP port of %s (SC8180X hyp.elf, TZ.XF.5.7)%s.\n\n  SPDX-License-Identifier: BSD-2-Clause-Patent\n**/\n\n#include <Qhyp/QhypInternal.h>\n\n"
first_user = {}
for path in sorted(glob.glob(os.path.join(SPLIT, "*.c"))):
    cu = os.path.basename(path)
    if cu.startswith("_"):
        continue
    rel = cu.replace("__", "/")
    src = open(path, encoding="utf-8").read()
    funcs = re.split(r"(?m)^//----- \(([0-9a-f]+)\)\n", src)
    cu_protos = {k: v[len("static "):] if v.startswith("static ") else v
                 for k, v in load_protos(os.path.join(GD, cu + ".static_protos.h")).items()}
    body = []
    for i in range(1, len(funcs), 2):
        a = funcs[i]
        lines = funcs[i + 1].rstrip("\n").split("\n")
        rv = []
        keep = []
        for l in lines:
            if l.startswith("// "):
                if "using guessed type" not in l:
                    rv.append(re.sub(r"^// (?:[0-9A-F]{8}: )?", "", l))
                continue
            keep.append(l)
        t = conv_body(NL.join(keep), rv)
        bi = t.find("\n{")
        if bi > 0 and "@<" not in t[:bi]:
            t = dwarf_signature(t[:bi], cu_protos) + t[bi:]
        hdr = "// Original: 0x%s\n" % a
        for r in rv:
            hdr += "// QHYP-REVIEW: %s\n" % r
        if re.search(r"__usercall|__spoils|JUMPOUT|@<", t):
            hdr += "// QHYP-REVIEW: needs manual port\n"
        body.append(hdr + t.strip() + NL)
    code = NL.join(body)
    ids = set(re.findall(r"\b([A-Za-z_]\w*)\b", code))
    for i_ in sorted(ids):
        if i_ not in known and ("_" + i_) in known:
            code = re.sub(r"\b%s\b" % re.escape(i_), "_" + i_, code)
    inject = []
    for i_ in sorted(ids):
        if i_ in known or i_ not in IDADECL:
            continue
        a_ = addr_of(i_)
        if a_ is None or is_ext(a_):
            continue
        inject.append((i_, a_))
    data = os.path.join(GD, cu + ".data.c")
    sp = os.path.join(GD, cu + ".static_protos.h")
    o = os.path.join(OUT, os.path.dirname(rel))
    os.makedirs(o, exist_ok=True)
    with open(os.path.join(OUT, rel), "w", encoding="utf-8", newline=NL) as f:
        f.write(HDR % (rel, ""))
        if os.path.exists(sp):
            f.write("//\n// Local functions\n//\n" + open(sp).read() + NL)
        if os.path.exists(data):
            f.write("//\n// Data\n//\n" + conv_body(open(data).read(), []) + NL)
        if inject:
            f.write("//\n// Data without debug information (types and values from the decompiler)\n//\n")
            for i_, a_ in inject:
                owner = first_user.setdefault(i_, cu)
                dcl = conv_body(IDADECL[i_], [])
                if owner == cu:
                    f.write("/* 0x%x */\n%s;\n\n" % (a_, dcl))
                else:
                    f.write("extern %s;\n\n" % re.split(r"\s*=", dcl, 1)[0])
        f.write("//\n// Code\n//\n\n" + code)

for data in sorted(glob.glob(os.path.join(GD, "*.data.c"))):
    cu = os.path.basename(data)[:-len(".data.c")]
    if os.path.exists(os.path.join(SPLIT, cu)):
        continue
    rel = cu.replace("__", "/")
    os.makedirs(os.path.join(OUT, os.path.dirname(rel)), exist_ok=True)
    with open(os.path.join(OUT, rel), "w", encoding="utf-8", newline=NL) as f:
        f.write(HDR % (rel, ": data only"))
        sp = os.path.join(GD, cu + ".static_protos.h")
        if os.path.exists(sp):
            f.write(open(sp).read() + NL)
        f.write(conv_body(open(data).read(), []))
print("ok", len(asm_protos), "asm protos")
