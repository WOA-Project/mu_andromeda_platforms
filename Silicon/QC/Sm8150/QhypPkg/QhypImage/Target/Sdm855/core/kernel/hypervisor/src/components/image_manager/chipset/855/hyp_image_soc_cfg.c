/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/chipset/855/hyp_image_soc_cfg.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  SoC specific image manager setup: programs the GPU SMMU PRR registers.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571b5a0
int
hyp_image_soc_config (
  void
  )
{
  int  smmuProgramGPUPRR;

  smmuProgramGPUPRR = SMMU_Program_GPU_PRR ();
  if (smmuProgramGPUPRR) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU_Program_GPU_PRR: Failed with ecode %d", smmuProgramGPUPRR);
  }

  return smmuProgramGPUPRR;
}
