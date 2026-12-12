/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUVirtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// One 64-bit register value seen as two 32-bit words. The stock code
// indexes it as "buf32[bn]", where bn is the word reached so far (0 or 1).
//
typedef union {
  uint64    u64;
  uint32    u32[2];
} SMMU_HYP_BUF32_t;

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
static uint32  uHistBufIndex;

/* 0x858b0ea8 HYP_ZI */
SMMU_HYP_Virt_Op_t  aSMMU_HYP_Virtual_Oper_History[100];

/* 0x858b1b28 HYP_ZI */
static uint32  uHistBufIndex;

//
// Code
//

// Original: 0x85729b10
boolean
SMMU_HYP_ValidateMaster (
  SMMUAddr_t      regAddr,
  SMMUDeviceId_t  *pSMMUDeviceID
  )
{
  SMMUDeviceId_t  maxDev;
  SMMUAddr_t      regMaster;

  if (!pSMMUDeviceID) {
    return 0;
  }

  maxDev    = SMMU_APPS_TCU;
  regMaster = regAddr & 0xFFFF0000;
  while (regMaster != SMMU_GetDeviceConfigEntry (maxDev)->baseVirtAddr) {
    if ((uint32)++ maxDev >= SMMU_MASTER_DEV_ID_COUNT) {
      return 0;
    }
  }

  *pSMMUDeviceID = maxDev;
  return 1;
}

