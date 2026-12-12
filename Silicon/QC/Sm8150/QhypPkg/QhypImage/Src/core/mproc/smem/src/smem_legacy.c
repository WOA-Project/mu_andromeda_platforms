/** @file
  QHYP port of core/mproc/smem/src/smem_legacy.c (SC8180X hyp.elf, TZ.XF.5.7).

  Legacy (pre-partition, version 0xB) SMEM backend: a fixed block of static
  items at the start of SMEM, then a heap described by the heap info and
  allocation table static items. Remote host items go to the partitioned
  backend.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define HYP_LOG_FATAL  4u

//
// Static items scanned in smem_legacy_buf_data_tbl (the last entry is the
// SMEM_INVALID terminator).
//
#define SMEM_LEGACY_NUM_STATIC_ITEMS  9u

//
// SMEM_HW_RESET_DETECT has a fixed size and offset (the sum of the sizes
// of the static items before it).
//
#define SMEM_HW_RESET_DETECT_SIZE    8u
#define SMEM_HW_RESET_DETECT_OFFSET  0x20D0u

#define SMEM_ALLOCATION_ENTRY_ALLOCATED  1u

//
// Allocation table entries with a larger base_ext are not reachable.
//
#define SMEM_LEGACY_MAX_BASE_EXT  3u

//
// smem_legacy_info pointers before smem_legacy_init.
//
#define SMEM_LEGACY_INFO_UNINITIALIZED  ((void *)-1)

//
// Stock SMEM_ASSERT logs __LINE__ of the stock source; the port passes
// those line numbers explicitly.
//
#define SMEM_ASSERT_AT_LINE(cond, line)                                                   \
  do {                                                                                     \
    if (!(cond)) {                                                                         \
      hyp_log (HYP_LOG_FATAL, "SMEM ASSERT in %s() function at %d line.", __func__, line); \
    }                                                                                      \
  } while (0)

//
// Data
//

/* 0x857465b0 HYP_CODE1 */
const smem_legacy_buf_data_type  smem_legacy_buf_data_tbl[10] = {
  { .tag = SMEM_MEM_FIRST,               .size = 0x40   },
  { .tag = SMEM_VERSION_INFO,            .size = 0x80   },
  { .tag = SMEM_HEAP_INFO,               .size = 0x10   },
  { .tag = SMEM_ALLOCATION_TABLE,        .size = 0x2000 },
  { .tag = SMEM_HW_RESET_DETECT,         .size = 8      },
  { .tag = SMEM_RESERVED_AARM_WARM_BOOT, .size = 4      },
  { .tag = SMEM_DIAG_ERR_MESSAGE,        .size = 0xc8   },
  { .tag = SMEM_SPINLOCK_ARRAY,          .size = 0x20   },
  { .tag = SMEM_MEMORY_BARRIER_LOCATION, .size = 4      },
  { .tag = SMEM_INVALID }
};

/* 0x85746600 HYP_CODE1 */
const smem_funcs_type  smem_legacy_funcs = {
  .alloc       = smem_legacy_alloc,
  .get_addr    = smem_legacy_get_addr,
  .alloc_ex    = smem_legacy_alloc_ex,
  .get_addr_ex = smem_legacy_get_addr_ex
};

//
// 0x857717d0 HYP_RW. Stock split this struct into smem_legacy_info.0 and
// smem_legacy_info.1 (smem_buf_data_tbl is never read and was dropped).
//
static smem_legacy_info_type  smem_legacy_info = {
  .smem_heap_info        = SMEM_LEGACY_INFO_UNINITIALIZED,
  .smem_allocation_table = SMEM_LEGACY_INFO_UNINITIALIZED,
  .smem_buf_data_tbl     = smem_legacy_buf_data_tbl
};

//
// Code
//

