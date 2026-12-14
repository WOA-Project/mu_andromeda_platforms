/** @file
  Stock hypervisor build followed by the core sources.

  The DSC passes one of these (QHYP_TARGET in QhypPkg.dsc):

    QHYP_SDM1000  SC8180X ("1000"), stock TZ.XF.5.7-00182
    QHYP_SDM855   SM8150 ("855"),   stock TZ.XF.5.2-577283

  Without either, the SDM1000 build is selected. Code that differs between
  the two stock builds is wrapped in #if QHYP_SDM855 / #if QHYP_SDM1000.
  Shared by C and assembly.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_SOC_H_
#define QHYP_SOC_H_

#if defined (QHYP_SDM855) && QHYP_SDM855
  #if defined (QHYP_SDM1000) && QHYP_SDM1000
    #error "QHYP_SDM855 and QHYP_SDM1000 are exclusive"
  #endif
  #undef  QHYP_SDM1000
#define QHYP_SDM1000  0
#else
  #undef  QHYP_SDM855
#define QHYP_SDM855  0
  #undef  QHYP_SDM1000
#define QHYP_SDM1000  1
#endif

#if !defined (QHYP_ACPI_PIL) || !QHYP_SDM855
  #undef  QHYP_ACPI_PIL
#define QHYP_ACPI_PIL  0
#endif

#endif
