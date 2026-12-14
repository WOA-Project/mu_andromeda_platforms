/** @file
  QHYP port of core/pmic/pm/app/misc/src/pm_app_mor_hyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  Memory overwrite request (MOR): sets the PMIC SDAM flag through SPMI.

  Not part of the SDM855 build.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Not part of the SDM855 build. */
#if !QHYP_SDM855

//
// Code
//

/**
  Write the ship-mode value to the PMIC SDAM when status is TRUE, so that
  the next boot knows a memory overwrite is pending.

  @return PM_ERR_FLAG_SUCCESS, or PM_ERR_FLAG_BUS_ERR if the write failed.

  Original: 0x8572e7ec
**/
pm_err_flag_type
pm_app_mor_set_sdam_flag (
  boolean  status
  )
{
  int               err_flag;
  pm_reg_data_type  *ship_mode_data;
  uint8             data[4];

  err_flag       = status;
  ship_mode_data = pm_get_ship_mode_data ();
  data[0]        = ship_mode_data->val;
  if ((err_flag == 1) && SpmiBus_WriteLong (ship_mode_data->sid, SPMI_ACCESS_PRIORITY_LOW, ship_mode_data->addr, data, 1u)) {
    return PM_ERR_FLAG_BUS_ERR;
  } else {
    return PM_ERR_FLAG_SUCCESS;
  }
}

#endif
