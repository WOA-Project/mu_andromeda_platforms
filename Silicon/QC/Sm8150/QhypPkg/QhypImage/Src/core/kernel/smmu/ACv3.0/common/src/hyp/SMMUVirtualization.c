/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUVirtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMMU register virtualization: HLOS accesses to the SMMU global register
  space trap to EL2 and are emulated here, so that HLOS cannot take over
  stage 2 context banks or streams owned by other VMs.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Register offset within an SMMU instance, its 4 KB page, and the instance
// base.
//
#define SMMU_HYP_REG_OFFSET_MASK  0xFFFF
#define SMMU_HYP_REG_PAGE_MASK    0xF000
#define SMMU_HYP_REG_MASTER_MASK  0xFFFF0000

//
// Register space layout: GS0 [0x0000, 0x1000), GS1 [0x1000, 0x2000), the
// global range ends at 0x5000, implementation defined space 1 is the page
// at 0x6000.
//
#define SMMU_HYP_GS1_OFFSET        0x1000
#define SMMU_HYP_GS1_END           0x2000
#define SMMU_HYP_GLB_RANGE_END     0x5000
#define SMMU_HYP_IMPL_DEF1_OFFSET  0x6000
#define SMMU_HYP_IMPL_DEF1_END     0x7000

//
// Registers handled by the emulation.
//
#define SMMU_HYP_CR0_OFFSET             0x0
#define SMMU_HYP_IDR0_OFFSET            0x20
#define SMMU_HYP_IDR1_OFFSET            0x24
#define SMMU_HYP_SMR_OFFSET             0x800    // SMRn
#define SMMU_HYP_S2CR_OFFSET            0xC00    // S2CRn
#define SMMU_HYP_CBAR_OFFSET            0x1000   // CBARn
#define SMMU_HYP_CBAR_LAST              0x11FC
#define SMMU_HYP_CBFRSYNRA_OFFSET       0x1400   // CBFRSYNRAn
#define SMMU_HYP_CBFRSYNRA_LAST         0x15FC
#define SMMU_HYP_MICRO_MMU_CTRL_OFFSET  0x6000

//
// Last SMRn and S2CRn: 128 of each on SDM855 (TZ.XF.5.2-577283), 256 SMRn and
// 244 S2CRn on SDM1000.
//
#if QHYP_SDM855
#define SMMU_HYP_SMR_LAST   0x9FC
#define SMMU_HYP_S2CR_LAST  0xDFC
#else
#define SMMU_HYP_SMR_LAST   0xBFC
#define SMMU_HYP_S2CR_LAST  0xFCC
#endif

//
// CR0 bits kept from the hardware on HLOS writes: CLIENTPD, EXIDENABLE,
// USFCFG and SMCFCFG.
//
#define SMMU_HYP_CR0_HYP_MASK  0x00200409

//
// CBFRSYNRAn stream ID field (all HLOS sees under the SoC workaround).
//
#define SMMU_HYP_CBFRSYNRA_SID_MASK  0xFFFF

//
// S2CRn.TYPE values.
//
#define SMMU_HYP_S2CR_TYPE_TRANSLATION  0
#define SMMU_HYP_S2CR_TYPE_BYPASS       1
#define SMMU_HYP_S2CR_TYPE_FAULT        2

//
// CBARn.TYPE values.
//
#define SMMU_HYP_CBAR_TYPE_S2            0   // stage 2 only
#define SMMU_HYP_CBAR_TYPE_S1_S2_BYPASS  1   // stage 1, stage 2 bypass
#define SMMU_HYP_CBAR_TYPE_S1_S2_FAULT   2   // stage 1, stage 2 fault
#define SMMU_HYP_CBAR_TYPE_NESTED        3   // stage 1 + stage 2 nested

//
// TRUE if an SMR is valid: in extended stream ID mode (S2CR.EXIDVALID) the
// SMR MASK must not be all ones, otherwise SMR.VALID must be set.
//
#define SMMU_HYP_SMR_IS_VALID(s2cr, smr)                                                    \
  (  ((s2cr).formatted.EXIDVALID && ((smr).formatted.smr_type.type_exid1.MASK != 0xFFFF)) \
  || (!(s2cr).formatted.EXIDVALID && (smr).formatted.smr_type.type_exid0.VALID))

//
// Configured stream IDs (SMMUCtxBankConfigEntry_t.uMaskedSIDs): VALID [31],
// MASK [30:16], ID [15:0].
//
#define SMMU_HYP_SID_VALID       0x80000000
#define SMMU_HYP_SID_MASK_FIELD  0x7FFF0000

//
// Virtualization history depth.
//
#define SMMU_HYP_HIST_BUF_SIZE  100

//
// TCSR_SOC_HW_VERSION: platform (family) [31:28], chip id [27:16], major
// [15:8], minor [7:0].
//
#define HWIO_TCSR_SOC_HW_VERSION_ADDR  0x01FC8000ULL
#define HWIO_TCSR_SOC_HW_VERSION_IN    (*(volatile uint32 *)HWIO_TCSR_SOC_HW_VERSION_ADDR)

//
// SoC revision that needs the SMMU software workaround.
//
#define SMMU_HYP_SW_WA_PLATFORM_ID    3
#define SMMU_HYP_SW_WA_CHIP_ID        0
#define SMMU_HYP_SW_WA_MAJOR_VERSION  1

//
// Local functions
//
static boolean
SMMU_HYP_ValidateAddrWithinGlbRange (
  SMMUAddr_t  regAddr
  );

static boolean
SMMU_HYP_ValidateGlbRange (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  );

static SMMUResult_t
SMMU_HYP_VirtualizeIDR1 (
  SMMUAddr_t  regAddr,
  uint32      *buf
  );

static void
SMMU_HYP_LogVirtOpHist (
  SMMUAddr_t               regAddr,
  SMMU_HYP_OperWithSize_t  eOp,
  uint64                   uRegVal,
  SMMUResult_t             eRes,
  uint32                   *puHBufIndex
  );

static void
SMMU_HYP_LogVirtOpHistResult (
  SMMUAddr_t    regAddr,
  uint64        uRegVal,
  SMMUResult_t  eRes,
  uint32        uHBufIndex
  );

static SMMUResult_t
SMMU_HYP_GetSIDInfo (
  SMMUDeviceId_t      devId,
  uint32              uSID,
  ACVirtualMachineId  *pClientVMID,
  uint32              *puS2CB
  );

static SMMUResult_t
SMMU_HYP_GetS2CRiInfo (
  SMMUAddr_t  baseVirtAddr,
  uint32      uNUMSMRG,
  uint32      uSkipIndx,
  uint32      uMatchCBNDX,
  uint32      *puIndx
  );

//
// Data
//

/* 0x858b0ea8 HYP_ZI */
SMMU_HYP_Virt_Op_t  aSMMU_HYP_Virtual_Oper_History[SMMU_HYP_HIST_BUF_SIZE];

/* 0x858b1b28 HYP_ZI */
static uint32  uHistBufIndex;

//
// Code
//

/**
  Find the SMMU instance whose register base contains regAddr.

  Original: 0x85729b10
**/
boolean
SMMU_HYP_ValidateMaster (
  SMMUAddr_t      regAddr,
  SMMUDeviceId_t  *pSMMUDeviceID
  )
{
  uint32                   maxDev;
  uint32                   i;
  SMMUAddr_t               regMaster;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;

  if (pSMMUDeviceID == NULL) {
    return FALSE;
  }

  maxDev    = SMMU_MASTER_DEV_ID_COUNT;
  regMaster = regAddr & SMMU_HYP_REG_MASTER_MASK;

  for (i = SMMU_APPS_TCU; i < maxDev; i++) {
    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)i);
    if (regMaster == pSMMUDeviceConfigEntry->baseVirtAddr) {
      *pSMMUDeviceID = (SMMUDeviceId_t)i;
      return TRUE;
    }
  }

  return FALSE;
}

