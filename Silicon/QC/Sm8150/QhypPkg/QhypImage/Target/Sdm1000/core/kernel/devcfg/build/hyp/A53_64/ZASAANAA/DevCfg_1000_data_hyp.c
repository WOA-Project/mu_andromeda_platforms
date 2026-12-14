/** @file
  QHYP port of core/kernel/devcfg/build/hyp/A53_64/ZASAANAA/DevCfg_1000_data_hyp.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Descriptor of the in-image SoC device configuration (DALPROP_PropsInfo).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x8573fe68 HYP_CODE1 */
const DALProps  DALPROP_PropsInfo_1000_hyp = {
  .pDALPROP_PropBin    = &DALPROP_PropBin_1000_hyp,
  .pDALPROP_StructPtrs = &DALPROP_StructPtrs_1000_hyp,
  .dwDeviceSize        = 0xa9,
  .pDevices            = &driver_list_1000_hyp
};
