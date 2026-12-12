/** @file
  QHYP port of ssg/securemsm/platform/arch/arm/aarch64/lib/cache.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85725ca8
void
cache_d_clean_and_inval_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  uint64    line;
  v_addr_t  i;

  line = 4u << ((_ReadStatusReg (CTR_EL0) >> 16) & 0xF);
  if (len) {
    __dsb (0xFu);
    for (i = vaddr & ~(line - 1); i < vaddr + len; i += line) {
      __asm__ volatile ("dc civac, %0" :: "r"(i) : "memory");
    }

    __dsb (0xFu);
  }
}

// Original: 0x85725cec
void
cache_d_inval_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  uint64    line;
  v_addr_t  i;

  line = 4u << ((_ReadStatusReg (CTR_EL0) >> 16) & 0xF);
  if (len) {
    __dsb (0xFu);
    for (i = vaddr & ~(line - 1); i < vaddr + len; i += line) {
      __asm__ volatile ("dc ivac, %0" :: "r"(i) : "memory");
    }

    __dsb (0xFu);
  }
}

// Original: 0x85725d30
void
cache_d_clean_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  uint64    line;
  v_addr_t  i;

  line = 4u << ((_ReadStatusReg (CTR_EL0) >> 16) & 0xF);
  if (len) {
    __dsb (0xFu);
    for (i = vaddr & ~(line - 1); i < vaddr + len; i += line) {
      __asm__ volatile ("dc cvac, %0" :: "r"(i) : "memory");
    }

    __dsb (0xFu);
  }
}

// Original: 0x85725d74
void
cache_flush_region_to_pou (
  v_addr_t  vaddr,
  size_t    len
  )
{
  uint64    ctr;
  uint64    iline;
  uint64    dline;
  uint64    line;
  v_addr_t  i;

  ctr   = _ReadStatusReg (CTR_EL0);
  iline = 4u << (ctr & 0xF);
  dline = 4u << ((ctr >> 16) & 0xF);
  line  = (iline >= dline) ? dline : iline;
  if (len) {
    __dsb (0xFu);
    for (i = vaddr & ~(line - 1); i < vaddr + len; i += line) {
      __asm__ volatile ("ic ivau, %0" :: "r"(i) : "memory");
      __asm__ volatile ("dc cvau, %0" :: "r"(i) : "memory");
    }

    __dsb (0xFu);
  }
}

// Original: 0x85725de0
size_t
get_min_cache_granule_size (
  void
  )
{
  char  StatusReg;
  int   readStatusReg;
  int   readStatusReg2;
  char  bYTE2;

  StatusReg      = _ReadStatusReg (CTR_EL0);
  readStatusReg  = _ReadStatusReg (CTR_EL0);
  readStatusReg2 = _ReadStatusReg (CTR_EL0);
  if (4 << (StatusReg & 0xF) <= (uint32)(4 << (BYTE2 (readStatusReg) & 0xF))) {
    bYTE2 = readStatusReg2;
  } else {
    bYTE2 = BYTE2 (readStatusReg2);
  }

  return (uint32)(4 << (bYTE2 & 0xF));
}
