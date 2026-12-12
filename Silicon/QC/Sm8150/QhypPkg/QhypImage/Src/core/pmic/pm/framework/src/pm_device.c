/** @file
  QHYP port of core/pmic/pm/framework/src/pm_device.c (SC8180X hyp.elf, TZ.XF.5.7).

  PMIC framework entry points used by the hypervisor.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Initializes the PMIC driver.

  Original: 0x8572e874
**/
pm_err_flag_type
pm_init (
  void
  )
{
  return pm_init_image ();
}

/**
  Turns on the QFPROM (fuse) programming rail.

  Original: 0x8572e878
**/
pm_err_flag_type
pm_enable_qfuse_power_rail (
  void
  )
{
  return pm_app_qfprom_rail_ctrl (PM_ON);
}

/**
  Turns off the QFPROM (fuse) programming rail.

  Original: 0x8572e880
**/
pm_err_flag_type
pm_disable_qfuse_power_rail (
  void
  )
{
  return pm_app_qfprom_rail_ctrl (PM_OFF);
}

/**
  SPMI RPU configuration hook; nothing to configure on this target.

  Original: 0x8572e888
**/
pm_err_flag_type
pm_spmi_xpu_config (
  const pm_spmi_rpu_type  **rpu_cfg_ptr,
  uint32                  *cfg_sz_ptr
  )
{
  return PM_ERR_FLAG_SUCCESS;
}

/**
  Translates an SPMI channel owner into the AC destination VM (RW) used to
  map the channel.

  Original: 0x8572e890
**/
pm_err_flag_type
pm_get_ac_dest_info (
  SpmiCfg_OwnerMask              ownerMask,
  hyp_memprot_dstVM_perm_info_t  *destInfo
  )
{
  pm_err_flag_type  err_flag = PM_ERR_FLAG_SUCCESS;

  destInfo->dstVMperm = VM_PERM_RW;
  destInfo->ctx       = 0;
  destInfo->ctxsize   = 0;

  switch (ownerMask) {
    case SPMI_OWNER_APPS:
      /* As in stock, APPS maps to VM 7 (AC_VM_SSC_HLOS), not AC_VM_HLOS. */
      destInfo->dstVM = AC_VM_SSC_HLOS;
      break;
    case SPMI_OWNER_TZ:
      destInfo->dstVM = AC_VM_TZ;
      break;
    case SPMI_OWNER_MSS:
      destInfo->dstVM = AC_VM_MSS_MSA;
      break;
    case SPMI_OWNER_LPASS:
      destInfo->dstVM = AC_VM_LPASS;
      break;
    case SPMI_OWNER_AOP:
      destInfo->dstVM = AC_VM_RPM;
      break;
    case SPMI_OWNER_SSC:
      destInfo->dstVM = AC_VM_SSC_Q6_ELF;
      break;
    case SPMI_OWNER_SECPROC:
      destInfo->dstVM = AC_VM_SPSS_SP;
      break;
    default:
      err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
      break;
  }

  return err_flag;
}
