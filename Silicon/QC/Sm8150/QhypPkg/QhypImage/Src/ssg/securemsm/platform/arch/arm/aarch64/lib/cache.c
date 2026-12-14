/** @file
  QHYP port of ssg/securemsm/platform/arch/arm/aarch64/lib/cache.c (SC8180X hyp.elf, TZ.XF.5.7).

  Cache maintenance by virtual address range.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// CTR_EL0: DminLine [19:16] and IminLine [3:0], log2 of the line size in
// 4-byte words.
//
#define CACHE_CTR_DMINLINE_SHIFT  16
#define CACHE_CTR_LINE_MASK       0xF
#define CACHE_WORD_SIZE           4

#define CACHE_MIN(a, b)  (((a) < (b)) ? (a) : (b))

//
// Code
//

/**
  Smallest data cache line size, in bytes.
  Inlined into the region operations in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) size_t
get_dcache_granule_size (
  void
  )
{
  uint64_t  ctr_el0;

  ctr_el0 = _ReadStatusReg (CTR_EL0);

  return CACHE_WORD_SIZE << ((ctr_el0 >> CACHE_CTR_DMINLINE_SHIFT) & CACHE_CTR_LINE_MASK);
}

/**
  Smallest instruction cache line size, in bytes.
  Inlined into cache_flush_region_to_pou and get_min_cache_granule_size in
  stock (no symbol).
**/
static inline __attribute__ ((always_inline)) size_t
get_icache_granule_size (
  void
  )
{
  uint64_t  ctr_el0;

  ctr_el0 = _ReadStatusReg (CTR_EL0);

  return CACHE_WORD_SIZE << (ctr_el0 & CACHE_CTR_LINE_MASK);
}

/**
  Clean one data cache line to the point of coherency.
  Inlined into cache_d_clean_region in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
clean_dcache_granule (
  uintptr_t  addr
  )
{
  __asm__ volatile ("dc cvac, %0" :: "r"(addr) : "memory");
}

/**
  Clean and invalidate one data cache line to the point of coherency.
  Inlined into cache_d_clean_and_inval_region in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
clean_inval_dcache_granule (
  uintptr_t  addr
  )
{
  __asm__ volatile ("dc civac, %0" :: "r"(addr) : "memory");
}

/**
  Invalidate one data cache line to the point of coherency.
  Inlined into cache_d_inval_region in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
inval_dcache_granule (
  uintptr_t  addr
  )
{
  __asm__ volatile ("dc ivac, %0" :: "r"(addr) : "memory");
}

/**
  Clean one data cache line to the point of unification.
  Inlined into cache_flush_region_to_pou in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
clean_dcache_granule_pou (
  uintptr_t  addr
  )
{
  __asm__ volatile ("dc cvau, %0" :: "r"(addr) : "memory");
}

/**
  Invalidate one instruction cache line to the point of unification.
  Inlined into cache_flush_region_to_pou in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
inval_icache_granule (
  uintptr_t  addr
  )
{
  __asm__ volatile ("ic ivau, %0" :: "r"(addr) : "memory");
}

/**
  Make one line coherent between the instruction and data caches.
  Inlined into cache_flush_region_to_pou in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
unify_cache_granule (
  uintptr_t  addr
  )
{
  inval_icache_granule (addr);
  clean_dcache_granule_pou (addr);
}

/**
  Apply op to every granule covering [addr, addr + length), between two
  full-system barriers.
  Inlined into the region operations in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
do_dcache_op_by_addr (
  uintptr_t  addr,
  size_t     length,
  cache_op   op,
  size_t     granule_size
  )
{
  uintptr_t  start_addr;

  if (length == 0) {
    return;
  }

  start_addr = addr & ~(granule_size - 1);
  __dsb (0xFu);

  for ( ; start_addr < addr + length; start_addr += granule_size) {
    op (start_addr);
  }

  __dsb (0xFu);
}

/**
  Clean and invalidate the data cache over a range.

  Original: 0x85725ca8
**/
void
cache_d_clean_and_inval_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  do_dcache_op_by_addr (vaddr, len, clean_inval_dcache_granule, get_dcache_granule_size ());
}

/**
  Invalidate the data cache over a range.

  Original: 0x85725cec
**/
void
cache_d_inval_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  do_dcache_op_by_addr (vaddr, len, inval_dcache_granule, get_dcache_granule_size ());
}

/**
  Clean the data cache over a range.

  Original: 0x85725d30
**/
void
cache_d_clean_region (
  v_addr_t  vaddr,
  size_t    len
  )
{
  do_dcache_op_by_addr (vaddr, len, clean_dcache_granule, get_dcache_granule_size ());
}

/**
  Make a range coherent for instruction fetch (invalidate I-cache, clean
  D-cache to the point of unification).

  Original: 0x85725d74
**/
void
cache_flush_region_to_pou (
  v_addr_t  vaddr,
  size_t    len
  )
{
  do_dcache_op_by_addr (
    vaddr,
    len,
    unify_cache_granule,
    CACHE_MIN (get_icache_granule_size (), get_dcache_granule_size ())
    );
}

/**
  Smallest of the instruction and data cache line sizes, in bytes.

  Original: 0x85725de0
**/
size_t
get_min_cache_granule_size (
  void
  )
{
  return CACHE_MIN (get_icache_granule_size (), get_dcache_granule_size ());
}
