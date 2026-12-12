/** @file
  QHYP port of core/pmic/pm/framework/src/pm_hyp_image.c (SC8180X hyp.elf, TZ.XF.5.7).

  PMIC init for the hypervisor image: every SPMI channel range group owned by
  APPS, LPASS or AOP is mapped read/write into the stage 2 tables of the
  owning VM.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define AC_PERM_W  0x2
#define AC_PERM_R  0x4

//
// SpmiCfg.h: single bus wrappers over SpmiBusCfg (bus 0).
//

/**
  Inlined into pm_init_image in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
SpmiCfg_Init (
  boolean  initHw
  )
{
  return SpmiBusCfg_Init (initHw);
}

/**
  Inlined into pm_init_image in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
SpmiCfg_GetChannelInfo (
  uint16              channel,
  SpmiCfg_ChannelCfg  *chanCfg,
  SpmiCfg_RGConfig    *rgCfg
  )
{
  return SpmiBusCfg_GetChannelInfo (0, channel, chanCfg, rgCfg);
}

/**
  Inlined into pm_init_image in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
SpmiCfg_GetNumChannels (
  uint32  *numChan
  )
{
  return SpmiBusCfg_GetNumChannels (0, numChan);
}

//
// Code
//

/**
  Bring up the SPMI bus and map the PMIC register range group of every
  channel owned by APPS (HLOS), LPASS (ADSP) or AOP (RPM) into that VM.

  Original: 0x8572e920
**/
pm_err_flag_type
pm_init_image (
  void
  )
{
  pm_err_flag_type    err_flag;
  uint32              index;
  uint32              no_of_channels;
  SpmiCfg_ChannelCfg  channel_cfg;
  SpmiCfg_RGConfig    spmi_rg_cfg;
  pm_hyp_map_type     map_ptr;

  if (SpmiBus_Init () != SPMI_SUCCESS) {
    return PM_ERR_FLAG_BUS_ERR;
  }

  if (SpmiCfg_Init (FALSE) != SPMI_SUCCESS) {
    return PM_ERR_FLAG_BUS_ERR;
  }

  if (SpmiCfg_GetNumChannels (&no_of_channels) != SPMI_SUCCESS) {
    return PM_ERR_FLAG_BUS_ERR;
  }

  err_flag = PM_ERR_FLAG_SUCCESS;

  for (index = 0; index < no_of_channels; index++) {
    if (SpmiCfg_GetChannelInfo ((uint16)index, &channel_cfg, &spmi_rg_cfg) != SPMI_SUCCESS) {
      continue;
    }

    if (  (spmi_rg_cfg.ownerMask != SPMI_OWNER_APPS)
       && (spmi_rg_cfg.ownerMask != SPMI_OWNER_LPASS)
       && (spmi_rg_cfg.ownerMask != SPMI_OWNER_AOP))
    {
      continue;
    }

    map_ptr.ac_attr.uSize        = spmi_rg_cfg.size;
    map_ptr.ac_attr.uInputAddr   = spmi_rg_cfg.startAddr;
    map_ptr.ac_attr.uOutputAddr  = spmi_rg_cfg.startAddr;
    map_ptr.ac_attr.uPermissions = AC_PERM_R | AC_PERM_W;

    switch (spmi_rg_cfg.ownerMask) {
      case SPMI_OWNER_APPS:
        map_ptr.vm_id = AC_VM_HLOS;
        if (ACMapIoRange (map_ptr.vm_id, &map_ptr.ac_attr, 1) != AC_SUCCESS) {
          return PM_ERR_FLAG_FAILURE;
        }

        break;

      case SPMI_OWNER_AOP:
        map_ptr.vm_id = AC_VM_RPM;
        if (ACMapIoRange (map_ptr.vm_id, &map_ptr.ac_attr, 1) != AC_SUCCESS) {
          return PM_ERR_FLAG_FAILURE;
        }

        break;

      case SPMI_OWNER_LPASS:
        map_ptr.vm_id = AC_VM_ADSP_Q6_ELF;
        if (ACMapIoRange (map_ptr.vm_id, &map_ptr.ac_attr, 1) != AC_SUCCESS) {
          return PM_ERR_FLAG_FAILURE;
        }

        break;

      default:
        break;
    }
  }

  return err_flag;
}

/**
  QFPROM rail control is not handled by the hypervisor.

  Original: 0x8572ea5c
**/
pm_err_flag_type
pm_app_qfprom_rail_ctrl (
  pm_on_off_type  on_off_state
  )
{
  return PM_ERR_FLAG_SUCCESS;
}
