/** @file
  QHYP port of the PMIC secure UI protection added in SM8150 TZ.XF.5.2-577283
  (no stock symbols: the image is stripped).

  On secure UI entry, the PMIC peripherals listed by pm_get_sui_periph_data
  are unmapped from HLOS. They are mapped back on exit.

  Only in the SDM855 build.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only in the SDM855 build. */
#if QHYP_SDM855

#define AC_PERM_W  0x2
#define AC_PERM_R  0x4

//
// Code
//

/**
  Unmap (protect = TRUE) or map back read/write (protect = FALSE) the SPMI
  channel of every secure UI PMIC peripheral in the HLOS stage 2 tables.

  @return PM_ERR_FLAG_SUCCESS, PM_ERR_FLAG_BUS_ERR if a channel lookup
          failed, PM_ERR_FLAG_FEATURE_NOT_SUPPORTED if a channel is not owned
          by APPS or AOP, or PM_ERR_FLAG_FAILURE if the (un)map failed.

  Original: (SM8150: 0x85730838, no stock symbol)
**/
pm_err_flag_type
pm_app_sui_protect_pmic (
  boolean  protect
  )
{
  uint32                    count;
  const pm_sui_periph_type  *periphs;
  uint8                     index;
  uint16                    channel;
  ACUnmapAttributesType     unmap_attr;
  ACMapAttributesType       map_attr;
  SpmiBusCfg_ChannelCfg     channel_cfg;
  SpmiBusCfg_RGConfig       rg_cfg;

  count   = 0;
  periphs = pm_get_sui_periph_data (&count);

  for (index = 0; index < count; index++) {
    if (SpmiBusCfg_FindChannel (0, periphs[index].sid, periphs[index].periph, &channel) != SPMI_SUCCESS) {
      return PM_ERR_FLAG_BUS_ERR;
    }

    if (SpmiBusCfg_GetChannelInfo (0, channel, &channel_cfg, &rg_cfg) != SPMI_SUCCESS) {
      return PM_ERR_FLAG_BUS_ERR;
    }

    if ((rg_cfg.ownerMask != SPMI_OWNER_AOP) && (rg_cfg.ownerMask != SPMI_OWNER_APPS)) {
      return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
    }

    if (protect) {
      unmap_attr.uSize      = rg_cfg.size;
      unmap_attr.uInputAddr = rg_cfg.startAddr;
      if (ACUnmapIoRange (AC_VM_HLOS, &unmap_attr, 1) != AC_SUCCESS) {
        return PM_ERR_FLAG_FAILURE;
      }
    } else {
      // As in stock, the shareability and memory attributes are left unset.
      map_attr.uSize        = rg_cfg.size;
      map_attr.uInputAddr   = rg_cfg.startAddr;
      map_attr.uOutputAddr  = rg_cfg.startAddr;
      map_attr.uPermissions = AC_PERM_R | AC_PERM_W;
      if (ACMapIoRange (AC_VM_HLOS, &map_attr, 1) != AC_SUCCESS) {
        return PM_ERR_FLAG_FAILURE;
      }
    }
  }

  return PM_ERR_FLAG_SUCCESS;
}

#endif
