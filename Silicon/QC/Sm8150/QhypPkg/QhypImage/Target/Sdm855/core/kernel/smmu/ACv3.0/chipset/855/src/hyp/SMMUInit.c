/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/855/src/hyp/SMMUInit.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  SMMU initialization: context bank and stream match table setup, nested SIDs
  and per-device init.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0

//
// Per-VM context bank list size (SMMU_MMUContext_t.aCtxtList).
//
#define SMMU_MAX_CTXT_PER_VM  80u

//
// Entries of SMMUBPAttrCtrlConfigEntry_t.uMaskedSIDs and of
// SMMUDeviceConfigEntry_t.BPAttrCtrlConfigEntry.
//
#define SMMU_MAX_BP_SIDS        10u
#define SMMU_MAX_BP_ATTR_CTRLS  4

//
// Unused configuration slots and unused bypass entries.
//
#define SMMU_INVALID_CFG   0xFFFFFFFFu
#define SMMU_INVALID_VMID  ((ACVirtualMachineId)0xFFFFFFFF)

//
// SMMU_ConfigStreamToContext sidType of a bypass stream.
//
#define SMMU_SID_TYPE_BYPASS  0xFFFFFFFFu
#define SMMU_SID_TYPE_CTX     0u

//
// S2CRn.TYPE / CBARn.TYPE values.
//
#define SMMU_S2CR_TYPE_FAULT  2u
#define SMMU_S2CR_CBNDX_NONE  0xFFu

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

/* 0x85778288 HYP_RW */
uint32  numNestedSIDs[2];

/* 0x85778290 HYP_RW */
uint32  numS2andBypassSIDs[2];

/* 0x858b24f8 HYP_ZI */
static boolean  bHavePropHandle;

/* 0x858b2500 HYP_ZI */
static DevCfgMemAddr  ghPropSMMU[2];

//
// Code
//

/**
  Number of nested stream IDs found on an SMMU at init.

  Original: 0x8572d5dc
**/
uint32
get_nested_sids (
  SMMUDeviceId_t  dev
  )
{
  return numNestedSIDs[dev];
}

/**
  Find a free stream match register, searching from the highest index down.
  With extended stream IDs the valid bit is S2CRn.EXIDVALID, otherwise
  SMRn.VALID. *availSMREntry is only written when one is found.

  Inlined into SMMU_ConfigSMT in stock (no symbol).

  @retval SMMU_ERR_OUT_OF_RANGE  No free entry.
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_SearchFreeSMREntry_HiLo (
  SMMUAddr_t  baseVirtAddr,
  uint32      maxSMREntries,
  uint32      useEXID,
  int32       *availSMREntry
  )
{
  int32             i;
  SMMU_HAL_SMRn_t   smrVal;
  SMMU_HAL_S2CRn_t  s2crVal;

  smrVal.raw  = 0;
  s2crVal.raw = 0;

  for (i = (int32)maxSMREntries - 1; i >= 0; i--) {
    if (useEXID) {
      SMMUHAL_GetS2CRn (baseVirtAddr, i, &s2crVal);

      if (!s2crVal.formatted.EXIDVALID) {
        *availSMREntry = i;
        break;
      }
    } else {
      SMMUHAL_GetSMRn (baseVirtAddr, i, &smrVal);

      if (!smrVal.formatted.smr_type.type_exid0.VALID) {
        *availSMREntry = i;
        break;
      }
    }
  }

  return (i < 0) ? SMMU_ERR_OUT_OF_RANGE : SMMU_ERR_OK;
}

/**
  Find a free stream match register. As in stock, only the high-to-low
  search exists: every caller passes bLow2HighIndex = FALSE.

  Inlined into SMMU_ConfigSMT in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_SearchFreeSMREntry (
  SMMUAddr_t  baseVirtAddr,
  uint32      maxSMREntries,
  uint32      useEXID,
  boolean     bLow2HighIndex,
  int32       *availSMREntry
  )
{
  return SMMU_SearchFreeSMREntry_HiLo (baseVirtAddr, maxSMREntries, useEXID, availSMREntry);
}

/**
  Register a context bank with its VM's MMU context, registering that
  context with LPAE on first use.

  @retval SMMU_ERR_OUT_OF_RANGE         Bad VM or context list full.
  @retval SMMU_ERR_REGISTER_MMU_FAILED  LPAE_RegisterMMU failed.

  Original: 0x8572d5ec
**/
SMMUResult_t
SMMU_ConstructMMUContext (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          cb
  )
{
  SMMUResult_t              rc;
  int                       mmu_rc;
  uint32                    i;
  uint32                    uVMID;
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  LPAE_MMU_attr_t           mmu_attr = { 0 };
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;

  pSMMUDeviceConfigEntry  = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cb];
  uVMID                   = pSMMUCtxBankConfigEntry->clientVMID;

  if (uVMID >= AC_VM_LAST) {
    return SMMU_ERR_OUT_OF_RANGE;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_CTXT, SMMU_APPS_TCU, 0, uVMID);

  i = aSMMU_MMUContext[uVMID].uNumCtxt;
  if (i >= SMMU_MAX_CTXT_PER_VM) {
    rc = SMMU_ERR_OUT_OF_RANGE;
  } else {
    aSMMU_MMUContext[uVMID].aCtxtList[i] = (smmuDeviceID << 16) | cb;
    aSMMU_MMUContext[uVMID].uNumCtxt     = i + 1;

    if (aSMMU_MMUContext[uVMID].bInit) {
      rc = SMMU_ERR_OK;
    } else {
      mmu_attr.mmu_ctxt    = &aSMMU_MMUContext[uVMID];
      mmu_attr.tlb_inval   = NULL;
      mmu_attr.pre_update  = NULL;
      mmu_attr.post_update = SMMU_PostUpdateCallback;
      mmu_attr.uncached    = 1;

      mmu_rc = LPAE_RegisterMMU ((ACVirtualMachineId)uVMID, &mmu_attr);
      if (mmu_rc != E_SUCCESS) {
        rc = SMMU_ERR_REGISTER_MMU_FAILED;
      } else {
        rc                            = SMMU_ERR_OK;
        aSMMU_MMUContext[uVMID].bInit = TRUE;
      }
    }
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_CTXT, SMMU_APPS_TCU, 0, uVMID);

  return rc;
}

