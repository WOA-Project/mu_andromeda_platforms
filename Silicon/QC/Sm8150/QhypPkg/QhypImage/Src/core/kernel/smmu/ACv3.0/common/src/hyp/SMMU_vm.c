/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMU_vm.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMMU driver entry points for the VM layer: driver init, attaching a VM to
  its SMMU context banks, and enabling translation.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// TCSR_SOC_HW_VERSION: platform (family) [31:28], chip id [27:16], major
// [15:8], minor [7:0].
//
#define HWIO_TCSR_SOC_HW_VERSION_ADDR  0x01FC8000ULL
#define HWIO_TCSR_SOC_HW_VERSION_IN    (*(volatile uint32 *)HWIO_TCSR_SOC_HW_VERSION_ADDR)

//
// Data
//

/* 0x858b0ea0 HYP_ZI */
boolean  bBUBypassSMMU;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858b0ea1 */
char  bDriverInit;

//
// Code
//

/**
  Initialise the SMMU driver and every SMMU device once, on the primary CPU
  cold boot, unless SMMU is bypassed for bring-up.

  Original: 0x85729510
**/
IxErrnoType
SMMUDriverInit (
  boolean  primaryCpuColdBoot
  )
{
  uint32                   maxDev;
  SMMUAddr_t               baseVirtAddr;
  uint32                   devId;
  SMMUResult_t             rc;
  IxErrnoType              ret;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;

  ret = E_SUCCESS;

  if ((primaryCpuColdBoot != TRUE) || (bBUBypassSMMU == TRUE)) {
    return ret;
  }

  if (bDriverInit & 1) {
    return E_SUCCESS;
  }

  if (SMMU_Initialize () != SMMU_ERR_OK) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU: Driver Init failed");
    return E_FAILURE;
  }

  maxDev = SMMU_MMSS_OXILI;
  for (devId = SMMU_APPS_TCU; devId <= maxDev; devId++) {
    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId)) {
      return E_FAILURE;
    }

    rc = SMMU_InitDevice ((SMMUDeviceId_t)devId, 0);
    if (rc != SMMU_ERR_OK) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU: Init dev %s failed, err=%d", pSMMUDeviceConfigEntry->szDevName, rc);
      return E_FAILURE;
    }

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId)) {
      return E_FAILURE;
    }
  }

  bDriverInit = 1;

  return E_SUCCESS;
}

/**
  TRUE if the SoC is an Istari part (family 3, chip id 0 or 4) newer than
  uSOCVersion.

  Inlined into SMMUAttach and SMMUSetTranslationStatus in stock (no
  out-of-line copy).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_IS_SOC_ISTARI_POST_VER (
  uint32  uSOCVersion
  )
{
  soc_hw_version_type  socHWInfo;

  socHWInfo.raw = HWIO_TCSR_SOC_HW_VERSION_IN;

  return (socHWInfo.formatted.uPlatformId == 3)
         && ((socHWInfo.formatted.uChipId | 4) == 4)
         && (socHWInfo.raw > uSOCVersion);
}

/**
  TRUE if the SoC version matches uSOCVersion exactly.

  Inlined into SMMUAttach and SMMUSetTranslationStatus in stock (no
  out-of-line copy).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_IS_SOC (
  uint32  uSOCVersion
  )
{
  soc_hw_version_type  socHWInfo;
  uint32               uFamily;
  uint32               uDevice;
  uint32               uMajor;
  uint32               uMinor;

  socHWInfo.raw = HWIO_TCSR_SOC_HW_VERSION_IN;
  uFamily       = uSOCVersion >> 28;
  uDevice       = (uSOCVersion >> 16) & 0xFFF;
  uMajor        = (uSOCVersion >> 8) & 0xFF;
  uMinor        = uSOCVersion & 0xFF;

  return (socHWInfo.formatted.uPlatformId == uFamily)
         && (socHWInfo.formatted.uChipId == uDevice)
         && (socHWInfo.formatted.uMajorVersion == uMajor)
         && (socHWInfo.formatted.uMinorVersion == uMinor);
}

/**
  TRUE if a VM without SMMU context banks is still acceptable on this SoC:
  the MSS non-MSA VM on SoC 3.0.1.0, and the RPM VM unless the SoC is an
  Istari part newer than 2.1 other than 3.0.3.0.
**/
#define SMMU_VM_ABSENT_OK(vmid)                                                        \
  ((((vmid) == AC_VM_MSS_NONMSA) && SMMU_IS_SOC (0x30000100))                          \
   || (((vmid) == AC_VM_RPM) && (!SMMU_IS_SOC_ISTARI_POST_VER (0x30000201) || SMMU_IS_SOC (0x30000300))))

