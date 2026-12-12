/** @file
  QHYP port of core/hwengines/bam/bam_ac.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* No address: declared in the stock debug info, not placed in the image. */
const bam_ac_map_type  bam_ac_map[2];

/* 0x85756f70 HYP_CODE1 */
const ACMapAttributesType  bam_ce1_vm_hlos_maps[3] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1dd9000,
    .uOutputAddr    = 0x1dd9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85756fe8 HYP_CODE1 */
const ACMapAttributesType  bam_ce1_vm_adsp_q6_elf_maps[3] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1de1000,
    .uOutputAddr    = 0x1de1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85757060 HYP_CODE1 */
const bam_smmu_map_type  bam_ce1_ac_maps[2] = {
  { .vm = AC_VM_HLOS,        .maps = &bam_ce1_vm_hlos_maps,        .num_maps = 3 },
  { .vm = AC_VM_ADSP_Q6_ELF, .maps = &bam_ce1_vm_adsp_q6_elf_maps, .num_maps = 3 }
};

//
// Code
//

// Original: 0x8573c684
int
bam_ac_init (
  void
  )
{
  int     ret;
  uint32  *i;

  ret = 0;
  for (i = &bam_ce1_ac_maps[0].num_maps;
       !ACMapIoRange ((ACVirtualMachineId)*(i - 4), *((const ACMapAttributesType **)i - 1), *i);
       i += 6)
  {
    if ((uint32)++ ret > 1) {
      return 0;
    }
  }

  return 1;
}
