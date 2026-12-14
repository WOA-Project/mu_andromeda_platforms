/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUTranslation.c (SC8180X hyp.elf, TZ.XF.5.7).

  Context bank translation setup, TLB maintenance callbacks run after stage 2
  page table updates, and the SMMU_Reconfigure service that hands a free
  stage 2 context bank (nested under a stage 1 bank) to a set of masters.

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
// SoC revision that needs the TLB invalidate software workaround.
//
#define SMMU_SW_WA_PLATFORM_ID    3
#define SMMU_SW_WA_CHIP_ID        0
#define SMMU_SW_WA_MAJOR_VERSION  1

//
// CBn_TCR2.PASIZE / CBn_TTBCR.PASIZE encodings.
//
#define SMMU_PASIZE_32BIT  0
#define SMMU_PASIZE_36BIT  1
#define SMMU_PASIZE_48BIT  5

//
// CBn_MAIR0/1 for stage 1 context banks.
//
#define SMMU_CB_MAIR0_VAL  0xBB440400u
#define SMMU_CB_MAIR1_VAL  0xEEDDFFAAu

//
// Values programmed into the CBn_* register fields.
//
#define SMMU_TCR2_SEP_UPSTREAM       7
#define SMMU_TTBCR_ORGN_WB_WA        3
#define SMMU_SCTLR_SHCFG_NSH         3
#define SMMU_SCTLR_S1_MEMATTR        5
#define SMMU_SCTLR_S2_MEMATTR        0xF
#define SMMU_SCTLR_NSCFG_SECURE      2
#define SMMU_SCTLR_NSCFG_NON_SECURE  3

//
// smmu_dev_cb_info[] list terminator and the "taken" marker of a cb_info.
//
#define SMMU_CB_IDX_INVALID  0x80
#define CB_NOT_AVAIL         0

//
// Bit 31 of a masked SID marks it as owned by the context bank holding it.
//
#define SMMU_SID_OWNED_MASK  0x7FFFFFFFu

//
// SMMU_Reconfigure return codes.
//
#define SMMU_RECONF_ERR_INTERNAL  1
#define SMMU_RECONF_ERR_FAILED    3

//
// Data
//

/* 0x858aad1c HYP_ZI */
SMMU_MMUContext_t  aSMMU_MMUContext[AC_VM_LAST];

/* 0x858b0e9c HYP_ZI */
uint32  g_SMMU_GPU_Power_Down;

//
// Code
//

