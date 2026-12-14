/** @file
  QHYP port of core/kernel/devcfg/build/hyp/A53_64/ZASAANAA/DevCfgSegInfo_hyp.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  In-image SoC property table, selected by the TCSR soc_number.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// TCSR_SOC_HW_VERSION soc_numbers.
//
#define SOC_NUMBER_SC8180X  0x6006

/* 0x8575a978 HYP_RW */
// In-image SoC properties, selected by the TCSR soc_number. NULL-terminated.
DEVCFG_TARGET_INFO  devcfg_target_soc_info_hyp[] = {
  { .tcsr_soc_info = SOC_NUMBER_SC8180X, .plinker_soc_seg_sym = &DALPROP_PropsInfo_1000_hyp },
  { 0 }
};
