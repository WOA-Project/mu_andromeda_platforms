/** @file
  QHYP port of core/kernel/devcfg/build/hyp/A53_64/YAQAANAA/DevCfg_855_data_hyp.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  Descriptor of the in-image SoC device configuration (DALPROP_PropsInfo).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x85748ab8 HYP_CODE1 */
const DALProps  DALPROP_PropsInfo_855_hyp = {
  .pDALPROP_PropBin    = &DALPROP_PropBin_855_hyp,
  .pDALPROP_StructPtrs = &DALPROP_StructPtrs_855_hyp,
  .dwDeviceSize        = 0xdd,
  .pDevices            = &driver_list_855_hyp
};
