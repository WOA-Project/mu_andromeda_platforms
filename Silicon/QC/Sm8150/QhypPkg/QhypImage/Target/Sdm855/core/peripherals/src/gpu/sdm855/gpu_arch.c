/** @file
  QHYP port of core/peripherals/src/gpu/sdm855/gpu_arch.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  GPU (GMU) microcode bring-up: hands the GMU the load address of its
  firmware image.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define GPU_UCODE_START_LO_ADDR  0x02C3C000u
#define GPU_UCODE_START_HI_ADDR  0x02C3C004u
#define GPU_UCODE_CTRL_ADDR      0x02C3C008u
#define GPU_UCODE_CTRL_START     3u

//
// Code
//

/**
  Programs the GPU microcode start address and starts it.

  Original: 0x8571fce0
**/
int
gpu_ucode_bring_up (
  PILSubsys  *subsys
  )
{
  uintptr_t  start;
  uintnt     elf_start_high;
  uintnt     elf_start_lo;

  start          = PILSubsys_getMemStart (subsys);
  elf_start_lo   = start & 0xFFFFFFFFu;
  elf_start_high = start >> 32;

  *(volatile uint32 *)(uintptr_t)GPU_UCODE_START_LO_ADDR = (uint32)elf_start_lo;
  *(volatile uint32 *)(uintptr_t)GPU_UCODE_START_HI_ADDR = (uint32)elf_start_high;
  *(volatile uint32 *)(uintptr_t)GPU_UCODE_CTRL_ADDR     = GPU_UCODE_CTRL_START;

  return 0;
}