/**
  TRUE on the SoC revision that needs the CBA2R software workaround
  (TCSR_SOC_HW_VERSION platform 3, chip 0, major 1).
  Inlined into SMMU_HYP_ValidateGS1, SMMU_HYP_ReadReg and
  SMMU_HYP_VirtualizeWriteReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_APPLY_SW_WA (
  void
  )
{
  soc_hw_version_type  socHWInfo;

  socHWInfo.raw = HWIO_TCSR_SOC_HW_VERSION_IN;

  return (socHWInfo.formatted.uPlatformId == SMMU_HYP_SW_WA_PLATFORM_ID)
         && (socHWInfo.formatted.uChipId == SMMU_HYP_SW_WA_CHIP_ID)
         && (socHWInfo.formatted.uMajorVersion == SMMU_HYP_SW_WA_MAJOR_VERSION);
}

/**
  IDR0 as seen by HLOS: NUMSMRG reports only the stream match groups left to
  HLOS, and nested/stage 2 translation support (NTS, S2TS) is hidden.
  Inlined into SMMU_HYP_ReadReg and SMMU_HYP_VirtualizeWriteReg in stock
  (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeIDR0 (
  SMMUAddr_t      regAddr,
  uint32          *buf,
  SMMUDeviceId_t  devID
  )
{
  SMMU_HAL_Secure_IDR0_t  idr0Val;

  idr0Val.raw = 0;

  if (buf == NULL) {
    return SMMU_ERR_NULL_POINTER;
  }

  SMMUHAL_GetSecureIDR0 (regAddr & SMMU_HYP_REG_MASTER_MASK, &idr0Val);
  idr0Val.formatted.NUMSMRG = numNestedSIDs[devID];
  idr0Val.formatted.NTS     = 0;
  idr0Val.formatted.S2TS    = 0;
  *buf                      = idr0Val.raw;

  return SMMU_ERR_OK;
}

/**
  Write one 32 or 64-bit register as is. A 64-bit write must start on an
  even buf32 word.
  Inlined into SMMU_HYP_VirtualizeWriteReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_ExactWriteReg (
  SMMUDeviceId_t  devID,
  SMMUAddr_t      regAddr,
  uint32          *uBytesToOp,
  const uint32    *buf32,
  uint32          bn
  )
{
  SMMUResult_t  rc;

  if (*uBytesToOp == 4) {
    *(volatile uint32 *)(uintnt)regAddr = buf32[bn];
    *uBytesToOp                         = 4;
    rc                                  = SMMU_ERR_OK;
  } else if ((bn & 1) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Exact Write: buf32 not align bn=%d", bn);
    rc = SMMU_ERR_GENERIC_ERROR;
  } else {
    *(volatile uint64 *)(uintnt)regAddr = buf32[bn] | ((uint64)buf32[bn + 1] << 32);
    *uBytesToOp                         = 8;
    rc                                  = SMMU_ERR_OK;
  }

  return rc;
}

/**
  SMRn write. A valid SMR is only accepted if its stream ID belongs to the
  VM that owns the context bank its S2CR points to; stage 1 bypass banks are
  converted to nested banks on the way.
  Inlined into SMMU_HYP_VirtualizeWriteReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeSMRWrite (
  SMMUDeviceId_t  devId,
  SMMUAddr_t      regAddr,
  uint32          bufSize,
  uint32          buf
  )
{
  uint32                  regOffset;
  SMMUAddr_t              baseVirtAddr;
  uint32                  n;
  SMMUResult_t            rc;
  ACVirtualMachineId      eVMID;
  ACVirtualMachineId      eVMIDi;
  uint32                  uS2CB;
  uint32                  s2crIndex;
  uint32                  s2crCBNDX;
  SMMU_HAL_SMRn_t         smrVal;
  SMMU_HAL_CR0_t          cr0Val;
  SMMU_HAL_S2CRn_t        s2crVal;
  SMMU_HAL_Secure_IDR1_t  idr1Val;
  SMMU_HAL_CBARn_t        cbarVal;
  SMMU_HAL_CBARn_t        cbarS2Val;
  SMMU_HAL_Secure_IDR0_t  virtIDR0Val;

  regOffset     = regAddr & SMMU_HYP_REG_OFFSET_MASK;
  baseVirtAddr  = regAddr & SMMU_HYP_REG_MASTER_MASK;
  n             = (regOffset - SMMU_HYP_SMR_OFFSET) >> 2;
  idr1Val.raw   = 0;
  cr0Val.raw    = 0;
  s2crVal.raw   = 0;
  smrVal.raw    = 0;
  cbarVal.raw   = 0;
  cbarS2Val.raw = 0;
  eVMIDi        = AC_VM_LAST;
  eVMID         = AC_VM_LAST;
  s2crIndex     = 0;
  uS2CB         = 0;

  SMMUHAL_GetSMRn (baseVirtAddr, n, &smrVal);

  if (smrVal.raw == buf) {
    return SMMU_ERR_OK;
  }

  SMMUHAL_GetSecureCR0 (baseVirtAddr, &cr0Val);
  smrVal.raw = buf;

  if (cr0Val.formatted.EXIDENABLE) {
    SMMUHAL_GetS2CRn (baseVirtAddr, n, &s2crVal);

    if (!s2crVal.formatted.EXIDVALID) {
      goto Write;
    }
  } else if (!smrVal.formatted.smr_type.type_exid0.VALID) {
    goto Write;
  }

  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);
  rc = SMMU_HYP_GetSIDInfo (devId, smrVal.raw, &eVMID, &uS2CB);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  if ((eVMID == AC_VM_NONE) || (uS2CB == idr1Val.formatted.NUMCB)) {
    hyp_log (HYP_LOG_ERROR, "SMMU Virt SMR: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, devId);
    return SMMU_ERR_INVALID_PARAM;
  }

  SMMUHAL_GetS2CRn (baseVirtAddr, n, &s2crVal);

  if (s2crVal.formatted.TYPE == SMMU_HYP_S2CR_TYPE_FAULT) {
    goto Write;
  }

  s2crCBNDX = s2crVal.formatted.FIELD;
  SMMUHAL_GetCBARn (baseVirtAddr, s2crCBNDX, &cbarVal);

  switch (cbarVal.formatted.cbar_type.type_s1.TYPE) {
    case SMMU_HYP_CBAR_TYPE_S2:
      if (cbarVal.formatted.cbar_type.type_s2.VMID == eVMID) {
        goto Write;
      }

      hyp_log (HYP_LOG_ERROR, "SMMU Virt: S2: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, devId);

      return SMMU_ERR_INVALID_PARAM;

    case SMMU_HYP_CBAR_TYPE_NESTED:
      SMMUHAL_GetCBARn (baseVirtAddr, cbarVal.formatted.cbar_type.type_s2_nested.CBNDX, &cbarS2Val);

      if (cbarS2Val.formatted.cbar_type.type_s2.VMID == eVMID) {
        goto Write;
      }

      hyp_log (HYP_LOG_ERROR, "SMMU Virt: S1/S2: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, devId);

      return SMMU_ERR_INVALID_PARAM;

    case SMMU_HYP_CBAR_TYPE_S1_S2_FAULT:
      //
      // Every other stream mapped to this bank must belong to the same VM.
      // As in stock, smrVal keeps the last SMRi read when the scan ends.
      //
      SMMU_HYP_VirtualizeIDR0 (regAddr, &virtIDR0Val.raw, devId);

      while (1) {
        rc = SMMU_HYP_GetS2CRiInfo (baseVirtAddr, virtIDR0Val.formatted.NUMSMRG, n, s2crCBNDX, &s2crIndex);
        if (rc != SMMU_ERR_OK) {
          return rc;
        }

        if (s2crIndex == virtIDR0Val.formatted.NUMSMRG) {
          goto Write;
        }

        SMMUHAL_GetS2CRn (baseVirtAddr, s2crIndex, &s2crVal);
        SMMUHAL_GetSMRn (baseVirtAddr, s2crIndex, &smrVal);

        if (SMMU_HYP_SMR_IS_VALID (s2crVal, smrVal)) {
          rc = SMMU_HYP_GetSIDInfo (devId, smrVal.raw, &eVMIDi, &uS2CB);
          if (rc != SMMU_ERR_OK) {
            return rc;
          }

          if ((eVMIDi != AC_VM_NONE) && (uS2CB != idr1Val.formatted.NUMCB) && (eVMID == eVMIDi)) {
            smrVal.raw = buf;
            goto Write;
          }

          hyp_log (HYP_LOG_ERROR, "SMMU Virt SMR: Invalid SIDi=0x%08x for Dev ID=%d", smrVal.raw, devId);

          return SMMU_ERR_INVALID_PARAM;
        }

        if (++s2crIndex > virtIDR0Val.formatted.NUMSMRG) {
          HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Unreachable error in writing SMR=0x%0x08x for Dev ID=%d", smrVal.raw, devId);
          goto Write;
        }
      }

    default:
      //
      // Stage 1 with stage 2 bypass: keep the HLOS value in the virtual
      // buffer and turn the bank into a nested one.
      //
      rc = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, devId, s2crCBNDX, cbarVal.raw);
      if (rc != SMMU_ERR_OK) {
        return rc;
      }

      cbarVal.formatted.cbar_type.type_s2_nested.VMID      = SMMU_APPLY_SW_WA () ? (uint8) ~s2crCBNDX : eVMID;
      cbarVal.formatted.cbar_type.type_s2_nested.CBNDX     = uS2CB;
      cbarVal.formatted.cbar_type.type_s2_nested.TYPE      = SMMU_HYP_CBAR_TYPE_NESTED;
      cbarVal.formatted.cbar_type.type_s2_nested.reserved2 = 0;
      SMMUHAL_SetCBARn (baseVirtAddr, s2crCBNDX, cbarVal);
      break;
  }

Write:
  SMMUHAL_SetSMRn_raw (baseVirtAddr, n, smrVal);
  return SMMU_ERR_OK;
}

/**
  S2CRn write. Bypass is turned into fault; a translating S2CR is only
  accepted if the stream it serves belongs to the VM that owns the target
  context bank, converting stage 1 bypass banks to nested banks.
  Inlined into SMMU_HYP_VirtualizeWriteReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeS2CRWrite (
  SMMUDeviceId_t  devId,
  SMMUAddr_t      regAddr,
  uint32          bufSize,
  uint32          buf
  )
{
  uint32                  regOffset;
  SMMUAddr_t              baseVirtAddr;
  uint32                  n;
  SMMUResult_t            rc;
  uint32                  uVirtIDR1Val;
  ACVirtualMachineId      eVMID;
  ACVirtualMachineId      eVMIDi;
  uint32                  uS2CB;
  uint32                  s2crIndex;
  uint32                  s2crCBNDX;
  SMMU_HAL_S2CRn_t        s2crVal;
  SMMU_HAL_Secure_IDR1_t  idr1Val;
  SMMU_HAL_SMRn_t         smrVal;
  SMMU_HAL_CBARn_t        cbarVal;
  SMMU_HAL_S2CRn_t        s2criVal;
  SMMU_HAL_SMRn_t         smriVal;
  SMMU_HAL_CBARn_t        cbarS2Val;
  SMMU_HAL_Secure_IDR0_t  virtIDR0Val;

  regOffset     = regAddr & SMMU_HYP_REG_OFFSET_MASK;
  baseVirtAddr  = regAddr & SMMU_HYP_REG_MASTER_MASK;
  n             = (regOffset - SMMU_HYP_S2CR_OFFSET) >> 2;
  idr1Val.raw   = 0;
  s2crVal.raw   = 0;
  s2criVal.raw  = 0;
  smrVal.raw    = 0;
  smriVal.raw   = 0;
  cbarVal.raw   = 0;
  uVirtIDR1Val  = 0;
  cbarS2Val.raw = 0;
  eVMIDi        = AC_VM_LAST;
  eVMID         = AC_VM_LAST;
  s2crIndex     = 0;
  uS2CB         = 0;

  SMMUHAL_GetS2CRn (baseVirtAddr, n, &s2crVal);

  if (s2crVal.raw == buf) {
    return SMMU_ERR_OK;
  }

  rc = SMMU_HYP_VirtualizeIDR1 (regAddr, &uVirtIDR1Val);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  s2crVal.raw = buf;
  idr1Val.raw = uVirtIDR1Val;

  if (  (s2crVal.formatted.TYPE == SMMU_HYP_S2CR_TYPE_BYPASS)
     || (s2crVal.formatted.TYPE == SMMU_HYP_S2CR_TYPE_FAULT))
  {
    s2crVal.formatted.TYPE = SMMU_HYP_S2CR_TYPE_FAULT;
    goto Write;
  }

  if (  (s2crVal.formatted.TYPE != SMMU_HYP_S2CR_TYPE_TRANSLATION)
     || (s2crVal.formatted.FIELD >= idr1Val.formatted.NUMCB))
  {
    hyp_log (HYP_LOG_ERROR, "SMMU Virt: Invalid S2CRn value=0x%08x for Dev ID=%d", s2crVal.raw, devId);
    return SMMU_ERR_INVALID_PARAM;
  }

  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);
  SMMUHAL_GetSMRn (baseVirtAddr, n, &smrVal);

  if (!SMMU_HYP_SMR_IS_VALID (s2crVal, smrVal)) {
    goto Write;
  }

  rc = SMMU_HYP_GetSIDInfo (devId, smrVal.raw, &eVMID, &uS2CB);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  if ((eVMID == AC_VM_NONE) || (uS2CB == idr1Val.formatted.NUMCB)) {
    hyp_log (HYP_LOG_ERROR, "SMMU Virt S2CR: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, devId);
    return SMMU_ERR_INVALID_PARAM;
  }

  s2crCBNDX = s2crVal.formatted.FIELD;
  SMMUHAL_GetCBARn (baseVirtAddr, s2crCBNDX, &cbarVal);

  switch (cbarVal.formatted.cbar_type.type_s1.TYPE) {
    case SMMU_HYP_CBAR_TYPE_S2:
      if (cbarVal.formatted.cbar_type.type_s2.VMID == eVMID) {
        goto Write;
      }

      hyp_log (HYP_LOG_ERROR, "SMMU Virt: S2: Invalid S2CR=0x%08x for Dev ID=%d", s2crVal.raw, devId);

      return SMMU_ERR_INVALID_PARAM;

    case SMMU_HYP_CBAR_TYPE_NESTED:
      SMMUHAL_GetCBARn (baseVirtAddr, cbarVal.formatted.cbar_type.type_s2_nested.CBNDX, &cbarS2Val);

      if (cbarS2Val.formatted.cbar_type.type_s2.VMID == eVMID) {
        goto Write;
      }

      hyp_log (HYP_LOG_ERROR, "SMMU Virt: S1/S2: Invalid S2CR=0x%08x for Dev ID=%d", s2crVal.raw, devId);

      return SMMU_ERR_INVALID_PARAM;

    case SMMU_HYP_CBAR_TYPE_S1_S2_FAULT:
      //
      // Every other stream mapped to this bank must belong to the same VM.
      //
      SMMU_HYP_VirtualizeIDR0 (regAddr, &virtIDR0Val.raw, devId);

      while (1) {
        rc = SMMU_HYP_GetS2CRiInfo (baseVirtAddr, virtIDR0Val.formatted.NUMSMRG, n, s2crCBNDX, &s2crIndex);
        if (rc != SMMU_ERR_OK) {
          return rc;
        }

        if (s2crIndex == virtIDR0Val.formatted.NUMSMRG) {
          goto Write;
        }

        SMMUHAL_GetS2CRn (baseVirtAddr, s2crIndex, &s2criVal);
        SMMUHAL_GetSMRn (baseVirtAddr, s2crIndex, &smriVal);

        if (SMMU_HYP_SMR_IS_VALID (s2criVal, smriVal)) {
          rc = SMMU_HYP_GetSIDInfo (devId, smriVal.raw, &eVMIDi, &uS2CB);
          if (rc != SMMU_ERR_OK) {
            return rc;
          }

          if ((eVMIDi != AC_VM_NONE) && (uS2CB != idr1Val.formatted.NUMCB) && (eVMID == eVMIDi)) {
            goto Write;
          }

          hyp_log (HYP_LOG_ERROR, "SMMU Virt S2CR: Invalid SIDi=0x%08x for Dev ID=%d", smriVal.raw, devId);

          return SMMU_ERR_INVALID_PARAM;
        }

        if (++s2crIndex > virtIDR0Val.formatted.NUMSMRG) {
          HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Unreachable error in writing S2CR=0x%0x08x for Dev ID=%d", s2crVal.raw, devId);
          goto Write;
        }
      }

    default:
      //
      // Stage 1 with stage 2 bypass: keep the HLOS value in the virtual
      // buffer and turn the bank into a nested one.
      //
      rc = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, devId, s2crCBNDX, cbarVal.raw);
      if (rc != SMMU_ERR_OK) {
        return rc;
      }

      cbarVal.formatted.cbar_type.type_s2_nested.VMID      = SMMU_APPLY_SW_WA () ? (uint8) ~s2crCBNDX : eVMID;
      cbarVal.formatted.cbar_type.type_s2_nested.CBNDX     = uS2CB;
      cbarVal.formatted.cbar_type.type_s2_nested.TYPE      = SMMU_HYP_CBAR_TYPE_NESTED;
      cbarVal.formatted.cbar_type.type_s2_nested.reserved2 = 0;
      SMMUHAL_SetCBARn (baseVirtAddr, s2crCBNDX, cbarVal);
      break;
  }

Write:
  SMMUHAL_SetS2CRn (baseVirtAddr, n, s2crVal);
  return SMMU_ERR_OK;
}

/**
  CBARn write: HLOS may only program stage 1 with stage 2 bypass banks.
  Banks already serving a valid stream are turned into nested banks for
  the owning VM, with the HLOS value kept in the virtual buffer.
  Inlined into SMMU_HYP_VirtualizeWriteReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeCBARWrite (
  SMMUDeviceId_t  devId,
  SMMUAddr_t      regAddr,
  uint32          bufSize,
  uint32          buf
  )
{
  uint32                  regOffset;
  uint32                  n;
  SMMU_HAL_CBARn_t        cbarVal;
  SMMUResult_t            rc;
  uint32                  uS2CB;
  uint32                  uNumSMRG;
  ACVirtualMachineId      eVMIDi;
  uint32                  s2crIndex;
  SMMUAddr_t              baseVirtAddr;
  SMMU_HAL_S2CRn_t        s2criVal;
  SMMU_HAL_SMRn_t         smriVal;
  SMMU_HAL_Secure_IDR0_t  virtIDR0Val;

  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;
  n            = (regOffset - SMMU_HYP_CBAR_OFFSET) >> 2;
  cbarVal.raw  = buf;
  s2criVal.raw = 0;
  eVMIDi       = AC_VM_LAST;
  smriVal.raw  = 0;
  uS2CB        = 0;
  s2crIndex    = 0;

  if (cbarVal.formatted.cbar_type.type_s1.TYPE != SMMU_HYP_CBAR_TYPE_S1_S2_BYPASS) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Invalid CBARn value=0x%08x for Dev ID=%d", cbarVal.raw, devId);
    return SMMU_ERR_INVALID_PARAM;
  }

  baseVirtAddr = regAddr & SMMU_HYP_REG_MASTER_MASK;
  SMMU_HYP_VirtualizeIDR0 (regAddr, &virtIDR0Val.raw, devId);
  uNumSMRG = virtIDR0Val.formatted.NUMSMRG;

  while (1) {
    rc = SMMU_HYP_GetS2CRiInfo (baseVirtAddr, uNumSMRG, uNumSMRG, n, &s2crIndex);
    if (rc != SMMU_ERR_OK) {
      return rc;
    }

    if (s2crIndex == uNumSMRG) {
      //
      // No stream uses this bank: program it as is.
      //
      SMMUHAL_SetCBARn (baseVirtAddr, n, cbarVal);

      return SMMU_ERR_OK;
    }

    SMMUHAL_GetS2CRn (baseVirtAddr, s2crIndex, &s2criVal);
    SMMUHAL_GetSMRn (baseVirtAddr, s2crIndex, &smriVal);

    if (SMMU_HYP_SMR_IS_VALID (s2criVal, smriVal)) {
      break;
    }

    if (++s2crIndex > uNumSMRG) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Unreachable error in writing CBAR=0x%0x08x for Dev ID=%d", cbarVal.raw, devId);
      return SMMU_ERR_OK;
    }
  }

  rc = SMMU_HYP_GetSIDInfo (devId, smriVal.raw, &eVMIDi, &uS2CB);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  rc = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, devId, n, cbarVal.raw);
  if (rc != SMMU_ERR_OK) {
    return rc;
  }

  cbarVal.formatted.cbar_type.type_s2_nested.VMID      = SMMU_APPLY_SW_WA () ? (uint8) ~n : eVMIDi;
  cbarVal.formatted.cbar_type.type_s2_nested.CBNDX     = uS2CB;
  cbarVal.formatted.cbar_type.type_s2_nested.TYPE      = SMMU_HYP_CBAR_TYPE_NESTED;
  cbarVal.formatted.cbar_type.type_s2_nested.reserved2 = 0;
  SMMUHAL_SetCBARn (baseVirtAddr, n, cbarVal);

  return rc;
}

/**
  Emulated HLOS write of up to 8 bytes of SMMU register space, one 32 or
  64-bit register at a time. Registers the hypervisor owns are filtered or
  rewritten before they reach the hardware.

  Original: 0x85729b70
**/
SMMUResult_t
SMMU_HYP_VirtualizeWriteReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      buf
  )
{
  uint32                     uBytesToOp;
  SMMUDeviceId_t             devID;
  SMMUResult_t               rc;
  boolean                    bVirt;
  boolean                    bClkPwrDomainOn;
  int32                      bSize;
  uint32                     bn;
  uint64                     uRegVal64;
  uint32                     uRegVal;
  SMMU_HAL_MICRO_MMU_CTRL_t  uMMUCtrl;
  uint32                     regOffset;
  SMMU_HAL_CR0_t             cr0Val;
  SMMU_HAL_Secure_IDR0_t     virtIDR0Val;
  SMMU_HAL_Secure_IDR1_t     virtIDR1Val;
  uint32                     buf32[2];

  devID           = SMMU_MASTER_DEV_ID_COUNT;
  bVirt           = FALSE;
  virtIDR1Val.raw = 0;
  cr0Val.raw      = 0;
  buf32[0]        = 0;
  buf32[1]        = 0;
  uBytesToOp      = 0;
  bClkPwrDomainOn = FALSE;

  if (!SMMU_HYP_ValidateMaster (regAddr, &devID) || !SMMU_HYP_ValidateAddrWithinGlbRange (regAddr)) {
    return SMMU_ERR_OUT_OF_RANGE;
  }

  if (SMMU_IsClockPowerDomainOn (devID, &bClkPwrDomainOn) != 0) {
    return SMMU_ERR_GENERIC_ERROR;
  }

  if (SMMU_enable_clock (devID) != 0) {
    return SMMU_ERR_ENABLE_CLOCK_FAILED;
  }

  bn       = 0;
  bSize    = bufSize;
  buf32[0] = (uint32)buf;
  buf32[1] = (uint32)(buf >> 32);

  do {
    if (bn >= 2) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt Read: buf32 overflow bn=%d", bn);
      rc = SMMU_ERR_GENERIC_ERROR;
      goto Exit;
    }

    SMMU_HYP_ValidateGlbRange (regAddr, SMMU_HYP_WRITE, &bVirt, &uBytesToOp);

    if (bVirt != TRUE) {
      //
      // Pass-through write.
      //
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

      if (uBytesToOp == 4) {
        *(volatile uint32 *)(uintnt)regAddr = buf32[bn];
        uBytesToOp                          = 4;
        rc                                  = SMMU_ERR_OK;
      } else if ((bn & 1) != 0) {
        HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt Write: buf32 not align bn=%d", bn);
        rc = SMMU_ERR_GENERIC_ERROR;
      } else {
        *(volatile uint64 *)(uintnt)regAddr = buf32[bn] | ((uint64)buf32[bn + 1] << 32);
        uBytesToOp                          = 8;
        rc                                  = SMMU_ERR_OK;
      }

      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

      if (rc != SMMU_ERR_OK) {
        goto Exit;
      }
    } else {
      regOffset = regAddr & SMMU_HYP_REG_OFFSET_MASK;
      if (regOffset < SMMU_HYP_GS1_OFFSET) {
        if (regOffset == SMMU_HYP_CR0_OFFSET) {
          //
          // CR0: the hypervisor keeps CLIENTPD, EXIDENABLE, USFCFG and SMCFCFG.
          //
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMUHAL_GetSecureCR0 (regAddr & SMMU_HYP_REG_MASTER_MASK, &cr0Val);
          cr0Val.raw = (cr0Val.raw & SMMU_HYP_CR0_HYP_MASK) | (buf32[bn] & ~SMMU_HYP_CR0_HYP_MASK);
          SMMUHAL_SetSecureCR0 (regAddr & SMMU_HYP_REG_MASTER_MASK, cr0Val);
          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
        } else if (  ((regOffset >= SMMU_HYP_SMR_OFFSET) && (regOffset <= SMMU_HYP_SMR_LAST))
                  || ((regOffset >= SMMU_HYP_S2CR_OFFSET) && (regOffset <= SMMU_HYP_S2CR_LAST)))
        {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMU_HYP_VirtualizeIDR0 (regAddr, &virtIDR0Val.raw, devID);
          rc = SMMU_ERR_OK;

          if (regOffset < SMMU_HYP_S2CR_OFFSET) {
            if (((regOffset - SMMU_HYP_SMR_OFFSET) >> 2) < virtIDR0Val.formatted.NUMSMRG) {
              rc = SMMU_HYP_VirtualizeSMRWrite (devID, regAddr, bufSize, buf32[bn]);
            }
          } else {
            if (((regOffset - SMMU_HYP_S2CR_OFFSET) >> 2) < virtIDR0Val.formatted.NUMSMRG) {
              rc = SMMU_HYP_VirtualizeS2CRWrite (devID, regAddr, bufSize, buf32[bn]);
            }
          }

          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

          if (rc != SMMU_ERR_OK) {
            goto Exit;
          }
        } else if (  ((regOffset >= 0x180) && (regOffset <= 0x184))
                  || ((regOffset >= 0x100) && (regOffset <= 0x13C))
                  || ((regOffset >= 0x50) && (regOffset <= 0x58))
                  || (regOffset == 0x4C)
                  || ((regOffset >= 0x40) && (regOffset <= 0x48)))
        {
          //
          // GPAR, GATS operations, fault status: writes are dropped.
          //
          uBytesToOp = bufSize;
        } else if (  ((regOffset >= 0x78) && (regOffset <= 0x7C))
                  || ((regOffset >= 0x64) && (regOffset <= 0x70))
                  || ((regOffset >= 0xB0) && (regOffset <= 0xB8))
                  || ((regOffset >= 0xC0) && (regOffset <= 0xC4)))
        {
          //
          // TLB maintenance: only forwarded while the SMMU is powered.
          //
          if (bClkPwrDomainOn == TRUE) {
            SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
            rc = SMMU_HYP_ExactWriteReg (devID, regAddr, &uBytesToOp, buf32, bn);
            SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

            if (rc != SMMU_ERR_OK) {
              goto Exit;
            }
          }
        }
      } else if (regOffset < SMMU_HYP_GS1_END) {
        if ((regOffset >= SMMU_HYP_CBAR_OFFSET) && (regOffset <= SMMU_HYP_CBAR_LAST)) {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMU_HYP_VirtualizeIDR1 (regAddr, &virtIDR1Val.raw);
          rc = SMMU_ERR_OK;

          if (((regOffset - SMMU_HYP_CBAR_OFFSET) >> 2) < virtIDR1Val.formatted.NUMCB) {
            rc = SMMU_HYP_VirtualizeCBARWrite (devID, regAddr, bufSize, buf32[bn]);
          }

          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

          if (rc != SMMU_ERR_OK) {
            goto Exit;
          }
        } else if ((regOffset >= SMMU_HYP_CBFRSYNRA_OFFSET) && (regOffset <= SMMU_HYP_CBFRSYNRA_LAST)) {
          uRegVal = SMMU_APPLY_SW_WA () ? (buf32[bn] & SMMU_HYP_CBFRSYNRA_SID_MASK) : buf32[bn];
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMUHAL_SetCBFRSYNRAn (regAddr & SMMU_HYP_REG_MASTER_MASK, (regOffset - SMMU_HYP_CBFRSYNRA_OFFSET) >> 2, uRegVal);
          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
        }
      } else if (regOffset < SMMU_HYP_IMPL_DEF1_END) {
        //
        // Implementation defined space: only actual changes are written.
        //
        SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

        if (regOffset == SMMU_HYP_MICRO_MMU_CTRL_OFFSET) {
          uMMUCtrl.raw = buf32[bn];
          SMMUHAL_SetMicroMMUCtrl (regAddr & SMMU_HYP_REG_MASTER_MASK, uMMUCtrl);
        } else if (uBytesToOp == 4) {
          uRegVal = *(volatile uint32 *)(uintnt)regAddr;
          if (uRegVal != buf32[bn]) {
            *(volatile uint32 *)(uintnt)regAddr = buf32[bn];
          }
        } else {
          uRegVal64 = *(volatile uint64 *)(uintnt)regAddr;
          if ((uRegVal64 != buf) && (uBytesToOp == 8)) {
            *(volatile uint64 *)(uintnt)regAddr = buf;
          }
        }

        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
      } else {
        hyp_log (HYP_LOG_ERROR, "SMMU Virt: Illegal write for reg addr=0x%08x", regAddr);
        rc = SMMU_ERR_GENERIC_ERROR;
        goto Exit;
      }
    }

    uBytesToOp = (uBytesToOp < bufSize) ? uBytesToOp : bufSize;
    bSize     -= uBytesToOp;
    regAddr   += uBytesToOp;
    bn        += uBytesToOp >> 2;
  } while (bSize > 0);

  rc = SMMU_ERR_OK;

