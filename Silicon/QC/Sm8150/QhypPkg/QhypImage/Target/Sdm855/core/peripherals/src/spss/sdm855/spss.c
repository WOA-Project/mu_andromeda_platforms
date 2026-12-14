/** @file
  QHYP port of core/peripherals/src/spss/sdm855/spss.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Secure processor (SPSS) subsystem: bring up and tear down callbacks for PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85720c18
int
spss_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t   entry;
  ptrdiff_t  MemOffset;
  int        ImageRange;

  entry      = PILSubsys_getELF (subsys)->entry;
  MemOffset  = PILSubsys_getMemOffset (subsys);
  ImageRange = PILSubsys_getImageRange (subsys);

  if (Clock_SetupProcessor (CLOCK_PROCESSOR_SPSS)) {
    if (hyp_make_smc (0x2000C02u, 2u, 0x7FFFFFFFu, 1u, 0, 33, 0)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s PIL_EC_RESTORE_SEC_STATE_FAIL", "spss_bring_up");
    } else {
      ((volatile uint32 *)0x163008ULL)[6060030] = MemOffset + entry;
      ((volatile uint32 *)0x163008ULL)[6060031] = (uint16)((MemOffset + entry) >> 32);
      ((volatile uint32 *)0x163008ULL)[6060032] = ImageRange & 0xFFFFF;
      ((volatile uint32 *)0x163008ULL)[6060033] = MemOffset + entry;
      ((volatile uint32 *)0x163008ULL)[6060034] = ((volatile uint32 *)0x163008ULL)[6060031];
      ((volatile uint32 *)0x163008ULL)[6060035] = ImageRange & 0xFFFFF;
      __dsb (0xFu);

      if (Clock_EnableProcessor (CLOCK_PROCESSOR_SPSS)) {
        return 0;
      }

      HYP_LOGN (HYP_LOG_ERROR, "%s ClockEnable failed", "spss_bring_up");
    }
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockSetup failed", "spss_bring_up");
  }

  return 1;
}

// Original: 0x85720d40
int
spss_tear_down (
  PILSubsys  *subsys
  )
{
  if (Clock_ResetProcessor (CLOCK_PROCESSOR_SPSS)) {
    return 0;
  }

  HYP_LOGN (HYP_LOG_ERROR, "%s ClockReset failed", "spss_tear_down");

  return 1;
}
