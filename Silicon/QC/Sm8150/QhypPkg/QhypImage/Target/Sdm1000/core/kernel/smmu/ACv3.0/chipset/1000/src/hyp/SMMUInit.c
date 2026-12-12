/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/1000/src/hyp/SMMUInit.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static SMMUResult_t
SMMU_ConfigSMT (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          ctxBankNumber,
  boolean         bBypassAttrCtrl,
  uint32          uBypassAttrCtrlNumber,
  boolean         bLow2HighIndex
  );

//
// Data
//
static DevCfgMemAddr  ghPropSMMU[2];

/* 0x85776f88 HYP_RW */
uint32  numNestedSIDs[2];

/* 0x85776f90 HYP_RW */
uint32  numS2andBypassSIDs[2];

/* 0x858b1b48 HYP_ZI */
static DevCfgMemAddr  ghPropSMMU[2];

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858b1b40 */
char  bHavePropHandle;

//
// Code
//

// Original: 0x8572b7f0
uint32
get_nested_sids (
  SMMUDeviceId_t  dev
  )
{
  return numNestedSIDs[dev];
}

// Original: 0x8572b800
SMMUResult_t
SMMU_ConstructMMUContext (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          cb
  )
{
  int64              clientVMID;
  SMMUResult_t       ret;
  SMMU_MMUContext_t  *smmuMMUContext;
  int64              uNumCtxt;
  SMMU_MMUContext_t  *smmuMMUContext2;
  boolean            *p_bInit;
  int                bInit;
  LPAE_MMU_attr_t    mmu_attr;

  __builtin_memset (&mmu_attr, 0, sizeof (mmu_attr));
  clientVMID = (uint32)SMMU_GetDeviceConfigEntry (smmuDeviceID)->ctxBankConfigEntry[cb].clientVMID;
  if ((uint32)clientVMID > 0x2F) {
    return SMMU_ERR_OUT_OF_RANGE;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_CTXT, SMMU_APPS_TCU, 0, clientVMID);
  smmuMMUContext = &aSMMU_MMUContext[clientVMID];
  uNumCtxt       = smmuMMUContext->uNumCtxt;
  if ((uint32)uNumCtxt <= 0x7F) {
    smmuMMUContext2                      = &aSMMU_MMUContext[clientVMID];
    smmuMMUContext2->aCtxtList[uNumCtxt] = cb | (smmuDeviceID << 16);
    smmuMMUContext->uNumCtxt             = uNumCtxt + 1;
    bInit                                = smmuMMUContext2->bInit;
    p_bInit                              = &smmuMMUContext2->bInit;
    if (bInit) {
      ret = SMMU_ERR_OK;
    } else {
      mmu_attr.mmu_ctxt    = &aSMMU_MMUContext[clientVMID];
      mmu_attr.tlb_inval   = 0;
      mmu_attr.pre_update  = 0;
      mmu_attr.uncached    = 1;
      mmu_attr.post_update = SMMU_PostUpdateCallback;
      if (LPAE_RegisterMMU ((ACVirtualMachineId)clientVMID, &mmu_attr)) {
        ret = SMMU_ERR_REGISTER_MMU_FAILED;
      } else {
        ret      = SMMU_ERR_OK;
        *p_bInit = 1;
      }
    }
  } else {
    ret = SMMU_ERR_OUT_OF_RANGE;
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_CTXT, SMMU_APPS_TCU, 0, clientVMID);
  return ret;
}