Exit:
  SMMU_memory_barrier ();

  if (SMMU_disable_clock (devID) != 0) {
    return SMMU_ERR_DISABLE_CLOCK_FAILED;
  }

  return rc;
}

/**
  TRUE if regAddr lies in the emulated global register range (below 0x5000,
  or implementation defined space 1).

  Original: 0x8572a93c
**/
static boolean
SMMU_HYP_ValidateAddrWithinGlbRange (
  SMMUAddr_t  regAddr
  )
{
  uint32  regOffset;

  regOffset = regAddr & SMMU_HYP_REG_PAGE_MASK;
  if ((regOffset >= SMMU_HYP_GLB_RANGE_END) && (regOffset != SMMU_HYP_IMPL_DEF1_OFFSET)) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: SMMU register address 0x%08x out of range", regAddr);
    return FALSE;
  }

  return TRUE;
}

/**
  Global register space 0 (offset 0x0000-0x0FFF): decide whether an access
  is emulated and how wide it is.
  Inlined into SMMU_HYP_ValidateGlbRange in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_HYP_ValidateGS0 (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  )
{
  uint32  regOffset;

  *bVirtualize = FALSE;
  *uBytesToOp  = 4;
  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;

  //
  // IDR0/IDR1: reads are emulated.
  //
  if ((regOffset == 0x20) || (regOffset == 0x24)) {
    if (eOp == SMMU_HYP_READ) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // SMRn and S2CRn: writes are emulated.
  //
  if (  ((regOffset >= SMMU_HYP_SMR_OFFSET) && (regOffset <= SMMU_HYP_SMR_LAST))
     || ((regOffset >= SMMU_HYP_S2CR_OFFSET) && (regOffset <= SMMU_HYP_S2CR_LAST)))
  {
    if (eOp == SMMU_HYP_WRITE) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // CR2, ACR: passed through.
  //
  if ((regOffset == 0x10) || (regOffset == 0x8)) {
    return TRUE;
  }

  //
  // CR0: writes are emulated.
  //
  if (regOffset == 0x0) {
    if (eOp == SMMU_HYP_WRITE) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // GPAR, GFAR, GFSR/GFSYNRn: always emulated (GPAR and GFAR are 64-bit).
  //
  if (  ((regOffset >= 0x180) && (regOffset <= 0x184))
     || ((regOffset >= 0x40) && (regOffset <= 0x48))
     || ((regOffset >= 0x50) && (regOffset <= 0x58)))
  {
    if ((regOffset == 0x180) || (regOffset == 0x40)) {
      *uBytesToOp = 8;
    }

    *bVirtualize = TRUE;
    return TRUE;
  }

  if ((regOffset == 0x80) || ((regOffset >= 0x88) && (regOffset <= 0x9C))) {
    if (eOp == SMMU_HYP_READ) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // IDR2-7, TLBGSTATUS, GATSR, peripheral/component ID: passed through.
  //
  if (  ((regOffset >= 0x28) && (regOffset <= 0x3C))
     || (regOffset == 0x74)
     || (regOffset == 0x188)
     || ((regOffset >= 0xFD0) && (regOffset <= 0xFFC))
     || (regOffset == 0x4C))
  {
    return TRUE;
  }

  if (regOffset == 0x84) {
    if (eOp == SMMU_HYP_READ) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // TLB maintenance: writes are emulated.
  //
  if (  ((regOffset >= 0xC0) && (regOffset <= 0xC4))
     || ((regOffset >= 0xB0) && (regOffset <= 0xB8))
     || ((regOffset >= 0x64) && (regOffset <= 0x70))
     || ((regOffset >= 0x78) && (regOffset <= 0x7C)))
  {
    if (eOp == SMMU_HYP_WRITE) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  //
  // GATS1/GATS12 operations (64-bit): writes are emulated.
  //
  if ((regOffset >= 0x100) && (regOffset <= 0x13C)) {
    *uBytesToOp = 8;
    if (eOp == SMMU_HYP_WRITE) {
      *bVirtualize = TRUE;
    }

    return TRUE;
  }

  return FALSE;
}

/**
  Implementation defined space (page 0x6000): writes are emulated except for
  the registers HLOS owns.
  Inlined into SMMU_HYP_ValidateGlbRange in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_HYP_ValidateImplDef1 (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  )
{
  uint32  regOffset;

  *bVirtualize = FALSE;
  *uBytesToOp  = 4;
  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;

  if (  (regOffset == 0x6018)
     || (regOffset == 0x6050)
     || (regOffset == 0x6A0C)
     || ((regOffset >= 0x6B00) && (regOffset <= 0x6B24)))
  {
    return TRUE;
  }

  if ((regOffset == 0x6008) || (regOffset == 0x6940) || (regOffset == 0x6960) || (regOffset == 0x6BF0)) {
    *uBytesToOp = 8;
  }

  if (eOp == SMMU_HYP_WRITE) {
    *bVirtualize = TRUE;
  }

  return TRUE;
}

/**
  Global register space 1 (offset 0x1000-0x1FFF): CBARn is always emulated,
  CBA2Rn only when the SoC workaround applies.
  Inlined into SMMU_HYP_ValidateGlbRange in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_HYP_ValidateGS1 (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  )
{
  uint32  regOffset;

  *bVirtualize = FALSE;
  *uBytesToOp  = 4;
  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;

  if (  ((regOffset >= 0x1000) && (regOffset <= 0x11FC))
     || (((regOffset >= 0x1400) && (regOffset <= 0x15FC)) && SMMU_APPLY_SW_WA ()))
  {
    *bVirtualize = TRUE;
    return TRUE;
  }

  return FALSE;
}

/**
  Classify an access to the SMMU global register space: whether it is
  emulated (*bVirtualize) and its width (*uBytesToOp).

  Original: 0x8572a980
**/
static boolean
SMMU_HYP_ValidateGlbRange (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  )
{
  uint32  regOffset;

  *bVirtualize = FALSE;
  *uBytesToOp  = 4;
  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;

  if (regOffset < SMMU_HYP_GLB_RANGE_END) {
    if (regOffset < SMMU_HYP_GS1_OFFSET) {
      return SMMU_HYP_ValidateGS0 (regAddr, eOp, bVirtualize, uBytesToOp);
    }

    if (regOffset < SMMU_HYP_GS1_END) {
      return SMMU_HYP_ValidateGS1 (regAddr, eOp, bVirtualize, uBytesToOp);
    }
  } else if ((regAddr & SMMU_HYP_REG_PAGE_MASK) == SMMU_HYP_IMPL_DEF1_OFFSET) {
    return SMMU_HYP_ValidateImplDef1 (regAddr, eOp, bVirtualize, uBytesToOp);
  }

  return FALSE;
}