/**
  Offset of a static item: the sum of the sizes of the items before it.

  Original: 0x8572e138
**/
static uint32
smem_legacy_get_offset (
  smem_mem_type  tag
  )
{
  uint32  idx;
  uint32  offset;

  offset = 0;

  for (idx = 0; idx < SMEM_LEGACY_NUM_STATIC_ITEMS; idx++) {
    if (smem_legacy_buf_data_tbl[idx].tag == tag) {
      break;
    }

    offset += smem_legacy_buf_data_tbl[idx].size;
  }

  if (smem_legacy_buf_data_tbl[idx].tag != tag) {
    hyp_log (HYP_LOG_FATAL, "Invalid memory type %d", tag);
  }

  return offset;
}

/**
  Size of a static item.

  Original: 0x8572df70
**/
static uint32
smem_legacy_get_static_size (
  smem_mem_type  tag
  )
{
  uint32  buf_tbl_idx;

  for (buf_tbl_idx = 0; buf_tbl_idx < SMEM_LEGACY_NUM_STATIC_ITEMS; buf_tbl_idx++) {
    if (smem_legacy_buf_data_tbl[buf_tbl_idx].tag == tag) {
      break;
    }
  }

  SMEM_ASSERT_AT_LINE (buf_tbl_idx < SMEM_LEGACY_NUM_STATIC_ITEMS, 230);

  return smem_legacy_buf_data_tbl[buf_tbl_idx].size;
}

/**
  Map the SMEM pages between the static items and the end of the heap.
  Nothing needs mapping on the hypervisor, but the heap info is still read.

  Inlined into smem_legacy_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
smem_legacy_map_generic_pages (
  void
  )
{
  volatile smem_heap_info_type  *heap_info;
  uint32                        mapping_offset;
  uint32                        mapping_size;

  mapping_offset = smem_legacy_get_offset (SMEM_MEMORY_BARRIER_LOCATION) +
                   smem_legacy_get_static_size (SMEM_MEMORY_BARRIER_LOCATION);

  heap_info    = smem_legacy_info.smem_heap_info;
  mapping_size = heap_info->free_offset + heap_info->heap_remaining - mapping_offset;

  (void)smem_os_map_page_attr (mapping_offset, mapping_size, FALSE);
}

/**
  Address of a static item, if buf_size is its size.

  Original: 0x8572ded4
**/
static void *
smem_legacy_alloc_static (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  uint32  tbl_idx;

  if (smem_type == SMEM_HW_RESET_DETECT) {
    if (buf_size != SMEM_HW_RESET_DETECT_SIZE) {
      return NULL;
    }

    return smem_info.smem_base_addr + SMEM_HW_RESET_DETECT_OFFSET;
  }

  for (tbl_idx = 0; tbl_idx < SMEM_LEGACY_NUM_STATIC_ITEMS; tbl_idx++) {
    if (smem_legacy_buf_data_tbl[tbl_idx].tag == smem_type) {
      break;
    }
  }

  if ((smem_legacy_buf_data_tbl[tbl_idx].tag != smem_type) || (smem_legacy_buf_data_tbl[tbl_idx].size != buf_size)) {
    return NULL;
  }

  return smem_info.smem_base_addr + smem_legacy_get_offset (smem_type);
}

