/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_virtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  Register virtualization dispatch: maps a trapped lower-EL data abort address
  to the matching virtualized device and calls its handler.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define HYP_VIRT_MAX_REG          0x1Fu  // x0-x30 and xzr
#define HYP_VIRT_ACCESS_SIZE_32   2u     // ESR_EL2.ISS.SAS
#define HYP_VIRT_ACCESS_SIZE_64   3u
#define HYP_VIRT_ERR_NOT_VIRT     1u
#define HYP_VIRT_ERR_INVALID_ACC  16u

//
// Data
//

/* 0x8575ac28 HYP_RW */
uint32 (*pVirtualizationWriteHandlerTable[2])(uint32, uint32, uint64) = { SMMU_HYP_WriteReg, DCC_HYP_WriteReg };

/* 0x8575ac38 HYP_RW */
uint32  (*pVirtualizationReadHandlerTable[2])(
  uint32,
  uint32,
  uint64 *
  ) = { SMMU_HYP_ReadReg, DCC_HYP_ReadReg };

//
// Code
//

/**
  Find the virtualized device a trapped register access targets.

  @return 0 for an SMMU, 1 for the DCC, 2 if the address is not virtualized.

  Original: 0x85718750
**/
uint32
hyp_parseaddr_get_virtidx (
  uint64  ipa_addr
  )
{
  uint32          ret;
  SMMUDeviceId_t  pSMMUDeviceID;

  ret           = ipa_addr;
  pSMMUDeviceID = SMMU_MASTER_DEV_ID_COUNT;
  if (SMMU_HYP_ValidateMaster (ipa_addr, &pSMMUDeviceID)) {
    return 0;
  }

  if (DCC_HYP_ValidateAddress (ret)) {
    return 1;
  }

  HYP_LOGN (HYP_LOG_ERROR, "HYP Virt: Illegal virtualization request for reg addr=0x%08x", ret);

  return 2;
}

/**
  Emulate a trapped MMIO access to a virtualized device (SMMU or DCC) by
  calling its read or write handler with the register rt of reg_array.

  @return 0 on success, 1 for an address that is not virtualized, 16 for an
          invalid register or access size, or the handler's error.

  Original: 0x857187e8
**/
uint32
hyp_virtualization (
  uint64   *reg_array,
  uint64   ipa_addr,
  uint64   size_of_access,
  uint32   rt,
  boolean  rw
  )
{
  uint64  *reg;
  uint32  access_size;
  uint32  virtidx;

  if (rt > HYP_VIRT_MAX_REG) {
    return HYP_VIRT_ERR_INVALID_ACC;
  }

  reg = &reg_array[rt];

  if (size_of_access == HYP_VIRT_ACCESS_SIZE_32) {
    access_size = sizeof (uint32);
  } else if (size_of_access == HYP_VIRT_ACCESS_SIZE_64) {
    access_size = sizeof (uint64);
  } else {
    return HYP_VIRT_ERR_INVALID_ACC;
  }

  virtidx = hyp_parseaddr_get_virtidx (ipa_addr);
  if (virtidx > 1) {
    return HYP_VIRT_ERR_NOT_VIRT;
  }

  if (rw) {
    return pVirtualizationWriteHandlerTable[virtidx]((uint32)ipa_addr, access_size, *reg);
  }

  return pVirtualizationReadHandlerTable[virtidx]((uint32)ipa_addr, access_size, reg);
}
