/** @file
  QHYP port of core/mproc/smem/src/smem_partition.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
smem_part_ensure_cached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  );

static void
smem_part_ensure_uncached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  );

static boolean
smem_part_process_item (
  smem_partition_info_type               *info,
  smem_alloc_params_type                 *params,
  smem_partition_allocation_header_type  **item_hdr,
  uint16                                 padding_header,
  uint32                                 *size_remaining,
  boolean                                cached
  );

//
// Data
//
static smem_partition_info_type  smem_info_prt[11];

/* 0x85746528 HYP_CODE1 */
const smem_funcs_type  smem_part_funcs = {
  .alloc       = smem_part_alloc,
  .get_addr    = smem_part_get_addr,
  .alloc_ex    = smem_part_alloc_ex,
  .get_addr_ex = smem_part_get_addr_ex
};

/* 0x858be610 HYP_ZI */
static smem_partition_info_type  smem_info_prt[11];

//
// Code
//

// Original: 0x8572d1f4
void *
smem_part_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  smem_alloc_params_type  params;

  if ((uint32)smem_type < SMEM_AARM_PARTITION_TABLE) {
    return 0;
  }

  params.smem_type   = smem_type;
  params.size        = buf_size;
  params.buffer      = 0;
  params.flags       = 0;
  params.remote_host = SMEM_INVALID_HOST;
  if (smem_part_alloc_ex (&params)) {
    return 0;
  } else {
    return params.buffer;
  }
}

// Original: 0x8572d268
void *
smem_part_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  int32                   addr;
  smem_alloc_params_type  params;

  params.remote_host = SMEM_INVALID_HOST;
  params.smem_type   = smem_type;
  params.size        = 0;
  params.buffer      = 0;
  params.flags       = 0;
  addr               = smem_part_get_addr_ex (&params);
  *buf_size          = params.size;
  if (addr) {
    return 0;
  } else {
    return params.buffer;
  }
}

// Original: 0x8572d2e0
int32
smem_part_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  int64                       remote_host;
  uint32                      size;
  smem_partition_info_type    *info;
  uint32                      size_total;
  uint32                      value;
  uint32                      value2;
  uint64                      size_cacheline;
  short                       padding_data;
  int64                       offset_free_uncached;
  smem_partition_header_type  *header2;
  char                        *str;
  smem_partition_header_type  *header3;
  smem_mem_type               smemType;
  uint32                      offsetFreeUncached;
  int64                       offset_free_cached;
  uint64                      sizeCacheline;
  smem_partition_header_type  *header;
  char                        *str2;
  uint64                      value3;
  uint64                      sizeCacheline2;
  smem_partition_header_type  *header4;
  uint32                      offsetFreeCached;
  smem_mem_type               smem_type;

  remote_host = (uint32)params->remote_host;
  if (((_DWORD)remote_host != 0xFFFF) && ((uint32)remote_host > 0xA)) {
    return -2;
  }

  if (params->smem_type >= (uint32)smem_info.max_items) {
    return -2;
  }

  size = params->size;
  if (size - 1 >= smem_info.smem_size) {
    return -2;
  }

  if ((_DWORD)remote_host == 0xFFFF) {
    info = &smem_info_prt[9];
  } else {
    info = &smem_info_prt[remote_host];
  }

  if (!info->size) {
    params->buffer = 0;
    return -3;
  }

  size_total = (size + 7) & 0xFFFFFFF8;
  if (info && ((params->flags & 0x80000000) != 0)) {
    size_cacheline = info->size_cacheline;
    value2         = (size - 1 + (uint32)size_cacheline) / (uint32)size_cacheline * size_cacheline;
    value          = value2 + (size_cacheline + 15) / size_cacheline * size_cacheline;
  } else {
    value  = size_total + 16;
    value2 = (size + 7) & 0xFFFFFFF8;
  }

  smem_spin_lock (3u);
  if (smem_part_get_addr_ex (params)) {
    if (!smem_tzhyp_early_boot_check ()) {
      smem_spin_unlock (3u);
      return -1;
    }

    padding_data = value2 - size;
    if ((params->flags & 0x80000000) != 0) {
      offset_free_cached = info->offset_free_cached;
      if (value <= (int)offset_free_cached - info->offset_mapped_uncached) {
        sizeCacheline  = info->size_cacheline;
        header         = info->header;
        params->size   = size_total;
        str2           = (char *)header + offset_free_cached;
        value3         = (uint64)&str2[(sizeCacheline + 15) % sizeCacheline + -15LL - sizeCacheline];
        params->buffer = &str2[-value];
        smem_part_ensure_cached_mapping (info, offset_free_cached - value);
        *(_DWORD *)(value3 + 4)           = value2;
        sizeCacheline2                    = info->size_cacheline;
        header4                           = info->header;
        offsetFreeCached                  = info->offset_free_cached - value;
        info->offset_free_cached          = offsetFreeCached;
        header4->offset_free_cached       = offsetFreeCached;
        LODWORD (header4)                 = info->debug_info.num_alloc_cached;
        smem_type                         = params->smem_type;
        *(_WORD *)value3                  = -23131;
        *(_WORD *)(value3 + 8)            = padding_data;
        *(_WORD *)(value3 + 2)            = smem_type;
        *(_WORD *)(value3 + 10)           = -16 - (sizeCacheline2 + 15) % sizeCacheline2 + sizeCacheline2 + 15;
        info->debug_info.num_alloc_cached = (_DWORD)header4 + 1;
        goto LABEL_29;
      }
    } else {
      offset_free_uncached = info->offset_free_uncached;
      if (value <= info->offset_mapped_cached - (int)offset_free_uncached) {
        header2        = info->header;
        params->size   = size_total;
        str            = (char *)header2 + offset_free_uncached;
        params->buffer = (char *)&header2->offset_free_cached + offset_free_uncached;
        smem_part_ensure_uncached_mapping (info, offset_free_uncached + value);
        *((_DWORD *)str + 1)                = value2;
        header3                             = info->header;
        smemType                            = params->smem_type;
        offsetFreeUncached                  = info->offset_free_uncached + value;
        info->offset_free_uncached          = offsetFreeUncached;
        header3->offset_free_uncached       = offsetFreeUncached;
        LODWORD (header3)                   = info->debug_info.num_alloc_uncached;
        *((_WORD *)str + 1)                 = smemType;
        *(_WORD *)str                       = -23131;
        *((_WORD *)str + 4)                 = padding_data;
        *((_WORD *)str + 5)                 = 0;
        info->debug_info.num_alloc_uncached = (_DWORD)header3 + 1;
LABEL_29:
        memory_barrier ();
        smem_spin_unlock (3u);
        return 0;
      }
    }

    smem_spin_unlock (3u);
    return -3;
  }

  smem_spin_unlock (3u);
  if (params->size == size_total) {
    return 0;
  } else {
    return -6;
  }
}