/**
  Point every context bank of vmid at its stage-2 page table and enable (or
  only program) translation.

  Original: 0x857295f8
**/
IxErrnoType
SMMUAttach (
  ACVirtualMachineId  vmid,
  boolean             bTranslationEnable
  )
{
  boolean                  bClkPwrDomainOn;
  uint32                   cb;
  uint32                   devId;
  uint32                   i;
  SMMUResult_t             rc;
  IxErrnoType              ret;
  int                      mmu_rc;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  LPAE_PT_attr_t           pt_attr;

  ret             = E_SUCCESS;
  bClkPwrDomainOn = FALSE;

  if (bBUBypassSMMU == TRUE) {
    return ret;
  }

  if ((uint32)vmid > AC_VM_HIGHEST) {
    return E_INVALID_ARG;
  }

  if (vmid == AC_VM_NONE) {
    return E_SUCCESS;
  }

  if (!(bDriverInit & 1)) {
    ret = E_FAILURE;

    if (SMMUDriverInit (TRUE) != E_SUCCESS) {
      return ret;
    }
  }

  if (!aSMMU_MMUContext[vmid].bInit) {
    if (SMMU_VM_ABSENT_OK (vmid)) {
      return E_SUCCESS;
    }

    HYP_LOGN (HYP_LOG_ERROR, "SMMU Info: VMID %d not support", vmid);

    return E_NOT_SUPPORTED;
  }

  for (i = 0; i < aSMMU_MMUContext[vmid].uNumCtxt; i++) {
    cb                     = aSMMU_MMUContext[vmid].aCtxtList[i];
    devId                  = cb >> 16;
    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);

    if (  SMMU_IsClockPowerDomainOn ((SMMUDeviceId_t)devId, &bClkPwrDomainOn)
       || SMMU_enable_clock ((SMMUDeviceId_t)devId))
    {
      return E_FAILURE;
    }

    if (LPAE_GetPTAttr (vmid, &pt_attr)) {
      SMMU_disable_clock ((SMMUDeviceId_t)devId);
      return E_FAILURE;
    }

    if (!pt_attr.pt_base) {
      SMMU_disable_clock ((SMMUDeviceId_t)devId);
      HYP_LOGN (HYP_LOG_ERROR, "SMMU: Pagetable for VMID %d not set up", vmid);

      return E_FAILURE;
    }

    cb &= 0xFFFF;
    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
    rc = SMMU_ConfigCBTranslation (vmid, (SMMUDeviceId_t)devId, cb, bTranslationEnable, bClkPwrDomainOn, &pt_attr);
    if (rc != SMMU_ERR_OK) {
      hyp_log (HYP_LOG_ERROR, "SMMU: Config %s CB%d translation failed with VMID=%d, err=%d", pSMMUDeviceConfigEntry->szDevName, cb, vmid, rc);
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
    mmu_rc = SMMU_disable_clock ((SMMUDeviceId_t)devId);
    if ((rc != SMMU_ERR_OK) || mmu_rc) {
      return E_FAILURE;
    }

    ret = E_SUCCESS;
  }

  return ret;
}

/**
  Turn translation on or off (SCTLR.M) in every context bank of vmid that
  already has a page table.

  Original: 0x85729898
**/
IxErrnoType
SMMUSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             bEnable
  )
{
  uint64                   ttbr0Val;
  SMMUAddr_t               baseVirtAddr;
  uint32                   cb;
  uint32                   devId;
  uint32                   i;
  IxErrnoType              ret;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_HAL_CBn_SCTLR_t     sctlrVal;

  ret          = E_SUCCESS;
  ttbr0Val     = 0;
  sctlrVal.raw = 0;

  if (bBUBypassSMMU == TRUE) {
    return ret;
  }

  if ((uint32)vmid > AC_VM_HIGHEST) {
    return E_INVALID_ARG;
  }

  if (vmid == AC_VM_NONE) {
    return E_SUCCESS;
  }

  if (!(bDriverInit & 1)) {
    ret = E_FAILURE;

    if (SMMUDriverInit (TRUE) != E_SUCCESS) {
      return ret;
    }
  }

  if (!aSMMU_MMUContext[vmid].bInit) {
    if (SMMU_VM_ABSENT_OK (vmid)) {
      return E_SUCCESS;
    }

    HYP_LOGN (HYP_LOG_ERROR, "SMMU Info: VMID %d not support", vmid);

    return E_NOT_SUPPORTED;
  }

  for (i = 0; i < aSMMU_MMUContext[vmid].uNumCtxt; i++) {
    boolean  bTtbrSet;

    cb                     = aSMMU_MMUContext[vmid].aCtxtList[i];
    devId                  = cb >> 16;
    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);
    baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId)) {
      return E_FAILURE;
    }

    cb &= 0xFFFF;
    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
    SMMUHAL_GetTTBR0 (baseVirtAddr, cb, &ttbr0Val);
    bTtbrSet = ttbr0Val != 0;
    if (bTtbrSet) {
      SMMUHAL_GetSCTLR (baseVirtAddr, cb, &sctlrVal);
      sctlrVal.formatted.translation_stage.s1.M = (bEnable == TRUE);
      SMMUHAL_SetSCTLR (baseVirtAddr, cb, sctlrVal);
    } else {
      hyp_log (HYP_LOG_ERROR, "SMMU: Dev %s CB%d TTBR0 not set", pSMMUDeviceConfigEntry->szDevName, cb);
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId) || !bTtbrSet) {
      return E_FAILURE;
    }

    ret = E_SUCCESS;
  }

  return ret;
}
