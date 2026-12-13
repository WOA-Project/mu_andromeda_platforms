/** @file
  QHYP port of core/peripherals/src/gpu/gpu.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571ebd0
int
gpu_ucode_tear_down (
  PILSubsys  *subsys
  )
{
  return 0;
}

// Original: 0x8571ebd8
int
gpu_ucode_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  if ((state | 1) == 1) {
    return gpu_ucode_bring_up (subsys);
  }

  hyp_log (HYP_LOG_ERROR, "%s Invalid state", "gpu_ucode_set_state");
  return 1;
}