/**
  Initialize a non-secure context bank (translation off, faults reported,
  AArch64, owning VMID, type and interrupt), then map its stream IDs to it.

  Original: 0x8572d724
**/
SMMUResult_t
SMMU_ContextBankInit (
  SMMUDeviceId_t            smmuDeviceID,
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry,
  int                       streamMatching,
  uint32                    ctxBankNumber
  )
{
  boolean                  bLow2HighIndex;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  SMMU_HAL_CBn_SCTLR_t     sctlr;
  SMMU_HAL_CBn_ACTLR_t     actlr;
  SMMU_HAL_CBA2Rn_t        cba2r;
  SMMU_HAL_CBARn_t         cbar;

  bLow2HighIndex = FALSE;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  SMMU_memory_barrier ();

  SMMUHAL_SetTTBR0 (baseVirtAddr, ctxBankNumber, 0);

  sctlr.raw = 0;
  SMMUHAL_GetSCTLR (baseVirtAddr, ctxBankNumber, &sctlr);
  sctlr.formatted.translation_stage.s2.M       = 1;
  sctlr.formatted.translation_stage.s2.CFIE    = 1;
  sctlr.formatted.translation_stage.s2.CFCFG   = 1;
  sctlr.formatted.translation_stage.s2.MEMATTR = 0xF;
  SMMUHAL_SetSCTLR (baseVirtAddr, ctxBankNumber, sctlr);

  actlr.raw = 0;
  SMMUHAL_GetACTLR (baseVirtAddr, ctxBankNumber, &actlr);
  actlr.formatted.BPRCOSH = 0;
  actlr.formatted.BPRCISH = 0;
  actlr.formatted.BPRCNSH = 0;
  SMMUHAL_SetACTLR (baseVirtAddr, ctxBankNumber, actlr);

  SMMU_memory_barrier ();

  cba2r.raw = 0;
  SMMUHAL_GetCBA2Rn (baseVirtAddr, ctxBankNumber, &cba2r);
  cba2r.formatted.VA64 = 1;
  cba2r.formatted.MONC = 0;
  SMMUHAL_SetCBA2Rn (baseVirtAddr, ctxBankNumber, cba2r);

  cbar.raw = 0;
  SMMUHAL_GetCBARn (baseVirtAddr, ctxBankNumber, &cbar);
  cbar.formatted.cbar_type.type_s2.TYPE    = pSMMUCtxBankConfigEntry->eCBType;
  cbar.formatted.cbar_type.type_s2.VMID    = pSMMUCtxBankConfigEntry->clientVMID;
  cbar.formatted.cbar_type.type_s2.IRPTNDX = pSMMUCtxBankConfigEntry->interruptIndex;
  SMMUHAL_SetCBARn (baseVirtAddr, ctxBankNumber, cbar);

  return SMMU_ConfigSMT (smmuDeviceID, ctxBankNumber, FALSE, 0, bLow2HighIndex);
}