/**
  Allocate (or find) a heap item.

  Inlined into smem_legacy_alloc in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void *
smem_legacy_alloc_dynamic (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  void    *result;
  uint32  remaining;
  uint32  offset;

  if (smem_type >= SMEM_INVALID) {
    return NULL;
  }

  buf_size = SMEM_ROUND_UP_8 (buf_size);

  smem_spin_lock (SMEM_SPINLOCK_SMEM_ALLOC);

  if (smem_legacy_info.smem_allocation_table[smem_type].allocated == SMEM_ALLOCATION_ENTRY_ALLOCATED) {
    //
    // Already allocated: only returned if the size matches.
    //
    if (  (buf_size == smem_legacy_info.smem_allocation_table[smem_type].size)
       && (smem_legacy_info.smem_allocation_table[smem_type].base_ext <= SMEM_LEGACY_MAX_BASE_EXT))
    {
      result = smem_info.smem_base_addr + smem_legacy_info.smem_allocation_table[smem_type].offset;
    } else {
      result = NULL;
    }
  } else if (smem_tzhyp_early_boot_check ()) {
    remaining = smem_legacy_info.smem_heap_info->heap_remaining;
    if (remaining >= buf_size) {
      offset = smem_legacy_info.smem_heap_info->free_offset;

      smem_legacy_info.smem_heap_info->free_offset    = offset + buf_size;
      smem_legacy_info.smem_heap_info->heap_remaining = remaining - buf_size;

      smem_legacy_info.smem_allocation_table[smem_type].offset    = offset;
      smem_legacy_info.smem_allocation_table[smem_type].size      = buf_size;
      smem_legacy_info.smem_allocation_table[smem_type].allocated = SMEM_ALLOCATION_ENTRY_ALLOCATED;

      result = smem_info.smem_base_addr + offset;
    } else {
      result = NULL;
    }

    smem_os_mem_barrier ();
  } else {
    result = NULL;
  }

  smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);

  return result;
}

/**
  smem_alloc for the legacy backend.

  Original: 0x8572db58
**/
void *
smem_legacy_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  if (smem_type <= SMEM_MEMORY_BARRIER_LOCATION) {
    return smem_legacy_alloc_static (smem_type, buf_size);
  }

  return smem_legacy_alloc_dynamic (smem_type, buf_size);
}

/**
  smem_get_addr for the legacy backend.

  As in stock, an out-of-range smem_type is only logged before the
  allocation table is indexed with it, and a NULL item address or a
  non-zero base_ext skips the bounds check (and leaves *buf_size set).

  Original: 0x8572dc78
**/
void *
smem_legacy_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  void  *result;

  if (smem_type <= SMEM_MEMORY_BARRIER_LOCATION) {
    *buf_size = smem_legacy_get_static_size (smem_type);
    return smem_legacy_alloc_static (smem_type, *buf_size);
  }

  if (smem_type >= SMEM_INVALID) {
    hyp_log (HYP_LOG_FATAL, "Invalid SMEM memory type, %d, requested.", smem_type);
  }

  smem_spin_lock (SMEM_SPINLOCK_SMEM_ALLOC);

  result = NULL;

  if (smem_legacy_info.smem_allocation_table[smem_type].allocated == SMEM_ALLOCATION_ENTRY_ALLOCATED) {
    *buf_size = smem_legacy_info.smem_allocation_table[smem_type].size;

    if (smem_legacy_info.smem_allocation_table[smem_type].base_ext <= SMEM_LEGACY_MAX_BASE_EXT) {
      result = smem_info.smem_base_addr + smem_legacy_info.smem_allocation_table[smem_type].offset;

      if ((result != NULL) && (smem_legacy_info.smem_allocation_table[smem_type].base_ext == 0)) {
        uint8  *smem_data_end_addr;

        smem_data_end_addr = smem_info.smem_base_addr + smem_info.smem_size;

        if (  ((uint32)((uint8 *)result - smem_info.smem_base_addr) >= smem_info.smem_size)
           || (((uint8 *)result + *buf_size) >= smem_data_end_addr))
        {
          result    = NULL;
          *buf_size = 0;
        }
      }
    } else {
      *buf_size = 0;
    }
  } else {
    *buf_size = 0;
  }

  smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);

  return result;
}

