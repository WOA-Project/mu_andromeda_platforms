/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUVirtBuffer.c (SC8180X hyp.elf, TZ.XF.5.7).

  Shadow copies of the SMMU stage 1 context bank attribute registers (CBARn)
  used while the SMMU is virtualized.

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

/**
  Allocate, for each SMMU, the virtual copy of its stage-1 context bank
  attribute registers (CBARn), one word per context bank.

  As in stock, a clock disable failure also returns
  SMMU_ERR_ENABLE_CLOCK_FAILED.

  Original: 0x8572b5f8
**/
SMMUResult_t
SMMU_HYP_InitVirtBuffer (
  void
  )
{
  SMMUResult_t             rc;
  uint32                   devId;
  uint32                   maxDev;
  SMMUAddr_t               baseVirtAddr;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_HAL_Secure_IDR1_t   idr1Val;

  idr1Val.raw = 0;
  maxDev      = SMMU_MASTER_DEV_ID_COUNT;
  for (devId = 0; devId < maxDev; devId++) {
    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);
    baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return SMMU_ERR_ENABLE_CLOCK_FAILED;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, (SMMUDeviceId_t)devId, 0, 0);

    SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);
    paSMMU_VS1CBARn[devId] = (SMMU_HAL_CBARn_t *)hyp_malloc (idr1Val.formatted.NUMCB * sizeof (SMMU_HAL_CBARn_t));
    if (paSMMU_VS1CBARn[devId] == NULL) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU VirtBuff: malloc dev %s VCBAR failed", pSMMUDeviceConfigEntry->szDevName);
      rc = SMMU_ERR_MALLOC_FAILED;
    } else {
      secure_memset (paSMMU_VS1CBARn[devId], 0, idr1Val.formatted.NUMCB * sizeof (SMMU_HAL_CBARn_t));
      rc = SMMU_ERR_OK;
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS, (SMMUDeviceId_t)devId, 0, 0);

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return SMMU_ERR_ENABLE_CLOCK_FAILED;
    }

    if (rc != SMMU_ERR_OK) {
      return rc;
    }
  }

  return SMMU_ERR_OK;
}

/**
  Read entry n of a device's virtual CBARn buffer. eVBuff is unused: CBARn
  is the only virtual buffer.

  Original: 0x8572b724
**/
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

/**
  Write entry n of a device's virtual CBARn buffer. eVBuff is unused.

  Original: 0x8572b78c
**/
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
