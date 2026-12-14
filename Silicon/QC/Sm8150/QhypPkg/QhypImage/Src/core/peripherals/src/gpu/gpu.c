/** @file
  QHYP port of core/peripherals/src/gpu/gpu.c (SC8180X hyp.elf, TZ.XF.5.7).

  GPU microcode subsystem: tear down and state change callbacks for PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Nothing to tear down for the GPU microcode.

  Original: 0x8571ebd0
**/
int
gpu_ucode_tear_down (
  PILSubsys  *subsys
  )
{
  return 0;
}

/**
  Set the GPU microcode state: states 0 and 1 both bring it up.

  @return 0 on success, 1 for an invalid state or a failed bring-up.

  Original: 0x8571ebd8
**/
int
gpu_ucode_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  if ((state | 1) == 1) {
    return gpu_ucode_bring_up (subsys);
  }

  HYP_LOGN (HYP_LOG_ERROR, "%s Invalid state", "gpu_ucode_set_state");

  return 1;
}