// Original: 0x8572b938
SMMUResult_t
SMMU_ContextBankInit (
  SMMUDeviceId_t            smmuDeviceID,
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry,
  int                       streamMatching,
  uint32                    ctxBankNumber
  )
{
  SMMUAddr_t            baseVirtAddr;
  boolean               bLow2HighIndex;
  SMMU_HAL_CBA2Rn_t     cba2r;
  SMMU_HAL_CBARn_t      cbar;
  SMMU_HAL_CBn_ACTLR_t  actlr;
  SMMU_HAL_CBn_SCTLR_t  sctlr;

  baseVirtAddr = SMMU_GetDeviceConfigEntry (smmuDeviceID)->baseVirtAddr;
  SMMU_memory_barrier ();
  SMMUHAL_SetTTBR0 (baseVirtAddr, ctxBankNumber, 0);
  sctlr.raw = 0;
  SMMUHAL_GetSCTLR (baseVirtAddr, ctxBankNumber, &sctlr);
  sctlr.raw |= 0xF00C1u;
  SMMUHAL_SetSCTLR (baseVirtAddr, ctxBankNumber, sctlr);
  actlr.raw = 0;
  SMMUHAL_GetACTLR (baseVirtAddr, ctxBankNumber, &actlr);
  actlr.raw &= 0x8FFFFFFF;
  SMMUHAL_SetACTLR (baseVirtAddr, ctxBankNumber, actlr);
  SMMU_memory_barrier ();
  cba2r.raw = 0;
  SMMUHAL_GetCBA2Rn (baseVirtAddr, ctxBankNumber, &cba2r);
  cba2r.raw = cba2r.raw & 0xFFFFFFFC | 1;
  SMMUHAL_SetCBA2Rn (baseVirtAddr, ctxBankNumber, cba2r);
  cbar.raw = 0;
  SMMUHAL_GetCBARn (baseVirtAddr, ctxBankNumber, &cbar);
  cbar.raw = cbar.raw & 0xFCFF00
             | ((pSMMUCtxBankConfigEntry->eCBType & 3) << 16) & 0xFFFFFF
             | LOBYTE (pSMMUCtxBankConfigEntry->clientVMID)
             | (pSMMUCtxBankConfigEntry->interruptIndex << 24);
  SMMUHAL_SetCBARn (baseVirtAddr, ctxBankNumber, cbar);
  return (uint32)SMMU_ConfigSMT (smmuDeviceID, ctxBankNumber, 0, 0, 0); // bLow2HighIndex is unused
}

// Original: 0x8572baac
SMMUResult_t
SMMU_ConfigSMT (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          ctxBankNumber,
  boolean         bBypassAttrCtrl,
  uint32          uBypassAttrCtrlNumber,
  boolean         bLow2HighIndex
  )
{
  int                      value;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  int64                    result;
  char                     *str;
  int                      value2;
  uint32                   *ptr;
  int                      value3;
  uint32                   baseVirtAddr;
  uint32                   raw_low;
  uint32                   entry;
  char                     formatted;
  uint32                   index;
  uint32                   value4;
  SMMU_HAL_SMRn_t          *smmuHALSMRn;
  SMMU_HAL_SMRn_t          smr2;
  char                     *str2;
  uint64                   value5;
  int64                    value6;
  SMMU_HAL_SMRn_t          *uMaskedSIDs;
  SMMU_HAL_SMRn_t          smrVal;
  SMMU_HAL_CR0_t           secureCR0;
  SMMU_HAL_Secure_IDR0_t   SecureIdr0;
  SMMU_HAL_S2CRn_t         s2cr;
  SMMU_HAL_SMRn_t          smr;

  value             = bBypassAttrCtrl;
  SecureIdr0.raw    = 0;
  secureCR0.raw     = 0;
  DeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  if (value) {
    result = 0;
    str    = (char *)DeviceConfigEntry + 48 * uBypassAttrCtrlNumber;
    value3 = *((_DWORD *)str + 17);
    ptr    = (uint32 *)(str + 68);
    value2 = value3;
    if ((value3 == -1) || (value2 == 1)) {
      return result;
    }
  } else {
    ptr = 0;
  }

  baseVirtAddr = DeviceConfigEntry->baseVirtAddr;
  SMMUHAL_GetSecureCR0 (DeviceConfigEntry->baseVirtAddr, &secureCR0);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &SecureIdr0);
  raw_low = LOBYTE (SecureIdr0.raw);
  if ((SecureIdr0.raw & 0x8000000) == 0) {
    entry = 0;
    goto LABEL_17;
  }

  formatted = (char)secureCR0.raw;
  index     = LOBYTE (SecureIdr0.raw) - 1;
  smr.raw   = 0;
  s2cr.raw  = 0;
  if (!*(_BYTE *)&SecureIdr0.formatted) {
LABEL_14:
    entry = 0;
    goto LABEL_16;
  }

  while ((formatted & 8) == 0) {
    SMMUHAL_GetSMRn (baseVirtAddr, index, &smr);
    if ((smr.raw & 0x80000000) == 0) {
      goto LABEL_15;
    }

LABEL_13:
    if ((--index & 0x80000000) != 0) {
      goto LABEL_14;
    }
  }

  SMMUHAL_GetS2CRn (baseVirtAddr, index, &s2cr);
  if ((*((_BYTE *)&s2cr.formatted + 1) & 4) != 0) {
    goto LABEL_13;
  }