/**
  IDR1 as seen by HLOS: NUMCB excludes the stage 2 only context banks the
  hypervisor uses (TYPE 0 with a VMID assigned).

  Original: 0x8572abd4
**/
static SMMUResult_t
SMMU_HYP_VirtualizeIDR1 (
  SMMUAddr_t  regAddr,
  uint32      *buf
  )
{
  uint32                  cntS2CB;
  int32                   i;
  SMMUAddr_t              regMaster;
  SMMU_HAL_Secure_IDR1_t  idr1Val;
  SMMU_HAL_CBARn_t        cbarVal;

  idr1Val.raw = 0;
  cbarVal.raw = 0;

  if (buf == NULL) {
    return SMMU_ERR_NULL_POINTER;
  }

  regMaster = regAddr & SMMU_HYP_REG_MASTER_MASK;
  SMMUHAL_GetSecureIDR1 (regMaster, &idr1Val);
  cntS2CB = 0;

  for (i = idr1Val.formatted.NUMCB - 1; i >= 0; i--) {
    SMMUHAL_GetCBARn (regMaster, i, &cbarVal);

    if (  (cbarVal.formatted.cbar_type.type_s2.VMID != 0)
       && (cbarVal.formatted.cbar_type.type_s2.TYPE == SMMU_HYP_CBAR_TYPE_S2))
    {
      cntS2CB++;
    }
  }

  idr1Val.formatted.NUMCB -= cntS2CB;
  *buf                     = idr1Val.raw;

  return SMMU_ERR_OK;
}