// Original: 0x85729b70
SMMUResult_t
SMMU_HYP_VirtualizeWriteReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      buf
  )
{
  SMMUAddr_t              uRegVal;
  SMMUResult_t            SIDInfo;
  uint32                  value;
  signed int              value2;
  uint32                  value3;
  uint32                  value4;
  bool                    flag;
  SMMUDeviceId_t          smmuDeviceId;
  uint32                  index2;
  uint32                  cbarS2Val;
  int64                   value5;
  SMMUAddr_t              virtIDR0Val;
  uint32                  lobyte;
  SMMUDeviceId_t          devID;
  int64                   value6;
  uint32                  lobyte2;
  uint32                  index3;
  SMMU_HAL_SMRn_t         smmuHALSMRn;
  uint32                  value7;
  int64                   devId;
  int                     bSize;
  SMMU_HAL_S2CRn_t        s2crVal;
  uint32                  virtIDR1Val;
  uint32                  value8;
  uint32                  cbfrsynra;
  uint32                  index4;
  SMMU_HAL_SMRn_t         smmuHALSMRn2;
  int64                   devId2;
  uint32                  uVirtIDR1Val;
  uint32                  index5;
  SMMU_HAL_SMRn_t         smr2;
  uint8                   raw;
  SMMU_HAL_CBARn_t        cbarVal;
  uint32                  value9;
  char                    formatted;
  uint32                  value10;
  uint32                  unumsmrg;
  SMMUResult_t            S2CRiInfo;
  uint32                  value11;
  uint8                   byteValue;
  char                    type_exid0;
  uint32                  value12;
  uint32                  lobyte3;
  uint8                   byteValue2;
  char                    byteValue3;
  uint32                  uMatchCBNDX;
  uint32                  uMatchCBNDXa;
  SMMUDeviceId_t          baseVirtAddr;
  uint32                  baseVirtAddra;
  boolean                 bClkPwrDomainOn[4];
  uint32                  uBytesToOp;
  SMMU_HYP_BUF32_t        buf32;
  SMMU_HAL_CR0_t          secureCR0;
  uint32                  buf2;
  boolean                 bVirtualize[4];
  SMMUDeviceId_t          pSMMUDeviceID;
  uint32                  s2crIndex;
  uint32                  puS2CB2;
  uint32                  index;
  uint32                  puS2CB;
  uint32                  buf3;
  ACVirtualMachineId      cbar2;
  SMMU_HAL_CBARn_t        cbar;
  SMMU_HAL_SMRn_t         puIndx;
  SMMU_HAL_SMRn_t         smrVal;
  SMMU_HAL_S2CRn_t        pClientVMID;
  SMMU_HAL_SMRn_t         smr;
  SMMU_HAL_S2CRn_t        s2cr;
  SMMU_HAL_Secure_IDR0_t  SecureIdr0;

  uRegVal            = regAddr;
  pSMMUDeviceID      = SMMU_MASTER_DEV_ID_COUNT;
  bVirtualize[0]     = 0;
  buf2               = 0;
  secureCR0.raw      = 0;
  buf32.u64          = 0;
  uBytesToOp         = 0;
  bClkPwrDomainOn[0] = 0;
  if (!SMMU_HYP_ValidateMaster (regAddr, &pSMMUDeviceID) || !SMMU_HYP_ValidateAddrWithinGlbRange (uRegVal)) {
    return SMMU_ERR_OUT_OF_RANGE;
  }

  if (SMMU_IsClockPowerDomainOn (pSMMUDeviceID, bClkPwrDomainOn)) {
    return SMMU_ERR_GENERIC_ERROR;
  }

  if (SMMU_enable_clock (pSMMUDeviceID)) {
    return SMMU_ERR_ENABLE_CLOCK_FAILED;
  }

  value     = 0;
  value2    = bufSize;
  buf32.u64 = buf;
  while (1) {
    if (value >= 2) {
      hyp_log (3u, "SMMU Virt Read: buf32 overflow bn=%d", value);
LABEL_183:
      SIDInfo = SMMU_ERR_GENERIC_ERROR;
      goto LABEL_184;
    }

    SMMU_HYP_ValidateGlbRange (uRegVal, SMMU_HYP_WRITE, bVirtualize, &uBytesToOp);
    if (bVirtualize[0] != 1) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      if (uBytesToOp == 4) {
        SIDInfo            = SMMU_ERR_OK;
        *(_DWORD *)uRegVal = buf32.u32[value];
        uBytesToOp         = 4;
      } else if ((value & 1) != 0) {
        hyp_log (3u, "SMMU Virt Write: buf32 not align bn=%d", value);
        SIDInfo = SMMU_ERR_GENERIC_ERROR;
      } else {
        SIDInfo            = SMMU_ERR_OK;
        *(_QWORD *)uRegVal = buf32.u32[value] | ((uint64)buf32.u32[value + 1] << 32);
        uBytesToOp         = 8;
      }

      goto LABEL_54;
    }

    if ((uint16)uRegVal > 0xFFFu) {
      break;
    }

    if (!(_WORD)uRegVal) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      SMMUHAL_GetSecureCR0 (uRegVal & 0xFFFF0000, &secureCR0);
      secureCR0.raw = secureCR0.raw & 0x200409 | buf32.u32[value] & 0xFFDFFBF6;
      SMMUHAL_SetSecureCR0 (uRegVal & 0xFFFF0000, secureCR0);
      goto LABEL_84;
    }

    value3 = (uint16)uRegVal - 2048;
    value4 = (uint16)uRegVal - 3072;
    if ((value3 >= 0x1FD) && (value4 > 0x1FC)) {
      if (  ((uint32)(uint16)uRegVal - 384 < 5)
         || ((uint32)(uint16)uRegVal - 256 < 0x3D)
         || ((uint32)(uint16)uRegVal - 80 < 9)
         || ((uint16)uRegVal == 76)
         || ((uint32)(uint16)uRegVal - 64 <= 8))
      {
        uBytesToOp = bufSize;
      } else {
        flag = (uint32)(uint16)uRegVal - 120 >= 5
               && (uint32)(uint16)uRegVal - 100 >= 0xD
               && (uint32)(uint16)uRegVal - 176 >= 9
               && (uint32)(uint16)uRegVal - 192 >= 5;
        if (!flag && (bClkPwrDomainOn[0] == 1)) {
          smmuDeviceId = pSMMUDeviceID;
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
          if (uBytesToOp == 4) {
            SIDInfo            = SMMU_ERR_OK;
            *(_DWORD *)uRegVal = buf32.u32[value];
            uBytesToOp         = 4;
          } else if ((value & 1) != 0) {
            hyp_log (3u, "SMMU Exact Write: buf32 not align bn=%d", value);
            SIDInfo = SMMU_ERR_GENERIC_ERROR;
          } else {
            SIDInfo            = SMMU_ERR_OK;
            *(_QWORD *)uRegVal = buf32.u32[value] | ((uint64)buf32.u32[value + 1] << 32);
            uBytesToOp         = 8;
          }

          devID = smmuDeviceId;
          goto LABEL_55;
        }
      }

      goto LABEL_99;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
    value6         = (uint32)pSMMUDeviceID;
    SecureIdr0.raw = 0;
    baseVirtAddra  = uRegVal & 0xFFFF0000;
    SMMUHAL_GetSecureIDR0 (uRegVal & 0xFFFF0000, &SecureIdr0);
    lobyte2 = LOBYTE (numNestedSIDs[value6]);
    if ((uint16)uRegVal < 0xC00u) {
      index4 = value3 >> 2;
      if (value3 >> 2 >= lobyte2) {
        goto LABEL_97;
      }

      smmuHALSMRn2.raw = buf32.u32[value];
      devId2           = (uint32)pSMMUDeviceID;
      s2cr.raw         = 0;
      smr.raw          = 0;
      pClientVMID.raw  = 0;
      smrVal.raw       = 0;
      puIndx.raw       = 0;
      cbar.raw         = 0;
      buf3             = 48;
      cbar2            = AC_VM_LAST;
      index            = 0;
      puS2CB           = 0;
      SMMUHAL_GetSMRn (baseVirtAddra, index4, &smrVal);
      SIDInfo = SMMU_ERR_OK;
      if (smrVal.raw == smmuHALSMRn2.raw) {
        goto LABEL_98;
      }

      SMMUHAL_GetSecureCR0 (baseVirtAddra, (SMMU_HAL_CR0_t *)&smr);
      smrVal.raw = smmuHALSMRn2.raw;
      if ((*(_BYTE *)&smr.formatted.smr_type.type_exid0 & 8) != 0) {
        SMMUHAL_GetS2CRn (baseVirtAddra, index4, &pClientVMID);
        if ((*((_BYTE *)&pClientVMID.formatted + 1) & 4) == 0) {
          goto LABEL_95;
        }
      } else if ((smmuHALSMRn2.raw & 0x80000000) == 0) {
        uVirtIDR1Val = uRegVal & 0xFFFF0000;
LABEL_80:
        index5   = index4;
        smr2.raw = smmuHALSMRn2.raw;
LABEL_96:
        SMMUHAL_SetSMRn_raw (uVirtIDR1Val, index5, smr2);
        goto LABEL_97;
      }

      SMMUHAL_GetSecureIDR1 (baseVirtAddra, (SMMU_HAL_Secure_IDR1_t *)&s2cr);
      SIDInfo = SMMU_HYP_GetSIDInfo ((SMMUDeviceId_t)devId2, smrVal.raw, &cbar2, &puS2CB);
      if (SIDInfo == SMMU_ERR_OK) {
        if ((cbar2 == AC_VM_NONE) || (puS2CB == LOBYTE (s2cr.raw))) {
          hyp_log (3u, "SMMU Virt SMR: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, (uint32)devId2);
LABEL_124:
          SIDInfo = SMMU_ERR_INVALID_PARAM;
          goto LABEL_98;
        }

        SMMUHAL_GetS2CRn (baseVirtAddra, index4, &pClientVMID);
        formatted = (char)pClientVMID.raw;
        if ((pClientVMID.raw & 0x30000) == 0x20000) {
          goto LABEL_95;
        }

        uMatchCBNDX = LOBYTE (pClientVMID.raw);
        SMMUHAL_GetCBARn (baseVirtAddra, LOBYTE (pClientVMID.raw), (SMMU_HAL_CBARn_t *)&puIndx);
        value10 = puIndx.raw & 0x30000;
        if ((puIndx.raw & 0x30000) == 0) {
          if (LOBYTE (puIndx.raw) == cbar2) {
            goto LABEL_95;
          }

          hyp_log (3u, "SMMU Virt: S2: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, (uint32)devId2);
          goto LABEL_124;
        }

        byteValue3 = formatted;
        if (value10 == 196608) {
          SMMUHAL_GetCBARn (baseVirtAddra, *((uint8 *)&puIndx.formatted.smr_type.type_exid0 + 1), &cbar);
          if (LOBYTE (cbar.raw) == cbar2) {
            goto LABEL_95;
          }

          hyp_log (3u, "SMMU Virt: S1/S2: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, (uint32)devId2);
          goto LABEL_124;
        }

        if (value10 == 0x20000) {
          SecureIdr0.raw = 0;
          SMMUHAL_GetSecureIDR0 (baseVirtAddra, &SecureIdr0);
          unumsmrg = LOBYTE (numNestedSIDs[devId2]);
          while (1) {
            S2CRiInfo = SMMU_HYP_GetS2CRiInfo (baseVirtAddra, unumsmrg, index4, uMatchCBNDX, &index);
            value11   = unumsmrg;
            SIDInfo   = S2CRiInfo;
            if (S2CRiInfo) {
              break;
            }

            unumsmrg = value11;
            if (index == value11) {
              goto LABEL_95;
            }

            SMMUHAL_GetS2CRn (baseVirtAddra, index, &pClientVMID);
            SMMUHAL_GetSMRn (baseVirtAddra, index, &smrVal);
            if (  ((*(_WORD *)&pClientVMID.formatted & 0x400) != 0) && (smrVal.raw < 0xFFFF0000)
               || ((*(_WORD *)&pClientVMID.formatted & 0x400) == 0) && ((smrVal.raw & 0x80000000) != 0))
            {
              SIDInfo = SMMU_HYP_GetSIDInfo ((SMMUDeviceId_t)devId2, smrVal.raw, (ACVirtualMachineId *)&buf3, &puS2CB);
              if (SIDInfo) {
                break;
              }

              if (buf3 && (puS2CB != LOBYTE (s2cr.raw)) && (cbar2 == buf3)) {
                uVirtIDR1Val = uRegVal & 0xFFFF0000;
                smrVal.raw   = smmuHALSMRn2.raw;
                goto LABEL_80;
              }

              hyp_log (3u, "SMMU Virt SMR: Invalid SIDi=0x%08x for Dev ID=%d", smrVal.raw, (uint32)devId2);
              goto LABEL_124;
            }

            if (++index > unumsmrg) {
              hyp_log (3u, "SMMU Virt: Unreachable error in writing SMR=0x%0x08x for Dev ID=%d", smrVal.raw, devId2);
              goto LABEL_95;
            }
          }
        } else {
          SIDInfo = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, (SMMUDeviceId_t)devId2, uMatchCBNDX, puIndx.raw);
          if (SIDInfo == SMMU_ERR_OK) {
            if (((*(volatile _DWORD *)0x1FC8000ULL) & 0xFFFFFF00) == 0x30000100) {
              byteValue = ~byteValue3;
            } else {
              byteValue = cbar2;
            }

            puIndx.raw = puIndx.raw & 0xFF0C0000 | byteValue | ((uint8)puS2CB << 8) | 0x30000;
            SMMUHAL_SetCBARn (baseVirtAddra, uMatchCBNDX, (SMMU_HAL_CBARn_t)puIndx.raw);
LABEL_95:
            smr2.raw     = smrVal.raw;
            uVirtIDR1Val = uRegVal & 0xFFFF0000;
            index5       = index4;
            goto LABEL_96;
          }
        }
      }
    } else {
      index3 = value4 >> 2;
      if (value4 >> 2 >= lobyte2) {
        goto LABEL_97;
      }

      smmuHALSMRn.raw = buf32.u32[value];
      value7          = uRegVal & 0xFFFF0000;
      devId           = (uint32)pSMMUDeviceID;
      s2cr.raw        = 0;
      smr.raw         = 0;
      pClientVMID.raw = 0;
      smrVal.raw      = 0;
      puIndx.raw      = 0;
      cbar.raw        = 0;
      buf3            = 0;
      cbar2           = AC_VM_NONE;
      index           = 48;
      puS2CB          = 48;
      s2crIndex       = 0;
      puS2CB2         = 0;
      SMMUHAL_GetS2CRn (baseVirtAddra, index3, (SMMU_HAL_S2CRn_t *)&smr);
      SIDInfo = SMMU_ERR_OK;
      if (smr.raw != smmuHALSMRn.raw) {
        SIDInfo = SMMU_HYP_VirtualizeIDR1 (uRegVal, &buf3);
        if (SIDInfo == SMMU_ERR_OK) {
          bSize    = HIWORD (smmuHALSMRn.raw) & 3;
          smr.raw  = smmuHALSMRn.raw;
          s2cr.raw = buf3;
          if ((uint32)(bSize - 1) < 2) {
            s2crVal.raw = smmuHALSMRn.raw & 0xFFFCFFFF | 0x20000;
            smr.raw     = (uint32)s2crVal.raw;
            goto LABEL_64;
          }

          if (bSize || (LOBYTE (smmuHALSMRn.raw) >= (uint32)(uint8)buf3)) {
            hyp_log (3u, "SMMU Virt: Invalid S2CRn value=0x%08x for Dev ID=%d", smmuHALSMRn.raw, (uint32)devId);
            goto LABEL_124;
          }

          SMMUHAL_GetSecureIDR1 (baseVirtAddra, (SMMU_HAL_Secure_IDR1_t *)&s2cr);
          SMMUHAL_GetSMRn (baseVirtAddra, index3, &smrVal);
          if (  (((*(_WORD *)&smr.formatted.smr_type.type_exid0 & 0x400) == 0) || (smrVal.raw >= 0xFFFF0000))
             && (((*(_WORD *)&smr.formatted.smr_type.type_exid0 & 0x400) != 0) || ((smrVal.raw & 0x80000000) == 0)))
          {
            goto LABEL_173;
          }

          SIDInfo = SMMU_HYP_GetSIDInfo ((SMMUDeviceId_t)devId, smrVal.raw, (ACVirtualMachineId *)&puS2CB, &puS2CB2);
          if (SIDInfo == SMMU_ERR_OK) {
            if (!puS2CB || (puS2CB2 == LOBYTE (s2cr.raw))) {
              hyp_log (3u, "SMMU Virt S2CR: Invalid SID=0x%08x for Dev ID=%d", smrVal.raw, (uint32)devId);
              goto LABEL_124;
            }

            type_exid0   = (char)smr.raw;
            uMatchCBNDXa = LOBYTE (smr.raw);
            SMMUHAL_GetCBARn (baseVirtAddra, LOBYTE (smr.raw), &cbar);
            value12 = cbar.raw & 0x30000;
            if ((cbar.raw & 0x30000) == 0) {
              value7 = uRegVal & 0xFFFF0000;
              if (LOBYTE (cbar.raw) == puS2CB) {
                goto LABEL_173;
              }

              hyp_log (3u, "SMMU Virt: S2: Invalid S2CR=0x%08x for Dev ID=%d", smr.raw, (uint32)devId);
              goto LABEL_124;
            }

            if (value12 == 196608) {
              value7 = uRegVal & 0xFFFF0000;
              SMMUHAL_GetCBARn (
                baseVirtAddra,
                *((uint8 *)&cbar.formatted.cbar_type.type_s1 + 1),
                (SMMU_HAL_CBARn_t *)&cbar2
                );
              if ((uint8)cbar2 == puS2CB) {
                goto LABEL_173;
              }

              hyp_log (3u, "SMMU Virt: S1/S2: Invalid S2CR=0x%08x for Dev ID=%d", smr.raw, (uint32)devId);
              goto LABEL_124;
            }

            if (value12 == 0x20000) {
              SecureIdr0.raw = 0;
              SMMUHAL_GetSecureIDR0 (baseVirtAddra, &SecureIdr0);
              lobyte3 = LOBYTE (numNestedSIDs[devId]);
              while (1) {
                SIDInfo = SMMU_HYP_GetS2CRiInfo (baseVirtAddra, lobyte3, index3, uMatchCBNDXa, &s2crIndex);
                if (SIDInfo) {
                  break;
                }

                if (s2crIndex == lobyte3) {
                  goto LABEL_179;
                }

                SMMUHAL_GetS2CRn (baseVirtAddra, s2crIndex, &pClientVMID);
                SMMUHAL_GetSMRn (baseVirtAddra, s2crIndex, &puIndx);
                if (  ((*(_WORD *)&pClientVMID.formatted & 0x400) != 0) && (puIndx.raw < 0xFFFF0000)
                   || ((*(_WORD *)&pClientVMID.formatted & 0x400) == 0) && ((puIndx.raw & 0x80000000) != 0))
                {
                  SIDInfo = SMMU_HYP_GetSIDInfo ((SMMUDeviceId_t)devId, puIndx.raw, (ACVirtualMachineId *)&index, &puS2CB2);
                  if (SIDInfo) {
                    break;
                  }

                  if (index && (puS2CB2 != LOBYTE (s2cr.raw)) && (puS2CB == index)) {
LABEL_179:
                    s2crVal.raw = (uint32)smr.raw;
                    virtIDR1Val = uRegVal & 0xFFFF0000;
                    goto LABEL_65;
                  }

                  hyp_log (3u, "SMMU Virt S2CR: Invalid SIDi=0x%08x for Dev ID=%d", puIndx.raw, (uint32)devId);
                  goto LABEL_124;
                }

                if (++s2crIndex > lobyte3) {
                  hyp_log (3u, "SMMU Virt: Unreachable error in writing S2CR=0x%0x08x for Dev ID=%d", smr.raw, devId);
                  value7 = uRegVal & 0xFFFF0000;
                  goto LABEL_173;
                }
              }
            } else {
              value7  = uRegVal & 0xFFFF0000;
              SIDInfo = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, (SMMUDeviceId_t)devId, uMatchCBNDXa, cbar.raw);
              if (SIDInfo == SMMU_ERR_OK) {
                if (((*(volatile _DWORD *)0x1FC8000ULL) & 0xFFFFFF00) == 0x30000100) {
                  byteValue2 = ~type_exid0;
                } else {
                  byteValue2 = puS2CB;
                }

                cbar.raw = cbar.raw & 0xFF0C0000 | byteValue2 | ((uint8)puS2CB2 << 8) | 0x30000;
                SMMUHAL_SetCBARn (baseVirtAddra, uMatchCBNDXa, cbar);
LABEL_173:
                s2crVal.raw = (uint32)smr.raw;
LABEL_64:
                virtIDR1Val = value7;
LABEL_65:
                SMMUHAL_SetS2CRn (virtIDR1Val, index3, s2crVal);
LABEL_97:
                SIDInfo = SMMU_ERR_OK;
              }
            }
          }
        }
      }
    }

LABEL_98:
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
    if (SIDInfo) {
      goto LABEL_184;
    }

LABEL_99:
    if (uBytesToOp >= bufSize) {
      value9 = bufSize;
    } else {
      value9 = uBytesToOp;
    }

    value2    -= value9;
    uRegVal   += value9;
    value     += value9 >> 2;
    uBytesToOp = value9;
    if (value2 <= 0) {
      SIDInfo = SMMU_ERR_OK;
      goto LABEL_184;
    }
  }

  if ((uint16)uRegVal >> 13) {
    if ((uint16)uRegVal >> 12 > 6u) {
      hyp_log (3u, "SMMU Virt: Illegal write for reg addr=0x%08x", uRegVal);
      goto LABEL_183;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
    if ((uint16)uRegVal == 24576) {
      SMMUHAL_SetMicroMMUCtrl (uRegVal & 0xFFFF0000, *(SMMU_HAL_MICRO_MMU_CTRL_t *)&buf32.u32[value]);
    } else if (uBytesToOp == 4) {
      if (*(_DWORD *)uRegVal != buf32.u32[value]) {
        *(_DWORD *)uRegVal = buf32.u32[value];
      }
    } else if ((*(_QWORD *)uRegVal != buf) && (uBytesToOp == 8)) {
      *(_QWORD *)uRegVal = buf;
    }

    goto LABEL_84;
  }

  if ((uint32)(uint16)uRegVal - 4096 > 0x1FC) {
    value8 = (uint16)uRegVal - 5120;
    if (value8 > 0x1FC) {
      goto LABEL_99;
    }

    if (((*(volatile _DWORD *)0x1FC8000ULL) & 0xFFFFFF00) == 0x30000100) {
      cbfrsynra = (uint16)buf32.u32[value];
    } else {
      cbfrsynra = buf32.u32[value];
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
    SMMUHAL_SetCBFRSYNRAn (uRegVal & 0xFFFF0000, value8 >> 2, cbfrsynra);
LABEL_84:
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
    goto LABEL_99;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
  SMMU_HYP_VirtualizeIDR1 (uRegVal, &buf2);
  SIDInfo = SMMU_ERR_OK;
  index2  = ((uint32)(uint16)uRegVal - 4096) >> 2;
  if (index2 >= (uint8)buf2) {
    goto LABEL_54;
  }

  cbarS2Val       = buf32.u32[value];
  value5          = (uint32)pSMMUDeviceID;
  s2cr.raw        = 0;
  pClientVMID.raw = 48;
  smr.raw         = 0;
  smrVal.raw      = 0;
  puIndx.raw      = 0;
  if ((cbarS2Val & 0x30000) != 0x10000) {
    hyp_log (3u, "SMMU Virt: Invalid CBARn value=0x%08x for Dev ID=%d", cbarS2Val, pSMMUDeviceID);
    SIDInfo = SMMU_ERR_INVALID_PARAM;
    goto LABEL_54;
  }

  virtIDR0Val    = uRegVal & 0xFFFF0000;
  SecureIdr0.raw = 0;
  SMMUHAL_GetSecureIDR0 (uRegVal & 0xFFFF0000, &SecureIdr0);
  baseVirtAddr = (int)value5;
  lobyte       = LOBYTE (numNestedSIDs[value5]);
  while (2) {
    SIDInfo = SMMU_HYP_GetS2CRiInfo (virtIDR0Val, lobyte, lobyte, index2, (uint32 *)&puIndx);
    if (SIDInfo) {
      goto LABEL_54;
    }

    if (puIndx.raw == lobyte) {
      SMMUHAL_SetCBARn (virtIDR0Val, index2, (SMMU_HAL_CBARn_t)cbarS2Val);
      goto LABEL_111;
    }

    SMMUHAL_GetS2CRn (virtIDR0Val, puIndx.raw, &s2cr);
    SMMUHAL_GetSMRn (virtIDR0Val, puIndx.raw, &smr);
    if (  (((*(_WORD *)&s2cr.formatted & 0x400) == 0) || (smr.raw >= 0xFFFF0000))
       && (((*(_WORD *)&s2cr.formatted & 0x400) != 0) || ((smr.raw & 0x80000000) == 0)))
    {
      if (++puIndx.raw <= lobyte) {
        continue;
      }

      hyp_log (3u, "SMMU Virt: Unreachable error in writing CBAR=0x%0x08x for Dev ID=%d", cbarS2Val, baseVirtAddr);
LABEL_111:
      SIDInfo = SMMU_ERR_OK;
      goto LABEL_54;
    }

    break;
  }

  SIDInfo = SMMU_HYP_GetSIDInfo (baseVirtAddr, smr.raw, (ACVirtualMachineId *)&pClientVMID, (uint32 *)&smrVal);
  if (SIDInfo == SMMU_ERR_OK) {
    SIDInfo = SMMU_HYP_SetVirtBuffer (SMMU_VBUFFER_CBAR, baseVirtAddr, index2, cbarS2Val);
    if (SIDInfo == SMMU_ERR_OK) {
      if (((*(volatile _DWORD *)0x1FC8000ULL) & 0xFFFFFF00) == 0x30000100) {
        raw = -1 - index2;
      } else {
        raw = pClientVMID.raw;
      }

      cbarVal.raw = cbarS2Val & 0xFF0C0000 | raw | (LOBYTE (smrVal.raw) << 8) | 0x30000;
      SMMUHAL_SetCBARn (virtIDR0Val, index2, cbarVal);
    }
  }

LABEL_54:
  devID = pSMMUDeviceID;
LABEL_55:
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
  if (SIDInfo == SMMU_ERR_OK) {
    goto LABEL_99;
  }

LABEL_184:
  SMMU_memory_barrier ();
  if (SMMU_disable_clock (pSMMUDeviceID)) {
    return SMMU_ERR_DISABLE_CLOCK_FAILED;
  }

  return SIDInfo;
}

// Original: 0x8572a93c
boolean
SMMU_HYP_ValidateAddrWithinGlbRange (
  SMMUAddr_t  regAddr
  )
{
  SMMUAddr_t  regOffset;
  boolean     result;

  regOffset = regAddr & 0xF000;
  result    = 1;
  if ((regOffset >= 0x5000) && (regOffset != 24576)) {
    hyp_log (3u, "SMMU Virt: SMMU register address 0x%08x out of range", regAddr);
    return 0;
  }

  return result;
}

// Original: 0x8572a980
boolean
SMMU_HYP_ValidateGlbRange (
  SMMUAddr_t       regAddr,
  SMMU_HYP_Oper_t  eOp,
  boolean          *bVirtualize,
  uint32           *uBytesToOp
  )
{
  int  value;

  *bVirtualize = 0;
  *uBytesToOp  = 4;
  if ((uint16)regAddr >= 0x5000u) {
    if ((regAddr & 0xF000) != 0x6000) {
      return regAddr;
    }

    *bVirtualize = 0;
    *uBytesToOp  = 4;
    if (  ((uint16)regAddr == 24600)
       || ((uint16)regAddr == 24656)
       || ((uint16)regAddr == 27148)
       || ((uint32)(uint16)regAddr - 27392 < 0x25))
    {
      return regAddr;
    }

    if ((uint16)regAddr > 0x695Fu) {
      if ((uint16)regAddr != 27632) {
        value = 26976;
LABEL_44:
        if ((uint16)regAddr != value) {
          goto LABEL_46;
        }
      }
    } else if ((uint16)regAddr != 24584) {
      value = 26944;
      goto LABEL_44;
    }

    *uBytesToOp = 8;
    goto LABEL_46;
  }

  if ((uint16)regAddr > 0xFFFu) {
    if (!((uint16)regAddr >> 13)) {
      *bVirtualize = 0;
      *uBytesToOp  = 4;
      if (  ((uint32)(uint16)regAddr - 4096 <= 0x1FC)
         || ((uint32)(uint16)regAddr - 5120 < 0x1FD) && ((*(volatile uint32 *)0x1FC8000ULL) >> 8 == 3145729))
      {
        goto LABEL_47;
      }
    }

    return regAddr;
  }

  *bVirtualize = 0;
  *uBytesToOp  = 4;
  if (((uint16)regAddr | 4) == 0x24) {
    goto LABEL_4;
  }

  if (((uint32)(uint16)regAddr - 2048 >= 0x1FD) && ((uint32)(uint16)regAddr - 3072 > 0x1FC)) {
    if (((uint16)regAddr == 16) || ((uint16)regAddr == 8)) {
      return regAddr;
    }

    if ((_WORD)regAddr) {
      if (  ((uint32)(uint16)regAddr - 384 < 5)
         || ((uint32)(uint16)regAddr - 64 < 9)
         || ((uint32)(uint16)regAddr - 80 <= 8))
      {
        if (((uint16)regAddr == 384) || ((uint16)regAddr == 64)) {
          *uBytesToOp = 8;
        }

        goto LABEL_47;
      }

      if (((uint16)regAddr == 128) || ((uint32)(uint16)regAddr - 136 <= 0x14)) {
        goto LABEL_4;
      }

      if (  ((uint32)(uint16)regAddr - 40 < 0x15)
         || ((uint16)regAddr == 116)
         || ((uint16)regAddr == 392)
         || ((uint32)(uint16)regAddr - 4048 < 0x2D)
         || ((uint16)regAddr == 76))
      {
        return regAddr;
      }

      if ((uint16)regAddr == 132) {
LABEL_4:
        if (eOp == SMMU_HYP_READ) {
          goto LABEL_47;
        }

        return regAddr;
      }

      if (  ((uint32)(uint16)regAddr - 192 >= 5)
         && ((uint32)(uint16)regAddr - 176 >= 9)
         && ((uint32)(uint16)regAddr - 100 >= 0xD)
         && ((uint32)(uint16)regAddr - 120 > 4))
      {
        if ((uint32)(uint16)regAddr - 256 <= 0x3C) {
          *uBytesToOp = 8;
          if (eOp == SMMU_HYP_WRITE) {
            goto LABEL_47;
          }
        }

        return regAddr;
      }
    }
  }

LABEL_46:
  if (eOp == SMMU_HYP_WRITE) {
LABEL_47:
    *bVirtualize = 1;
  }

  return regAddr;
}

// Original: 0x8572abd4
SMMUResult_t
SMMU_HYP_VirtualizeIDR1 (
  SMMUAddr_t  regAddr,
  uint32      *buf
  )
{
  SMMUAddr_t              regMaster;
  SMMU_HAL_Secure_IDR1_t  idr1Val;
  char                    byteValue;
  int                     lobyte;
  SMMU_HAL_CBARn_t        cbar;
  SMMU_HAL_Secure_IDR1_t  SecureIdr1;

  SecureIdr1.raw = 0;
  cbar.raw       = 0;
  if (!buf) {
    return SMMU_ERR_NULL_POINTER;
  }

  regMaster = regAddr & 0xFFFF0000;
  SMMUHAL_GetSecureIDR1 (regAddr & 0xFFFF0000, &SecureIdr1);
  idr1Val.raw = SecureIdr1.raw;
  byteValue   = 0;
  if (SecureIdr1.raw) {
    lobyte = LOBYTE (SecureIdr1.raw) + 1;
    do {
      SMMUHAL_GetCBARn (regMaster, lobyte - 2, &cbar);
      --lobyte;
      byteValue += LOBYTE (cbar.raw) != 0 && (cbar.raw & 0x30000) == 0;
    } while (lobyte > 1);

    idr1Val.raw = SecureIdr1.raw;
  }

  SecureIdr1.raw = idr1Val.raw & 0xFFFFFF00 | (uint8)(*(_BYTE *)&idr1Val.formatted - byteValue);
  *buf           = SecureIdr1.raw;
  return SMMU_ERR_OK;
}

// Original: 0x8572acac
SMMUResult_t
SMMU_HYP_ReadReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      *buf
  )
{
  SMMUResult_t             ret;
  SMMU_HYP_OperWithSize_t  eOp;
  SMMUResult_t             VirtBuffer;
  uint32                   value;
  SMMUAddr_t               baseVirtAddr;
  signed int               value2;
  SMMU_HAL_Secure_IDR0_t   *smmuHALSecureIDR0;
  int64                    value3;
  int64                    value4;
  uint32                   value5;
  int64                    hidword;
  int64                    value6;
  uint32                   n;
  SMMUDeviceId_t           devId;
  uint32                   *puVirtBuffVal;
  SMMUDeviceId_t           eDev;
  uint16                   value7;
  SMMUDeviceId_t           devID;
  char                     bVirt;
  int64                    value8;
  uint64                   prevBufVal;
  uint32                   value9;
  uint32                   uHBufIndex;
  uint32                   uBytesToOp;
  SMMU_HYP_BUF32_t         buf32;
  uint32                   cbfrsynra;
  boolean                  bVirtualize[4];
  uint32                   buf2;
  SMMUDeviceId_t           pSMMUDeviceID;
  SMMU_HAL_Secure_IDR0_t   SecureIdr0;

  uHBufIndex = -1;
  if (bBUBypassSMMU == 1) {
    return SMMU_ERR_OK;
  }

  if (bufSize == 4) {
    eOp = SMMU_HYP_READ32;
  } else {
    eOp = SMMU_HYP_READ64;
  }

  if (!buf) {
    ret = SMMU_ERR_NULL_POINTER;
    SMMU_HYP_LogVirtOpHist (regAddr, eOp, 0, SMMU_ERR_NULL_POINTER, &uHBufIndex);
    return ret;
  }

  secure_memset (buf, 0, bufSize);
  SMMU_HYP_LogVirtOpHist (regAddr, eOp, *buf, SMMU_ERR_RESULT_SIZE, &uHBufIndex);
  buf2           = 0;
  pSMMUDeviceID  = SMMU_MASTER_DEV_ID_COUNT;
  bVirtualize[0] = 0;
  cbfrsynra      = 0;
  buf32.u64      = 0;
  uBytesToOp     = 0;
  if (!SMMU_HYP_ValidateMaster (regAddr, &pSMMUDeviceID) || !SMMU_HYP_ValidateAddrWithinGlbRange (regAddr)) {
    VirtBuffer = SMMU_ERR_OUT_OF_RANGE;
    goto LABEL_12;
  }

  if (SMMU_enable_clock (pSMMUDeviceID)) {
    VirtBuffer = SMMU_ERR_ENABLE_CLOCK_FAILED;
    goto LABEL_12;
  }

  value        = 0;
  baseVirtAddr = regAddr;
  value2       = bufSize;
  while (1) {
    if (value >= 2) {
      hyp_log (3u, "SMMU Virt Read: buf32 overflow bn=%d", value);
      goto LABEL_55;
    }

    SMMU_HYP_ValidateGlbRange (baseVirtAddr, SMMU_HYP_READ, bVirtualize, &uBytesToOp);
    if (bVirtualize[0] != 1) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      value5 = uBytesToOp;
      if (uBytesToOp == 4) {
        LODWORD (hidword) = *(_DWORD *)baseVirtAddr;
        value6            = value;
      } else {
        value5       = 8;
        value6       = 1;
        hidword      = HIDWORD (*(_QWORD *)baseVirtAddr);
        buf32.u32[0] = (uint32)*(_QWORD *)baseVirtAddr;
      }

      eDev              = pSMMUDeviceID;
      buf32.u32[value6] = hidword;
      uBytesToOp        = value5;
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, eDev, 0, 0);
      goto LABEL_49;
    }

    if ((uint16)baseVirtAddr <= 0xFFFu) {
      if ((uint16)baseVirtAddr == 36) {
        SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
        VirtBuffer = SMMU_HYP_VirtualizeIDR1 (baseVirtAddr, &buf32.u32[value]);
        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
        if (VirtBuffer) {
          goto LABEL_56;
        }
      } else {
        if ((uint16)baseVirtAddr == 32) {
          SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
          smmuHALSecureIDR0 = (SMMU_HAL_Secure_IDR0_t *)&buf32.u32[value];
          value3            = (uint32)pSMMUDeviceID;
          SecureIdr0.raw    = 0;
          if (smmuHALSecureIDR0) {
            SMMUHAL_GetSecureIDR0 (baseVirtAddr & 0xFFFF0000, &SecureIdr0);
            value4                 = value3;
            LODWORD (value3)       = pSMMUDeviceID;
            VirtBuffer             = SMMU_ERR_OK;
            SecureIdr0.raw         = SecureIdr0.raw & 0xCFFFFF00 | LOBYTE (numNestedSIDs[value4]);
            smmuHALSecureIDR0->raw = SecureIdr0.raw;
          } else {
            VirtBuffer = SMMU_ERR_NULL_POINTER;
          }

          devID = (int)value3;
          goto LABEL_48;
        }

        if (  ((uint32)(uint16)baseVirtAddr - 128 < 0x1D)
           || ((uint32)(uint16)baseVirtAddr - 384 < 5)
           || ((uint32)(uint16)baseVirtAddr - 64 < 9)
           || ((uint32)(uint16)baseVirtAddr - 80 <= 8))
        {
          secure_memset (&buf32, 0, bufSize);
          uBytesToOp = bufSize;
        }
      }

      goto LABEL_49;
    }

    if ((uint16)baseVirtAddr >> 13) {
      break;
    }

    if ((uint32)(uint16)baseVirtAddr - 4096 <= 0x1FC) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      SMMU_HYP_VirtualizeIDR1 (baseVirtAddr, &buf2);
      VirtBuffer = SMMU_ERR_OK;
      n          = ((uint32)(uint16)baseVirtAddr - 4096) >> 2;
      if (n < (uint8)buf2) {
        devId          = pSMMUDeviceID;
        SecureIdr0.raw = 0;
        puVirtBuffVal  = &buf32.u32[value];
        SMMUHAL_GetCBARn (baseVirtAddr & 0xFFFF0000, n, (SMMU_HAL_CBARn_t *)&SecureIdr0);
        if ((BYTE2 (SecureIdr0.raw) & 3u) - 2 >= 2) {
          if ((SecureIdr0.raw & 0x30000) != 0) {
            VirtBuffer     = SMMU_ERR_OK;
            *puVirtBuffVal = SecureIdr0.raw;
          } else {
            hyp_log (3u, "SMMU Virt: Invalid access to CBAR%d for Dev ID=%d", n, devId);
            VirtBuffer = SMMU_ERR_INVALID_PARAM;
          }
        } else {
          VirtBuffer = SMMU_HYP_GetVirtBuffer (SMMU_VBUFFER_CBAR, devId, n, puVirtBuffVal);
        }
      }

      devID = pSMMUDeviceID;
LABEL_48:
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
      if (VirtBuffer) {
        goto LABEL_56;
      }

      goto LABEL_49;
    }

    if ((uint32)(uint16)baseVirtAddr - 5120 <= 0x1FC) {
      SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      SMMUHAL_GetCBFRSYNRAn (baseVirtAddr & 0xFFFF0000, ((uint32)(uint16)baseVirtAddr - 5120) >> 2, &cbfrsynra);
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, pSMMUDeviceID, 0, 0);
      value7           = cbfrsynra;
      buf32.u32[value] = cbfrsynra;
      if ((*(volatile _DWORD *)0x1FC8000ULL) >> 8 == 3145729) {
        buf32.u32[value] = value7;
      }
    }

