/** @file
  QHYP port of core/kernel/hypervisor/build/build/hyp/A53_64/ZASAANAA/oem_version.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  OEM image variant and version strings embedded in the image.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#if QHYP_SDM855
/* SDM855 0x85761cbf HYP_RW */
char  IMAGE_VARIANT_STRING_AUTO_UPDATED[31] = "IMAGE_VARIANT_STRING=YAQAANAAA";
#else
/* 0x8575ac9e HYP_RW */
char  IMAGE_VARIANT_STRING_AUTO_UPDATED[31] = "IMAGE_VARIANT_STRING=ZASAANAAA";
#endif

/* 0x8575acbd HYP_RW */
char  OEM_IMAGE_VERSION_STRING_AUTO_UPDATED[29] = "OEM_IMAGE_VERSION_STRING=CRM";
