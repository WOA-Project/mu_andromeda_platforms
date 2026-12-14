/** @file
  QHYP port of ssg/securemsm/seccam/src/smc_camerass_hyp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Camera subsystem syscalls: protect or unprotect the camera PHYs (and their
  lanes) for secure camera sessions.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

/* TZ camera PHY protection SMCs (SIP service 0x18) */
#define TZ_CAMERASS_PHY_PROTECT_ID        0x02001806u
#define TZ_CAMERASS_PHY_PROTECT_LANES_ID  0x02001807u
#define TZ_CAMERASS_PARAM_ID              2u
#define TZ_CAMERASS_AVMID                 0x7FFFFFFFu

//
// Code
//

/**
  Forward a camera PHY protect request for phy_id to TZ.

  Original: 0x85740e08
**/
uint64_t
CameraSS_DynamicPHYProtect (
  uint32_t  protect,
  uint32_t  phy_id
  )
{
  int  ret;

  ret = hyp_make_smc (TZ_CAMERASS_PHY_PROTECT_ID, TZ_CAMERASS_PARAM_ID, TZ_CAMERASS_AVMID, 1u, 0, protect, phy_id);
  if (ret != 0) {
    HYP_LOGN (HYP_LOG_DEBUG, "CameraSS_DynamicPHYProtect called for phy_id: %d, protect: %d, ret: %d", phy_id, protect, ret);
  }

  return (uint64_t)(int64_t)ret;
}

/**
  Forward a camera PHY protect request for the PHYs of phy_id_mask to TZ.

  Original: 0x85740e9c
**/
int32_t
CameraSS_DynamicPHYProtectLanes (
  uintptr_t  protect,
  uintptr_t  phy_id_mask
  )
{
  int  ret;

  ret = hyp_make_smc (TZ_CAMERASS_PHY_PROTECT_LANES_ID, TZ_CAMERASS_PARAM_ID, TZ_CAMERASS_AVMID, 1u, 0, protect, phy_id_mask);
  if (ret != 0) {
    HYP_LOGN (HYP_LOG_DEBUG, "CameraSS_DynamicPHYProtectLanes called for protect: %d, phy_id_mask: %d. ret: %d", protect, phy_id_mask, ret);
  }

  return ret;
}

#endif
