# Parse llvm-dwarfdump --debug-info text into DIE tree.
import re, pickle, os, sys
class DIE:
    __slots__ = ("off", "tag", "attrs", "children", "parent", "cu")
    def __init__(s, off, tag): s.off=off; s.tag=tag; s.attrs={}; s.children=[]; s.parent=None; s.cu=None
    def name(s): return s.attrs.get("DW_AT_name")
    def ref(s, a="DW_AT_type"):
        v = s.attrs.get(a); return v
    def __repr__(s): return "<%x %s %s>" % (s.off, s.tag, s.name())
hdr = re.compile(r"^0x([0-9a-f]{8}):(\s+)(DW_TAG_\w+|NULL)")
attr = re.compile(r"^\s+(DW_AT_\w+)\s+\((.*)\)\s*$")
def parse(path):
    dies = {}; stack = []; cu = None; cur = None
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = hdr.match(line)
            if m:
                off = int(m.group(1), 16); ind = len(m.group(2)); tag = m.group(3)
                depth = (ind - 1) // 2
                if tag == "NULL":
                    cur = None
                    continue
                d = DIE(off, tag); dies[off] = d
                while stack and stack[-1][0] >= depth: stack.pop()
                if stack: d.parent = stack[-1][1]; d.parent.children.append(d)
                if tag == "DW_TAG_compile_unit": cu = d
                d.cu = cu
                stack.append((depth, d)); cur = d
                continue
            if cur is None: continue
            m = attr.match(line)
            if m:
                k, v = m.group(1), m.group(2)
                if k in ("DW_AT_type", "DW_AT_specification", "DW_AT_abstract_origin", "DW_AT_sibling"):
                    mm = re.match(r"0x([0-9a-f]+)", v); v = int(mm.group(1), 16) if mm else v
                elif v.startswith('"') and v.endswith('"'):
                    v = v[1:-1]
                elif re.fullmatch(r"0x[0-9a-f]+", v): v = int(v, 16)
                elif re.fullmatch(r"-?\d+", v): v = int(v)
                cur.attrs[k] = v
    return dies
def load(base):
    pk = os.path.join(base, "dw.pkl")
    if os.path.exists(pk): return pickle.load(open(pk, "rb"))
    sys.setrecursionlimit(100000)
    d = parse(os.path.join(base, "dwarf_info.txt")); pickle.dump(d, open(pk, "wb"), protocol=4); return d
if __name__ == "__main__":
    d = load(os.path.dirname(os.path.abspath(__file__)))
    import collections
    print(len(d), collections.Counter(x.tag for x in d.values()).most_common(25))
