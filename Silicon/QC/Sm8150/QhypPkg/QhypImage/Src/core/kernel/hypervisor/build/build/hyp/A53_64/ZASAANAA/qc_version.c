/** @file
  QHYP port of core/kernel/hypervisor/build/build/hyp/A53_64/ZASAANAA/qc_version.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Qualcomm image version string embedded in the image
  (QC_IMAGE_VERSION_STRING).

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#if QHYP_SDM855
/* 0x85761c96 HYP_RW */
char  QC_IMAGE_VERSION_STRING_AUTO_UPDATED[41] = "QC_IMAGE_VERSION_STRING=TZ.XF.5.2-577283";
#else
/* 0x8575ac76 HYP_RW */
char  QC_IMAGE_VERSION_STRING_AUTO_UPDATED[40] = "QC_IMAGE_VERSION_STRING=TZ.XF.5.7-00182";
#endif