/**
  CBARn read: stage 1 (bypass) banks are read directly, stage 1 + stage 2
  and nested banks come from the virtual buffer, stage 2 only banks belong
  to the hypervisor.
  Inlined into SMMU_HYP_ReadReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeCBARRead (
  SMMUDeviceId_t  devId,
  SMMUAddr_t      regAddr,
  uint32          bufSize,
  uint32          *buf
  )
{
  uint32            regOffset;
  uint32            n;
  SMMUAddr_t        baseVirtAddr;
  SMMU_HAL_CBARn_t  cbarVal;
  SMMUResult_t      rc;

  regOffset    = regAddr & SMMU_HYP_REG_OFFSET_MASK;
  n            = (regOffset - SMMU_HYP_CBAR_OFFSET) >> 2;
  baseVirtAddr = regAddr & SMMU_HYP_REG_MASTER_MASK;
  cbarVal.raw  = 0;
  SMMUHAL_GetCBARn (baseVirtAddr, n, &cbarVal);

  if (  (cbarVal.formatted.cbar_type.type_s1.TYPE == SMMU_HYP_CBAR_TYPE_S1_S2_FAULT)
     || (cbarVal.formatted.cbar_type.type_s1.TYPE == SMMU_HYP_CBAR_TYPE_NESTED))
  {
    rc = SMMU_HYP_GetVirtBuffer (SMMU_VBUFFER_CBAR, devId, n, buf);
  } else if (cbarVal.formatted.cbar_type.type_s1.TYPE != SMMU_HYP_CBAR_TYPE_S2) {
    *buf = cbarVal.raw;
    rc   = SMMU_ERR_OK;
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Invalid access to CBAR%d for Dev ID=%d", n, devId);
    rc = SMMU_ERR_INVALID_PARAM;
  }

  return rc;
}

/**
  Emulated read of up to 8 bytes of SMMU register space, one 32 or 64-bit
  register at a time.
  Inlined into SMMU_HYP_ReadReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) SMMUResult_t
SMMU_HYP_VirtualizeReadReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      *buf
  )
{
  SMMUDeviceId_t          devID;
  SMMUResult_t            rc;
  boolean                 bVirt;
  uint32                  uBytesToOp;
  int32                   bSize;
  uint32                  bn;
  uint64                  uRegVal64;
  uint32                  n;
  uint32                  uRegVal;
  uint32                  regOffset;
  SMMU_HAL_Secure_IDR1_t  virtIDR1Val;
  uint32                  buf32[2];

  virtIDR1Val.raw = 0;
  devID           = SMMU_MASTER_DEV_ID_COUNT;
  bVirt           = FALSE;
  uRegVal         = 0;
  buf32[0]        = 0;
  buf32[1]        = 0;
  uBytesToOp      = 0;

  if (!SMMU_HYP_ValidateMaster (regAddr, &devID) || !SMMU_HYP_ValidateAddrWithinGlbRange (regAddr)) {
    return SMMU_ERR_OUT_OF_RANGE;
  }

  if (SMMU_enable_clock (devID) != 0) {
    return SMMU_ERR_ENABLE_CLOCK_FAILED;
  }

  bn    = 0;
  bSize = bufSize;

  do {
    if (bn >= 2) {
      HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt Read: buf32 overflow bn=%d", bn);
      rc = SMMU_ERR_GENERIC_ERROR;
      goto Exit;
    }

    SMMU_HYP_ValidateGlbRange (regAddr, SMMU_HYP_READ, &bVirt, &uBytesToOp);

    if (bVirt != TRUE) {
      //
      // Pass-through read.
      //
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

      if (uBytesToOp == 4) {
        buf32[bn] = *(volatile uint32 *)(uintnt)regAddr;
      } else {
        uRegVal64  = *(volatile uint64 *)(uintnt)regAddr;
        buf32[0]   = (uint32)uRegVal64;
        buf32[1]   = (uint32)(uRegVal64 >> 32);
        uBytesToOp = 8;
      }

      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
    } else {
      regOffset = regAddr & SMMU_HYP_REG_OFFSET_MASK;
      if (regOffset < SMMU_HYP_GS1_OFFSET) {
        if (regOffset == SMMU_HYP_IDR1_OFFSET) {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          rc = SMMU_HYP_VirtualizeIDR1 (regAddr, &buf32[bn]);
          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

          if (rc != SMMU_ERR_OK) {
            goto Exit;
          }
        } else if (regOffset == SMMU_HYP_IDR0_OFFSET) {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          rc = SMMU_HYP_VirtualizeIDR0 (regAddr, &buf32[bn], devID);
          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

          if (rc != SMMU_ERR_OK) {
            goto Exit;
          }
        } else if (  ((regOffset >= 0x80) && (regOffset <= 0x9C))
                  || ((regOffset >= 0x180) && (regOffset <= 0x184))
                  || ((regOffset >= 0x40) && (regOffset <= 0x48))
                  || ((regOffset >= 0x50) && (regOffset <= 0x58)))
        {
          //
          // Secure-only / fault registers read as zero.
          //
          secure_memset (buf32, 0, bufSize);
          uBytesToOp = bufSize;
        }
      } else if (regOffset < SMMU_HYP_GS1_END) {
        if ((regOffset >= SMMU_HYP_CBAR_OFFSET) && (regOffset <= SMMU_HYP_CBAR_LAST)) {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMU_HYP_VirtualizeIDR1 (regAddr, &virtIDR1Val.raw);
          rc = SMMU_ERR_OK;
          n  = (regOffset - SMMU_HYP_CBAR_OFFSET) >> 2;
          if (n < virtIDR1Val.formatted.NUMCB) {
            rc = SMMU_HYP_VirtualizeCBARRead (devID, regAddr, bufSize, &buf32[bn]);
          }

          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);

          if (rc != SMMU_ERR_OK) {
            goto Exit;
          }
        } else if ((regOffset >= SMMU_HYP_CBFRSYNRA_OFFSET) && (regOffset <= SMMU_HYP_CBFRSYNRA_LAST)) {
          n = (regOffset - SMMU_HYP_CBFRSYNRA_OFFSET) >> 2;
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          SMMUHAL_GetCBFRSYNRAn (regAddr & SMMU_HYP_REG_MASTER_MASK, n, &uRegVal);
          SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
          buf32[bn] = uRegVal;

          if (SMMU_APPLY_SW_WA ()) {
            //
            // Only the stream ID is reported.
            //
            buf32[bn] = uRegVal & SMMU_HYP_CBFRSYNRA_SID_MASK;
          }
        }
      } else {
        hyp_log (HYP_LOG_ERROR, "SMMU Virt: Illegal read for reg addr=0x%08x", regAddr);
        rc = SMMU_ERR_GENERIC_ERROR;
        goto Exit;
      }
    }

    uBytesToOp = (uBytesToOp < bufSize) ? uBytesToOp : bufSize;
    *buf      |= (uint64)buf32[bn] << (bn * 32);
    bSize     -= uBytesToOp;
    regAddr   += uBytesToOp;
    bn        += uBytesToOp >> 2;
  } while (bSize > 0);

  rc = SMMU_ERR_OK;

Exit:
  if (SMMU_disable_clock (devID) != 0) {
    rc = SMMU_ERR_DISABLE_CLOCK_FAILED;
  }

  return rc;
}

/**
  Emulated HLOS read of SMMU register space, logged in the virtualization
  history. Only SMMU_ERR_OUT_OF_RANGE is reported back; other failures read
  as success.

  Original: 0x8572acac
**/
SMMUResult_t
SMMU_HYP_ReadReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      *buf
  )
{
  SMMUResult_t             rc;
  uint32                   uLogIndex;
  SMMU_HYP_OperWithSize_t  eOp;

  uLogIndex = (uint32)-1;

  if (bBUBypassSMMU == TRUE) {
    return SMMU_ERR_OK;
  }

  eOp = (bufSize == 4) ? SMMU_HYP_READ32 : SMMU_HYP_READ64;

  if (buf == NULL) {
    rc = SMMU_ERR_NULL_POINTER;
    SMMU_HYP_LogVirtOpHist (regAddr, eOp, 0, rc, &uLogIndex);

    return rc;
  }

  secure_memset (buf, 0, bufSize);
  SMMU_HYP_LogVirtOpHist (regAddr, eOp, *buf, SMMU_ERR_RESULT_SIZE, &uLogIndex);

  rc = SMMU_HYP_VirtualizeReadReg (regAddr, bufSize, buf);

  SMMU_HYP_LogVirtOpHistResult (regAddr, *buf, rc, uLogIndex);

  return (rc == SMMU_ERR_OUT_OF_RANGE) ? SMMU_ERR_OUT_OF_RANGE : SMMU_ERR_OK;
}

