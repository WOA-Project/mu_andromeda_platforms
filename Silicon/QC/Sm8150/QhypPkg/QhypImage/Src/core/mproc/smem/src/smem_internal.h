/** @file
  QHYP port: definitions shared by the core/mproc/smem sources (SC8180X
  hyp.elf, TZ.XF.5.7).

  Stock keeps the OS helpers below as static inline functions in the smem OS
  header (DWARF: every smem CU carries inlined copies at the same lines); the
  constants are the values the stock code uses.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_SMEM_INTERNAL_H_
#define QHYP_SMEM_INTERNAL_H_

#include <Qhyp/QhypInternal.h>

//
// smem_*_ex status codes.
//
#define SMEM_STATUS_SUCCESS           0
#define SMEM_STATUS_FAILURE           (-1)
#define SMEM_STATUS_INVALID_PARAM     (-2)
#define SMEM_STATUS_OUT_OF_RESOURCES  (-3)
#define SMEM_STATUS_NOT_FOUND         (-4)
#define SMEM_STATUS_SIZE_MISMATCH     (-6)

//
// smem_alloc_params_type.flags: the item lives in the cached (top-down)
// region of its partition.
//
#define SMEM_ALLOC_FLAG_CACHED  0x80000000u

//
// Spinlock serializing SMEM allocations.
//
#define SMEM_SPINLOCK_SMEM_ALLOC  3u

//
// The hypervisor's own host id: its local partition is also used for
// SMEM_INVALID_HOST (no remote host) and for the common partition.
//
#define SMEM_THIS_HOST  SMEM_HYP

#define SMEM_PAGE_SIZE  0x1000u

//
// smem_heap_info_type.initialized once boot set up the heap.
//
#define SMEM_HEAP_INFO_INIT  1u

//
// Version array (static allocation header, also the SMEM_VERSION_FIRST..
// SMEM_VERSION_LAST items): one word per host slot.
//
#define SMEM_VERSION_INFO_SIZE         32u
#define SMEM_VERSION_THIS_HOST_INDEX   0u
#define SMEM_MASTER_SBL_VERSION_INDEX  7u
#define SMEM_VERSION_SLOT_14_INDEX     14u

#define SMEM_ROUND_UP(value, align)  ((((value) + (align) - 1) / (align)) * (align))
#define SMEM_ROUND_UP_8(value)       (((value) + 7) & ~7u)

/**
  Map the SMEM region for the hypervisor.

  Inlined into smem_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void *
smem_os_map_base_va (
  void    *smem_phys_addr,
  uint32  size
  )
{
  return smem_os_map_memory_va (smem_phys_addr, size);
}

/**
  Page-rounded size covering [page_offset, page_offset + page_size). SMEM is
  mapped up front on the hypervisor, so nothing is mapped and cached is
  unused.

  Inlined into the smem_partition mapping helpers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
smem_os_map_page_attr (
  uint32   page_offset,
  uint32   page_size,
  boolean  cached
  )
{
  uint32  aligned_offset;

  aligned_offset = page_offset & (SMEM_PAGE_SIZE - 1);

  return (aligned_offset + page_size + SMEM_PAGE_SIZE - 1) & ~(SMEM_PAGE_SIZE - 1);
}

/**
  Full memory barrier.

  Inlined into the smem sources in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
smem_os_mem_barrier (
  void
  )
{
  memory_barrier ();
}

#endif // QHYP_SMEM_INTERNAL_H_
