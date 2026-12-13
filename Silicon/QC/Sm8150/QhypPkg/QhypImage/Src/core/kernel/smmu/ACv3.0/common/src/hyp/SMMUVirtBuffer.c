/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUVirtBuffer.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static SMMU_HAL_CBARn_t  *paSMMU_VS1CBARn[2];

/* 0x858b1b30 HYP_ZI */
static SMMU_HAL_CBARn_t  *paSMMU_VS1CBARn[2];

//
// Code
//

// Original: 0x8572b5f8
SMMUResult_t
SMMU_HYP_InitVirtBuffer (
  void
  )
{
  int64                    eDev;
  SMMU_HAL_CBARn_t         **paSMMUVS1CBARn;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  uint32                   baseVirtAddr;
  SMMU_HAL_CBARn_t         *buffer;
  SMMUResult_t             ret;
  SMMU_HAL_Secure_IDR1_t   idr1Val;

  eDev           = 0;
  paSMMUVS1CBARn = paSMMU_VS1CBARn;
  idr1Val.raw    = 0;
  while (1) {
    DeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)eDev);
    baseVirtAddr      = DeviceConfigEntry->baseVirtAddr;
    if (SMMU_enable_clock ((SMMUDeviceId_t)eDev)) {
      break;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, (SMMUDeviceId_t)eDev, 0, 0);
    SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);
    buffer            = (SMMU_HAL_CBARn_t *)hyp_malloc (4 * (uint32)LOBYTE (idr1Val.raw));
    *paSMMUVS1CBARn++ = buffer;
    if (buffer) {
      secure_memset (buffer, 0, 4 * (uint32)LOBYTE (idr1Val.raw));
      ret = SMMU_ERR_OK;
    } else {
      hyp_log (HYP_LOG_ERROR, "SMMU VirtBuff: malloc dev %s VCBAR failed", DeviceConfigEntry->szDevName);
      ret = SMMU_ERR_MALLOC_FAILED;
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, (SMMUDeviceId_t)eDev, 0, 0);
    if (SMMU_disable_clock ((SMMUDeviceId_t)eDev)) {
      break;
    }

    if (ret) {
      return ret;
    }

    if ((uint64)++ eDev > 1) {
      return SMMU_ERR_OK;
    }
  }

  return SMMU_ERR_ENABLE_CLOCK_FAILED;
}

// Original: 0x8572b724
SMMUResult_t
SMMU_HYP_GetVirtBuffer (
  SMMU_VBuffer_type  eVBuff,
  SMMUDeviceId_t     devId,
  uint32             n,
  uint32             *puVirtBuffVal
  )
{
  SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, devId, 0, 0);
  *puVirtBuffVal = paSMMU_VS1CBARn[devId][n].raw;
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, devId, 0, 0);
  return SMMU_ERR_OK;
}

// Original: 0x8572b78c
SMMUResult_t
SMMU_HYP_SetVirtBuffer (
  SMMU_VBuffer_type  eVBuff,
  SMMUDeviceId_t     devId,
  uint32             n,
  uint32             uVirtBuffVal
  )
{
  SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, devId, 0, 0);
  paSMMU_VS1CBARn[devId][n].raw = uVirtBuffVal;
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, devId, 0, 0);
  return SMMU_ERR_OK;
}
