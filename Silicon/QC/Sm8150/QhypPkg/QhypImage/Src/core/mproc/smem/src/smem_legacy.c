/** @file
  QHYP port of core/mproc/smem/src/smem_legacy.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void *
smem_legacy_alloc_static (
  smem_mem_type  smem_type,
  uint32         buf_size
  );

static uint32
smem_legacy_get_static_size (
  smem_mem_type  tag
  );

static uint32
smem_legacy_get_offset (
  smem_mem_type  tag
  );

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
// Data without debug information (types and values recovered from the image)
//
/* 0x857717d0 */
// smem_legacy_info.heap_info (smem_heap_info_type *)
_DWORD  *smem_legacy_info_0 = (_DWORD *)0xFFFFFFFFFFFFFFFFULL;

/* 0x857717d8 */
// smem_legacy_info.alloc_table (smem_alloc_table_type *)
int64  smem_legacy_info_1 = -1LL;

//
// Code
//

// Original: 0x8572db58
void *
smem_legacy_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  uint8   *ret;
  uint32  value;
  uint32  *ptr;
  _DWORD  *smem_legacy_info0;
  uint32  value2;
  bool    flag;
  uint32  value3;
  int64   value4;
  _DWORD  *ptr2;

  if ((uint32)smem_type <= SMEM_MEMORY_BARRIER_LOCATION) {
    return smem_legacy_alloc_static (smem_type, buf_size);
  }

  if ((uint32)smem_type <= SMEM_IPA_FILTER_TABLE) {
    value = (buf_size + 7) & 0xFFFFFFF8;
    smem_spin_lock (3u);
    if (*(_DWORD *)(smem_legacy_info_1 + 16LL * (uint32)smem_type) == 1) {
      ptr = (uint32 *)(smem_legacy_info_1 + 16LL * (uint32)smem_type);
      if ((value == ptr[2]) && (ptr[3] <= 3)) {
        ret = &smem_info.smem_base_addr[ptr[1]];
LABEL_15:
        smem_spin_unlock (3u);
        return ret;
      }
    } else if (smem_tzhyp_early_boot_check ()) {
      smem_legacy_info0 = smem_legacy_info_0;
      value2            = *((_DWORD *)smem_legacy_info_0 + 2);
      flag              = value2 >= value;
      value3            = value2 - value;
      if (flag) {
        value4                              = *((uint32 *)smem_legacy_info_0 + 1);
        *((_DWORD *)smem_legacy_info_0 + 1) = value4 + value;
        smem_legacy_info0[2]                = value3;
        ptr2                                = (_DWORD *)(smem_legacy_info_1 + 16LL * (uint32)smem_type);
        ptr2[1]                             = value4;
        ptr2[2]                             = value;
        *ptr2                               = 1;
        ret                                 = &smem_info.smem_base_addr[value4];
      } else {
        ret = 0;
      }

      memory_barrier ();
      goto LABEL_15;
    }

    ret = 0;
    goto LABEL_15;
  }

  return 0;
}

// Original: 0x8572dc78
void *
smem_legacy_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  uint32  static_size;
  uint32  *ptr;
  int64   value;
  _DWORD  *ptr2;
  uint8   *ret;
  int64   value2;

  if ((uint32)smem_type > SMEM_MEMORY_BARRIER_LOCATION) {
    if ((uint32)smem_type >= SMEM_INVALID) {
      hyp_log (4u, "Invalid SMEM memory type, %d, requested.", smem_type);
    }

    smem_spin_lock (3u);
    if (  (*(_DWORD *)(smem_legacy_info_1 + 16LL * (uint32)smem_type) != 1)
       || (ptr = (uint32 *)(smem_legacy_info_1 + 16LL * (uint32)smem_type),
           value = ptr[2],
           *buf_size = value,
           ptr2 = ptr + 3,
           (ptr[3] >= 4))
       || (value2 = ptr[1], ((ret = &smem_info.smem_base_addr[value2]) != 0))
       && !*ptr2
       && (  ((uint32)value2 >= smem_info.smem_size)
          || (&ret[value] >= &smem_info.smem_base_addr[(uint64)smem_info.smem_size])))
    {
      ret       = 0;
      *buf_size = 0;
    }

    smem_spin_unlock (3u);
    return ret;
  } else {
    static_size = smem_legacy_get_static_size (smem_type);
    *buf_size   = static_size;
    return smem_legacy_alloc_static (smem_type, static_size);
  }
}

// Original: 0x8572dd78
int32
smem_legacy_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  smem_host_type  remote_host;
  uint32          size_rounded8;
  void            *ret;

  remote_host = params->remote_host;
  if ((params->remote_host != SMEM_INVALID_HOST) && ((uint32)remote_host > SMEM_NPU)) {
    return -2;
  }

  if ((remote_host != SMEM_INVALID_HOST) && (remote_host != SMEM_HYP)) {
    return smem_part_alloc_ex (params);
  }

  size_rounded8 = (params->size + 7) & 0xFFFFFFF8;
  ret           = smem_legacy_alloc (params->smem_type, size_rounded8);
  if (!ret) {
    return -1;
  }

  params->buffer = ret;
  params->size   = size_rounded8;
  return 0;
}