/**
  Start a virtualization history entry; its index is returned through
  puHBufIndex for SMMU_HYP_LogVirtOpHistResult.

  Original: 0x8572b1ac
**/
static void
SMMU_HYP_LogVirtOpHist (
  SMMUAddr_t               regAddr,
  SMMU_HYP_OperWithSize_t  eOp,
  uint64                   uRegVal,
  SMMUResult_t             eRes,
  uint32                   *puHBufIndex
  )
{
  if (puHBufIndex == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: NULL hist buffer index pointer");
    return;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);

  //
  // As in stock, the index wraps when it reaches a multiple of the size.
  //
  if ((uHistBufIndex % SMMU_HYP_HIST_BUF_SIZE) == 0) {
    uHistBufIndex = 0;
  }

  aSMMU_HYP_Virtual_Oper_History[uHistBufIndex].uCpuId   = hyp_current_cpu ();
  aSMMU_HYP_Virtual_Oper_History[uHistBufIndex].regAddr  = regAddr;
  aSMMU_HYP_Virtual_Oper_History[uHistBufIndex].eOpWSize = eOp;
  aSMMU_HYP_Virtual_Oper_History[uHistBufIndex].uRegVal  = uRegVal;
  aSMMU_HYP_Virtual_Oper_History[uHistBufIndex].eResult  = eRes;
  *puHBufIndex                                           = uHistBufIndex;
  uHistBufIndex++;

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
}

