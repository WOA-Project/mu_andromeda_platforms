/** @file
  QHYP port of core/peripherals/src/cdsp/sdm1000/cdsp.c (SC8180X hyp.elf, TZ.XF.5.7).

  Compute DSP (CDSP) subsystem: bring up and tear down callbacks for PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571fce4
int
cdsp_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t  entry;
  int       MemOffset;

  entry     = PILSubsys_getELF (subsys)->entry;
  MemOffset = PILSubsys_getMemOffset (subsys);

  if (Clock_SetupProcessor (CLOCK_PROCESSOR_TURING)) {
    ((volatile uint32 *)0x8009000ULL)[777220] = ((uint32)(MemOffset + entry) >> 4) & 0xFFFFFF0;
    __dsb (0xFu);

    if (Clock_EnableProcessor (CLOCK_PROCESSOR_TURING)) {
      return 0;
    }

    hyp_log (HYP_LOG_ERROR, "%s ClockEnable failed", "cdsp_bring_up");
  } else {
    hyp_log (HYP_LOG_ERROR, "%s ClockSetup failed", "cdsp_bring_up");
  }

  return 1;
}

// Original: 0x8571fd84
int
cdsp_tear_down (
  PILSubsys  *subsys
  )
{
  if (Clock_ResetProcessor (CLOCK_PROCESSOR_TURING)) {
    return 0;
  }

  hyp_log (HYP_LOG_ERROR, "%s ClockReset failed", "cdsp_tear_down");

  return 1;
}
