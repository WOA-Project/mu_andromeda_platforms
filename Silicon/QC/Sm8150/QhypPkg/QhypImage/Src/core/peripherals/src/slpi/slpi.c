/** @file
  QHYP port of core/peripherals/src/slpi/slpi.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x857209d4
int
ssc_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t  entry;
  int       MemOffset;

  entry     = PILSubsys_getELF (subsys)->entry;
  MemOffset = PILSubsys_getMemOffset (subsys);
  if (Clock_SetupProcessor (CLOCK_PROCESSOR_SSC)) {
    ((volatile uint32 *)0x2B05014ULL)[6140] = ((uint32)(MemOffset + entry) >> 4) & 0xFFFFFF0 | ((volatile uint32 *)0x2B05014ULL)[6140] & 0xF;
    ((volatile uint32 *)0x2B05014ULL)[6139] = 1;
    __dsb (0xFu);
    if (hyp_make_smc (0x2000C02u, 2u, 0x7FFFFFFFu, 1u, 0, 28, 0)) {
      hyp_log (HYP_LOG_ERROR, "%s SLPI xPU setup failed", "ssc_bring_up");
    } else {
      if (Clock_EnableProcessor (CLOCK_PROCESSOR_SSC)) {
        return 0;
      }

      hyp_log (HYP_LOG_ERROR, "%s ClockEnable failed", "ssc_bring_up");
    }
  } else {
    hyp_log (HYP_LOG_ERROR, "%s ClockSetup failed", "ssc_bring_up");
  }

  return 1;
}

// Original: 0x85720ab8
int
ssc_tear_down (
  PILSubsys  *subsys
  )
{
  if (Clock_ResetProcessor (CLOCK_PROCESSOR_SSC)) {
    return 0;
  }

  hyp_log (HYP_LOG_ERROR, "%s ClockReset failed", "ssc_tear_down");
  return 1;
}