/**
  Map a page table output address size in bits to its PASIZE encoding.

  Inlined into SMMU_ConfigCBTranslation in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32_t
convert_output_size (
  uint32_t  output_bit_size
  )
{
  uint32_t  pasize;

  switch (output_bit_size) {
    case 36:
      pasize = SMMU_PASIZE_36BIT;
      break;
    case 48:
      pasize = SMMU_PASIZE_48BIT;
      break;
    default:
      pasize = SMMU_PASIZE_32BIT;
      break;
  }

  return pasize;
}

/**
  Program the translation registers of a context bank: the TLB is flushed
  first if the SMMU is powered, then MAIR/TCR2 (stage 1 only), TTBCR, TTBR0
  (stage 2 only), FSR, ACTLR and finally SCTLR, which enables or disables
  translation.

  Original: 0x85728920
**/
SMMUResult_t
SMMU_ConfigCBTranslation (
  ACVirtualMachineId    vmid,
  SMMUDeviceId_t        smmuDeviceID,
  uint32                ctxBankNumber,
  boolean               enable,
  boolean               bClkPwrDomainOn,
  const LPAE_PT_attr_t  *pt_attr
  )
{
  uint32                    mairVal;
  uint64                    ttbr0Val;
  SMMUResult_t              rc;
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  SMMUAddr_t                baseVirtAddr;
  SMMU_HAL_CBn_TCR2_t       tcr2;
  SMMU_HAL_CBn_TTBCR_t      ttbcr;
  SMMU_HAL_CBn_FSR_t        fsr;
  SMMU_HAL_CBn_ACTLR_t      actlr;
  SMMU_HAL_CBn_SCTLR_t      sctlr;
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;

  pSMMUDeviceConfigEntry  = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[ctxBankNumber];
  baseVirtAddr            = pSMMUDeviceConfigEntry->baseVirtAddr;

  if (  (pSMMUCtxBankConfigEntry->eCBType != SMMU_CB_S2_CTX)
     && (pSMMUCtxBankConfigEntry->eCBType != SMMU_CB_S1_CTX_S2_BYPASS))
  {
    return SMMU_ERR_INVALID_PARAM;
  }

  if (bClkPwrDomainOn == TRUE) {
    if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S1_CTX_S2_BYPASS) {
      SMMUHAL_InvalidateCBTLBAll (baseVirtAddr, ctxBankNumber);
    } else {
      SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, vmid);
    }

    SMMU_memory_barrier ();
  }

  if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S1_CTX_S2_BYPASS) {
    mairVal = SMMU_CB_MAIR0_VAL;
    rc      = SMMUHAL_SetMAIR0 (baseVirtAddr, ctxBankNumber, mairVal);
    mairVal = SMMU_CB_MAIR1_VAL;
    rc     |= SMMUHAL_SetMAIR1 (baseVirtAddr, ctxBankNumber, mairVal);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }

    tcr2.raw = 0;
    rc       = SMMUHAL_GetTCR2 (baseVirtAddr, ctxBankNumber, &tcr2);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }

    tcr2.formatted.TBI0   = 0;
    tcr2.formatted.TBI1   = 0;
    tcr2.formatted.SEP    = SMMU_TCR2_SEP_UPSTREAM;
    tcr2.formatted.PASIZE = convert_output_size (pt_attr->output_bit_size);
    rc                    = SMMUHAL_SetTCR2 (baseVirtAddr, ctxBankNumber, tcr2);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }
  }

  ttbcr.raw = 0;
  rc        = SMMUHAL_GetTTBCR (baseVirtAddr, ctxBankNumber, &ttbcr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S1_CTX_S2_BYPASS) {
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.EPD1  = 1;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.EPD0  = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.IRGN0 = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.ORGN0 = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.SH0   = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.TG0   = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.T1SZ  = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.A1    = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s1.T0SZ  = 64 - pt_attr->input_bit_size;
  } else {
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.PASIZE = convert_output_size (pt_attr->output_bit_size);
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.TG0    = pt_attr->granule_size;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.ORGN0  = SMMU_TTBCR_ORGN_WB_WA;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.IRGN0  = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.SH0    = 0;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.SL0    = pt_attr->start_level;
    ttbcr.formatted.va64_type.va64_1.translation_stage.s2.T0SZ   = 64 - pt_attr->input_bit_size;
  }

  rc = SMMUHAL_SetTTBCR (baseVirtAddr, ctxBankNumber, ttbcr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S2_CTX) {
    ttbr0Val = PT_VA2PA ((uint64)pt_attr->pt_base);
    rc       = SMMUHAL_SetTTBR0 (baseVirtAddr, ctxBankNumber, ttbr0Val);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }
  }

  SMMU_memory_barrier ();

  fsr.raw = 0;
  rc      = SMMUHAL_SetFSRRestore (baseVirtAddr, ctxBankNumber, fsr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  actlr.raw = 0;
  rc        = SMMUHAL_GetACTLR (baseVirtAddr, ctxBankNumber, &actlr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  actlr.formatted.PRIVCFG = 0;
  actlr.formatted.BPRCOSH = 0;
  actlr.formatted.BPRCISH = 0;
  actlr.formatted.BPRCNSH = 0;
  rc                      = SMMUHAL_SetACTLR (baseVirtAddr, ctxBankNumber, actlr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  sctlr.raw = 0;
  rc        = SMMUHAL_GetSCTLR (baseVirtAddr, ctxBankNumber, &sctlr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  if (pSMMUCtxBankConfigEntry->eCBType == SMMU_CB_S1_CTX_S2_BYPASS) {
    if (enable) {
      sctlr.formatted.translation_stage.s1.M = 1;
    } else {
      sctlr.formatted.translation_stage.s1.M            = 0;
      sctlr.formatted.translation_stage.s1.RACFG        = 0;
      sctlr.formatted.translation_stage.s1.WACFG        = 0;
      sctlr.formatted.translation_stage.s1.TRANSIENTCFG = 0;
      sctlr.formatted.translation_stage.s1.MTCFG        = 0;
      sctlr.formatted.translation_stage.s1.SHCFG        = SMMU_SCTLR_SHCFG_NSH;
    }

    if (pSMMUCtxBankConfigEntry->secure) {
      sctlr.formatted.translation_stage.s1.NSCFG = SMMU_SCTLR_NSCFG_SECURE;
    } else {
      sctlr.formatted.translation_stage.s1.NSCFG = SMMU_SCTLR_NSCFG_NON_SECURE;
    }

    sctlr.formatted.translation_stage.s1.E       = 0;
    sctlr.formatted.translation_stage.s1.HUPCF   = 0;
    sctlr.formatted.translation_stage.s1.WXN     = 0;
    sctlr.formatted.translation_stage.s1.UWXN    = 0;
    sctlr.formatted.translation_stage.s1.ASIDPNE = 0;
    sctlr.formatted.translation_stage.s1.MEMATTR = SMMU_SCTLR_S1_MEMATTR;
    sctlr.formatted.translation_stage.s1.CFCFG   = 1;
    sctlr.formatted.translation_stage.s1.AFFD    = 0;
    sctlr.formatted.translation_stage.s1.CFRE    = 1;
    sctlr.formatted.translation_stage.s1.CFIE    = 1;
  } else {
    if (enable) {
      sctlr.formatted.translation_stage.s2.M = 1;
    } else {
      sctlr.formatted.translation_stage.s2.M     = 0;
      sctlr.formatted.translation_stage.s2.RACFG = 0;
      sctlr.formatted.translation_stage.s2.WACFG = 0;
      sctlr.formatted.translation_stage.s2.SHCFG = SMMU_SCTLR_SHCFG_NSH;
    }

    sctlr.formatted.translation_stage.s2.PTW     = 0;
    sctlr.formatted.translation_stage.s2.BSU     = 0;
    sctlr.formatted.translation_stage.s2.FB      = 0;
    sctlr.formatted.translation_stage.s2.MEMATTR = SMMU_SCTLR_S2_MEMATTR;

    if (vmid == AC_VM_VIDEO_FW) {
      sctlr.formatted.translation_stage.s2.HUPCF = 1;
      sctlr.formatted.translation_stage.s2.CFCFG = 0;
    } else {
      sctlr.formatted.translation_stage.s2.HUPCF = 0;
      sctlr.formatted.translation_stage.s2.CFCFG = 1;
    }

    sctlr.formatted.translation_stage.s2.E    = 0;
    sctlr.formatted.translation_stage.s2.AFFD = 0;
    sctlr.formatted.translation_stage.s2.CFRE = 1;
    sctlr.formatted.translation_stage.s2.CFIE = 1;
  }

  rc = SMMUHAL_SetSCTLR (baseVirtAddr, ctxBankNumber, sctlr);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  SMMU_memory_barrier ();

  return SMMU_ERR_OK;
}

/**
  TRUE on the SoC revision that needs the TLB invalidate software workaround
  (TCSR_SOC_HW_VERSION platform 3, chip 0, major 1).

  Inlined into SMMU_PostUpdateCallback and SMMU_PostUpdateCallbackEco in stock
  (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_APPLY_SW_WA (
  void
  )
{
  soc_hw_version_type  socHWInfo;

  socHWInfo.raw = HWIO_TCSR_SOC_HW_VERSION_IN;

  return (socHWInfo.formatted.uPlatformId == SMMU_SW_WA_PLATFORM_ID)
         && (socHWInfo.formatted.uChipId == SMMU_SW_WA_CHIP_ID)
         && (socHWInfo.formatted.uMajorVersion == SMMU_SW_WA_MAJOR_VERSION);
}

/**
  Invalidate the stage 2 TLB entries of an IPA in every context bank of a VM
  MMU context. Skipped entirely when DVM broadcast handles the invalidation.

  Original: 0x85728ccc
**/
void
SMMU_TLBInvalidateByAddrCallback (
  uint64_t  ipaAddr,
  void      *mmu_ctxt
  )
{
  boolean                  bClkPwrDomainOn;
  uint32                   cb;
  uint32                   devId;
  uint32                   i;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_MMUContext_t        *ctxt;

  ctxt            = (SMMU_MMUContext_t *)mmu_ctxt;
  bClkPwrDomainOn = FALSE;

  for (i = 0; i < ctxt->uNumCtxt; i++) {
    devId = ctxt->aCtxtList[i] >> 16;
    cb    = ctxt->aCtxtList[i] & 0xFFFF;

    if (hyp_enable_dvm) {
      continue;
    }

    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);

    if ((devId == SMMU_MMSS_OXILI) && g_SMMU_GPU_Power_Down) {
      continue;
    }

    if (SMMU_IsClockPowerDomainOn ((SMMUDeviceId_t)devId, &bClkPwrDomainOn) != SMMU_ERR_OK) {
      HYP_LOGN (HYP_LOG_FATAL, "SMMU_TLBInvalidateByAddrCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", devId);
    }

    //
    // As in stock, bClkPwrDomainOn is not reset between iterations.
    //
    if (!bClkPwrDomainOn) {
      continue;
    }

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBIPA, (SMMUDeviceId_t)devId, cb, 0);
    SMMUHAL_InvalidateCBTLBIPAS2 (pSMMUDeviceConfigEntry->baseVirtAddr, cb, ipaAddr);
    SMMU_memory_barrier ();
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_TLBIPA, (SMMUDeviceId_t)devId, cb, 0);

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }
  }
}

