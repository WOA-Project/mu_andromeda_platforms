/** @file
  QHYP port of core/peripherals/src/gpu/sdm1000/gpu_arch.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571ec14
int
gpu_ucode_bring_up (
  PILSubsys  *subsys
  )
{
  uintptr_t  MemStart;
  int        value;
  uintptr_t  start;

  MemStart                           = PILSubsys_getMemStart (subsys);
  value                              = MemStart;
  start                              = HIDWORD (MemStart);
  (*(volatile uint32 *)0x2C3C000ULL) = value;
  (*(volatile uint32 *)0x2C3C004ULL) = start;
  (*(volatile uint32 *)0x2C3C008ULL) = 3;
  return 0;
}
