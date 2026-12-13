/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_virtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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

// Original: 0x85718750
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

  hyp_log (HYP_LOG_ERROR, "HYP Virt: Illegal virtualization request for reg addr=0x%08x", ret);
  return 2;
}

// Original: 0x857187e8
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

  if (rt > 0x1F) {
    return 16;
  }

  reg = &reg_array[rt];
  if (size_of_access == 2) {
    access_size = 4;
  } else if (size_of_access == 3) {
    access_size = 8;
  } else {
    return 16;
  }

  virtidx = hyp_parseaddr_get_virtidx (ipa_addr);
  if (virtidx > 1) {
    return 1;
  }

  if (rw) {
    return pVirtualizationWriteHandlerTable[virtidx]((uint32)ipa_addr, access_size, *reg);
  }

  return pVirtualizationReadHandlerTable[virtidx]((uint32)ipa_addr, access_size, reg);
}
