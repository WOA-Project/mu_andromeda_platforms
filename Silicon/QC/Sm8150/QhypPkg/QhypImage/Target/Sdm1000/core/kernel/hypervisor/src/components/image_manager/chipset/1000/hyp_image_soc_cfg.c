/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/chipset/1000/hyp_image_soc_cfg.c (SC8180X hyp.elf, TZ.XF.5.7).

  SoC specific image manager setup: programs the GPU SMMU PRR registers.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571ab08
int
hyp_image_soc_config (
  void
  )
{
  int  smmuProgramGPUPRR;

  smmuProgramGPUPRR = SMMU_Program_GPU_PRR ();
  if (smmuProgramGPUPRR) {
    hyp_log (HYP_LOG_ERROR, "SMMU_Program_GPU_PRR: Failed with ecode %d", smmuProgramGPUPRR);
  }

  return smmuProgramGPUPRR;
}