/**
  smem_alloc_ex for the legacy backend: local items come from the legacy
  heap, remote host items from the partitions.

  Original: 0x8572dd78
**/
int32
smem_legacy_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  int32  status;

  if ((params->remote_host != SMEM_INVALID_HOST) && (params->remote_host >= SMEM_NUM_HOSTS)) {
    status = SMEM_STATUS_INVALID_PARAM;
  } else if ((params->remote_host == SMEM_INVALID_HOST) || (params->remote_host == SMEM_THIS_HOST)) {
    uint32  size_rounded8;
    void    *ret;

    size_rounded8 = SMEM_ROUND_UP_8 (params->size);
    ret           = smem_legacy_alloc (params->smem_type, size_rounded8);
    if (ret != NULL) {
      params->buffer = ret;
      params->size   = size_rounded8;
      status         = SMEM_STATUS_SUCCESS;
    } else {
      status = SMEM_STATUS_FAILURE;
    }
  } else {
    status = smem_part_alloc_ex (params);
  }

  return status;
}

/**
  smem_get_addr_ex for the legacy backend.

  Original: 0x8572de00
**/
int32
smem_legacy_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  int32  status;

  if (params->smem_type >= SMEM_INVALID) {
    status = SMEM_STATUS_INVALID_PARAM;
  } else if ((params->remote_host != SMEM_INVALID_HOST) && (params->remote_host >= SMEM_NUM_HOSTS)) {
    status = SMEM_STATUS_INVALID_PARAM;
  } else if ((params->remote_host == SMEM_INVALID_HOST) || (params->remote_host == SMEM_THIS_HOST)) {
    uint32  local_size;
    void    *ret;

    ret = smem_get_addr (params->smem_type, &local_size);
    if (ret != NULL) {
      params->buffer = ret;
      params->size   = local_size;
      status         = SMEM_STATUS_SUCCESS;
    } else {
      status = SMEM_STATUS_FAILURE;
    }
  } else {
    status = smem_part_get_addr_ex (params);
  }

  return status;
}

/**
  Record a buffer allocated outside SMEM's own heap in the allocation
  table. As in stock, the heap accounting moves by 8 bytes whatever the
  size.

  Original: 0x8572dfdc
**/
void
smem_alloc_add_table_entry (
  smem_mem_type  smem_type,
  void           *buffer,
  uint32         size
  )
{
  uint32  offset;

  offset = (uint32)(uintptr_t)buffer - (uint32)(uintptr_t)smem_info.smem_base_addr;

  if (smem_legacy_info.smem_allocation_table == SMEM_LEGACY_INFO_UNINITIALIZED) {
    hyp_log (HYP_LOG_FATAL, "In new SMEM version smem_alloc_add_table_entry() is not supported");
    return;
  }

  if (smem_type >= SMEM_MEM_LAST) {
    hyp_log (HYP_LOG_FATAL, "Invalid smem_type=%d", smem_type);
    return;
  }

  smem_spin_lock (SMEM_SPINLOCK_SMEM_ALLOC);

  smem_legacy_info.smem_allocation_table[smem_type].offset    = offset;
  smem_legacy_info.smem_allocation_table[smem_type].size      = size;
  smem_legacy_info.smem_allocation_table[smem_type].allocated = SMEM_ALLOCATION_ENTRY_ALLOCATED;

  smem_legacy_info.smem_heap_info->free_offset    += 8;
  smem_legacy_info.smem_heap_info->heap_remaining -= 8;

  smem_os_mem_barrier ();

  smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
}

/**
  Locate the heap info and allocation table static items.

  Original: 0x8572e0ac
**/
void
smem_legacy_init (
  void
  )
{
  smem_legacy_info.smem_heap_info = (volatile smem_heap_info_type *)(smem_info.smem_base_addr +
                                                                     smem_legacy_get_offset (SMEM_HEAP_INFO));
  if (smem_legacy_info.smem_heap_info->initialized != SMEM_HEAP_INFO_INIT) {
    hyp_log (HYP_LOG_FATAL, "Can't initialize heap info");
  }

  smem_legacy_map_generic_pages ();

  smem_legacy_info.smem_allocation_table = (volatile smem_legacy_allocation_table_type *)(smem_info.smem_base_addr +
                                                                                         smem_legacy_get_offset (SMEM_ALLOCATION_TABLE));
}
