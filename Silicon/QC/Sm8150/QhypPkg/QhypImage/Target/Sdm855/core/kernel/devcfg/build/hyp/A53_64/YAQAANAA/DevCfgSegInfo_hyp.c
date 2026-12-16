/** @file
  QHYP port of core/kernel/devcfg/build/hyp/A53_64/YAQAANAA/DevCfgSegInfo_hyp.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  In-image SoC property table, selected by the TCSR soc_number.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// TCSR_SOC_HW_VERSION soc_number.
//
#define SOC_NUMBER_SM8150  0x6003

/* 0x85761998 HYP_RW */
// In-image SoC properties, selected by the TCSR soc_number. NULL-terminated.
DEVCFG_TARGET_INFO  devcfg_target_soc_info_hyp[] = {
  { .tcsr_soc_info = SOC_NUMBER_SM8150, .plinker_soc_seg_sym = &DALPROP_PropsInfo_855_hyp },
  { 0 }
};
