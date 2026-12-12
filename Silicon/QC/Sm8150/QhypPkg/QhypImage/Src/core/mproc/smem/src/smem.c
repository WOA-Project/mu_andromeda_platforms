/** @file
  QHYP port of core/mproc/smem/src/smem.c (SC8180X hyp.elf, TZ.XF.5.7).

  Shared memory front end: lazy initialization and dispatch of the
  allocation / lookup calls to the legacy or partitioned backend.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define HYP_LOG_FATAL  4u

//
// Version words in the static allocation header.
//
#define SMEM_MAJOR_VERSION_MASK        0xFFFF0000u
#define SMEM_LEGACY_VERSION_ID         0x000B0000u
#define SMEM_VERSION_ID                0x000C0000u

//
// Data
//

/* 0x85776f98 HYP_RW */
smem_info_type  smem_info;

//
// Code
//

/**
  Allocate (or find) an SMEM item through the active backend.

  Original: 0x8572cd4c
**/
void *
smem_alloc (
  smem_mem_type  smem_type,
  uint32         buf_size
  )
{
  void  *smem_buf;

  smem_buf = NULL;

  if (smem_info.state != SMEM_STATE_INITIALIZED) {
    smem_init ();
  }

  if (  (smem_info.state == SMEM_STATE_INITIALIZED)
     && (smem_info.funcs != NULL)
     && (smem_info.funcs->alloc != NULL))
  {
    if ((uint32)smem_type < smem_info.max_items) {
      smem_buf = smem_info.funcs->alloc (smem_type, buf_size);
    }
  }

  return smem_buf;
}

/**
  Look up an existing SMEM item through the active backend.

  Original: 0x8572cf10
**/
void *
smem_get_addr (
  smem_mem_type  smem_type,
  uint32         *buf_size
  )
{
  void  *smem_buf;

  smem_buf = NULL;

  if (smem_info.state != SMEM_STATE_INITIALIZED) {
    smem_init ();
  }

  if (  (smem_info.state == SMEM_STATE_INITIALIZED)
     && (smem_info.funcs != NULL)
     && (smem_info.funcs->get_addr != NULL))
  {
    if ((uint32)smem_type < smem_info.max_items) {
      smem_buf = smem_info.funcs->get_addr (smem_type, buf_size);
    }
  }

  return smem_buf;
}

/**
  Extended allocation. Edge (remote host) items are only reachable once the
  partitions are initialized; local and hypervisor items always are.

  Original: 0x8572cfa4
**/
int32
smem_alloc_ex (
  smem_alloc_params_type  *params
  )
{
  int32  ret;

  if (params == NULL) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if (smem_info.state != SMEM_STATE_INITIALIZED) {
    smem_init ();
  }

  ret = SMEM_STATUS_FAILURE;

  if (  (smem_info.state == SMEM_STATE_INITIALIZED)
     && (smem_info.funcs != NULL)
     && (smem_info.funcs->alloc_ex != NULL))
  {
    if (params->smem_type >= smem_info.max_items) {
      ret = SMEM_STATUS_INVALID_PARAM;
    } else if (  (smem_init_partitions_completed == TRUE)
              || (params->remote_host == SMEM_INVALID_HOST)
              || (params->remote_host == SMEM_HYP))
    {
      ret = smem_info.funcs->alloc_ex (params);
    }
  }

  return ret;
}

/**
  Extended lookup, with the same partition rule as smem_alloc_ex.

  Original: 0x8572d05c
**/
int32
smem_get_addr_ex (
  smem_alloc_params_type  *params
  )
{
  int32  ret;

  if (params == NULL) {
    return SMEM_STATUS_INVALID_PARAM;
  }

  if (smem_info.state != SMEM_STATE_INITIALIZED) {
    smem_init ();
  }

  ret = SMEM_STATUS_FAILURE;

  if (  (smem_info.state == SMEM_STATE_INITIALIZED)
     && (smem_info.funcs != NULL)
     && (smem_info.funcs->get_addr_ex != NULL))
  {
    if (params->smem_type >= smem_info.max_items) {
      ret = SMEM_STATUS_INVALID_PARAM;
    } else if (  (smem_init_partitions_completed == TRUE)
              || (params->remote_host == SMEM_INVALID_HOST)
              || (params->remote_host == SMEM_HYP))
    {
      ret = smem_info.funcs->get_addr_ex (params);
    }
  }

  return ret;
}

