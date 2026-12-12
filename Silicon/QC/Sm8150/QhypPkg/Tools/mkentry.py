# mkentry.py asm_gen.S out.S
# Turn the asm2s.py output into the buildable QhypEntry.S (CLANGPDB / COFF).
import sys, re
src = open(sys.argv[1], encoding='utf-8').read().split('\n')
LOCAL = {'loop', 'Lock', 'clearloop', 'Unreachable'}
out = []
labels = []
for l in src:
    m = re.match(r'^([A-Za-z_][A-Za-z0-9_]*):$', l)
    if m: labels.append(m.group(1))
glob = [n for n in labels if not re.match(r'^(L_[0-9a-f]+|SEQ\d+_[0-9a-f]+)$', n) and n not in LOCAL]

pending = []   # labels waiting for a following .balign
junk = re.compile(r'^\s*and\s+w24, w18, w18, lsr #22\s*$')
n_cold = 0
for i, l in enumerate(src):
    if junk.match(l):
        continue                                     # data filler in the stock vector page
    if re.match(r'^\s*// literal ', l):
        continue                                     # stock literal pool, re-emitted by the assembler
    m = re.match(r'^([A-Za-z_][A-Za-z0-9_]*):$', l)
    if m:
        if m.group(1) == 'EL2_vector_table':
            out.append('  .balign 0x800')
        pending.append(l); continue
    if l.strip() == '.balign 0x80':
        out.append(l); out.extend(pending); pending = []; continue
    out.extend(pending); pending = []
    l = l.replace('=hyp_stack_dynamic_top', '=QHYP_STACK_BOTTOM')
    l = l.replace('=hyp_log_area', '=QHYP_LOG_AREA')
    out.append(l.rstrip())
out.extend(pending)

# Cold-boot data region: stock passes Image$$HYP_RW$$Base (hyp_cpu_boot_state).
txt = '\n'.join(out)
old = '  bl       hyp_buff_region_init\n  ldr x0, =hyp_cpu_boot_state\n  ldr x1, =QHYP_LOG_AREA\n  bl       hyp_mm_cold_init\n'
new = ('  bl       hyp_buff_region_init\n'
       '  // Port: RW base is the first writable PE section (stock: Image$$HYP_RW$$Base)\n'
       '  bl       QhypGetRwBase\n  ldr x1, =QHYP_LOG_AREA\n  bl       hyp_mm_cold_init\n')
assert txt.count(old) == 1, 'cold init pattern'
txt = txt.replace(old, new)

hdr = '''/** @file
  Qhyp EL2 assembly: entry (hyp_main), EL2 vector table, SMC/abort paths,
  TZ communicator, cache/CPU/MMU helpers.

  Generated from SC8180X hyp.elf (TZ.XF.5.7) by re/asm2s.py + re/mkentry.py:
  instruction-for-instruction copy of the stock assembly regions with symbolic
  operands. Port changes:
    - literal pools are re-emitted by the assembler (ldr xN, =sym)
    - stack / DIAG log addresses come from QhypLayout.h
    - hyp_mm_cold_init gets the PE RW base from QhypGetRwBase()
    - vector table 0x800 aligned, entries 0x80 aligned

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypLayout.h>

  .text
  .p2align 12
'''
hdr += '  .globl _ModuleEntryPoint\n' + ''.join('  .globl %s\n' % n for n in glob) + '\n'
assert txt.startswith('hyp_main:\n')
txt = '// EDK2 IMAGE_ENTRY_POINT alias of hyp_main\n_ModuleEntryPoint:\n' + txt
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write(hdr + txt.rstrip() + '\n\n  .ltorg\n')
print(len(glob), 'globals')
