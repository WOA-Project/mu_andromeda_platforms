/** @file
  QHYP port of core/mproc/smem/src/smem_partition.c (SC8180X hyp.elf, TZ.XF.5.7).

  Partitioned SMEM backend. Each partition (one per remote host, plus the
  common partition) holds uncached items growing up from its header and
  cached items growing down from its end:

    header | hdr item | hdr item | ... free ... | item hdr | item hdr | end

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead:
  there, as in stock, item addresses are compared through their low 32 bits
  (hypervisor virtual addresses are below 4 GB) and a corrupted item header
  does not stop the partition scan.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define SMEM_TOC_IDENTIFIER               0x434F5424u // "$TOC"
#define SMEM_TOC_VERSION                  1u
#define SMEM_TOC_SIZE                     0x1000u
#define SMEM_TOC_MAX_ENTRIES              20u
#define SMEM_PARTITION_HEADER_IDENTIFIER  0x54525024u // "$PRT"
#define SMEM_ALLOC_HDR_CANARY             0xA5A5u

//
// Fixed (static) items live outside the partitions.
//
#define SMEM_FIRST_PARTITION_ITEM  SMEM_AARM_PARTITION_TABLE

//
// Stock SMEM_ASSERT logs __LINE__ of the stock source; the port passes
// those line numbers explicitly.
//
#define SMEM_ASSERT_AT_LINE(cond, line)                                                   \
  do {                                                                                     \
    if (!(cond)) {                                                                         \
      HYP_LOGN (HYP_LOG_FATAL, "SMEM ASSERT in %s() function at %d line.", __func__, line); \
    }                                                                                      \
  } while (0)

#if QHYP_SDM855

//
// smem_part_process_item result. As in stock, a corrupted header is a
// mismatch like any other.
//
typedef boolean SMEM_PART_ITEM_STATUS;
#define SMEM_PART_ITEM_FOUND      TRUE
#define SMEM_PART_ITEM_NOT_FOUND  FALSE
#define SMEM_PART_ITEM_CORRUPT    FALSE

//
// As in stock, item addresses are compared through their low 32 bits.
//
typedef uint32 SMEM_PART_ADDR;
#define SMEM_PART_ADDR_OF(Ptr)  ((uint32)(uintptr_t)(Ptr))

#else

typedef int32 SMEM_PART_ITEM_STATUS;
#define SMEM_PART_ITEM_FOUND      SMEM_STATUS_SUCCESS
#define SMEM_PART_ITEM_NOT_FOUND  SMEM_STATUS_NOT_FOUND
#define SMEM_PART_ITEM_CORRUPT    SMEM_STATUS_FAILURE

typedef uint8 *SMEM_PART_ADDR;
#define SMEM_PART_ADDR_OF(Ptr)  ((uint8 *)(Ptr))

#endif

//
// Data
//

/* 0x85746528 HYP_CODE1 */
const smem_funcs_type  smem_part_funcs = {
  .alloc       = smem_part_alloc,
  .get_addr    = smem_part_get_addr,
  .alloc_ex    = smem_part_alloc_ex,
  .get_addr_ex = smem_part_get_addr_ex
};

/* 0x858be610 HYP_ZI */
static smem_partition_info_type  smem_info_prt[SMEM_NUM_HOSTS];

//
// Code
//

/**
  Grow the uncached mapping of a partition up to new_offset.

  Original: 0x8572d778
**/
static void
smem_part_ensure_uncached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  )
{
  if (info->offset_mapped_uncached < new_offset) {
    uint32  mapping_size;
    uint32  mapping_offset;

    mapping_size   = new_offset - info->offset_mapped_uncached;
    mapping_offset = info->offset_mapped_uncached +
                     (uint32)((uint8 *)info->header - smem_info.smem_base_addr);

    info->offset_mapped_uncached += smem_os_map_page_attr (mapping_offset, mapping_size, FALSE);
  }
}