/**
  Flush the TLB of every SMMU a VM MMU context uses after its stage 2 page
  table changed: by VMID, or the whole non-secure non-hyp TLB on the SoC
  revision that needs the workaround. The VMID is the index of mmu_ctxt in
  aSMMU_MMUContext.

  Original: 0x85728e18
**/
void
SMMU_PostUpdateCallback (
  void  *mmu_ctxt
  )
{
  boolean                  bClkPwrDomainOn;
  uint32                   devId;
  uint32                   uVMID;
  uint32                   i;
  SMMUAddr_t               baseVirtAddr;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_MMUContext_t        *ctxt;

  ctxt            = (SMMU_MMUContext_t *)mmu_ctxt;
  bClkPwrDomainOn = FALSE;
  uVMID           = (uint32)(((uintptr_t)ctxt - (uintptr_t)aSMMU_MMUContext) / sizeof (SMMU_MMUContext_t));

  for (i = 0; i < ctxt->uNumCtxt; i++) {
    devId = ctxt->aCtxtList[i] >> 16;

    if ((devId == SMMU_MMSS_OXILI) && g_SMMU_GPU_Power_Down) {
      continue;
    }

    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);
    baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

    if (SMMU_IsClockPowerDomainOn ((SMMUDeviceId_t)devId, &bClkPwrDomainOn) != SMMU_ERR_OK) {
      HYP_LOGN (HYP_LOG_FATAL, "SMMU_PostUpdateCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", devId);
    }

    if (!bClkPwrDomainOn) {
      continue;
    }

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }

    if (SMMU_APPLY_SW_WA ()) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
      SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (baseVirtAddr);
      SMMU_memory_barrier ();
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
    } else {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBVMID, (SMMUDeviceId_t)devId, 0, uVMID);
      SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, uVMID);
      SMMU_memory_barrier ();
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_TLBVMID, (SMMUDeviceId_t)devId, 0, uVMID);
    }

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }
  }
}

