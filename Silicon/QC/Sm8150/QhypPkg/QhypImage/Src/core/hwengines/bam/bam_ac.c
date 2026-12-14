/** @file
  QHYP port of core/hwengines/bam/bam_ac.c (SC8180X hyp.elf, TZ.XF.5.7).

  BAM access control: the crypto engine BAM pipe tables and bam_ac_init, which
  assigns the pipes to their VMs at boot.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

#if !QHYP_SDM855
/* No address: declared in the stock debug info, not placed in the image. */
const bam_ac_map_type  bam_ac_map[2];
#endif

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

#if QHYP_SDM855
// BAM map list table. Not referenced by the code: bam_ac_init walks
// bam_ce1_ac_maps directly, as the stock compiler did.
/* SDM855 0x8575f558 HYP_CODE1 */
const bam_ac_map_type  bam_ac_map[2] = {
  { .ac_maps = bam_ce1_ac_maps, .num_map = ARRAY_SIZE (bam_ce1_ac_maps) },
};
#endif

//
// Code
//

/**
  Map the crypto engine (CE1) BAM register ranges into the VMs that drive
  it: HLOS and the ADSP Q6.

  Stock walks bam_ac_map, a constant table of BAM map lists that the
  compiler folded away; its only list is bam_ce1_ac_maps, walked directly
  here.

  @return 0 on success, 1 if a range could not be mapped.

  Original: 0x8573c684
**/
int
bam_ac_init (
  void
  )
{
  uint32  j;

  for (j = 0; j < ARRAY_SIZE (bam_ce1_ac_maps); j++) {
    const bam_smmu_map_type *const  map = &bam_ce1_ac_maps[j];

    if (ACMapIoRange (map->vm, map->maps, map->num_maps) != AC_SUCCESS) {
      return 1;
    }
  }

  return 0;
}
