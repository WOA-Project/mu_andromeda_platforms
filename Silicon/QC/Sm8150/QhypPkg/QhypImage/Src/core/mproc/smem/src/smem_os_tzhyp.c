/** @file
  QHYP port of core/mproc/smem/src/smem_os_tzhyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMEM OS layer for TZ/hypervisor: the interrupt lock and the early boot
  check. smem_os_map_memory_va (identity mapping) is in
  Port/QhypTinyFuncs.c.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define HYP_LOG_FATAL  4u

#define DAL_SUCCESS                     0
#define DALSYS_SYNC_ATTR_NO_PREEMPTION  0x40u

//
// Data
//

/* 0x858be828 HYP_ZI */
static DALSYSSyncHandle  smem_os_intlock_handle;

/* 0x858be820 HYP_ZI */
static boolean  smem_os_inited;

//
// Code
//

/**
  Create the interrupt lock. Runs once.

  Original: 0x8572e368
**/
void
smem_os_init (
  void
  )
{
  if (smem_os_inited) {
    return;
  }

  if (DALSYS_SyncCreate (DALSYS_SYNC_ATTR_NO_PREEMPTION, &smem_os_intlock_handle, NULL) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_FATAL, "DALSYS_SyncCreate() failed!");
  }

  smem_os_inited = TRUE;
}

/**
  Original: 0x8572e3bc
**/
void
smem_os_intlock (
  void
  )
{
  DALSYS_SyncEnter (smem_os_intlock_handle);
}

/**
  Original: 0x8572e3c8
**/
void
smem_os_intfree (
  void
  )
{
  DALSYS_SyncLeave (smem_os_intlock_handle);
}

/**
  Returns the virtual address of an SMEM region; the hypervisor maps it
  1:1, so phys_addr is returned unchanged.

  Original: 0x8572e3d4
**/
void *
smem_os_map_memory_va (
  void    *phys_addr,
  uint32  size
  )
{
  return phys_addr;
}

/**
  Whether SMEM is still in early boot: SBL and this host published their
  versions and no other version slot (besides slot 14) is set yet. New
  allocations are only allowed then.

  Original: 0x8572e3d8
**/
boolean
smem_tzhyp_early_boot_check (
  void
  )
{
  smem_static_allocs_type  *static_allocs;
  uint32                   *version_array;
  uint32                   idx;
  boolean                  check;

  check = FALSE;

  static_allocs = (smem_static_allocs_type *)smem_info.smem_base_addr;
  version_array = static_allocs->version;

  if (  (version_array[SMEM_MASTER_SBL_VERSION_INDEX] != 0)
     && (version_array[SMEM_VERSION_THIS_HOST_INDEX] != 0))
  {
    check = TRUE;

    for (idx = 0; idx < SMEM_VERSION_INFO_SIZE; idx++) {
      if (  (idx == SMEM_VERSION_THIS_HOST_INDEX)
         || (idx == SMEM_MASTER_SBL_VERSION_INDEX)
         || (idx == SMEM_VERSION_SLOT_14_INDEX))
      {
        continue;
      }

      if (version_array[idx] != 0) {
        check = FALSE;
        break;
      }
    }
  }

  return check;
}
