# splice.py <src.c> <replacement.c>
# Replacement file holds one or more functions, each starting with "// Original: 0xADDR".
# Each replaces the block in src from its marker up to the next "// Original:" marker
# (or the end of the file). A copy of the replacement is kept for re-application.
import sys, re
src, rep = sys.argv[1], sys.argv[2]
lines = open(src, encoding='utf-8').read().split('\n')
rtext = open(rep, encoding='utf-8').read().rstrip('\n').split('\n')
blocks, cur = [], None
for l in rtext:
    m = re.match(r'// Original: (0x[0-9a-fA-F]+)', l)
    if m:
        cur = [m.group(1).lower(), [l]]; blocks.append(cur)
    elif cur: cur[1].append(l)
for addr, body in blocks:
    idx = [i for i, l in enumerate(lines) if l.lower().startswith('// original: ' + addr)]
    if len(idx) != 1: sys.exit('marker %s found %d times' % (addr, len(idx)))
    s = idx[0]; e = s + 1
    while e < len(lines) and not lines[e].startswith('// Original: '): e += 1
    while body and body[-1] == '': body.pop()
    lines[s:e] = body + ['']
    print('replaced', addr)
open(src, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