/**
  Program stream match entries, downwards from the highest free one: either
  the stream IDs of a context bank, or (bBypassAttrCtrl) the bypass stream
  IDs of a bypass attribute control entry.

  @retval SMMU_ERR_OUT_OF_RANGE  Out of stream match entries.

  Original: 0x8572d898
**/
static SMMUResult_t
SMMU_ConfigSMT (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          ctxBankNumber,
  boolean         bBypassAttrCtrl,
  uint32          uBypassAttrCtrlNumber,
  boolean         bLow2HighIndex
  )
{
  SMMUResult_t                 rc;
  SMMUDeviceConfigEntry_t      *pSMMUDeviceConfigEntry;
  uint32                       i;
  uint32                       uMaxEntries;
  int32                        uAvailSMTEntry;
  uint32                       uNumCfgSIDs;
  SMMU_HAL_SMRn_t              smrVal;
  SMMUBPAttrCtrlConfigEntry_t  *pSMMUBPAttrCtrlConfigEntry;
  SMMUAddr_t                   baseVirtAddr;
  SMMU_HAL_CR0_t               cr0Val;
  SMMU_HAL_Secure_IDR0_t       idr0Val;
  SMMUCtxBankConfigEntry_t     *pSMMUCtxBankConfigEntry;

  uAvailSMTEntry             = 0;
  pSMMUBPAttrCtrlConfigEntry = NULL;
  idr0Val.raw                = 0;
  cr0Val.raw                 = 0;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);

  if (bBypassAttrCtrl) {
    pSMMUBPAttrCtrlConfigEntry = &pSMMUDeviceConfigEntry->BPAttrCtrlConfigEntry[uBypassAttrCtrlNumber];
    if (  (pSMMUBPAttrCtrlConfigEntry->clientVMID == SMMU_INVALID_VMID)
       || (pSMMUBPAttrCtrlConfigEntry->clientVMID == AC_VM_TZ))
    {
      return SMMU_ERR_OK;
    }
  }

  baseVirtAddr = pSMMUDeviceConfigEntry->baseVirtAddr;

  SMMUHAL_GetSecureCR0 (baseVirtAddr, &cr0Val);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &idr0Val);
  uMaxEntries = idr0Val.formatted.NUMSMRG;

  if (idr0Val.formatted.SMS) {
    rc = SMMU_SearchFreeSMREntry (baseVirtAddr, uMaxEntries, cr0Val.formatted.EXIDENABLE, bLow2HighIndex, &uAvailSMTEntry);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }
  }

  if (bBypassAttrCtrl) {
    for (i = 0; i < SMMU_MAX_BP_SIDS; i++) {
      if (pSMMUBPAttrCtrlConfigEntry->uMaskedSIDs[i] == SMMU_INVALID_CFG) {
        break;
      }

      if (uAvailSMTEntry < 0) {
        return SMMU_ERR_OUT_OF_RANGE;
      }

      SMMU_ConfigStreamToContext (
        smmuDeviceID,
        uAvailSMTEntry,
        pSMMUBPAttrCtrlConfigEntry->clientVMID,
        SMMU_SID_TYPE_BYPASS,
        cr0Val.formatted.EXIDENABLE
        );

      smrVal.raw = pSMMUBPAttrCtrlConfigEntry->uMaskedSIDs[i];
      SMMUHAL_SetSMRn_raw (baseVirtAddr, uAvailSMTEntry, smrVal);

      numS2andBypassSIDs[smmuDeviceID]++;

      uAvailSMTEntry--;
    }
  } else {
    pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[ctxBankNumber];
    uNumCfgSIDs             = pSMMUCtxBankConfigEntry->uNumCfgSIDs;

    for (i = 0; i < uNumCfgSIDs; i++) {
      if ((uAvailSMTEntry < 0) || ((uint32)uAvailSMTEntry >= uMaxEntries)) {
        return SMMU_ERR_OUT_OF_RANGE;
      }

      SMMU_ConfigStreamToContext (
        smmuDeviceID,
        uAvailSMTEntry,
        ctxBankNumber,
        SMMU_SID_TYPE_CTX,
        cr0Val.formatted.EXIDENABLE
        );

      smrVal.raw = pSMMUCtxBankConfigEntry->uMaskedSIDs[i];
      SMMUHAL_SetSMRn_raw (baseVirtAddr, uAvailSMTEntry, smrVal);

      uAvailSMTEntry--;
    }
  }

  SMMU_memory_barrier ();

  return SMMU_ERR_OK;
}

