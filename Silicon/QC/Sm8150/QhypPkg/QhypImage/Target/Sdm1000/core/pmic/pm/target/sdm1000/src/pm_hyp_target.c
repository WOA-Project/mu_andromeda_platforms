/** @file
  QHYP port of core/pmic/pm/target/sdm1000/src/pm_hyp_target.c (SC8180X hyp.elf, TZ.XF.5.7).

  PMIC ship mode data for this target.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static pm_reg_data_type  ship_mode_data;

/* 0x857717e4 HYP_RW */
static pm_reg_data_type  ship_mode_data = { .val = 0xa5, .addr = 0xb177 };

//
// Code
//

// Original: 0x8572ea64
pm_reg_data_type *
pm_get_ship_mode_data (
  void
  )
{
  return &ship_mode_data;
}
