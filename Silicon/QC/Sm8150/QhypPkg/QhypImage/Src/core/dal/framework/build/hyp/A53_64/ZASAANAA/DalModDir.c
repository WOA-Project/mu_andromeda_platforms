/** @file
  QHYP port of core/dal/framework/build/hyp/A53_64/ZASAANAA/DalModDir.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  DAL module directory: the list of DAL drivers built into the hypervisor
  (only the DAL system driver) that DALSYS walks to attach devices.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static DALREG_DriverInfo  *DALDriverInfoArr[1];

/* 0x8575a020 HYP_RW */
static DALREG_DriverInfo  *DALDriverInfoArr[1] = { &DALSystem_DriverInfo };

/* 0x8575a028 HYP_RW */
DALREG_DriverInfoList  gDALModDriverInfoList = { .dwLen = 1, .pDriverInfo = &DALDriverInfoArr };

/* 0x858a2800 HYP_ZI */
DALProps  DAL_Mod_Info;
