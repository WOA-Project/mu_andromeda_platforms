/** @file
  QHYP port of core/peripherals/src/cdsp/sdm855/cdsp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Compute DSP (CDSP) subsystem: bring up and tear down callbacks for PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Scrub the TZ secure channel shared with the CDSP (CP_CDSP): map it into
  the hypervisor, clear it and unmap it again. Only the first matching
  channel is handled.

  Inlined into cdsp_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
cdsp_reset_shared_channel (
  void
  )
{
  VMMapAttr_t  mapAttr;
  uint32       i;
  uint32       j;

  mapAttr.perm      = VM_PERM_RW;
  mapAttr.shareAttr = VM_SHARE_INNER;
  mapAttr.cacheAttr = VM_CACHE_OUTER_WT_INNER_WT;

  for (i = 0; i < ACTZSecChannelLength; i++) {
    for (j = 0; j < ACTZSecChannels[i].dstVMCnt; j++) {
      if (ACTZSecChannels[i].dstVM[j] != AC_VM_CP_CDSP) {
        continue;
      }

      mapAttr.size       = ACTZSecChannels[i].IPAsize;
      mapAttr.inputAddr  = ACTZSecChannels[i].IPAaddr;
      mapAttr.outputAddr = ACTZSecChannels[i].IPAaddr;
      if (VMMap (AC_VM_HYP, &mapAttr) != 0) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Channel VMMap Failed.", "cdsp_reset_shared_channel");
      }

      memset ((void *)(uintptr_t)ACTZSecChannels[i].IPAaddr, 0, ACTZSecChannels[i].IPAsize);

      if (VMUnmap (AC_VM_HYP, ACTZSecChannels[i].IPAaddr, ACTZSecChannels[i].IPAsize) != 0) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Channel VMUnmap Failed.", "cdsp_reset_shared_channel");
      }

      return;
    }
  }
}

// Original: 0x85720da4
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
      cdsp_reset_shared_channel ();
      return 0;
    }

    HYP_LOGN (HYP_LOG_ERROR, "%s ClockEnable failed", "cdsp_bring_up");
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockSetup failed", "cdsp_bring_up");
  }

  return 1;
}

// Original: 0x85720f88
int
cdsp_tear_down (
  PILSubsys  *subsys
  )
{
  if (Clock_ResetProcessor (CLOCK_PROCESSOR_TURING)) {
    return 0;
  }

  HYP_LOGN (HYP_LOG_ERROR, "%s ClockReset failed", "cdsp_tear_down");

  return 1;
}
