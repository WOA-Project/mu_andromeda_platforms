/** @file
  QHYP port of core/kernel/smmu/ACv3.0/impl/QSMMU/855/src/HALSMMU_ImplDef.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  SMMU implementation-defined registers: halt control, QoS and prefetch
  settings.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8572d2c0
SMMUResult_t
SMMUHAL_GetLocalHaltCtrl (
  uint32                      baseVirtAddr,
  uint32                      ctxBankNumber,
  SMMU_HAL_LOCAL_HALT_CTRL_t  *uHaltCtrl
  )
{
  SMMU_HAL_Secure_IDR1_t  uIDR1Val;

  uIDR1Val.raw = 0;
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &uIDR1Val);
  uHaltCtrl->raw = SMMU_HAL_IN (
                     baseVirtAddr,
                     ((((int)uIDR1Val.raw >> 31) & 0xF000) + 4096) * (2 << ((uIDR1Val.raw >> 28) & 7)) + (ctxBankNumber << 12),
                     0xD08u
                     );
  return SMMU_ERR_OK;
}

// Original: 0x8572d35c
SMMUResult_t
SMMUHAL_SetLocalHaltCtrl (
  uint32                      baseVirtAddr,
  uint32                      ctxBankNumber,
  SMMU_HAL_LOCAL_HALT_CTRL_t  uHaltCtrl
  )
{
  SMMU_HAL_Secure_IDR1_t  uIDR1Val;

  uIDR1Val.raw = 0;
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &uIDR1Val);
  SMMU_HAL_OUT (
    baseVirtAddr,
    ((((int)uIDR1Val.raw >> 31) & 0xF000) + 4096) * (2 << ((uIDR1Val.raw >> 28) & 7)) + (ctxBankNumber << 12),
    0xD08u,
    uHaltCtrl.raw
    );
  return 0;
}

// Original: 0x8572d3f8
SMMUResult_t
SMMUHAL_SetRegSMMUQOSARBCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB64u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d420
SMMUResult_t
SMMUHAL_SetRegSMMUQOSARBFPCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB68u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d448
SMMUResult_t
SMMUHAL_SetRegSMMUQOSTransSchedulerReservation (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB70u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d470
SMMUResult_t
SMMUHAL_SetRegSMMUQOSMSDemandHTWReservation (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB74u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d498
SMMUResult_t
SMMUHAL_SetRegSMMUQOSMSPrefetchHTWReservation (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB78u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d4c0
SMMUResult_t
SMMUHAL_SetRegSMMUOTReservationn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6B80u, 4 * index, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d4e8
SMMUResult_t
SMMUHAL_SetRegSMMUPLVLCtrl0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB48u, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d510
SMMUResult_t
SMMUHAL_SetRegSMMUuPLVLCtrl1 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6000u, 0xB4Cu, value);
  return SMMU_ERR_OK;
}

// Original: 0x8572d538
SMMUResult_t
SMMUHAL_SetRegSMMUPLVLHTWCtrln (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0x6B50u, 4 * index, value);
  return SMMU_ERR_OK;
}
