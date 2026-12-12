/** @file
  QHYP port of core/mproc/smem/src/smem.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x85776f98 HYP_RW */
smem_info_type  smem_info;

//
// Code
//

// Original: 0x8572cd4c
void *
smem_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  if (  ((smem_info.state == SMEM_STATE_INITIALIZED) || (smem_init (), (smem_info.state == SMEM_STATE_INITIALIZED)))
     && smem_info.funcs
     && smem_info.funcs->alloc
     && (smem_info.max_items > (uint32)smem_type))
  {
    return smem_info.funcs->alloc ((uint32)smem_type, buf_size);
  } else {
    return 0;
  }
}

// Original: 0x8572cde0
void
smem_init (
  void
  )
{
  int64  value;

  if (smem_info.state != SMEM_STATE_INITIALIZED) {
    smem_os_init ();
    smem_targ_init ();
    smem_info.smem_phys_base_addr = smem_targ_base_addr_get ();
    smem_info.smem_size           = smem_targ_size_get ();
    smem_info.smem_base_addr      = (uint8 *)smem_os_map_memory_va (smem_info.smem_phys_base_addr, smem_info.smem_size);
    if (smem_info.smem_base_addr) {
      smem_info.max_items = smem_targ_max_items_get ();
      if (*((_DWORD *)smem_info.smem_base_addr + 48) != 1) {
        hyp_log (4u, "SMEM is not initialized by Boot.");
      }

      smem_spin_lock_init ();
      if ((*((_DWORD *)smem_info.smem_base_addr + 23) & 0xFFFF0000) == 0xB0000) {
        smem_info.version = *((_DWORD *)smem_info.smem_base_addr + 23);
        smem_info.funcs   = &smem_legacy_funcs;
        smem_legacy_init ();
      } else {
        smem_info.version = 786432;
        smem_info.funcs   = &smem_part_funcs;
      }

      smem_part_init ();
      memory_barrier ();
      smem_info.state = SMEM_STATE_INITIALIZED;
      if (!smem_version_set (SMEM_VERSION_INFO, smem_info.version, 0xFFFF0000)) {
        hyp_log (4u, "smem_init: major version (%d) does not match all procs!", smem_info.version);
      }
    } else {
      hyp_log (
        4u,
        "SMEM base addr=0x%08X, size=%d memory mapping failed.",
        smem_info.smem_phys_base_addr,
        smem_info.smem_size
        );
    }
  }
}

// Original: 0x8572cf10
void *
smem_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  void  *(*get_addr)(
    smem_mem_type,
    uint32 *
    );

  if (  ((smem_info.state == SMEM_STATE_INITIALIZED) || (smem_init (), (smem_info.state == SMEM_STATE_INITIALIZED)))
     && smem_info.funcs
     && ((get_addr = smem_info.funcs->get_addr) != 0)
     && (smem_info.max_items > (uint32)smem_type))
  {
    return get_addr (smem_type, buf_size);
  } else {
    return 0;
  }
}

// Original: 0x8572cfa4
int32
smem_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  bool   flag;
  int32  result;

  int32  (*alloc_ex)(
    smem_alloc_params_type *
    );

  if (!params) {
    return -2;
  }

  if (smem_info.state == SMEM_STATE_INITIALIZED) {
    flag = 0;
  } else {
    smem_init ();
    flag = smem_info.state != SMEM_STATE_INITIALIZED;
  }

  result = -1;
  if (!flag && smem_info.funcs) {
    alloc_ex = smem_info.funcs->alloc_ex;
    if (!alloc_ex) {
      return -1;
    }

    if (params->smem_type < (uint32)smem_info.max_items) {
      if (  (smem_init_partitions_completed == 1)
         || (params->remote_host == SMEM_INVALID_HOST)
         || (params->remote_host == SMEM_HYP))
      {
        return alloc_ex (params);
      }

      return -1;
    }

    return -2;
  }

  return result;
}

// Original: 0x8572d05c
int32
smem_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  bool   flag;
  int32  result;

  int32  (*get_addr_ex)(
    smem_alloc_params_type *
    );

  if (!params) {
    return -2;
  }

  if (smem_info.state == SMEM_STATE_INITIALIZED) {
    flag = 0;
  } else {
    smem_init ();
    flag = smem_info.state != SMEM_STATE_INITIALIZED;
  }

  result = -1;
  if (!flag && smem_info.funcs) {
    get_addr_ex = smem_info.funcs->get_addr_ex;
    if (!get_addr_ex) {
      return -1;
    }

    if (params->smem_type < (uint32)smem_info.max_items) {
      if (  (smem_init_partitions_completed == 1)
         || (params->remote_host == SMEM_INVALID_HOST)
         || (params->remote_host == SMEM_HYP))
      {
        return get_addr_ex (params);
      }

      return -1;
    }

    return -2;
  }

  return result;
}

// Original: 0x8572d114
boolean
smem_version_set (
  smem_mem_type  type,
  uint32         version,
  uint32         mask
  )
{
  uint8    *smemAlloc;
  uint32   value;
  uint32   value2;
  boolean  result;
  int      value3;
  _BOOL4   flag;

  if (type == SMEM_VERSION_INFO) {
    smemAlloc = smem_info.smem_base_addr + 64;
    goto LABEL_5;
  }

  if ((uint32)(type - 107) > 0x18) {
    return 0;
  }

  smemAlloc = (uint8 *)smem_alloc (type, 0x80u);
  if (!smemAlloc) {
    hyp_log (4u, "smem_version_set: Unable to allocate version array: type %d.", type);
    return 0;
  }

LABEL_5:
  value                 = mask & version;
  *(_DWORD *)smemAlloc |= value;
  memory_barrier ();
  value2 = 1;
  result = 1;
  do {
    value3     = *(_DWORD *)smemAlloc;
    smemAlloc += 4;
    flag       = (value3 & mask) == 0 || (value3 & mask) == value;
    if (!flag) {
      result = 0;
    }

    if (!flag) {
      break;
    }
  } while (value2++ < 0x20);

  return result;
}

// Original: 0x8572d1ec
uint32
smem_get_num_hosts (
  void
  )
{
  return 11;
}
