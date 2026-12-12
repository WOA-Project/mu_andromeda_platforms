/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMU_vm.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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

// Original: 0x85729510
IxErrnoType
SMMUDriverInit (
  boolean  primaryCpuColdBoot
  )
{
  IxErrnoType              result;
  SMMUDeviceId_t           maxDev;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  SMMUResult_t             inited;

  result = E_SUCCESS;
  if ((primaryCpuColdBoot == 1) && (bBUBypassSMMU != 1)) {
    if ((bDriverInit & 1) != 0) {
      return E_SUCCESS;
    } else {
      if (SMMU_Initialize ()) {
        hyp_log (3u, "SMMU: Driver Init failed");
      } else {
        maxDev = SMMU_APPS_TCU;
        while (1) {
          DeviceConfigEntry = SMMU_GetDeviceConfigEntry (maxDev);
          if (SMMU_enable_clock (maxDev)) {
            break;
          }

          inited = SMMU_InitDevice (maxDev, 0);
          if (inited) {
            hyp_log (3u, "SMMU: Init dev %s failed, err=%d", DeviceConfigEntry->szDevName, inited);
            return E_FAILURE;
          }

          if (SMMU_disable_clock (maxDev)) {
            return E_FAILURE;
          }

          if ((uint32)++ maxDev > SMMU_MMSS_OXILI) {
            bDriverInit = 1;
            return E_SUCCESS;
          }
        }
      }

      return E_FAILURE;
    }
  }

  return result;
}

// Original: 0x857295f8
IxErrnoType
SMMUAttach (
  ACVirtualMachineId  vmid,
  boolean             bTranslationEnable
  )
{
  IxErrnoType              ret;
  SMMU_MMUContext_t        *pSMMUDeviceConfigEntry;
  int                      value;
  uint32                   ctxBankNumber;
  SMMUDeviceId_t           devId;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  SMMUResult_t             rc;
  int                      value2;
  int                      smmuDisableClock;
  int                      value3;
  int                      value4;
  LPAE_PT_attr_t           p_pt_attr;
  boolean                  bClkPwrDomainOn[4];

  ret                = E_SUCCESS;
  bClkPwrDomainOn[0] = 0;
  if (bBUBypassSMMU == 1) {
    return ret;
  }

  if ((uint32)vmid > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  if (vmid == AC_VM_NONE) {
    return E_SUCCESS;
  }

  if ((bDriverInit & 1) == 0) {
    ret = E_FAILURE;
    if (SMMUDriverInit (1u)) {
      return ret;
    }
  }

  if (!aSMMU_MMUContext[vmid].bInit) {
    value3 = 805306624;
    if (vmid == AC_VM_MSS_NONMSA) {
      value4 = (*(volatile _DWORD *)0x1FC8000ULL);
    } else {
      if (vmid != AC_VM_RPM) {
        goto LABEL_31;
      }

      if (  ((*(volatile _DWORD *)0x1FC8000ULL) >> 28 != 3)
         || ((((*(volatile uint32 *)0x1FC8000ULL) >> 16) & 0xFFB | 4) != 4)
         || ((*(volatile _DWORD *)0x1FC8000ULL) <= 0x30000201u))
      {
        return E_SUCCESS;
      }

      value4 = (*(volatile _DWORD *)0x1FC8000ULL);
      value3 = 805307136;
    }

    if (value4 == value3) {
      return E_SUCCESS;
    }

LABEL_31:
    hyp_log (3u, "SMMU Info: VMID %d not support", vmid);
    return E_NOT_SUPPORTED;
  }

  pSMMUDeviceConfigEntry = &aSMMU_MMUContext[vmid];
  if (!pSMMUDeviceConfigEntry->uNumCtxt) {
    return E_SUCCESS;
  }

  value = 0;
  while (1) {
    ctxBankNumber     = aSMMU_MMUContext[vmid].aCtxtList[value];
    devId             = HIWORD (ctxBankNumber);
    DeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)HIWORD (ctxBankNumber));
    if (SMMU_IsClockPowerDomainOn ((SMMUDeviceId_t)HIWORD (ctxBankNumber), bClkPwrDomainOn) || SMMU_enable_clock (devId)) {
      break;
    }

    if (LPAE_GetPTAttr (vmid, &p_pt_attr)) {
      SMMU_disable_clock (devId);
      return E_FAILURE;
    }

    if (!p_pt_attr.pt_base) {
      SMMU_disable_clock (devId);
      hyp_log (3u, "SMMU: Pagetable for VMID %d not set up", vmid);
      return E_FAILURE;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devId, 0, 0);
    rc = SMMU_ConfigCBTranslation (vmid, devId, (uint16)ctxBankNumber, bTranslationEnable, bClkPwrDomainOn[0], &p_pt_attr);
    if (rc) {
      hyp_log (
        3u,
        "SMMU: Config %s CB%d translation failed with VMID=%d, err=%d",
        DeviceConfigEntry->szDevName,
        (uint16)ctxBankNumber,
        vmid,
        rc
        );
      value2 = 0;
    } else {
      value2 = 1;
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devId, 0, 0);
    smmuDisableClock = SMMU_disable_clock (devId);
    ret              = E_FAILURE;
    if (value2) {
      if (!smmuDisableClock) {
        ret = E_SUCCESS;
        if (++value < pSMMUDeviceConfigEntry->uNumCtxt) {
          continue;
        }
      }
    }

    return ret;
  }

  return E_FAILURE;
}