LABEL_49:
    bVirt      = 32 * value;
    value8     = buf32.u32[value];
    prevBufVal = *buf;
    if (uBytesToOp >= bufSize) {
      value9 = bufSize;
    } else {
      value9 = uBytesToOp;
    }

    value2       -= value9;
    baseVirtAddr += value9;
    uBytesToOp    = value9;
    value        += value9 >> 2;
    *buf          = (value8 << bVirt) | prevBufVal;
    if (value2 <= 0) {
      VirtBuffer = SMMU_ERR_OK;
      goto LABEL_56;
    }
  }

  hyp_log (3u, "SMMU Virt: Illegal read for reg addr=0x%08x", baseVirtAddr);
LABEL_55:
  VirtBuffer = SMMU_ERR_GENERIC_ERROR;
LABEL_56:
  if (SMMU_disable_clock (pSMMUDeviceID)) {
    VirtBuffer = SMMU_ERR_DISABLE_CLOCK_FAILED;
  }

LABEL_12:
  SMMU_HYP_LogVirtOpHistResult (regAddr, *buf, VirtBuffer, uHBufIndex);
  return 4 * (VirtBuffer == SMMU_ERR_OUT_OF_RANGE);
}

// Original: 0x8572b1ac
void
SMMU_HYP_LogVirtOpHist (
  SMMUAddr_t               regAddr,
  SMMU_HYP_OperWithSize_t  eOp,
  uint64                   uRegVal,
  SMMUResult_t             eRes,
  uint32                   *puHBufIndex
  )
{
  int                 cpu;
  uint32              uHistBufIndex2;
  SMMU_HYP_Virt_Op_t  *smmuHYPVirtOp;
  uint32              uHistBufIndex3;

  if (puHBufIndex) {
    SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
    if (!(uHistBufIndex % 0x64)) {
      uHistBufIndex = 0;
    }

    cpu                     = hyp_current_cpu ();
    uHistBufIndex2          = uHistBufIndex;
    smmuHYPVirtOp           = &aSMMU_HYP_Virtual_Oper_History[uHistBufIndex];
    smmuHYPVirtOp->regAddr  = regAddr;
    smmuHYPVirtOp->eOpWSize = eOp;
    *puHBufIndex            = uHistBufIndex2;
    uHistBufIndex3          = uHistBufIndex;
    smmuHYPVirtOp->uCpuId   = cpu;
    smmuHYPVirtOp->uRegVal  = uRegVal;
    smmuHYPVirtOp->eResult  = eRes;
    uHistBufIndex           = uHistBufIndex3 + 1;
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
  } else {
    hyp_log (3u, "SMMU Virt: NULL hist buffer index pointer");
  }
}

