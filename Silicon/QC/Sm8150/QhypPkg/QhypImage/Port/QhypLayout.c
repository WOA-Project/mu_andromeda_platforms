/** @file
  Image layout helpers.

  The stock image passes Image$$HYP_RW$$Base (hyp_cpu_boot_state) and
  Image$$HYP_RW$$Limit (hyp_log_area) to hyp_mm_cold_init, which maps
  [0x85710000, RW base) as hyp code (RX) and [RW base, RW limit) as hyp data.
  Here the RW base is the first writable section of the loaded PE image
  (link with /ALIGN:4096 so it is page aligned); the limit stays QHYP_LOG_AREA.

  Runs with the MMU off (Device memory): every access is naturally aligned.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

extern const uint8  __ImageBase[];

#define PE_SCN_MEM_WRITE  0x80000000u

uint64
QhypGetRwBase (
  void
  )
{
  const volatile uint8  *Base = __ImageBase;
  uint32                PeOffset;
  uint32                NumSections;
  uint32                OptSize;
  uint32                SizeOfImage;
  uint32                RwRva;
  uint32                i;
  const volatile uint8  *Sec;

  PeOffset    = *(const volatile uint32 *)(Base + 0x3C);
  NumSections = *(const volatile uint16 *)(Base + PeOffset + 6);
  OptSize     = *(const volatile uint16 *)(Base + PeOffset + 20);
  SizeOfImage = *(const volatile uint32 *)(Base + PeOffset + 24 + 56);
  Sec         = Base + PeOffset + 24 + OptSize;

  RwRva = SizeOfImage;

  for (i = 0; i < NumSections; i++, Sec += 40) {
    uint32  Va    = *(const volatile uint32 *)(Sec + 12);
    uint32  Flags = *(const volatile uint32 *)(Sec + 36);

    if (((Flags & PE_SCN_MEM_WRITE) != 0) && (Va < RwRva)) {
      RwRva = Va;
    }
  }

  /* Round down: a misaligned section must stay writable (rodata may end up RW). */
  return (uint64)(uintptr_t)Base + (RwRva & ~0xFFFu);
}
