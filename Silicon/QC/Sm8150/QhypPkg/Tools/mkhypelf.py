#!/usr/bin/env python3
## @file
#  mkhypelf.py - package QhypImage.dll as a stock-shaped hyp.elf.
#
#  The stock boot chain (XBL loads hyp.mbn, TZ enters it at 0x85710000 on cold
#  and warm boot) consumes an ELF with a single RWX PT_LOAD segment:
#
#    vaddr = paddr = 0x85710000, entry = 0x85710000
#    filesz = code + initialised data, memsz up to the end of the carveout
#    region used by the hypervisor (0x85965000 on SDM1000, 0x85962000 on
#    SDM855: stacks, DIAG log, allocator).
#
#  This tool rebuilds that shape from the PE/COFF image produced by EDK2:
#
#    0x85710000  "b QHYP_IMAGE_BASE + AddressOfEntryPoint" (the trampoline)
#    0x85711000  the PE image as loaded (headers + sections), with its base
#                relocations applied for QHYP_IMAGE_BASE; the .reloc section
#                itself (always last) is dropped, nothing reads it at run time
#    ...         zero fill up to QHYP_RUNTIME_END (memsz, zeroed by the loader)
#
#  The result is what Qualcomm's sectools takes as input to produce a hashed
#  (and signed, where required) hyp.mbn. The PE headers stay in memory because
#  QhypGetRwBase() reads them at run time.
#
#  usage: mkhypelf.py QhypImage.dll hyp.elf [Sdm1000|Sdm855]
#  The target must be the QHYP_TARGET the DLL was built with (default Sdm1000).
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

import struct
import sys

#
# Must match Include/Qhyp/QhypLayout.h.
#
QHYP_ENTRY_ADDR  = 0x85710000
QHYP_IMAGE_BASE  = 0x85711000

#
# Per target: (QHYP_STACK_TOP, QHYP_BUFF_ALLOC_BASE + QHYP_BUFF_ALLOC_SIZE).
# The image must end below the stacks; memsz runs up to the stock memsz end.
#
TARGETS = {
  'Sdm1000': (0x858C1000, 0x858E5000 + 0x80000),
  'Sdm855':  (0x858BE000, 0x858E2000 + 0x80000),
}

IMAGE_REL_BASED_ABSOLUTE = 0
IMAGE_REL_BASED_DIR64    = 10
IMAGE_DIRECTORY_ENTRY_BASERELOC = 5


def fail (msg):
  sys.exit ('mkhypelf: error: ' + msg)


def load_pe (data):
  """Return (image as loaded at RVA 0, ImageBase, entry RVA, .reloc RVA/size, sections)."""
  if data[:2] != b'MZ':
    fail ('not a PE image')

  pe = struct.unpack_from ('<I', data, 0x3C)[0]
  if data[pe:pe + 4] != b'PE\0\0':
    fail ('missing PE signature')

  machine, nsections = struct.unpack_from ('<HH', data, pe + 4)
  if machine != 0xAA64:
    fail ('not an AArch64 image (machine 0x%x)' % machine)

  opt_size = struct.unpack_from ('<H', data, pe + 20)[0]
  opt = pe + 24
  if struct.unpack_from ('<H', data, opt)[0] != 0x20B:
    fail ('not a PE32+ image')

  entry_rva       = struct.unpack_from ('<I', data, opt + 16)[0]
  image_base      = struct.unpack_from ('<Q', data, opt + 24)[0]
  size_of_image   = struct.unpack_from ('<I', data, opt + 56)[0]
  size_of_headers = struct.unpack_from ('<I', data, opt + 60)[0]
  reloc_rva, reloc_size = struct.unpack_from ('<II', data, opt + 112 + 8 * IMAGE_DIRECTORY_ENTRY_BASERELOC)

  image = bytearray (size_of_image)
  image[:size_of_headers] = data[:size_of_headers]

  sections = []
  for index in range (nsections):
    sec = opt + opt_size + 40 * index
    virt_size, virt_addr, raw_size, raw_ptr = struct.unpack_from ('<IIII', data, sec + 8)
    copy = min (virt_size, raw_size)
    image[virt_addr:virt_addr + copy] = data[raw_ptr:raw_ptr + copy]
    sections.append ((virt_addr, virt_size))

  return image, image_base, entry_rva, reloc_rva, reloc_size, sections