// Original: 0x8572b290
void
SMMU_HYP_LogVirtOpHistResult (
  SMMUAddr_t    regAddr,
  uint64        uRegVal,
  SMMUResult_t  eRes,
  uint32        uHBufIndex
  )
{
  SMMU_HYP_Virt_Op_t  *smmuHYPVirtOp;

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
  smmuHYPVirtOp = &aSMMU_HYP_Virtual_Oper_History[uHBufIndex];
  if (smmuHYPVirtOp->regAddr == regAddr) {
    smmuHYPVirtOp->uRegVal = uRegVal;
    smmuHYPVirtOp->eResult = eRes;
  } else {
    hyp_log (3u, "SMMU Virt: Hist buffer index error");
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS, SMMU_APPS_TCU, 0, 0);
}

// Original: 0x8572b31c
SMMUResult_t
SMMU_HYP_WriteReg (
  SMMUAddr_t  regAddr,
  uint32      bufSize,
  uint64      buf
  )
{
  SMMU_HYP_OperWithSize_t  eOp;
  SMMUResult_t             rc;
  _BOOL4                   uLogIndex;
  uint32                   puHBufIndex;

  puHBufIndex = -1;
  if (bBUBypassSMMU == 1) {
    return SMMU_ERR_OK;
  }

  if (bufSize == 4) {
    eOp = SMMU_HYP_WRITE32;
  } else {
    eOp = SMMU_HYP_WRITE64;
  }

  SMMU_HYP_LogVirtOpHist (regAddr, eOp, buf, SMMU_ERR_RESULT_SIZE, &puHBufIndex);
  rc        = SMMU_HYP_VirtualizeWriteReg (regAddr, bufSize, buf);
  uLogIndex = rc == SMMU_ERR_OUT_OF_RANGE;
  SMMU_HYP_LogVirtOpHistResult (regAddr, buf, rc, puHBufIndex);
  return 4 * uLogIndex;
}