// Original: 0x8572de00
int32
smem_legacy_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  smem_mem_type   smem_type;
  smem_host_type  remote_host;
  void            *addr;
  uint32          local_size;
  uint32          buf_size;

  smem_type = params->smem_type;
  if ((uint32)smem_type > SMEM_IPA_FILTER_TABLE) {
    return -2;
  }

  remote_host = params->remote_host;
  if ((params->remote_host != SMEM_INVALID_HOST) && ((uint32)remote_host > SMEM_NPU)) {
    return -2;
  }

  if ((remote_host != SMEM_INVALID_HOST) && (remote_host != SMEM_HYP)) {
    return smem_part_get_addr_ex (params);
  }

  addr = smem_get_addr (smem_type, &buf_size);
  if (!addr) {
    return -1;
  }

  local_size     = buf_size;
  params->buffer = addr;
  params->size   = local_size;
  return 0;
}

// Original: 0x8572ded4
void *
smem_legacy_alloc_static (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  int64                            value;
  const smem_legacy_buf_data_type  *smem_legacy_buf_data_tbl2;
  uint8                            *smem_base_addr;

  if (smem_type == SMEM_HW_RESET_DETECT) {
    if (buf_size == 8) {
      return smem_info.smem_base_addr + 8400;
    } else {
      return 0;
    }
  } else {
    value                     = 0;
    smem_legacy_buf_data_tbl2 = smem_legacy_buf_data_tbl;
    while (smem_legacy_buf_data_tbl2->tag != smem_type) {
      ++value;
      ++smem_legacy_buf_data_tbl2;
      if ((_DWORD)value == 9) {
        if (smem_legacy_buf_data_tbl2->tag != smem_type) {
          return 0;
        }

        break;
      }
    }

    if (smem_legacy_buf_data_tbl[value].size == buf_size) {
      smem_base_addr = smem_info.smem_base_addr;
      return &smem_base_addr[smem_legacy_get_offset (smem_type)];
    }

    return 0;
  }
}

// Original: 0x8572df70
uint32
smem_legacy_get_static_size (
  smem_mem_type  tag
  )
{
  int64                            value;
  const smem_legacy_buf_data_type  *i;

  value = 0;
  for (i = smem_legacy_buf_data_tbl; i->tag != tag; ++i) {
    if ((uint32)++ value >= 9) {
      if ((_DWORD)value == 9) {
        hyp_log (4u, "SMEM ASSERT in %s() function at %d line.", "smem_legacy_get_static_size", 230);
      }

      return smem_legacy_buf_data_tbl[value].size;
    }
  }

  return smem_legacy_buf_data_tbl[value].size;
}

// Original: 0x8572dfdc
void
smem_alloc_add_table_entry (
  smem_mem_type  smem_type,
  void           *buffer,
  uint32         size
  )
{
  int     offset;
  _DWORD  *ptr;
  _DWORD  *smem_legacy_info0;

  if (smem_legacy_info_1 == -1) {
    hyp_log (4u, "In new SMEM version smem_alloc_add_table_entry() is not supported", size);
  } else if ((uint32)smem_type < SMEM_IPA_FILTER_TABLE) {
    offset = (_DWORD)buffer - LODWORD (smem_info.smem_base_addr);
    smem_spin_lock (3u);
    ptr                                  = (_DWORD *)(smem_legacy_info_1 + 16LL * (uint32)smem_type);
    ptr[1]                               = offset;
    ptr[2]                               = size;
    *ptr                                 = 1;
    smem_legacy_info0                    = smem_legacy_info_0;
    *((_DWORD *)smem_legacy_info_0 + 1) += 8;
    smem_legacy_info0[2]                -= 8;
    memory_barrier ();
    smem_spin_unlock (3u);
  } else {
    hyp_log (4u, "Invalid smem_type=%d", (uint32)smem_type);
  }
}

// Original: 0x8572e0ac
void
smem_legacy_init (
  void
  )
{
  uint8  *smem_base_addr;
  uint8  *heap_info;

  smem_base_addr     = smem_info.smem_base_addr;
  smem_legacy_info_0 = (_DWORD *)&smem_base_addr[smem_legacy_get_offset (SMEM_HEAP_INFO)];
  if (*(_DWORD *)smem_legacy_info_0 != 1) {
    hyp_log (4u, "Can't initialize heap info");
  }

  smem_legacy_get_offset (SMEM_MEMORY_BARRIER_LOCATION);
  smem_legacy_get_static_size (SMEM_MEMORY_BARRIER_LOCATION);
  heap_info          = smem_info.smem_base_addr;
  smem_legacy_info_1 = (int64)&heap_info[smem_legacy_get_offset (SMEM_ALLOCATION_TABLE)];
}

// Original: 0x8572e138
uint32
smem_legacy_get_offset (
  smem_mem_type  tag
  )
{
  uint32                           ret;
  int                              value;
  const smem_legacy_buf_data_type  *smemLegacyBufDataTbl;
  uint32                           size;

  ret                  = 0;
  value                = 0;
  smemLegacyBufDataTbl = smem_legacy_buf_data_tbl;
  while (smemLegacyBufDataTbl->tag != tag) {
    size = smemLegacyBufDataTbl->size;
    ++value;
    ++smemLegacyBufDataTbl;
    ret += size;
    if (value == 9) {
      if (smemLegacyBufDataTbl->tag != tag) {
        hyp_log (4u, "Invalid memory type %d", tag);
      }

      return ret;
    }
  }

  return ret;
}
