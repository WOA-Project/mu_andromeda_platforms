import re, os, sys, collections
base = sys.argv[1]
cus = []  # (path, [addrs])
cur = None
for line in open(os.path.join(base, "re/cus.txt")):
    m = re.match(r"\s*[0-9a-f]+\s+\d+\s+(\S+\.c)\s*$", line)
    if m:
        cur = (m.group(1), []); cus.append(cur); continue
    m = re.match(r"\s+([0-9a-f]{8})\s+[0-9a-f]+\s+(\S+)", line)
    if m and cur: cur[1].append(int(m.group(1), 16))
a2cu = {}
for p, al in cus:
    for a in al: a2cu[a] = p
src = open(os.path.join(base, "ida_out/hyp_mmio.c"), encoding="utf-8").read()
parts = re.split(r"(?m)^//----- \(([0-9A-F]{16})\) -+\n", src)
hdr = parts[0]
blocks = collections.OrderedDict()
unk = []
for i in range(1, len(parts), 2):
    a = int(parts[i], 16); body = parts[i+1]
    cu = a2cu.get(a)
    if cu is None:
        cu = "_nocu"
        unk.append(a)
    blocks.setdefault(cu, []).append((a, body))
out = os.path.join(base, "split"); os.makedirs(out, exist_ok=True)
open(os.path.join(out, "_header.c"), "w", encoding="utf-8").write(hdr)
idx = open(os.path.join(out, "INDEX.txt"), "w")
for cu, bl in blocks.items():
    fn = cu.replace("/", "__")
    with open(os.path.join(out, fn), "w", encoding="utf-8") as f:
        for a, b in bl: f.write("//----- (%x)\n%s" % (a, b))
    lines = sum(b.count("\n") for a, b in bl)
    idx.write("%6d %4d %s\n" % (lines, len(bl), cu))
print("nocu:", " ".join("%x" % a for a in unk))