def apply_relocations (image, reloc_rva, reloc_size, delta):
  """Apply the .reloc directory in place; return the number of fixups."""
  fixups = 0
  offset = reloc_rva
  end = reloc_rva + reloc_size

  while offset < end:
    page_rva, block_size = struct.unpack_from ('<II', image, offset)
    if block_size < 8:
      fail ('corrupt relocation block at RVA 0x%x' % offset)

    for entry_offset in range (offset + 8, offset + block_size, 2):
      entry = struct.unpack_from ('<H', image, entry_offset)[0]
      kind = entry >> 12
      target = page_rva + (entry & 0xFFF)

      if kind == IMAGE_REL_BASED_ABSOLUTE:
        continue
      if kind != IMAGE_REL_BASED_DIR64:
        fail ('unsupported relocation type %d at RVA 0x%x' % (kind, target))

      value = struct.unpack_from ('<Q', image, target)[0]
      struct.pack_into ('<Q', image, target, (value + delta) & 0xFFFFFFFFFFFFFFFF)
      fixups += 1

    offset += block_size

  return fixups


def branch (source, target):
  """Encode an AArch64 'b target' placed at source."""
  displacement = (target - source) >> 2
  if not -(1 << 25) <= displacement < (1 << 25):
    fail ('trampoline target out of range')
  return 0x14000000 | (displacement & 0x03FFFFFF)


def build_elf (segment, memsz):
  """Single PT_LOAD RWX ELF64 executable at QHYP_ENTRY_ADDR."""
  ehsize, phentsize = 64, 56
  seg_offset = 0x1000                     # keep the segment page aligned in the file

  header = struct.pack (
    '<4sBBBBB7sHHIQQQIHHHHHH',
    b'\x7fELF', 2, 1, 1, 0, 0, b'\0' * 7,  # ELFCLASS64, little endian, SYSV
    2,                                     # ET_EXEC
    183,                                   # EM_AARCH64
    1,                                     # EV_CURRENT
    QHYP_ENTRY_ADDR,                       # e_entry
    ehsize,                                # e_phoff
    0,                                     # e_shoff (no sections)
    0,                                     # e_flags
    ehsize, phentsize, 1,                  # e_ehsize, e_phentsize, e_phnum
    0, 0, 0)                               # no section headers

  program_header = struct.pack (
    '<IIQQQQQQ',
    1,                                     # PT_LOAD
    7,                                     # PF_R | PF_W | PF_X, as stock
    seg_offset,
    QHYP_ENTRY_ADDR, QHYP_ENTRY_ADDR,      # vaddr, paddr
    len (segment), memsz,
    0x1000)

  out = bytearray (header + program_header)
  out += b'\0' * (seg_offset - len (out))
  out += segment
  return out


def main ():
  if len (sys.argv) not in (3, 4) or (len (sys.argv) == 4 and sys.argv[3] not in TARGETS):
    sys.exit ('usage: mkhypelf.py QhypImage.dll hyp.elf [%s]' % '|'.join (TARGETS))

  QHYP_STACK_TOP, QHYP_RUNTIME_END = TARGETS[sys.argv[3] if len (sys.argv) == 4 else 'Sdm1000']

  image, image_base, entry_rva, reloc_rva, reloc_size, sections = load_pe (open (sys.argv[1], 'rb').read ())

  fixups = apply_relocations (image, reloc_rva, reloc_size, QHYP_IMAGE_BASE - image_base)

  #
  # The fixups are applied above, so the .reloc section is dead weight: cut the
  # image at its start. It must be the last section, or live data would go too.
  #
  if reloc_size:
    reloc_sec = [s for s in sections if s[0] <= reloc_rva < s[0] + max (s[1], 1)]
    if len (reloc_sec) != 1 or reloc_sec[0][0] != max (s[0] for s in sections):
      fail ('the .reloc section is not the last section')
    del image[reloc_sec[0][0]:]

  image_end = QHYP_IMAGE_BASE + len (image)
  if image_end > QHYP_STACK_TOP:
    fail ('image ends at 0x%x, past the stacks at 0x%x' % (image_end, QHYP_STACK_TOP))

  #
  # Drop trailing zeros from the file image; the loader zero-fills up to memsz.
  #
  segment = bytearray (QHYP_IMAGE_BASE - QHYP_ENTRY_ADDR)
  struct.pack_into ('<I', segment, 0, branch (QHYP_ENTRY_ADDR, QHYP_IMAGE_BASE + entry_rva))
  segment += image
  segment = segment.rstrip (b'\0')
  segment += b'\0' * (-len (segment) % 16)

  open (sys.argv[2], 'wb').write (build_elf (segment, QHYP_RUNTIME_END - QHYP_ENTRY_ADDR))

  print ('mkhypelf: entry 0x%x -> 0x%x, image 0x%x..0x%x, %d relocations, filesz 0x%x, memsz 0x%x'
         % (QHYP_ENTRY_ADDR, QHYP_IMAGE_BASE + entry_rva, QHYP_IMAGE_BASE, image_end,
            fixups, len (segment), QHYP_RUNTIME_END - QHYP_ENTRY_ADDR))


if __name__ == '__main__':
  main ()