/**
  Publish this host's version in a version array and check it against
  every other host's (masked) version. Empty slots match.

  Original: 0x8572d114
**/
boolean
smem_version_set (
  smem_mem_type  type,
  uint32         version,
  uint32         mask
  )
{
  boolean  match;
  uint32   *version_array;
  uint32   my_version;
  uint32   idx;
  uint32   other_version;

  if (type == SMEM_VERSION_INFO) {
    smem_static_allocs_type  *static_allocs;

    static_allocs = (smem_static_allocs_type *)smem_info.smem_base_addr;
    version_array = static_allocs->version;
  } else if ((type >= SMEM_VERSION_FIRST) && (type <= SMEM_VERSION_LAST)) {
    version_array = smem_alloc (type, SMEM_VERSION_INFO_SIZE * sizeof (uint32));
    if (version_array == NULL) {
      hyp_log (HYP_LOG_FATAL, "smem_version_set: Unable to allocate version array: type %d.", type);
      return FALSE;
    }
  } else {
    return FALSE;
  }

  my_version                                  = version & mask;
  version_array[SMEM_VERSION_THIS_HOST_INDEX] |= my_version;

  smem_os_mem_barrier ();

  match = TRUE;
  for (idx = 0; idx < SMEM_VERSION_INFO_SIZE; idx++) {
    other_version = version_array[idx] & mask;
    if ((other_version != 0) && (other_version != my_version)) {
      match = FALSE;
      break;
    }
  }

  return match;
}

/**
  SBL version word from the static allocation header.

  Inlined into smem_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
smem_boot_version_get (
  void
  )
{
  volatile smem_static_allocs_type  *static_allocs;
  uint32                            version;

  static_allocs = (volatile smem_static_allocs_type *)smem_info.smem_base_addr;
  version       = static_allocs->version[SMEM_MASTER_SBL_VERSION_INDEX];

  return version;
}

/**
  Whether boot initialized the SMEM heap.

  Inlined into smem_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
smem_boot_init_check (
  void
  )
{
  volatile smem_static_allocs_type  *static_allocs;
  boolean                           init_status;

  static_allocs = (volatile smem_static_allocs_type *)smem_info.smem_base_addr;
  init_status   = (static_allocs->heap_info.initialized == SMEM_HEAP_INFO_INIT);

  return init_status;
}

/**
  Number of SMEM hosts.

  Original: 0x8572d1ec
**/
uint32
smem_get_num_hosts (
  void
  )
{
  return SMEM_NUM_HOSTS;
}

/**
  Map SMEM, pick the legacy or partitioned backend from the boot version
  and publish the hypervisor's SMEM version. Runs once.

  Original: 0x8572cde0
**/
void
smem_init (
  void
  )
{
  uint32  version;

  if (smem_info.state == SMEM_STATE_INITIALIZED) {
    return;
  }

  smem_os_init ();
  smem_targ_init ();

  smem_info.smem_phys_base_addr = smem_targ_base_addr_get ();
  smem_info.smem_size           = smem_targ_size_get ();
  smem_info.smem_base_addr      = smem_os_map_base_va (smem_info.smem_phys_base_addr, smem_info.smem_size);
  if (smem_info.smem_base_addr == NULL) {
    hyp_log (
      HYP_LOG_FATAL,
      "SMEM base addr=0x%08X, size=%d memory mapping failed.",
      smem_info.smem_phys_base_addr,
      smem_info.smem_size
      );
    return;
  }

  smem_info.max_items = smem_targ_max_items_get ();

  if (!smem_boot_init_check ()) {
    hyp_log (HYP_LOG_FATAL, "SMEM is not initialized by Boot.");
  }

  smem_spin_lock_init ();

  version = smem_boot_version_get ();
  if ((version & SMEM_MAJOR_VERSION_MASK) == SMEM_LEGACY_VERSION_ID) {
    smem_info.version = version;
    smem_info.funcs   = &smem_legacy_funcs;
    smem_legacy_init ();
  } else {
    smem_info.version = SMEM_VERSION_ID;
    smem_info.funcs   = &smem_part_funcs;
  }

  smem_part_init ();

  smem_os_mem_barrier ();
  smem_info.state = SMEM_STATE_INITIALIZED;

  if (!smem_version_set (SMEM_VERSION_INFO, smem_info.version, SMEM_MAJOR_VERSION_MASK)) {
    hyp_log (HYP_LOG_FATAL, "smem_init: major version (%d) does not match all procs!", smem_info.version);
  }
}