/**
  SMMU_PostUpdateCallback for a VM given by id. Entries on the APPS TCU
  (device 0) are skipped as well.

  Original: 0x85728fc4
**/
void
SMMU_PostUpdateCallbackEco (
  ACVirtualMachineId  vmid
  )
{
  boolean                  bClkPwrDomainOn;
  uint32                   devId;
  uint32                   i;
  SMMUAddr_t               baseVirtAddr;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMU_MMUContext_t        *ctxt;

  ctxt            = &aSMMU_MMUContext[vmid];
  bClkPwrDomainOn = FALSE;

  for (i = 0; i < ctxt->uNumCtxt; i++) {
    devId = ctxt->aCtxtList[i] >> 16;

    if ((devId == SMMU_APPS_TCU) || ((devId == SMMU_MMSS_OXILI) && g_SMMU_GPU_Power_Down)) {
      continue;
    }

    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)devId);
    baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

    if (SMMU_IsClockPowerDomainOn ((SMMUDeviceId_t)devId, &bClkPwrDomainOn) != SMMU_ERR_OK) {
      HYP_LOGN (HYP_LOG_FATAL, "SMMU_PostUpdateCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", devId);
    }

    if (!bClkPwrDomainOn) {
      continue;
    }

    if (SMMU_enable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }

    if (SMMU_APPLY_SW_WA ()) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
      SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (baseVirtAddr);
      SMMU_memory_barrier ();
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, (SMMUDeviceId_t)devId, 0, 0);
    } else {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBVMID, (SMMUDeviceId_t)devId, 0, vmid);
      SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, vmid);
      SMMU_memory_barrier ();
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_TLBVMID, (SMMUDeviceId_t)devId, 0, vmid);
    }

    if (SMMU_disable_clock ((SMMUDeviceId_t)devId) != SMMU_ERR_OK) {
      return;
    }
  }
}

/**
  Virtualization hack hook. As in stock, the body is compiled out.

  Original: 0x85729178
**/
void
SMMU_hackVirtualizationImpl (
  void
  )
{
}