// Original: 0x8572b3e8
SMMUResult_t
SMMU_HYP_GetSIDInfo (
  SMMUDeviceId_t      devId,
  uint32              uSID,
  ACVirtualMachineId  *pClientVMID,
  uint32              *puS2CB
  )
{
  SMMUResult_t             result;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  uint64                   raw_low;
  uint64                   value;
  uint32                   *uMaskedSIDs;
  uint32                   value2;
  uint32                   *ptr;
  uint32                   value3;
  SMMU_HAL_Secure_IDR1_t   idr1Val;

  result      = SMMU_ERR_NULL_POINTER;
  idr1Val.raw = 0;
  if (pClientVMID && puS2CB) {
    DeviceConfigEntry = SMMU_GetDeviceConfigEntry (devId);
    SMMUHAL_GetSecureIDR1 (DeviceConfigEntry->baseVirtAddr, &idr1Val);
    raw_low      = LOBYTE (idr1Val.raw);
    *pClientVMID = AC_VM_NONE;
    *puS2CB      = raw_low;
    if ((_DWORD)raw_low) {
      value       = 0;
      uMaskedSIDs = DeviceConfigEntry->ctxBankConfigEntry[0].uMaskedSIDs;
      do {
        if (*(uMaskedSIDs - 2) && *((_WORD *)uMaskedSIDs - 1)) {
          value2 = 0;
          ptr    = uMaskedSIDs;
          do {
            value3 = *ptr;
            if ((*ptr & 0x80000000) != 0) {
              if ((uSID & 0x7FFF0000) != 0) {
                if (value3 == (uSID & ~((uSID & 0x7FFF0000) >> 16))) {
                  goto LABEL_19;
                }
              } else if ((value3 & 0x7FFF0000) != 0) {
                if ((((HIWORD (value3) | 0x8000) ^ 0x7FFF) & (uint16)uSID) == (uint16)value3) {
                  goto LABEL_19;
                }
              } else if ((uint16)*ptr == (uint16)uSID) {
LABEL_19:
                *pClientVMID = *(uMaskedSIDs - 4);
                *puS2CB      = *((uint8 *)uMaskedSIDs - 4);
                return SMMU_ERR_OK;
              }
            }

            ++value2;
            ++ptr;
          } while (value2 < *((uint16 *)uMaskedSIDs - 1));
        }

        ++value;
        uMaskedSIDs += 36;
      } while (value < raw_low);
    }

    return SMMU_ERR_OK;
  }

  return result;
}

// Original: 0x8572b52c
SMMUResult_t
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
  if (!puIndx) {
    return SMMU_ERR_NULL_POINTER;
  }

  for (i = *puIndx; i < uNUMSMRG; ++i) {
    if (i != uSkipIndx) {
      SMMUHAL_GetS2CRn (baseVirtAddr, i, &s2crVal);
      if (((s2crVal.raw & 0x30000) == 0) && (LOBYTE (s2crVal.raw) == uMatchCBNDX)) {
        uNUMSMRG = i;
        break;
      }
    }
  }

  *puIndx = uNUMSMRG;
  return SMMU_ERR_OK;
}