LABEL_15:
  entry = index;
LABEL_16:
  if (((index >> 29) & 4) != 0) {
    return (index >> 29) & 4;
  }

LABEL_17:
  if (bBypassAttrCtrl) {
    value4      = 0;
    smmuHALSMRn = (SMMU_HAL_SMRn_t *)(ptr + 1);
    while (smmuHALSMRn->raw != -1) {
      if ((entry & 0x80000000) != 0) {
        return 4;
      }

      SMMU_ConfigStreamToContext (smmuDeviceID, entry, *ptr, 0xFFFFFFFF, (*(_BYTE *)&secureCR0.formatted & 8) != 0);
      smr2.raw = smmuHALSMRn->raw;
      ++smmuHALSMRn;
      SMMUHAL_SetSMRn_raw (baseVirtAddr, entry--, smr2);
      ++value4;
      ++numS2andBypassSIDs[smmuDeviceID];
      if (value4 >= 0xB) {
        break;
      }
    }

LABEL_28:
    SMMU_memory_barrier ();
    return 0;
  } else {
    str2   = (char *)DeviceConfigEntry + 144 * ctxBankNumber;
    value5 = *((uint16 *)str2 + 137);
    if (!*((_WORD *)str2 + 137)) {
      goto LABEL_28;
    }

    value6      = 0;
    uMaskedSIDs = (SMMU_HAL_SMRn_t *)DeviceConfigEntry->ctxBankConfigEntry[ctxBankNumber].uMaskedSIDs;
    while (1) {
      result = 4;
      if (((entry & 0x80000000) != 0) || (entry >= raw_low)) {
        break;
      }

      SMMU_ConfigStreamToContext (smmuDeviceID, entry, ctxBankNumber, 0, (*(_BYTE *)&secureCR0.formatted & 8) != 0);
      smrVal.raw = uMaskedSIDs->raw;
      ++uMaskedSIDs;
      SMMUHAL_SetSMRn_raw (baseVirtAddr, entry--, smrVal);
      if (++value6 >= value5) {
        goto LABEL_28;
      }
    }
  }

  return result;
}

// Original: 0x8572bcfc