/**
  Program the QSMMUv2 implementation defined registers from the device's
  "/dev/smmu_V1" devcfg entry. Values of 0xFFFFFFFF are left alone.

  Inlined into SMMU_InitDevice in stock (no symbol).

  @retval SMMU_ERR_GET_DAL_PROP_HANDLE_FAILED      No devcfg handle.
  @retval SMMU_ERR_UNSUPPORTED_INSTANCE_FOR_TARGET No entry for the SMMU.
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_ConfigImplDef1 (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  SMMUResult_t               rc;
  SMMUAddr_t                 baseAddr;
  uint32                     i;
  uint32                     uMaxNumFlows;
  DALSYSPropertyVar          PropVarSMMU;
  SMMUImplDef1ConfigEntry_t  *psImplDef1;
  SMMU_HAL_MICRO_MMU_CTRL_t  uMMUCtrl;
  char                       *pDevIDStr;

  rc           = SMMU_ERR_OK;
  uMMUCtrl.raw = 0;
  pDevIDStr    = "/dev/smmu_V1";

  if (!bHavePropHandle) {
    if (DALSYS_GetDALPropertyHandleStr (pDevIDStr, ghPropSMMU) != DAL_SUCCESS) {
      return SMMU_ERR_GET_DAL_PROP_HANDLE_FAILED;
    }

    bHavePropHandle = TRUE;
  }

  if (  (DALSYS_GetPropertyValue (ghPropSMMU, NULL, smmuDeviceID, &PropVarSMMU) != DAL_SUCCESS)
     || (PropVarSMMU.dwLen == 0))
  {
    return SMMU_ERR_UNSUPPORTED_INSTANCE_FOR_TARGET;
  }

  psImplDef1   = (SMMUImplDef1ConfigEntry_t *)PropVarSMMU.Val.pStruct;
  baseAddr     = psImplDef1->uBaseVirtAddr;
  uMaxNumFlows = psImplDef1->uNumFlows - 1;

  //
  // Program the micro MMU control and wait for it to go idle.
  //
  uMMUCtrl.raw = psImplDef1->uMicroMMUCtrl;
  SMMUHAL_SetMicroMMUCtrl (baseAddr, uMMUCtrl);

  do {
    SMMUHAL_GetMicroMMUCtrl (baseAddr, &uMMUCtrl);
  } while (!uMMUCtrl.formatted.IDLE);

  SMMUHAL_SetHTWAReqCtlr (baseAddr, psImplDef1->uHTWAReqCtrl);
  SMMUHAL_SetHUMCfg (baseAddr, psImplDef1->uHUMCfg);
  SMMUHAL_SetFilterCfg (baseAddr, psImplDef1->uFilterCfg);

  if (psImplDef1->uTLBIFilterCfg != SMMU_INVALID_CFG) {
    SMMUHAL_SetTLBIFilterCfg (baseAddr, psImplDef1->uTLBIFilterCfg);
  }

  //
  // TC1 lower pointers: flow 0, then flows 1..uNumFlows-1 up to the first
  // unused slot.
  //
  if (psImplDef1->uTC1SPTLBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1SPTLBLowerPtrs_0 (baseAddr, psImplDef1->uTC1SPTLBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1SPTLBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1SPTLBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1SPTLBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1BPTLBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1BPTLBLowerPtrs_0 (baseAddr, psImplDef1->uTC1BPTLBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1BPTLBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1BPTLBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1BPTLBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1BTLBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1BTLBLowerPtrs_0 (baseAddr, psImplDef1->uTC1BTLBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1BTLBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1BTLBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1BTLBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1L0BFBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1L0BFBLowerPtrs_0 (baseAddr, psImplDef1->uTC1L0BFBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1L0BFBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1L0BFBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1L0BFBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1GBBFBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1GBBFBLowerPtrs_0 (baseAddr, psImplDef1->uTC1GBBFBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1GBBFBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1GBBFBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1GBBFBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1MBBFBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1MBBFBLowerPtrs_0 (baseAddr, psImplDef1->uTC1MBBFBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1MBBFBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1MBBFBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1MBBFBLowerPtrsn[i]);
  }

  if (psImplDef1->uTC1KBBFBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1KBBFBLowerPtrs_0 (baseAddr, psImplDef1->uTC1KBBFBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC1KBBFBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC1KBBFBLowerPtrsn (baseAddr, i, psImplDef1->uaTC1KBBFBLowerPtrsn[i]);
  }

  //
  // TC1 SRAM base addresses and widths.
  //
  if (psImplDef1->uTC1SPTLBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1SPTLBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1SPTLBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1BPTLBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1BPTLBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1BPTLBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1BTLBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1BTLBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1BTLBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1GBBFBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1GBBFBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1GBBFBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1MBBFBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1MBBFBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1MBBFBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1KBBFBSRAMBaseAddr0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1KBBFBSRAMBaseAddr0 (baseAddr, psImplDef1->uTC1KBBFBSRAMBaseAddr0);
  }

  if (psImplDef1->uTC1BTLBWidth0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1BTLBWidth0 (baseAddr, psImplDef1->uTC1BTLBWidth0);
  }

  if (psImplDef1->uTC1MBBFBWidth0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1MBBFBWidth0 (baseAddr, psImplDef1->uTC1MBBFBWidth0);
  }

  if (psImplDef1->uTC1KBBFBWidth0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC1KBBFBWidth0 (baseAddr, psImplDef1->uTC1KBBFBWidth0);
  }

  //
  // TC2 lower pointers.
  //
  if (psImplDef1->uTC2GBBFBLowerPtrs_0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetTC2GBBFBLowerPtrs_0 (baseAddr, psImplDef1->uTC2GBBFBLowerPtrs_0);
  }

  for (i = 0; i < uMaxNumFlows; i++) {
    if (psImplDef1->uaTC2GBBFBLowerPtrsn[i] == SMMU_INVALID_CFG) {
      break;
    }

    SMMUHAL_SetTC2GBBFBLowerPtrsn (baseAddr, i, psImplDef1->uaTC2GBBFBLowerPtrsn[i]);
  }

  //
  // Variable length tables: every used slot is written (no early stop).
  //
  for (i = 0; i < psImplDef1->uNumSS2TBn; i++) {
    if (psImplDef1->uaSS2TBn[i] != SMMU_INVALID_CFG) {
      SMMUHAL_SetSS2TBn (baseAddr, i, psImplDef1->uaSS2TBn[i]);
    }
  }

  for (i = 0; i < psImplDef1->uNumNestedPrefetchEnables; i++) {
    if (psImplDef1->uNestedPrefetchEnablen[i] != 0) {
      SMMUHAL_SetNestedPrefetchEnablen (baseAddr, i, psImplDef1->uNestedPrefetchEnablen[i]);
    }
  }

  if (psImplDef1->uNestedPrefetchCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetNestedPrefetchCtrl (baseAddr, psImplDef1->uNestedPrefetchCtrl);
  }

  if (psImplDef1->uSlotManagerDemandReqCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetSlotManagerDemandReqCtrl (baseAddr, psImplDef1->uSlotManagerDemandReqCtrl);
  }

  if (psImplDef1->uSlotManagerNestedReqCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetSlotManagerNestedReqCtrl (baseAddr, psImplDef1->uSlotManagerNestedReqCtrl);
  }

  if (psImplDef1->uRegSMMUClkCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUClkCtrl (baseAddr, psImplDef1->uRegSMMUClkCtrl);
  }

  if (psImplDef1->uTLBISCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetTLBISCtrl (baseAddr, psImplDef1->uTLBISCtrl);
  }

  //
  // QoS.
  //
  if (psImplDef1->uQOSARBCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUQOSARBCtrl (baseAddr, psImplDef1->uQOSARBCtrl);
  }

  if (psImplDef1->uQOSARBFBCtrl != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUQOSARBFPCtrl (baseAddr, psImplDef1->uQOSARBFBCtrl);
  }

  if (psImplDef1->uQOSTransSchedulerReservation != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUQOSTransSchedulerReservation (baseAddr, psImplDef1->uQOSTransSchedulerReservation);
  }

  if (psImplDef1->uQOSMSDemandHTWReservation != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUQOSMSDemandHTWReservation (baseAddr, psImplDef1->uQOSMSDemandHTWReservation);
  }

  if (psImplDef1->uQOSMSPrefetchHTWReservation != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUQOSMSPrefetchHTWReservation (baseAddr, psImplDef1->uQOSMSPrefetchHTWReservation);
  }

  for (i = 0; i < psImplDef1->uNumOTReservations; i++) {
    if (psImplDef1->uOTReservationn[i] != SMMU_INVALID_CFG) {
      SMMUHAL_SetRegSMMUOTReservationn (baseAddr, i, psImplDef1->uOTReservationn[i]);
    }
  }

  //
  // Priority levels.
  //
  if (psImplDef1->uPLVLCtrl0 != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUPLVLCtrl0 (baseAddr, psImplDef1->uPLVLCtrl0);
  }

  if (psImplDef1->uPLVLCtrl1 != SMMU_INVALID_CFG) {
    SMMUHAL_SetRegSMMUuPLVLCtrl1 (baseAddr, psImplDef1->uPLVLCtrl1);
  }

  for (i = 0; i < psImplDef1->uNumHTWCtrls; i++) {
    if (psImplDef1->PLVLHTWCtrln[i] != SMMU_INVALID_CFG) {
      SMMUHAL_SetRegSMMUPLVLHTWCtrln (baseAddr, i, psImplDef1->PLVLHTWCtrln[i]);
    }
  }

  return rc;
}

/**
  Bring an SMMU to its hypervisor configuration: reset every context bank
  and stream mapping to fault, program the implementation defined registers
  (QSMMUv2), initialize the non-secure stage 2 context banks and their
  streams, map the bypass streams, then enable global fault reporting.

  As in stock, with no context bank to set up the result of the earlier
  register writes decides whether the bypass streams get mapped.

  Original: 0x8572dae8
**/
SMMUResult_t
SMMU_InitDevice (
  SMMUDeviceId_t  smmuDeviceID,
  boolean         bClkPwrDomainOn
  )
{
  SMMUAddr_t               baseVirtAddr;
  SMMUResult_t             rc;
  SMMU_HAL_SMRn_t          smrVal;
  SMMU_HAL_CBARn_t         cbarVal;
  int32                    j;
  int32                    i;
  int                      streamMatching;
  int                      maxSMREntries;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_HAL_Secure_IDR0_t   idr0Val;
  SMMU_HAL_Secure_IDR1_t   idr1Val;
  SMMU_HAL_ACR_t           acrVal;
  SMMU_HAL_CR2_t           cr2Val;
  SMMU_HAL_GFSR_t          fsr;
  SMMU_HAL_S2CRn_t         s2crVal;
  SMMU_HAL_AS2CRn_t        as2crVal;
  SMMU_HAL_CR0_t           cr0Val;

  idr0Val.raw  = 0;
  idr1Val.raw  = 0;
  cr0Val.raw   = 0;
  acrVal.raw   = 0;
  cr2Val.raw   = 0;
  fsr.raw      = 0;
  smrVal.raw   = 0;
  s2crVal.raw  = 0;
  as2crVal.raw = 0;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);

  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &idr0Val);
  maxSMREntries  = idr0Val.formatted.NUMSMRG;
  streamMatching = idr0Val.formatted.SMS;  // Unused by SMMU_ContextBankInit

  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);

  SMMUHAL_GetSecureACR (baseVirtAddr, &acrVal);
  acrVal.formatted.BPRCOSH = 0;
  acrVal.formatted.BPRCISH = 0;
  acrVal.formatted.BPRCNSH = 0;
  SMMUHAL_SetSecureACR (baseVirtAddr, acrVal);

  SMMUHAL_GetSecureCR2 (baseVirtAddr, &cr2Val);
  cr2Val.formatted.BPVMID = 0;
  SMMUHAL_SetSecureCR2 (baseVirtAddr, cr2Val);

  //
  // Clear any pending global fault.
  //
  rc = SMMUHAL_SetGFSRRestore (baseVirtAddr, fsr);

  //
  // Every context bank faults until it is set up.
  //
  for (i = 0; i < idr1Val.formatted.NUMCB; i++) {
    cbarVal.raw                              = 0;
    cbarVal.formatted.cbar_type.type_s1.TYPE = SMMU_CB_S1_CTX_S2_FAULT;
    SMMUHAL_SetCBARn (baseVirtAddr, i, cbarVal);
  }

  //
  // Every stream match entry is invalid and its stream faults.
  //
  for (j = 0; j < maxSMREntries; j++) {
    SMMUHAL_SetSMRn_raw (baseVirtAddr, j, smrVal);

    SMMUHAL_GetS2CRn (baseVirtAddr, j, &s2crVal);
    s2crVal.formatted.FIELD = SMMU_S2CR_CBNDX_NONE;
    s2crVal.formatted.TYPE  = SMMU_S2CR_TYPE_FAULT;
    SMMUHAL_SetS2CRn (baseVirtAddr, j, s2crVal);

    SMMUHAL_GetAS2CRn (baseVirtAddr, j, &as2crVal);
    as2crVal.formatted.BPRCOSH = 0;
    as2crVal.formatted.BPRCISH = 0;
    as2crVal.formatted.BPRCNSH = 0;
    rc                         = SMMUHAL_SetAS2CRn (baseVirtAddr, j, as2crVal);
  }

  if (pSMMUDeviceConfigEntry->smmuArch == SMMU_ARCH_QSMMUv2) {
    rc = SMMU_ConfigImplDef1 (smmuDeviceID);
    if (rc != SMMU_ERR_OK) {
      goto exit;
    }

    SMMU_memory_barrier ();
  }

  //
  // Context banks, from the highest down: count the nested streams, set up
  // the valid non-secure stage 2 banks.
  //
  for (i = idr1Val.formatted.NUMCB - 1; i >= 0; i--) {
    SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[i];

    if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S1_CTX_S2_NESTED) {
      numNestedSIDs[smmuDeviceID] += pSMMUCtxBankConfigEntry->uNumCfgSIDs;
    } else if (  pSMMUCtxBankConfigEntry->Valid
              && (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S2_CTX)
              && (pSMMUCtxBankConfigEntry->clientVMID != AC_VM_TZ))
    {
      rc = SMMU_ContextBankInit (smmuDeviceID, pSMMUCtxBankConfigEntry, streamMatching, i);
      if (rc != SMMU_ERR_OK) {
        goto exit;
      }

      numS2andBypassSIDs[smmuDeviceID] += pSMMUCtxBankConfigEntry->uNumCfgSIDs;

      rc = SMMU_ConstructMMUContext (smmuDeviceID, i);
      if (rc != SMMU_ERR_OK) {
        goto exit;
      }
    }
  }

  if (rc != SMMU_ERR_OK) {
    goto exit;
  }

  //
  // Bypass streams.
  //
  for (i = 0; i < SMMU_MAX_BP_ATTR_CTRLS; i++) {
    rc = SMMU_ConfigSMT (smmuDeviceID, 0, TRUE, i, FALSE);
    if (rc != SMMU_ERR_OK) {
      goto exit;
    }
  }

  //
  // The nested streams get whatever stream match entries are left.
  //
  if (  (numNestedSIDs[smmuDeviceID] > (uint32)maxSMREntries)
     || (numS2andBypassSIDs[smmuDeviceID] > (uint32)maxSMREntries))
  {
    rc = SMMU_ERR_OUT_OF_RANGE;
    goto exit;
  }

  numNestedSIDs[smmuDeviceID] = MIN (numNestedSIDs[smmuDeviceID], maxSMREntries - numS2andBypassSIDs[smmuDeviceID]);

  //
  // Enable the SMMU: global faults reported and interrupting, unmatched
  // streams fault, stream match conflicts fault.
  //
  SMMUHAL_GetSecureCR0 (baseVirtAddr, &cr0Val);
  cr0Val.formatted.CLIENTPD = 0;
  cr0Val.formatted.GFRE     = 1;
  cr0Val.formatted.GFIE     = 1;
  cr0Val.formatted.GCFGFRE  = 0;
  cr0Val.formatted.GCFGFIE  = 1;
  cr0Val.formatted.STALLD   = 0;
  cr0Val.formatted.GSE      = 1;
  cr0Val.formatted.USFCFG   = 1;
  cr0Val.formatted.SMCFCFG  = 1;
  rc                        = SMMUHAL_SetSecureCR0 (baseVirtAddr, cr0Val);

exit:
  SMMU_memory_barrier ();
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);

  return rc;
}
