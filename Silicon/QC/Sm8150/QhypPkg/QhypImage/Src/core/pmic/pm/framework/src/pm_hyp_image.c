/** @file
  QHYP port of core/pmic/pm/framework/src/pm_hyp_image.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8572e920
pm_err_flag_type
pm_init_image (
  void
  )
{
  pm_err_flag_type       ret;
  int                    channel;
  ACVirtualMachineId     eVm;
  ACMapAttributesType    pAttr;
  SpmiBusCfg_RGConfig    rgCfg;
  SpmiBusCfg_ChannelCfg  chanCfg;
  uint32                 numChan;

  if (  (SpmiBus_Init () == SPMI_SUCCESS)
     && (SpmiBusCfg_Init (0) == SPMI_SUCCESS)
     && (SpmiBusCfg_GetNumChannels (0, &numChan) == SPMI_SUCCESS))
  {
    if (!numChan) {
      return PM_ERR_FLAG_SUCCESS;
    }

    channel = 0;
    while (1) {
      if (  (SpmiBusCfg_GetChannelInfo (0, channel, &chanCfg, &rgCfg) == SPMI_SUCCESS)
         && (rgCfg.ownerMask <= (uint32)SPMI_OWNER_AOP)
         && (((1 << SLOBYTE (rgCfg.ownerMask)) & 0x10102) != 0))
      {
        pAttr.uPermissions = 6;
        pAttr.uSize        = rgCfg.size;
        pAttr.uInputAddr   = rgCfg.startAddr;
        pAttr.uOutputAddr  = rgCfg.startAddr;
        switch (rgCfg.ownerMask) {
          case SPMI_OWNER_AOP:
            eVm = AC_VM_RPM;
            goto LABEL_17;
          case SPMI_OWNER_LPASS:
            eVm = AC_VM_ADSP_Q6_ELF;
LABEL_17:
            ret = PM_ERR_FLAG_FAILURE;
            if (ACMapIoRange (eVm, &pAttr, 1u)) {
              return ret;
            }

            break;
          case SPMI_OWNER_APPS:
            eVm = AC_VM_HLOS;
            goto LABEL_17;
        }
      }

      ret = PM_ERR_FLAG_SUCCESS;
      if (++channel >= numChan) {
        return ret;
      }
    }
  }

  return PM_ERR_FLAG_BUS_ERR;
}

// Original: 0x8572ea5c
pm_err_flag_type
pm_app_qfprom_rail_ctrl (
  pm_on_off_type  on_off_state
  )
{
  return PM_ERR_FLAG_SUCCESS;
}
