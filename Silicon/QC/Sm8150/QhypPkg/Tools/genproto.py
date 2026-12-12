import sys, os, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.setrecursionlimit(100000)
import dw
H = os.path.dirname(os.path.abspath(__file__)); D = dw.load(H)
exec(open(os.path.join(H, "dw2h.py")).read().split("# ---- emission")[0].split("import dw\n")[1].replace("D = dw.load(os.path.dirname(os.path.abspath(__file__)))", ""))
OUT = sys.argv[1]
pub = []; per = collections.defaultdict(list); seen = set(); seen_s = set()
for x in sorted(D.values(), key=lambda q: q.off):
    if x.tag != "DW_TAG_subprogram" or x.name() is None: continue
    if "DW_AT_abstract_origin" in x.attrs or "DW_AT_specification" in x.attrs: continue
    ps = []
    for c in x.children:
        if c.tag == "DW_TAG_formal_parameter": ps.append(render(c.attrs.get("DW_AT_type"), c.name() or "__noname"))
        elif c.tag == "DW_TAG_unspecified_parameters": ps.append("...")
    if ps == ["..."]: ps = []
    if not ps: ps = ["void"]
    proto = render(x.attrs.get("DW_AT_type"), "%s(%s)" % (x.name(), ", ".join(ps))) + ";"
    cu = x.cu.name().split("/b/trustzone_images/")[-1]
    if x.attrs.get("DW_AT_external"):
        if x.name() in seen: continue
        seen.add(x.name()); pub.append(proto)
    else:
        if (cu, x.name()) in seen_s: continue
        seen_s.add((cu, x.name())); per[cu].append(("static " + proto) if "inline" not in proto else proto)
open(os.path.join(OUT, "_protos.h"), "w").write("\n".join(pub) + "\n")
for cu, l in per.items(): open(os.path.join(OUT, cu.replace("/", "__") + ".static_protos.h"), "w").write("\n".join(l) + "\n")
print(len(pub), "public;", sum(len(v) for v in per.values()), "static")