// Original: 0x8572d560
int32
smem_part_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  int64                                  remote_host;
  smem_partition_info_type               *info;
  smem_partition_header_type             *header;
  uint32                                 offset_free_cached;
  uint32                                 offset_free_uncached;
  uint32                                 size;
  bool                                   flag;
  smem_partition_allocation_header_type  *smemPartitionAllocationHeader;
  uint32                                 value;
  int                                    paddingHeader;
  uint32                                 value2;
  uint32                                 value3;
  uint32                                 size_remaining;
  smem_partition_allocation_header_type  *item_hdr;

  remote_host = (uint32)params->remote_host;
  if (((_DWORD)remote_host != 0xFFFF) && ((uint32)remote_host > 0xA)) {
    return -2;
  }

  if ((_DWORD)remote_host == 0xFFFF) {
    info = &smem_info_prt[9];
  } else {
    info = &smem_info_prt[remote_host];
  }

  if (!info->size) {
    params->buffer = 0;
    return -4;
  }

  smem_spin_lock (3u);
  header                     = info->header;
  offset_free_cached         = info->header->offset_free_cached;
  info->offset_free_cached   = offset_free_cached;
  offset_free_uncached       = header->offset_free_uncached;
  info->offset_free_uncached = offset_free_uncached;
  if (  (offset_free_uncached > offset_free_cached)
     || ((size = info->size, (offset_free_uncached <= size)) ? (flag = offset_free_cached > size) : (flag = 1), flag))
  {
    smem_spin_unlock (3u);
    return -3;
  }

  smem_part_ensure_uncached_mapping (info, offset_free_uncached);
  smemPartitionAllocationHeader = (smem_partition_allocation_header_type *)((uint32)info->header + 32LL);
  value                         = (uint32)info->header + info->offset_free_uncached;
  size_remaining                = info->size - 32;
  item_hdr                      = smemPartitionAllocationHeader;
  if (value <= (uint32)smemPartitionAllocationHeader) {
LABEL_21:
    smem_part_ensure_cached_mapping (info, info->offset_free_cached);
    paddingHeader = ((uint64)info->size_cacheline + 15) / info->size_cacheline * info->size_cacheline + 65520;
    value2        = info->size
                    + LODWORD (info->header)
                    - (uint16)(((uint64)info->size_cacheline + 15)
                               / info->size_cacheline
                               * LOWORD (info->size_cacheline)
                               - 16)
                    - 16;
    value3   = info->offset_free_cached + LODWORD (info->header);
    item_hdr = (smem_partition_allocation_header_type *)(info->size
                                                         + LODWORD (info->header)
                                                         - (uint16)(((uint64)info->size_cacheline + 15)
                                                                    / info->size_cacheline
                                                                    * LOWORD (info->size_cacheline)
                                                                    - 16)
                                                         - 16LL);
    if (value3 > value2) {
LABEL_24:
      smem_spin_unlock (3u);
      return -4;
    }

    while (!smem_part_process_item (info, params, &item_hdr, paddingHeader, &size_remaining, 1u)) {
      if (value3 > (uint32)item_hdr) {
        goto LABEL_24;
      }
    }
  } else {
    while (!smem_part_process_item (info, params, &item_hdr, 0, &size_remaining, 0)) {
      if (value <= (uint32)item_hdr) {
        goto LABEL_21;
      }
    }
  }

  smem_spin_unlock (3u);
  return 0;
}