/**
  Look up the stream ID info of a master in smmu_master_sid_info[], which is
  terminated by SMMU_MASTER_INVALID.

  Also inlined into SMMU_Reconfigure in stock.

  Original: 0x8572917c
**/
__attribute__ ((always_inline)) smmu_master_sid_info_t *
smmu_get_master_sid_info (
  master_id_t  masterId
  )
{
  uint32_t                i;
  smmu_master_sid_info_t  *p_sid_info;

  for (i = 0; ; i++) {
    p_sid_info = &smmu_master_sid_info[i];
    if (p_sid_info->masterId == masterId) {
      return p_sid_info;
    }

    if (p_sid_info->masterId == SMMU_MASTER_INVALID) {
      break;
    }
  }

  return NULL;
}

/**
  Claim the first available context bank of a device from smmu_dev_cb_info[].

  Inlined into SMMU_Reconfigure in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) smmu_cb_info_t *
find_available_cb (
  SMMUDeviceId_t  devid
  )
{
  uint32_t            i;
  uint32_t            cb_idx;
  smmu_cb_info_t      *p_entry_tmp;
  smmu_dev_cb_info_t  *p_dev_list;
  smmu_cb_info_t      *p_entry;

  p_dev_list = &smmu_dev_cb_info[devid];
  p_entry    = NULL;

  for (i = 0; (cb_idx = p_dev_list->cb_info[i].cb_idx) != SMMU_CB_IDX_INVALID; i++) {
    p_entry_tmp = &p_dev_list->cb_info[i];
    if (p_entry_tmp->available == CB_AVAIL) {
      p_entry_tmp->available = CB_NOT_AVAIL;
      p_entry                = p_entry_tmp;
      break;
    }
  }

  return p_entry;
}

/**
  Set up the new stage 2 context bank and a free stage 1 bank nested on it,
  then move the stream IDs of every master from the bank that owns them to
  the new stage 1 bank (the old bank's copy loses its owned bit).

  Inlined into SMMU_Reconfigure in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
smmu_update_stream_ids (
  SMMUDeviceId_t            smmuDeviceID,
  master_id_t               *masterId,
  uint32_t                  num_master_ids,
  smmu_cb_info_t            *p_cb_info,
  SMMUCtxBankConfigEntry_t  *p_new_s2_entry,
  const smmu_cfg_t          *cfg
  )
{
  SMMUCtxBankConfigEntry_t  *p_s1_entry;
  uint32_t                  i;
  uint32_t                  sid_idx;
  boolean                   found;
  master_id_t               master;
  smmu_master_sid_info_t    *p_sid_info;
  SMMUCtxBankConfigEntry_t  *p_old_cb_entry;

  p_s1_entry = SMMU_findUnusedS1CBConfigEntry (smmuDeviceID);
  if (p_s1_entry == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: No available S1 CB.");
    return FALSE;
  }

  p_new_s2_entry->clientVMID   = cfg->vmid;
  p_new_s2_entry->uIPABitWidth = cfg->pa_size;

  p_s1_entry->clientVMID       = cfg->vmid;
  p_s1_entry->Valid            = TRUE;
  p_s1_entry->eCBType          = SMMU_CB_S1_CTX_S2_NESTED;
  p_s1_entry->uS2NestedCBIndex = p_cb_info->cb_idx;
  p_s1_entry->uIPABitWidth     = cfg->pa_size;

  for (i = 0; i < num_master_ids; i++) {
    found  = FALSE;
    master = masterId[i];

    //
    // As in stock, SDM1000 does not check for an unknown master (NULL
    // dereference).
    //
    p_sid_info = smmu_get_master_sid_info (master);
 #if QHYP_SDM855
    if (p_sid_info == NULL) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: Could not find Sid information.");
      return FALSE;
    }

 #endif
    p_old_cb_entry = SMMU_GetCBConfigEntry (p_sid_info->devid, p_sid_info->current_owner_cb_idx);
    if (p_old_cb_entry == NULL) {
 #if QHYP_SDM855
      HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: Could not find CB.");
 #else
      hyp_log (HYP_LOG_ERROR, "SMMU reconf. failed: Could not find CB.");
 #endif
      return FALSE;
    }

    for (sid_idx = 0; sid_idx < p_old_cb_entry->uNumCfgSIDs; sid_idx++) {
      if (p_old_cb_entry->uMaskedSIDs[sid_idx] == p_sid_info->uMaskedSID) {
        p_old_cb_entry->uMaskedSIDs[sid_idx]              &= SMMU_SID_OWNED_MASK;
        p_s1_entry->uMaskedSIDs[p_s1_entry->uNumCfgSIDs++] = p_sid_info->uMaskedSID;
        found                                              = TRUE;
        break;
      }
    }

    if (!found) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: SID not found: 0x%x", p_sid_info->uMaskedSID);
      return FALSE;
    }
  }

  return TRUE;
}

/**
  Initialize a context bank and program its translation, with the SMMU
  clocked and the HWIO mutex held.

  Inlined into SMMU_Reconfigure in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_CBReconfigure (
  SMMUDeviceId_t            smmuDeviceID,
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry,
  uint32_t                  cb_idx,
  const LPAE_PT_attr_t      *pt_attr
  )
{
  boolean       bClkPwrDomainOn;
  SMMUResult_t  rc;
  SMMUResult_t  rc2;

  bClkPwrDomainOn = FALSE;

  rc = SMMU_enable_clock (smmuDeviceID);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);
  SMMU_memory_barrier ();
  rc = SMMU_ContextBankInit (smmuDeviceID, pSMMUCtxBankConfigEntry, TRUE, cb_idx);
  SMMU_memory_barrier ();

  //
  // As in stock, the mutex and the clock are left held on this error path.
  //
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  rc = SMMU_IsClockPowerDomainOn (smmuDeviceID, &bClkPwrDomainOn);
  if (rc != SMMU_ERR_OK) {
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);
    SMMU_disable_clock (smmuDeviceID);

    return rc;
  }

  rc = SMMU_ConfigCBTranslation (AC_VM_HLOS, smmuDeviceID, cb_idx, TRUE, bClkPwrDomainOn, pt_attr);
  SMMU_memory_barrier ();
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceID, 0, 0);

  rc2 = SMMU_disable_clock (smmuDeviceID);
  if ((rc == SMMU_ERR_OK) && (rc2 != SMMU_ERR_OK)) {
    return rc2;
  }

  return rc;
}

/**
  Give the masters a fresh stage 2 context bank of devid, described by cfg,
  with a stage 1 bank nested on it. The bank index is returned in
  ctxBankNumber.

  Original: 0x857291ac
**/
uint32_t
SMMU_Reconfigure (
  SMMUDeviceId_t    devid,
  master_id_t       *masterId,
  uint32_t          num_master_ids,
  uint32_t          *ctxBankNumber,
  const smmu_cfg_t  *cfg
  )
{
  SMMUCtxBankConfigEntry_t  *p_new_s2_cb_entry;
  SMMUResult_t              result;
  uint32_t                  ret;
  smmu_cb_info_t            *p_cb_info;
  boolean                   bret;

  p_cb_info = find_available_cb (devid);
  if (p_cb_info != NULL) {
    *ctxBankNumber = p_cb_info->cb_idx;
  }

  if ((p_cb_info == NULL) || (*ctxBankNumber == SMMU_CB_IDX_INVALID)) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: Oh, noes, CB resource exhaustion!");
    ret = SMMU_RECONF_ERR_FAILED;
    goto exit;
  }

  p_new_s2_cb_entry = SMMU_GetCBConfigEntry (devid, *ctxBankNumber);
  if (p_new_s2_cb_entry == NULL) {
    hyp_log (HYP_LOG_ERROR, "SMMU reconf. failed: Ooops, internal error.");
    ret = SMMU_RECONF_ERR_INTERNAL;
    goto exit;
  }

  bret = smmu_update_stream_ids (devid, masterId, num_master_ids, p_cb_info, p_new_s2_cb_entry, cfg);
  if (!bret) {
    ret = SMMU_RECONF_ERR_INTERNAL;
    goto exit;
  }

  {
    LPAE_PT_attr_t  pt_attr;

    pt_attr.pt_base         = (void *)PT_PA2VA (cfg->pt_base_addr);
    pt_attr.input_bit_size  = cfg->va_size;
    pt_attr.output_bit_size = cfg->pa_size;
    pt_attr.start_level     = cfg->start_level;
    pt_attr.granule_size    = cfg->granule_size;

    result = SMMU_CBReconfigure (devid, p_new_s2_cb_entry, *ctxBankNumber, &pt_attr);
  }

  if (result != SMMU_ERR_OK) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU reconf. failed: Error from SMMU driver: 0x%x", result);
    ret = SMMU_RECONF_ERR_FAILED;
    goto exit;
  }

  ret = 0;

exit:
  return ret;
}