/**
  Complete the history entry started by SMMU_HYP_LogVirtOpHist.

  Original: 0x8572b290
**/
static void
SMMU_HYP_LogVirtOpHistResult (
  SMMUAddr_t    regAddr,
  uint64        uRegVal,
  SMMUResult_t  eRes,
  uint32        uHBufIndex
  )
{
  SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);

  if (aSMMU_HYP_Virtual_Oper_History[uHBufIndex].regAddr == regAddr) {
    aSMMU_HYP_Virtual_Oper_History[uHBufIndex].uRegVal = uRegVal;
    aSMMU_HYP_Virtual_Oper_History[uHBufIndex].eResult = eRes;
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "SMMU Virt: Hist buffer index error");
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
}

/**
  Emulated HLOS write of SMMU register space, logged in the virtualization
  history. Only SMMU_ERR_OUT_OF_RANGE is reported back; other failures read
  as success.

  Original: 0x8572b31c
**/
SMMUResult_t
SMMU_HYP_WriteReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      buf
  )
{
  SMMUResult_t             rc;
  uint32                   uLogIndex;
  SMMU_HYP_OperWithSize_t  eOp;

  uLogIndex = (uint32)-1;

  if (bBUBypassSMMU == TRUE) {
    return SMMU_ERR_OK;
  }

  eOp = (bufSize == 4) ? SMMU_HYP_WRITE32 : SMMU_HYP_WRITE64;
  SMMU_HYP_LogVirtOpHist (regAddr, eOp, buf, SMMU_ERR_RESULT_SIZE, &uLogIndex);

  rc = SMMU_HYP_VirtualizeWriteReg (regAddr, bufSize, buf);

  SMMU_HYP_LogVirtOpHistResult (regAddr, buf, rc, uLogIndex);

  return (rc == SMMU_ERR_OUT_OF_RANGE) ? SMMU_ERR_OUT_OF_RANGE : SMMU_ERR_OK;
}