// Original: 0x8572d734
void
smem_part_ensure_cached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  )
{
  uint32  offset_mapped_cached;

  offset_mapped_cached = info->offset_mapped_cached;
  if (offset_mapped_cached > new_offset) {
    info->offset_mapped_cached = offset_mapped_cached
                                 - ((4095
                                     - new_offset
                                     + offset_mapped_cached
                                     + (((uint16)LODWORD (info->header)
                                         - LOWORD (smem_info.smem_base_addr)
                                         + (_WORD)new_offset)
                                        & 0xFFF))
                                    & 0xFFFFF000);
  }
}

// Original: 0x8572d778
void
smem_part_ensure_uncached_mapping (
  smem_partition_info_type  *info,
  uint32                    new_offset
  )
{
  uint32  offset_mapped_uncached;

  offset_mapped_uncached = info->offset_mapped_uncached;
  if (offset_mapped_uncached < new_offset) {
    info->offset_mapped_uncached = ((new_offset
                                     + 4095
                                     - offset_mapped_uncached
                                     + (((_WORD)offset_mapped_uncached
                                         + (uint16)LODWORD (info->header)
                                         - LOWORD (smem_info.smem_base_addr))
                                        & 0xFFF))
                                    & 0xFFFFF000)
                                   + offset_mapped_uncached;
  }
}

// Original: 0x8572d7b8
boolean
smem_part_process_item (
  smem_partition_info_type               *info,
  smem_alloc_params_type                 *params,
  smem_partition_allocation_header_type  **item_hdr,
  uint16                                 padding_header,
  uint32                                 *size_remaining,
  boolean                                cached
  )
{
  smem_partition_allocation_header_type  *smem_partition_allocation_header;
  int64                                  size;
  int64                                  value;
  boolean                                result;
  int                                    smem_type;
  smem_mem_type                          smem_type2;
  smem_partition_allocation_header_type  *buffer2;
  uint32                                 flags2;
  uint32                                 padding_data;

  smem_partition_allocation_header = *item_hdr;
  if ((*item_hdr)->canary != 42405) {
    return 0;
  }

  size = smem_partition_allocation_header->size;
  if ((uint32)size > info->size) {
    return 0;
  }

  LODWORD (value) = size + padding_header + 16;
  if (*size_remaining < (uint32)value) {
    return 0;
  }

  smem_type        = smem_partition_allocation_header->smem_type;
  smem_type2       = params->smem_type;
  *size_remaining -= value;
  if (smem_type2 == smem_type) {
    if (cached) {
      buffer2 = (smem_partition_allocation_header_type *)((char *)smem_partition_allocation_header - size);
      flags2  = params->flags | 0x80000000;
    } else {
      buffer2 = smem_partition_allocation_header + 1;
      flags2  = params->flags & 0x7FFFFFFF;
    }

    params->buffer                   = buffer2;
    params->flags                    = flags2;
    smem_partition_allocation_header = *item_hdr;
    padding_data                     = (*item_hdr)->padding_data;
    if ((uint32)size < padding_data) {
      return 0;
    }

    result       = 1;
    params->size = (size + 7 - padding_data) & 0xFFFFFFF8;
  } else {
    result = 0;
  }

  value = (uint32)value;
  if (cached) {
    value = -(int64)(uint32)value;
  }

  *item_hdr = (smem_partition_allocation_header_type *)((char *)smem_partition_allocation_header + value);
  return result;
}