/**
  Grow the cached mapping of a partition down to new_offset.

  Original: 0x8572d734
**/
static void
smem_part_ensure_cached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  )
{
  if (info->offset_mapped_cached > new_offset) {
    uint32  mapping_size;
    uint32  mapping_offset;

    mapping_size   = info->offset_mapped_cached - new_offset;
    mapping_offset = new_offset +
                     (uint32)((uint8 *)info->header - smem_info.smem_base_addr);

    info->offset_mapped_cached -= smem_os_map_page_attr (mapping_offset, mapping_size, TRUE);
  }
}

/**
  Check one item header and step *item_hdr to the next item (up for
  uncached items, down for cached ones).

  @retval SMEM_PART_ITEM_FOUND      The item is the one requested; params filled.
  @retval SMEM_PART_ITEM_NOT_FOUND  Another item.
  @retval SMEM_PART_ITEM_CORRUPT    Corrupted header (*item_hdr not stepped).

  Original: 0x8572d7b8
**/
static SMEM_PART_ITEM_STATUS
smem_part_process_item (
  smem_partition_info_type               *info,
  smem_alloc_params_type                 *params,
  smem_partition_allocation_header_type  **item_hdr,
  uint16                                 padding_header,
  uint32                                 *size_remaining,
  boolean                                cached
  )
{
  SMEM_PART_ITEM_STATUS  status;
  uint32                 size_item;
  uint32                 size_total;
  uint32                 padding_data;
  uint16                 smem_type;
  uint16                 canary;

  status = SMEM_PART_ITEM_NOT_FOUND;

  canary     = (*item_hdr)->canary;
  smem_type  = (*item_hdr)->smem_type;
  size_item  = (*item_hdr)->size;
  size_total = size_item + padding_header + sizeof (smem_partition_allocation_header_type);

  if (canary != SMEM_ALLOC_HDR_CANARY) {
    return SMEM_PART_ITEM_CORRUPT;
  }

  if (size_item > info->size) {
    return SMEM_PART_ITEM_CORRUPT;
  }

  if (*size_remaining < size_total) {
    return SMEM_PART_ITEM_CORRUPT;
  }

  *size_remaining -= size_total;

  if (params->smem_type == smem_type) {
    if (cached) {
      params->buffer = (uint8 *)*item_hdr - size_item;
      params->flags |= SMEM_ALLOC_FLAG_CACHED;
    } else {
      params->buffer = (uint8 *)*item_hdr + sizeof (smem_partition_allocation_header_type);
      params->flags &= ~SMEM_ALLOC_FLAG_CACHED;
    }

    padding_data = (*item_hdr)->padding_data;
    if (size_item < padding_data) {
      return SMEM_PART_ITEM_CORRUPT;
    }

    params->size = SMEM_ROUND_UP_8 (size_item - padding_data);
    status       = SMEM_PART_ITEM_FOUND;
  }

  if (cached) {
    *item_hdr = (smem_partition_allocation_header_type *)((uint8 *)*item_hdr - size_total);
  } else {
    *item_hdr = (smem_partition_allocation_header_type *)((uint8 *)*item_hdr + size_total);
  }

  return status;
}