/**
  Look up which VM and stage 2 context bank serve stream uSID, from the
  device configuration. *pClientVMID is AC_VM_NONE and *puS2CB is NUMCB when
  the stream is not configured.

  Original: 0x8572b3e8
**/
static SMMUResult_t
SMMU_HYP_GetSIDInfo (
  SMMUDeviceId_t      devId,
  uint32              uSID,
  ACVirtualMachineId  *pClientVMID,
  uint32              *puS2CB
  )
{
  uint32                    uInRawSID;
  uint32                    uSIDMaskVal;
  boolean                   bFound;
  uint32                    j;
  uint32                    i;
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  SMMU_HAL_Secure_IDR1_t    idr1Val;
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;

  idr1Val.raw = 0;

  if ((pClientVMID == NULL) || (puS2CB == NULL)) {
    return SMMU_ERR_NULL_POINTER;
  }

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (devId);
  SMMUHAL_GetSecureIDR1 (pSMMUDeviceConfigEntry->baseVirtAddr, &idr1Val);
  *pClientVMID = AC_VM_NONE;
  *puS2CB      = idr1Val.formatted.NUMCB;

  bFound = FALSE;

  for (i = 0; i < idr1Val.formatted.NUMCB; i++) {
    pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[i];
    if ((pSMMUCtxBankConfigEntry->eCBType == 0) || (pSMMUCtxBankConfigEntry->uNumCfgSIDs == 0)) {
      continue;
    }

    for (j = 0; j < pSMMUCtxBankConfigEntry->uNumCfgSIDs; j++) {
      uInRawSID = pSMMUCtxBankConfigEntry->uMaskedSIDs[j];
      if ((uInRawSID & SMMU_HYP_SID_VALID) == 0) {
        continue;
      }

      if ((uSID & SMMU_HYP_SID_MASK_FIELD) != 0) {
        //
        // As in stock, a masked uSID is compared against the raw entry.
        //
        uSIDMaskVal = (uSID & SMMU_HYP_SID_MASK_FIELD) >> 16;
        bFound      = (uInRawSID == (uSID & ~uSIDMaskVal));
      } else if ((uInRawSID & SMMU_HYP_SID_MASK_FIELD) != 0) {
        uSIDMaskVal = (uInRawSID & SMMU_HYP_SID_MASK_FIELD) >> 16;
        bFound      = (((uint16)uSID & (uint16) ~uSIDMaskVal) == (uint16)uInRawSID);
      } else {
        bFound = ((uint16)uInRawSID == (uint16)uSID);
      }

      if (bFound) {
        *pClientVMID = pSMMUCtxBankConfigEntry->clientVMID;
        *puS2CB      = pSMMUCtxBankConfigEntry->uS2NestedCBIndex;
        return SMMU_ERR_OK;
      }
    }
  }

  return SMMU_ERR_OK;
}

/**
  Find the next S2CR from *puIndx on (skipping uSkipIndx) that translates
  through context bank uMatchCBNDX. *puIndx is uNUMSMRG when there is none.

  Original: 0x8572b52c
**/
static SMMUResult_t
SMMU_HYP_GetS2CRiInfo (
  SMMUAddr_t  baseVirtAddr,
  uint32      uNUMSMRG,
  uint32      uSkipIndx,
  uint32      uMatchCBNDX,
  uint32      *puIndx
  )
{
  uint32            i;
  SMMU_HAL_S2CRn_t  s2crVal;

  s2crVal.raw = 0;

  if (puIndx == NULL) {
    return SMMU_ERR_NULL_POINTER;
  }

  for (i = *puIndx; i < uNUMSMRG; i++) {
    if (i == uSkipIndx) {
      continue;
    }

    SMMUHAL_GetS2CRn (baseVirtAddr, i, &s2crVal);

    if ((s2crVal.formatted.TYPE == SMMU_HYP_S2CR_TYPE_TRANSLATION) && (s2crVal.formatted.FIELD == uMatchCBNDX)) {
      *puIndx = i;
      return SMMU_ERR_OK;
    }
  }

  *puIndx = uNUMSMRG;
  return SMMU_ERR_OK;
}
