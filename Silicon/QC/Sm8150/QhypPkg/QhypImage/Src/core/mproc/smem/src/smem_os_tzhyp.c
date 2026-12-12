/** @file
  QHYP port of core/mproc/smem/src/smem_os_tzhyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static DALSYSSyncHandle  smem_os_intlock_handle;

/* 0x858be828 HYP_ZI */
static DALSYSSyncHandle  smem_os_intlock_handle;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858be820 */
char  smem_os_inited;

//
// Code
//

// Original: 0x8572e368
void
smem_os_init (
  void
  )
{
  if ((smem_os_inited & 1) == 0) {
    if (DALSYS_SyncCreate (0x40u, &smem_os_intlock_handle, 0)) {
      hyp_log (4u, "DALSYS_SyncCreate() failed!");
    }

    smem_os_inited = 1;
  }
}

// Original: 0x8572e3bc
void
smem_os_intlock (
  void
  )
{
  DALSYS_SyncEnter (smem_os_intlock_handle);
}

// Original: 0x8572e3c8
void
smem_os_intfree (
  void
  )
{
  DALSYS_SyncLeave (smem_os_intlock_handle);
}

// Original: 0x8572e3d8
boolean
smem_tzhyp_early_boot_check (
  void
  )
{
  int64  value;
  uint8  *i;

  if (*((_DWORD *)smem_info.smem_base_addr + 23) && *((_DWORD *)smem_info.smem_base_addr + 16)) {
    value = 0;
    for (i = smem_info.smem_base_addr + 64; (uint32)value <= 0xE && ((1 << value) & 0x4081) != 0 || !*(_DWORD *)i; i += 4) {
      if ((uint64)++ value >= 0x20) {
        return 1;
      }
    }
  }

  return 0;
}