/**
  Allocate an item in a partition, or return the existing one.

  Original: 0x8572d2e0
**/
int32
smem_part_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  smem_partition_info_type               *info;
  uint32                                 size_rounded8;
  uint32                                 size_item;
  uint32                                 size_total;
  int32                                  status;
  smem_partition_allocation_header_type  *item_hdr;
  uint16                                 padding_data;

  if ((params->remote_host != SMEM_INVALID_HOST) && (params->remote_host >= SMEM_NUM_HOSTS)) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if (params->smem_type >= smem_info.max_items) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if ((params->size == 0) || (params->size > smem_info.smem_size)) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if (params->remote_host == SMEM_INVALID_HOST) {
    info = &smem_info_prt[SMEM_THIS_HOST];
  } else {
    info = &smem_info_prt[params->remote_host];
  }

  //
  // As in stock, info is checked for NULL although it cannot be (SDM855:
  // after its size).
  //
 #if QHYP_SDM855
  if (info->size == 0) {
 #else
  if ((info == NULL) || (info->size == 0)) {
 #endif
    params->buffer = NULL;
    return SMEM_STATUS_OUT_OF_RESOURCES;
  }

  size_rounded8 = SMEM_ROUND_UP_8 (params->size);

 #if QHYP_SDM855
  if ((info != NULL) && ((params->flags & SMEM_ALLOC_FLAG_CACHED) != 0)) {
 #else
  if ((params->flags & SMEM_ALLOC_FLAG_CACHED) != 0) {
 #endif
    size_item  = SMEM_ROUND_UP (params->size, info->size_cacheline);
    size_total = size_item +
                 SMEM_ROUND_UP (sizeof (smem_partition_allocation_header_type), info->size_cacheline);
  } else {
    size_item  = size_rounded8;
    size_total = size_rounded8 + sizeof (smem_partition_allocation_header_type);
  }

  padding_data = size_item - params->size;

  smem_spin_lock (SMEM_SPINLOCK_SMEM_ALLOC);

  //
  // An existing item is returned if its size matches.
  //
  status = smem_part_get_addr_ex (params);
  if (status == SMEM_STATUS_SUCCESS) {
    smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
    return (params->size == size_rounded8) ? SMEM_STATUS_SUCCESS : SMEM_STATUS_SIZE_MISMATCH;
  }

  if (!smem_tzhyp_early_boot_check ()) {
    smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
    return SMEM_STATUS_FAILURE;
  }

  if ((params->flags & SMEM_ALLOC_FLAG_CACHED) != 0) {
    if (size_total > info->offset_free_cached - info->offset_mapped_uncached) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return SMEM_STATUS_OUT_OF_RESOURCES;
    }

    //
    // Cached items sit below their (cacheline-padded) header.
    //
    item_hdr = (smem_partition_allocation_header_type *)((uint8 *)info->header + info->offset_free_cached -
                                                         SMEM_ROUND_UP (sizeof (smem_partition_allocation_header_type), info->size_cacheline));
    params->buffer = (uint8 *)info->header + info->offset_free_cached - size_total;
    params->size   = size_rounded8;

    smem_part_ensure_cached_mapping (info, info->offset_free_cached - size_total);

    item_hdr->canary         = SMEM_ALLOC_HDR_CANARY;
    item_hdr->smem_type      = params->smem_type;
    item_hdr->size           = size_item;
    item_hdr->padding_data   = padding_data;
    item_hdr->padding_header = SMEM_ROUND_UP (sizeof (smem_partition_allocation_header_type), info->size_cacheline) -
                               sizeof (smem_partition_allocation_header_type);

    info->offset_free_cached        -= size_total;
    info->header->offset_free_cached = info->offset_free_cached;
    info->debug_info.num_alloc_cached++;
  } else {
    if (size_total > info->offset_mapped_cached - info->offset_free_uncached) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return SMEM_STATUS_OUT_OF_RESOURCES;
    }

    //
    // Uncached items follow their header.
    //
    item_hdr       = (smem_partition_allocation_header_type *)((uint8 *)info->header + info->offset_free_uncached);
    params->buffer = (uint8 *)item_hdr + sizeof (smem_partition_allocation_header_type);
    params->size   = size_rounded8;

    smem_part_ensure_uncached_mapping (info, info->offset_free_uncached + size_total);

    item_hdr->canary         = SMEM_ALLOC_HDR_CANARY;
    item_hdr->smem_type      = params->smem_type;
    item_hdr->size           = size_item;
    item_hdr->padding_data   = padding_data;
    item_hdr->padding_header = 0;

    info->offset_free_uncached        += size_total;
    info->header->offset_free_uncached = info->offset_free_uncached;
    info->debug_info.num_alloc_uncached++;
  }

  smem_os_mem_barrier ();

  smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);

  return SMEM_STATUS_SUCCESS;
}