// Original: 0x8572d87c
// Note: the stock compiler folded a conditional select, knowing that w26<Bu.
void
smem_part_init (
  void
  )
{
  int64                       value;
  uint32                      *p_size;
  uint32                      smem_size;
  uint8                       *ptr;
  uint32                      value2;
  uint32                      value3;
  uint8                       *ptr2;
  int64                       value4;
  uint8                       *ptr3;
  smem_host_type              remoteHost;
  int                         value5;
  smem_host_type              smemHost;
  bool                        flag;
  int                         value6;
  uint32                      page_size;
  uint8                       *ptr4;
  int64                       value7;
  uint32                      part_size;
  smem_partition_header_type  *hdr;
  smem_partition_info_type    *prt;
  int32                       addr;
  uint32                      value8;
  uint8                       *smem_base_addr;
  smem_alloc_params_type      params;

  value  = 0;
  p_size = &smem_info_prt[0].size;
  do {
    ++value;
    *p_size = 0;
    p_size += 12;
  } while (value != 11);

  smem_size      = smem_info.smem_size;
  smem_base_addr = smem_info.smem_base_addr;
  ptr            = &smem_info.smem_base_addr[smem_info.smem_size - 4096];
  if (*(_DWORD *)ptr == 1129272356) {
    if (*(_DWORD *)&smem_info.smem_base_addr[smem_info.smem_size - 4092] != 1) {
      hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 931);
    }

    value2 = *((_DWORD *)ptr + 2);
    if (value2 >= 0x15) {
      hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 932);
      value2 = *((_DWORD *)ptr + 2);
    }

    if (value2) {
      value3 = 0;
      ptr2   = ptr + 32;
      value8 = smem_size - 4096;
      do {
        value4     = value3;
        ptr3       = &ptr2[48 * value3];
        remoteHost = SMEM_HYP;
        value5     = *((uint16 *)ptr3 + 6);
        smemHost   = *((uint16 *)ptr3 + 7);
        flag       = value5 == 65534 && smemHost == SMEM_COMMON_HOST;
        if (  flag
           || ((smemHost != SMEM_HYP) ? (value6 = 0xFFFF) : (value6 = value5),
               (value5 != 9) ? (remoteHost = value6) : (remoteHost = smemHost),
               ((uint32)remoteHost <= SMEM_NPU)))
        {
          page_size = *(_DWORD *)&ptr2[48 * value4 + 4];
          if (page_size) {
            ptr4      = &ptr2[48 * value4];
            value7    = *(uint32 *)ptr4;
            part_size = *((_DWORD *)ptr4 + 4);
            hdr       = (smem_partition_header_type *)&smem_base_addr[value7];
            if (((uint64)&smem_base_addr[value7] & 0xFFF) != 0) {
              hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 985);
            }

            if (hdr->identifier != 1414680612) {
              hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 986);
            }

            if (!(_DWORD)value7) {
              hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 987);
            }

            if ((uint32)value7 >= value8) {
              hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_part_init", 988);
            }

            if (hdr->size == page_size) {
              params.remote_host                              = remoteHost;
              params.smem_type                                = SMEM_MEM_FIRST;
              prt                                             = &smem_info_prt[remoteHost];
              prt->header                                     = hdr;
              prt->size                                       = page_size;
              prt->size_cacheline                             = part_size;
              prt->offset_mapped_uncached                     = ((value7 & 0xFFF) + 4127) & 0x3000;
              prt->offset_mapped_cached                       = page_size;
              prt->offset_free_uncached                       = 32;
              prt->offset_free_cached                         = page_size;
              *(_QWORD *) &prt->debug_info.num_alloc_uncached = 0;
              *(_QWORD *) &prt->debug_info.num_scan_uncached  = 0;
              addr                                            = smem_part_get_addr_ex (&params);
              if (addr != -4) {
                if (addr) {
                  hyp_log (4u, "SMEM Partition %d init failed with status 0x%x", remoteHost, addr);
                }
              }
            }
          }
        }

        value3 = value4 + 1;
      } while ((uint32)(value4 + 1) < *((_DWORD *)ptr + 2));
    }
  }
}

// Original: 0x8572db30
uint32
smem_get_partition_sz (
  smem_host_type  remote_host
  )
{
  if ((uint32)remote_host > SMEM_NPU) {
    return 0;
  } else {
    return smem_info_prt[remote_host].size;
  }
}