SMMUResult_t
SMMU_InitDevice (
  SMMUDeviceId_t  smmuDeviceID,
  boolean         bClkPwrDomainOn
  )
{
  uint32                     *DeviceConfigEntry;
  uint32                     baseVirtAddr;
  uint32                     raw_low;
  int                        value;
  boolean                    flag;
  SMMUResult_t               status;
  signed int                 value2;
  uint32                     i;
  SMMUResult_t               status2;
  byte                       *pbVal;
  uint32                     baseVirtAddr2;
  int                        value3;
  uint32                     baseAddr;
  uint32                     value4;
  uint32                     value5;
  uint32                     value6;
  uint32                     value7;
  uint32                     value8;
  uint32                     value9;
  uint32                     j;
  uint32                     value10;
  uint32                     value11;
  uint32                     k;
  uint32                     value12;
  uint32                     value13;
  uint32                     m;
  uint32                     value14;
  uint32                     value15;
  uint32                     n;
  uint32                     value16;
  uint32                     value17;
  uint32                     ii;
  uint32                     value18;
  uint32                     value19;
  uint32                     jj;
  uint32                     value20;
  uint32                     value21;
  uint32                     value22;
  uint32                     value23;
  uint32                     value24;
  uint32                     value25;
  uint32                     value26;
  uint32                     value27;
  uint32                     value28;
  uint32                     value29;
  uint32                     value30;
  uint32                     kk;
  uint32                     value31;
  uint32                     value32;
  uint32                     mm;
  uint32                     value33;
  uint32                     value34;
  uint32                     nn;
  uint64                     value35;
  uint32                     value36;
  uint32                     value37;
  uint32                     value38;
  uint32                     value39;
  uint32                     value40;
  uint32                     value41;
  uint32                     value42;
  uint32                     value43;
  uint32                     value44;
  uint32                     value45;
  uint32                     value46;
  uint32                     i1;
  uint32                     value47;
  uint32                     value48;
  uint32                     value49;
  uint32                     value50;
  uint32                     i2;
  uint32                     value51;
  signed int                 lobyte;
  char                       *str;
  int                        value52;
  char                       *str2;
  int64                      value53;
  int                        value54;
  int                        value55;
  SMMUResult_t               status3;
  int                        value56;
  uint32                     value57;
  uint32                     value58;
  bool                       flag2;
  uint32                     value59;
  char                       *str3;
  SMMU_HAL_AS2CRn_t          as2cr;
  SMMU_HAL_S2CRn_t           s2cr;
  SMMU_HAL_CR2_t             secureCR2;
  SMMU_HAL_ACR_t             secureACR;
  SMMU_HAL_CR0_t             secureCR0;
  SMMU_HAL_Secure_IDR1_t     SecureIdr1;
  SMMU_HAL_Secure_IDR0_t     SecureIdr0;
  SMMU_HAL_MICRO_MMU_CTRL_t  uMMUCtrl;
  DALSYSPropertyVar          pDALPropVar;

  SecureIdr0.raw    = 0;
  SecureIdr1.raw    = 0;
  secureCR0.raw     = 0;
  secureACR.raw     = 0;
  secureCR2.raw     = 0;
  s2cr.raw          = 0;
  as2cr.raw         = 0;
  DeviceConfigEntry = (uint32 *)SMMU_GetDeviceConfigEntry (smmuDeviceID);
  baseVirtAddr      = *DeviceConfigEntry;
  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &SecureIdr0);
  raw_low = LOBYTE (SecureIdr0.raw);
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &SecureIdr1);
  SMMUHAL_GetSecureACR (baseVirtAddr, &secureACR);
  secureACR.raw &= 0x8FFFFFFF;
  SMMUHAL_SetSecureACR (baseVirtAddr, secureACR);
  SMMUHAL_GetSecureCR2 (baseVirtAddr, &secureCR2);
  secureCR2.raw &= 0xFFFFFF00;
  SMMUHAL_SetSecureCR2 (baseVirtAddr, secureCR2);
  status = (uint32)SMMUHAL_SetGFSRRestore (baseVirtAddr, (SMMU_HAL_GFSR_t) { 0 });
  if (SecureIdr1.raw) {
    value2 = 0;
    do {
      SMMUHAL_SetCBARn (baseVirtAddr, value2++, (SMMU_HAL_CBARn_t) { .raw = 0x20000 });
    } while (value2 < LOBYTE (SecureIdr1.raw));
  }

  if (raw_low) {
    for (i = 0; i != raw_low; ++i) {
      SMMUHAL_SetSMRn_raw (baseVirtAddr, i, (SMMU_HAL_SMRn_t) { .raw = 0 });
      SMMUHAL_GetS2CRn (baseVirtAddr, i, &s2cr);
      s2cr.raw = s2cr.raw & 0xFFFCFF00 | 0x200FF;
      SMMUHAL_SetS2CRn (baseVirtAddr, i, s2cr);
      SMMUHAL_GetAS2CRn (baseVirtAddr, i, &as2cr);
      as2cr.raw &= 0x8FFFFFFF;
      status     = (uint32)SMMUHAL_SetAS2CRn (baseVirtAddr, i, as2cr);
    }
  }

  if (DeviceConfigEntry[4] == 1) {
    uMMUCtrl.raw = 0;
    if ((bHavePropHandle & 1) == 0) {
      if (DALSYS_GetDALPropertyHandleStr ("/dev/smmu_V1", ghPropSMMU)) {
        status2 = SMMU_ERR_GET_DAL_PROP_HANDLE_FAILED;
        goto LABEL_153;
      }

      bHavePropHandle = 1;
    }

    if (DALSYS_GetPropertyValue (ghPropSMMU, 0, smmuDeviceID, &pDALPropVar) || !pDALPropVar.dwLen) {
      status2 = SMMU_ERR_UNSUPPORTED_INSTANCE_FOR_TARGET;
      goto LABEL_153;
    }

    pbVal         = pDALPropVar.Val.pbVal;
    baseVirtAddr2 = *pDALPropVar.Val.pdwVal;
    value3        = *((_DWORD *)pDALPropVar.Val.pbVal + 1);
    baseAddr      = *pDALPropVar.Val.pdwVal;
    uMMUCtrl.raw  = *(volatile uint32 *)(pDALPropVar.Val.pbVal + 20);
    SMMUHAL_SetMicroMMUCtrl (baseAddr, uMMUCtrl);
    do {
      SMMUHAL_GetMicroMMUCtrl (baseVirtAddr2, &uMMUCtrl);
    } while ((*(_BYTE *)&uMMUCtrl.formatted & 8) == 0);

    value4 = value3 - 1;
    SMMUHAL_SetHTWAReqCtlr (baseVirtAddr2, *((_DWORD *)pbVal + 6));
    SMMUHAL_SetHUMCfg (baseVirtAddr2, *((_DWORD *)pbVal + 7));
    SMMUHAL_SetFilterCfg (baseVirtAddr2, *((_DWORD *)pbVal + 8));
    value5 = *((_DWORD *)pbVal + 9);
    if (value5 != -1) {
      SMMUHAL_SetTLBIFilterCfg (baseVirtAddr2, value5);
    }

    value6 = *((_DWORD *)pbVal + 10);
    if (value6 != -1) {
      SMMUHAL_SetTC1SPTLBLowerPtrs_0 (baseVirtAddr2, value6);
    }

    if (value3 != 1) {
      value7 = 0;
      do {
        value8 = *(_DWORD *)&pbVal[4 * value7 + 44];
        if (value8 == -1) {
          break;
        }

        SMMUHAL_SetTC1SPTLBLowerPtrsn (baseVirtAddr2, value7++, value8);
      } while (value7 < value4);
    }

    value9 = *((_DWORD *)pbVal + 26);
    if (value9 != -1) {
      SMMUHAL_SetTC1BPTLBLowerPtrs_0 (baseVirtAddr2, value9);
    }

    if (value4) {
      for (j = 0; j < value4; ++j) {
        value10 = *(_DWORD *)&pbVal[4 * j + 108];
        if (value10 == -1) {
          break;
        }

        SMMUHAL_SetTC1BPTLBLowerPtrsn (baseVirtAddr2, j, value10);
      }
    }

    value11 = *((_DWORD *)pbVal + 42);
    if (value11 != -1) {
      SMMUHAL_SetTC1BTLBLowerPtrs_0 (baseVirtAddr2, value11);
    }

    if (value4) {
      for (k = 0; k < value4; ++k) {
        value12 = *(_DWORD *)&pbVal[4 * k + 172];
        if (value12 == -1) {
          break;
        }

        SMMUHAL_SetTC1BTLBLowerPtrsn (baseVirtAddr2, k, value12);
      }
    }

    value13 = *((_DWORD *)pbVal + 58);
    if (value13 != -1) {
      SMMUHAL_SetTC1L0BFBLowerPtrs_0 (baseVirtAddr2, value13);
    }

    if (value4) {
      for (m = 0; m < value4; ++m) {
        value14 = *(_DWORD *)&pbVal[4 * m + 236];
        if (value14 == -1) {
          break;
        }

        SMMUHAL_SetTC1L0BFBLowerPtrsn (baseVirtAddr2, m, value14);
      }
    }

    value15 = *((_DWORD *)pbVal + 74);
    if (value15 != -1) {
      SMMUHAL_SetTC1GBBFBLowerPtrs_0 (baseVirtAddr2, value15);
    }

    if (value4) {
      for (n = 0; n < value4; ++n) {
        value16 = *(_DWORD *)&pbVal[4 * n + 300];
        if (value16 == -1) {
          break;
        }

        SMMUHAL_SetTC1GBBFBLowerPtrsn (baseVirtAddr2, n, value16);
      }
    }

    value17 = *((_DWORD *)pbVal + 90);
    if (value17 != -1) {
      SMMUHAL_SetTC1MBBFBLowerPtrs_0 (baseVirtAddr2, value17);
    }

    if (value4) {
      for (ii = 0; ii < value4; ++ii) {
        value18 = *(_DWORD *)&pbVal[4 * ii + 364];
        if (value18 == -1) {
          break;
        }

        SMMUHAL_SetTC1MBBFBLowerPtrsn (baseVirtAddr2, ii, value18);
      }
    }

    value19 = *((_DWORD *)pbVal + 106);
    if (value19 != -1) {
      SMMUHAL_SetTC1KBBFBLowerPtrs_0 (baseVirtAddr2, value19);
    }

    if (value4) {
      for (jj = 0; jj < value4; ++jj) {
        value20 = *(_DWORD *)&pbVal[4 * jj + 428];
        if (value20 == -1) {
          break;
        }

        SMMUHAL_SetTC1KBBFBLowerPtrsn (baseVirtAddr2, jj, value20);
      }
    }

    value21 = *((_DWORD *)pbVal + 122);
    if (value21 != -1) {
      SMMUHAL_SetTC1SPTLBSRAMBaseAddr0 (baseVirtAddr2, value21);
    }

    value22 = *((_DWORD *)pbVal + 123);
    if (value22 != -1) {
      SMMUHAL_SetTC1BPTLBSRAMBaseAddr0 (baseVirtAddr2, value22);
    }

    value23 = *((_DWORD *)pbVal + 124);
    if (value23 != -1) {
      SMMUHAL_SetTC1BTLBSRAMBaseAddr0 (baseVirtAddr2, value23);
    }

    value24 = *((_DWORD *)pbVal + 125);
    if (value24 != -1) {
      SMMUHAL_SetTC1GBBFBSRAMBaseAddr0 (baseVirtAddr2, value24);
    }

    value25 = *((_DWORD *)pbVal + 126);
    if (value25 != -1) {
      SMMUHAL_SetTC1MBBFBSRAMBaseAddr0 (baseVirtAddr2, value25);
    }

    value26 = *((_DWORD *)pbVal + 127);
    if (value26 != -1) {
      SMMUHAL_SetTC1KBBFBSRAMBaseAddr0 (baseVirtAddr2, value26);
    }

    value27 = *((_DWORD *)pbVal + 128);
    if (value27 != -1) {
      SMMUHAL_SetTC1BTLBWidth0 (baseVirtAddr2, value27);
    }

    value28 = *((_DWORD *)pbVal + 129);
    if (value28 != -1) {
      SMMUHAL_SetTC1MBBFBWidth0 (baseVirtAddr2, value28);
    }

    value29 = *((_DWORD *)pbVal + 130);
    if (value29 != -1) {
      SMMUHAL_SetTC1KBBFBWidth0 (baseVirtAddr2, value29);
    }

    value30 = *((_DWORD *)pbVal + 131);
    if (value30 != -1) {
      SMMUHAL_SetTC2GBBFBLowerPtrs_0 (baseVirtAddr2, value30);
    }

    if (value4) {
      for (kk = 0; kk < value4; ++kk) {
        value31 = *(_DWORD *)&pbVal[4 * kk + 528];
        if (value31 == -1) {
          break;
        }

        SMMUHAL_SetTC2GBBFBLowerPtrsn (baseVirtAddr2, kk, value31);
      }
    }

    value32 = *((_DWORD *)pbVal + 147);
    if (value32) {
      for (mm = 0; mm < value32; ++mm) {
        value33 = *(_DWORD *)&pbVal[4 * mm + 592];
        if (value33 != -1) {
          SMMUHAL_SetSS2TBn (baseVirtAddr2, mm, value33);
          value32 = *((_DWORD *)pbVal + 147);
        }
      }
    }

    value34 = *((_DWORD *)pbVal + 2);
    if (value34) {
      for (nn = 0; nn < value34; ++nn) {
        value35 = *(uint32 *)&pbVal[4 * nn + 1104];
        if ((_DWORD)value35) {
          SMMUHAL_SetNestedPrefetchEnablen (baseVirtAddr2, nn, value35);
          value34 = *((_DWORD *)pbVal + 2);
        }
      }
    }

    value36 = *((_DWORD *)pbVal + 280);
    if (value36 != -1) {
      SMMUHAL_SetNestedPrefetchCtrl (baseVirtAddr2, value36);
    }

    value37 = *((_DWORD *)pbVal + 281);
    if (value37 != -1) {
      SMMUHAL_SetSlotManagerDemandReqCtrl (baseVirtAddr2, value37);
    }

    value38 = *((_DWORD *)pbVal + 282);
    if (value38 != -1) {
      SMMUHAL_SetSlotManagerNestedReqCtrl (baseVirtAddr2, value38);
    }

    value39 = *((_DWORD *)pbVal + 283);
    if (value39 != -1) {
      SMMUHAL_SetRegSMMUClkCtrl (baseVirtAddr2, value39);
    }

    value40 = *((_DWORD *)pbVal + 284);
    if (value40 != -1) {
      SMMUHAL_SetTLBISCtrl (baseVirtAddr2, value40);
    }

    value41 = *((_DWORD *)pbVal + 285);
    if (value41 != -1) {
      SMMUHAL_SetRegSMMUQOSARBCtrl (baseVirtAddr2, value41);
    }

    value42 = *((_DWORD *)pbVal + 286);
    if (value42 != -1) {
      SMMUHAL_SetRegSMMUQOSARBFPCtrl (baseVirtAddr2, value42);
    }

    value43 = *((_DWORD *)pbVal + 287);
    if (value43 != -1) {
      SMMUHAL_SetRegSMMUQOSTransSchedulerReservation (baseVirtAddr2, value43);
    }

    value44 = *((_DWORD *)pbVal + 288);
    if (value44 != -1) {
      SMMUHAL_SetRegSMMUQOSMSDemandHTWReservation (baseVirtAddr2, value44);
    }

    value45 = *((_DWORD *)pbVal + 289);
    if (value45 != -1) {
      SMMUHAL_SetRegSMMUQOSMSPrefetchHTWReservation (baseVirtAddr2, value45);
    }

    value46 = *((_DWORD *)pbVal + 3);
    if (value46) {
      for (i1 = 0; i1 < value46; ++i1) {
        value47 = *(_DWORD *)&pbVal[4 * i1 + 1160];
        if (value47 != -1) {
          SMMUHAL_SetRegSMMUOTReservationn (baseVirtAddr2, i1, value47);
          value46 = *((_DWORD *)pbVal + 3);
        }
      }
    }

    value48 = *((_DWORD *)pbVal + 292);
    if (value48 != -1) {
      SMMUHAL_SetRegSMMUPLVLCtrl0 (baseVirtAddr2, value48);
    }

    value49 = *((_DWORD *)pbVal + 293);
    if (value49 != -1) {
      SMMUHAL_SetRegSMMUuPLVLCtrl1 (baseVirtAddr2, value49);
    }

    value50 = *((_DWORD *)pbVal + 4);
    if (value50) {
      for (i2 = 0; i2 < value50; ++i2) {
        value51 = *(_DWORD *)&pbVal[4 * i2 + 1176];
        if (value51 != -1) {
          SMMUHAL_SetRegSMMUPLVLHTWCtrln (baseVirtAddr2, i2, value51);
          value50 = *((_DWORD *)pbVal + 4);
        }
      }
    }

    SMMU_memory_barrier ();
    status = SMMU_ERR_OK;
  }

  lobyte  = LOBYTE (SecureIdr1.raw);
  str     = (char *)DeviceConfigEntry + 130;
  value52 = 144;
  while (lobyte >= 1) {
    str2    = &str[lobyte * (int64)value52];
    value53 = lobyte-- + 1LL;
    while (1) {
      value54 = *(_DWORD *)(str2 - 6);
      if (value54 != 3) {
        break;
      }

      numNestedSIDs[smmuDeviceID] += *(uint16 *)str2;
LABEL_138:
      --value53;
      --lobyte;
      str2 -= 144;
      if (value53 <= 1) {
        goto LABEL_143;
      }
    }

    if (!*(str2 - 9) || value54 || (*(_DWORD *)(str2 - 14) == 1)) {
      goto LABEL_138;
    }

    str3    = str;
    value55 = value52;
    status2 = SMMU_ContextBankInit (smmuDeviceID, (SMMUCtxBankConfigEntry_t *)(str2 - 14), 0, lobyte); // streamMatching is unused
    if (status2 == SMMU_ERR_OK) {
      numS2andBypassSIDs[smmuDeviceID] += *(uint16 *)str2;
      status3                           = SMMU_ConstructMMUContext (smmuDeviceID, lobyte);
      str                               = str3;
      status2                           = status3;
      status                            = SMMU_ERR_OK;
      value52                           = value55;
      if (status3 == SMMU_ERR_OK) {
        continue;
      }
    }

    goto LABEL_153;
  }

LABEL_143:
  status2 = status;
  if (status == SMMU_ERR_OK) {
    value56 = -1;
    while (1) {
      status2 = (uint32)SMMU_ConfigSMT (smmuDeviceID, 0, 1u, ++value56, 0); // bLow2HighIndex is unused
      if (status2) {
        break;
      }

      if (value56 > 2) {
        value57 = numNestedSIDs[smmuDeviceID];
        if ((value57 <= raw_low) && (value58 = numS2andBypassSIDs[smmuDeviceID], (flag2 = raw_low >= value58), value59 = raw_low - value58, flag2)) {
          if (value57 >= value59) {
            value57 = value59;
          }

          numNestedSIDs[smmuDeviceID] = value57;
          SMMUHAL_GetSecureCR0 (baseVirtAddr, &secureCR0);
          secureCR0.raw = secureCR0.raw & 0xFFDFF8C8 | 0x200626;
          status2       = (uint32)SMMUHAL_SetSecureCR0 (baseVirtAddr, secureCR0);
        } else {
          status2 = SMMU_ERR_OUT_OF_RANGE;
        }

        break;
      }
    }
  }

LABEL_153:
  SMMU_memory_barrier ();
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);
  return status2;
}