/**
  Find an item in a partition: the uncached items are scanned first, then
  the cached ones.

  Original: 0x8572d560
**/
int32
smem_part_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  smem_partition_info_type               *info;
  SMEM_PART_ITEM_STATUS                  status;
  uint32                                 size_remaining;
  smem_partition_allocation_header_type  *item_hdr;
  SMEM_PART_ADDR                         limit_addr;
  uint16                                 padding_header;

  if ((params->remote_host != SMEM_INVALID_HOST) && (params->remote_host >= SMEM_NUM_HOSTS)) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if (params->remote_host == SMEM_INVALID_HOST) {
    info = &smem_info_prt[SMEM_THIS_HOST];
  } else {
    info = &smem_info_prt[params->remote_host];
  }

  if (info->size == 0) {
    params->buffer = NULL;
    return SMEM_STATUS_NOT_FOUND;
  }

  smem_spin_lock (SMEM_SPINLOCK_SMEM_ALLOC);

  //
  // Refresh the free offsets from the shared header (other hosts allocate
  // too) and sanity check them.
  //
  info->offset_free_cached   = info->header->offset_free_cached;
  info->offset_free_uncached = info->header->offset_free_uncached;

  if (  (info->offset_free_uncached > info->offset_free_cached)
 #if !QHYP_SDM855
     || (info->offset_free_uncached < sizeof (smem_partition_header_type))
 #endif
     || (info->offset_free_uncached > info->size)
     || (info->offset_free_cached > info->size))
  {
    smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
    return SMEM_STATUS_OUT_OF_RESOURCES;
  }

  //
  // Uncached items, bottom-up. A whole item header must fit below the
  // free offset (SDM855: only its start).
  //
  smem_part_ensure_uncached_mapping (info, info->offset_free_uncached);

  size_remaining = info->size - sizeof (smem_partition_header_type);

  item_hdr   = (smem_partition_allocation_header_type *)(SMEM_PART_ADDR_OF (info->header) + sizeof (smem_partition_header_type));
  limit_addr = SMEM_PART_ADDR_OF (info->header) + info->offset_free_uncached;

 #if QHYP_SDM855
  while (SMEM_PART_ADDR_OF (item_hdr) < limit_addr) {
    status = smem_part_process_item (info, params, &item_hdr, 0, &size_remaining, FALSE);
    if (status == SMEM_PART_ITEM_FOUND) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return SMEM_STATUS_SUCCESS;
    }
  }

 #else
  while ((uint8 *)item_hdr + sizeof (smem_partition_allocation_header_type) <= limit_addr) {
    status = smem_part_process_item (info, params, &item_hdr, 0, &size_remaining, FALSE);
    if ((status == SMEM_PART_ITEM_FOUND) || (status == SMEM_PART_ITEM_CORRUPT)) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return status;
    }
  }

 #endif

  //
  // Cached items, top-down, as long as the item header lies inside the
  // partition (SDM855: not checked).
  //
  smem_part_ensure_cached_mapping (info, info->offset_free_cached);

  padding_header = SMEM_ROUND_UP (sizeof (smem_partition_allocation_header_type), info->size_cacheline) -
                   sizeof (smem_partition_allocation_header_type);

  item_hdr = (smem_partition_allocation_header_type *)(SMEM_PART_ADDR_OF (info->header) + info->size - padding_header -
                                                       sizeof (smem_partition_allocation_header_type));
  limit_addr = SMEM_PART_ADDR_OF (info->header) + info->offset_free_cached;

  while (SMEM_PART_ADDR_OF (item_hdr) >= limit_addr) {
 #if QHYP_SDM855
    status = smem_part_process_item (info, params, &item_hdr, padding_header, &size_remaining, TRUE);
    if (status == SMEM_PART_ITEM_FOUND) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return SMEM_STATUS_SUCCESS;
    }

 #else
    if ((uint8 *)item_hdr + sizeof (smem_partition_allocation_header_type) > (uint8 *)info->header + info->size) {
      break;
    }

    status = smem_part_process_item (info, params, &item_hdr, padding_header, &size_remaining, TRUE);
    if ((status == SMEM_PART_ITEM_FOUND) || (status == SMEM_PART_ITEM_CORRUPT)) {
      smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);
      return status;
    }

 #endif
  }

  smem_spin_unlock (SMEM_SPINLOCK_SMEM_ALLOC);

  return SMEM_STATUS_NOT_FOUND;
}

