/** @file
  QHYP port of core/pmic/pm/framework/src/pm_device.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8572e878
pm_err_flag_type
pm_enable_qfuse_power_rail (
  void
  )
{
  return pm_app_qfprom_rail_ctrl (PM_ON);
}

// Original: 0x8572e880
pm_err_flag_type
pm_disable_qfuse_power_rail (
  void
  )
{
  return pm_app_qfprom_rail_ctrl (PM_OFF);
}

// Original: 0x8572e888
pm_err_flag_type
pm_spmi_xpu_config (
  const pm_spmi_rpu_type  **rpu_cfg_ptr,
  uint32                  *cfg_sz_ptr
  )
{
  return PM_ERR_FLAG_SUCCESS;
}

// Original: 0x8572e890
pm_err_flag_type
pm_get_ac_dest_info (
  SpmiCfg_OwnerMask              ownerMask,
  hyp_memprot_dstVM_perm_info_t  *destInfo
  )
{
  pm_err_flag_type  result;
  uint32            dstVM2;
  int               value;

  destInfo->ctx       = 0;
  destInfo->ctxsize   = 0;
  result              = PM_ERR_FLAG_INVALID_PARAMETER;
  destInfo->dstVMperm = 6;
  if (ownerMask > (SPMI_OWNER_LPASS|SPMI_OWNER_MSS|SPMI_OWNER_TZ|SPMI_OWNER_APPS)) {
    switch (ownerMask) {
      case SPMI_OWNER_AOP:
        dstVM2 = 2;
        break;
      case SPMI_OWNER_SSC:
        dstVM2 = 5;
        break;
      case SPMI_OWNER_SECPROC:
        dstVM2 = 26;
        break;
      default:
        return result;
    }

LABEL_12:
    destInfo->dstVM = dstVM2;
    return PM_ERR_FLAG_SUCCESS;
  } else {
    value  = ownerMask - 1;
    dstVM2 = 7;
    switch (value) {
      case 0:
        goto LABEL_12;
      case 1:
        dstVM2 = 1;
        goto LABEL_12;
      case 3:
        dstVM2 = 15;
        goto LABEL_12;
      case 7:
        dstVM2 = 22;
        goto LABEL_12;
      default:
        return result;
    }
  }
}