// Original: 0x85729898
IxErrnoType
SMMUSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             bEnable
  )
{
  IxErrnoType              ret;
  SMMU_MMUContext_t        *smmuMMUContext;
  int                      value;
  _BOOL4                   flag;
  uint32                   ctxBankNumber;
  SMMUDeviceId_t           devId;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  uint32                   baseVirtAddr;
  int                      value2;
  int                      smmuDisableClock;
  int                      value3;
  int                      value4;
  SMMU_HAL_CBn_SCTLR_t     sctlr;
  uint64                   ttAddr;

  ret       = E_SUCCESS;
  ttAddr    = 0;
  sctlr.raw = 0;
  if (bBUBypassSMMU == 1) {
    return ret;
  }

  if ((uint32)vmid > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  if (vmid == AC_VM_NONE) {
    return E_SUCCESS;
  }

  if ((bDriverInit & 1) == 0) {
    ret = E_FAILURE;
    if (SMMUDriverInit (1u)) {
      return ret;
    }
  }

  if (!aSMMU_MMUContext[vmid].bInit) {
    value3 = 805306624;
    if (vmid == AC_VM_MSS_NONMSA) {
      value4 = (*(volatile _DWORD *)0x1FC8000ULL);
    } else {
      if (vmid != AC_VM_RPM) {
        goto LABEL_29;
      }

      if (  ((*(volatile _DWORD *)0x1FC8000ULL) >> 28 != 3)
         || ((((*(volatile uint32 *)0x1FC8000ULL) >> 16) & 0xFFB | 4) != 4)
         || ((*(volatile _DWORD *)0x1FC8000ULL) <= 0x30000201u))
      {
        return E_SUCCESS;
      }

      value4 = (*(volatile _DWORD *)0x1FC8000ULL);
      value3 = 805307136;
    }

    if (value4 == value3) {
      return E_SUCCESS;
    }

LABEL_29:
    hyp_log (3u, "SMMU Info: VMID %d not support", vmid);
    return E_NOT_SUPPORTED;
  }

  smmuMMUContext = &aSMMU_MMUContext[vmid];
  if (!smmuMMUContext->uNumCtxt) {
    return E_SUCCESS;
  }

  value = 0;
  flag  = bEnable == 1;
  while (1) {
    ctxBankNumber     = aSMMU_MMUContext[vmid].aCtxtList[value];
    devId             = HIWORD (ctxBankNumber);
    DeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)HIWORD (ctxBankNumber));
    baseVirtAddr      = DeviceConfigEntry->baseVirtAddr;
    if (SMMU_enable_clock ((SMMUDeviceId_t)HIWORD (ctxBankNumber))) {
      break;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devId, 0, 0);
    SMMUHAL_GetTTBR0 (baseVirtAddr, (uint16)ctxBankNumber, &ttAddr);
    if (ttAddr) {
      SMMUHAL_GetSCTLR (baseVirtAddr, (uint16)ctxBankNumber, &sctlr);
      sctlr.raw = sctlr.raw & 0xFFFFFFFE | flag;
      SMMUHAL_SetSCTLR (baseVirtAddr, (uint16)ctxBankNumber, sctlr);
      value2 = 1;
    } else {
      hyp_log (3u, "SMMU: Dev %s CB%d TTBR0 not set", DeviceConfigEntry->szDevName, (uint16)ctxBankNumber);
      value2 = 0;
    }

    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devId, 0, 0);
    smmuDisableClock = SMMU_disable_clock (devId);
    ret              = E_FAILURE;
    if (value2) {
      if (!smmuDisableClock) {
        ret = E_SUCCESS;
        if (++value < smmuMMUContext->uNumCtxt) {
          continue;
        }
      }
    }

    return ret;
  }

  return E_FAILURE;
}