/**
  smem_alloc for the partitioned backend (local partition only).

  Original: 0x8572d1f4
**/
void *
smem_part_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  smem_alloc_params_type  params;
  int32                   ret;

  if (smem_type < SMEM_FIRST_PARTITION_ITEM) {
    return NULL;
  }

  params.remote_host = SMEM_INVALID_HOST;
  params.smem_type   = smem_type;
  params.size        = buf_size;
  params.buffer      = NULL;
  params.flags       = 0;

  ret = smem_part_alloc_ex (&params);

  return (ret == SMEM_STATUS_SUCCESS) ? params.buffer : NULL;
}

/**
  smem_get_addr for the partitioned backend (local partition only).

  Original: 0x8572d268
**/
void *
smem_part_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  smem_alloc_params_type  params;
  int32                   ret;

  params.remote_host = SMEM_INVALID_HOST;
  params.smem_type   = smem_type;
  params.size        = 0;
  params.buffer      = NULL;
  params.flags       = 0;

  ret = smem_part_get_addr_ex (&params);

  *buf_size = params.size;

  return (ret == SMEM_STATUS_SUCCESS) ? params.buffer : NULL;
}

/**
  Discover the partitions from the table of contents at the end of SMEM.

  The partition shared with no particular host (both hosts
  SMEM_COMMON_HOST) is stored as the local one. As in stock, only
  remote_host and smem_type of the probe params are set.

  Original: 0x8572d87c
**/
void
smem_part_init (
  void
  )
{
  uint32                  i;
  uint8                   *smem_base;
  uint32                  smem_size;
  uint32                  size;
  smem_alloc_params_type  params;
  int32                   status;
  smem_toc_type           *toc;

  for (i = 0; i < SMEM_NUM_HOSTS; i++) {
    smem_info_prt[i].size = 0;
  }

  smem_base = smem_info.smem_base_addr;
  smem_size = smem_info.smem_size;
  toc       = (smem_toc_type *)(smem_base + smem_size - SMEM_TOC_SIZE);

  if (toc->identifier != SMEM_TOC_IDENTIFIER) {
    return;
  }

 #if QHYP_SDM855
  SMEM_ASSERT_AT_LINE (toc->version == SMEM_TOC_VERSION, 931);
  SMEM_ASSERT_AT_LINE (toc->num_entries <= SMEM_TOC_MAX_ENTRIES, 932);
 #else
  SMEM_ASSERT_AT_LINE (toc->version == SMEM_TOC_VERSION, 939);
  SMEM_ASSERT_AT_LINE (toc->num_entries <= SMEM_TOC_MAX_ENTRIES, 940);
 #endif

  for (i = 0; i < toc->num_entries; i++) {
    smem_host_type       remote_host;
    smem_host_type       host0;
    smem_host_type       host1;
    smem_toc_entry_type  *entry;

    entry = &toc->entry[i];
    host0 = entry->host0;
    host1 = entry->host1;

    if ((host0 == SMEM_COMMON_HOST) && (host1 == SMEM_COMMON_HOST)) {
      remote_host = SMEM_THIS_HOST;
    } else {
      if (host0 == SMEM_THIS_HOST) {
        remote_host = host1;
      } else if (host1 == SMEM_THIS_HOST) {
        remote_host = host0;
      } else {
        remote_host = SMEM_INVALID_HOST;
      }

      if (remote_host >= SMEM_NUM_HOSTS) {
 #if QHYP_SDM855
        continue;
 #else
        remote_host = SMEM_INVALID_HOST;
 #endif
      }
    }

    size = entry->size;
 #if QHYP_SDM855
    if ((remote_host == SMEM_INVALID_HOST) || (size == 0)) {
 #else
    if ((size == 0) || (remote_host == SMEM_INVALID_HOST) || (size >= smem_size)) {
 #endif
      continue;
    }

    {
      uint32                      size_cacheline;
      uint32                      partition_offset;
      uint32                      part_size;
      uint32                      offset_mapped_uncached;
      smem_partition_header_type  *hdr;

      partition_offset = entry->offset;
      size_cacheline   = entry->size_cacheline;

 #if QHYP_SDM855
      hdr = (smem_partition_header_type *)(smem_base + partition_offset);

      SMEM_ASSERT_AT_LINE (((uintptr_t)hdr & (SMEM_PAGE_SIZE - 1)) == 0, 985);
      SMEM_ASSERT_AT_LINE (hdr->identifier == SMEM_PARTITION_HEADER_IDENTIFIER, 986);
      SMEM_ASSERT_AT_LINE (partition_offset != 0, 987);
      SMEM_ASSERT_AT_LINE (partition_offset < smem_size - SMEM_TOC_SIZE, 988);
 #else
      SMEM_ASSERT_AT_LINE (partition_offset != 0, 988);
      SMEM_ASSERT_AT_LINE (partition_offset < smem_size - SMEM_TOC_SIZE, 989);

      hdr = (smem_partition_header_type *)(smem_base + partition_offset);

      SMEM_ASSERT_AT_LINE (((uintptr_t)hdr & (SMEM_PAGE_SIZE - 1)) == 0, 996);
      SMEM_ASSERT_AT_LINE (hdr->identifier == SMEM_PARTITION_HEADER_IDENTIFIER, 997);
 #endif

      part_size = hdr->size;
      if (part_size != size) {
        continue;
      }

      offset_mapped_uncached = smem_os_map_page_attr (partition_offset, sizeof (smem_partition_header_type), FALSE);

      {
        smem_partition_info_type  *prt;

        prt = &smem_info_prt[remote_host];

        prt->header                        = hdr;
        prt->size                          = size;
        prt->size_cacheline                = size_cacheline;
        prt->offset_free_uncached          = sizeof (smem_partition_header_type);
        prt->offset_free_cached            = size;
        prt->offset_mapped_uncached        = offset_mapped_uncached;
        prt->offset_mapped_cached          = size;
        prt->debug_info.num_alloc_uncached = 0;
        prt->debug_info.num_alloc_cached   = 0;
        prt->debug_info.num_scan_uncached  = 0;
        prt->debug_info.num_scan_cached    = 0;
      }

      //
      // Validate the partition by scanning it.
      //
      params.remote_host = remote_host;
      params.smem_type   = SMEM_MEM_FIRST;

      status = smem_part_get_addr_ex (&params);
      if ((status != SMEM_STATUS_NOT_FOUND) && (status != SMEM_STATUS_SUCCESS)) {
        HYP_LOGN (HYP_LOG_FATAL, "SMEM Partition %d init failed with status 0x%x", remote_host, status);
      }
    }
  }
}

/**
  Size of the partition shared with remote_host (0 if none).

  Original: 0x8572db30
**/
uint32
smem_get_partition_sz (
  smem_host_type  remote_host
  )
{
  if (remote_host >= SMEM_NUM_HOSTS) {
    return 0;
  }

  return smem_info_prt[remote_host].size;
}
