/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/HALSMMU.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static uint32_t  SMMUHAL_GetMaxOAS_IDR_OAS2Size[6];

/* 0x85745c6c HYP_CODE1 */
static uint32_t  SMMUHAL_GetMaxOAS_IDR_OAS2Size[6] = { 0x20, 0x24, 0x28, 0x2a, 0x2c, 0x30 };

//
// Code
//

/**
  Offset of context bank 0 from the SMMU base: page size times the number of
  global pages, both from one read of SMMU_IDR1. Stock inlines this
  everywhere (DWARF: uIDR1Val, uPageSize, uNumPage).
**/
static inline __attribute__ ((always_inline)) uint32
SMMU_HAL_CTX_BANK0_OFFSET (
  uint32  baseAddr
  )
{
  uint32  uIDR1Val;
  uint32  uPageSize;
  uint32  uNumPage;

  uIDR1Val  = *(volatile uint32 *)(baseAddr + 0x24);
  uPageSize = (((int)uIDR1Val >> 31) & 0xF000) + 0x1000;
  uNumPage  = 2u << ((uIDR1Val >> 28) & 7);
  return uPageSize * uNumPage;
}

// Original: 0x85726f1c
uint32
SMMU_HAL_IN (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset
  )
{
  return *(volatile uint32 *)(reg_space_base + smmu_base + offset);
}

// Original: 0x85726f2c
void
SMMU_HAL_OUT (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset,
  uint32  value
  )
{
  *(volatile uint32 *)(reg_space_base + smmu_base + offset) = value;
}

// Original: 0x85726f3c
uint64
SMMU_HAL_IN64 (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset
  )
{
  return *(volatile uint64 *)(reg_space_base + smmu_base + offset);
}

// Original: 0x85726f4c
void
SMMU_HAL_OUT64 (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset,
  uint64  value
  )
{
  *(volatile uint64 *)(reg_space_base + smmu_base + offset) = value;
}

// Original: 0x85726f5c
SMMUResult_t
SMMUHAL_GetNMRR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *nmrr
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *nmrr  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 60);
  return SMMU_ERR_OK;
}

// Original: 0x85726f98
SMMUResult_t
SMMUHAL_GetPRRR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *prrr
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *prrr  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 56);
  return SMMU_ERR_OK;
}

// Original: 0x85726fd4
SMMUResult_t
SMMUHAL_SetMAIR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  mair0
  )
{
  uint32  value;
  int     value2;

  value                                                                                                       = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                      = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 56) = mair0;
  return SMMU_ERR_OK;
}

// Original: 0x8572700c
SMMUResult_t
SMMUHAL_SetMAIR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  mair1
  )
{
  uint32  value;
  int     value2;

  value                                                                                                       = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                      = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 60) = mair1;
  return SMMU_ERR_OK;
}

// Original: 0x85727044
SMMUResult_t
SMMUHAL_GetMAIR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *mair0
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *mair0 = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 56);
  return SMMU_ERR_OK;
}

// Original: 0x85727080
SMMUResult_t
SMMUHAL_GetMAIR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *mair1
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *mair1 = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 60);
  return SMMU_ERR_OK;
}

// Original: 0x857270bc
SMMUResult_t
SMMUHAL_GetSCTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_SCTLR_t  *sctlr
  )
{
  int     value;
  uint32  value2;

  value      = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2     = baseVirtAddr + (ctxBankNumber << 12);
  sctlr->raw = *(volatile uint32 *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)));
  return SMMU_ERR_OK;
}

// Original: 0x857270f4
SMMUResult_t
SMMUHAL_SetSCTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_SCTLR_t  sctlr
  )
{
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + baseVirtAddr + (ctxBankNumber << 12)) = sctlr.raw;
  return SMMU_ERR_OK;
}

// Original: 0x85727128
SMMUResult_t
SMMUHAL_GetCBARn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_CBARn_t  *cbar
  )
{
  volatile uint32  *ptr;

  ptr       = (volatile uint32 *)(baseVirtAddr + 4 * index + 4096);
  cbar->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727140
SMMUResult_t
SMMUHAL_SetCBARn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_CBARn_t  cbar
  )
{
  volatile SMMU_HAL_CBARn_t  *smmuHALCBARn;

  smmuHALCBARn      = (volatile SMMU_HAL_CBARn_t *)(baseVirtAddr + 4 * index + 4096);
  smmuHALCBARn->raw = cbar.raw;
  return 0;
}

// Original: 0x85727154
SMMUResult_t
SMMUHAL_GetCBFRSYNRAn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  *cbfrsynra
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 4 * index + 5120);
  *cbfrsynra = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727170
SMMUResult_t
SMMUHAL_SetCBFRSYNRAn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  cbfrsynra
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 5120);
  *ptr = cbfrsynra;
  return SMMU_ERR_OK;
}

// Original: 0x85727188
SMMUResult_t
SMMUHAL_GetCBA2Rn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_CBA2Rn_t  *cba2r
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 4 * index + 6144);
  cba2r->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857271a4
SMMUResult_t
SMMUHAL_SetCBA2Rn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_CBA2Rn_t  cba2r
  )
{
  volatile SMMU_HAL_CBA2Rn_t  *smmuHALCBA2Rn;

  smmuHALCBA2Rn      = (volatile SMMU_HAL_CBA2Rn_t *)(baseVirtAddr + 4 * index + 6144);
  smmuHALCBA2Rn->raw = cba2r.raw;
  return 0;
}

// Original: 0x857271bc
SMMUResult_t
SMMUHAL_GetS2CRn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_S2CRn_t  *s2cr
  )
{
  volatile uint32  *ptr;

  ptr       = (volatile uint32 *)(baseVirtAddr + 4 * index + 3072);
  s2cr->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857271d4
SMMUResult_t
SMMUHAL_SetS2CRn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_S2CRn_t  s2cr
  )
{
  volatile SMMU_HAL_S2CRn_t  *smmuHALS2CRn;

  smmuHALS2CRn      = (volatile SMMU_HAL_S2CRn_t *)(baseVirtAddr + 4 * index + 3072);
  smmuHALS2CRn->raw = s2cr.raw;
  return 0;
}

// Original: 0x857271e8
SMMUResult_t
SMMUHAL_GetAS2CRn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_AS2CRn_t  *as2cr
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 4 * index + 0x2000);
  as2cr->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727200
SMMUResult_t
SMMUHAL_SetAS2CRn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_AS2CRn_t  as2cr
  )
{
  volatile SMMU_HAL_AS2CRn_t  *smmuHALAS2CRn;

  smmuHALAS2CRn      = (volatile SMMU_HAL_AS2CRn_t *)(baseVirtAddr + 4 * index + 0x2000);
  smmuHALAS2CRn->raw = as2cr.raw;
  return 0;
}

// Original: 0x85727214
SMMUResult_t
SMMUHAL_SetSMRn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  id
  )
{
  *(volatile _DWORD *)(baseVirtAddr + 4 * index + 2048) = id & 0x7FFF | 0x80000000;
  return SMMU_ERR_OK;
}

// Original: 0x85727230
SMMUResult_t
SMMUHAL_SetSMRn_raw (
  uint32           baseVirtAddr,
  uint32           index,
  SMMU_HAL_SMRn_t  smr
  )
{
  volatile SMMU_HAL_SMRn_t  *smmuHALSMRn;

  smmuHALSMRn      = (volatile SMMU_HAL_SMRn_t *)(baseVirtAddr + 4 * index + 2048);
  smmuHALSMRn->raw = smr.raw;
  return 0;
}

// Original: 0x85727244
SMMUResult_t
SMMUHAL_GetSMRn (
  uint32           baseVirtAddr,
  uint32           index,
  SMMU_HAL_SMRn_t  *smr
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 4 * index + 2048);
  smr->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x8572725c
SMMUResult_t
SMMUHAL_GetSecureIDR0 (
  uint32                  baseVirtAddr,
  SMMU_HAL_Secure_IDR0_t  *SecureIdr0
  )
{
  volatile uint32  *ptr;

  ptr             = (volatile uint32 *)(baseVirtAddr + 32);
  SecureIdr0->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727270
SMMUResult_t
SMMUHAL_GetSecureIDR1 (
  uint32                  baseVirtAddr,
  SMMU_HAL_Secure_IDR1_t  *SecureIdr1
  )
{
  volatile uint32  *ptr;

  ptr             = (volatile uint32 *)(baseVirtAddr + 36);
  SecureIdr1->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727284
SMMUResult_t
SMMUHAL_GetIDR2 (
  uint32           baseVirtAddr,
  SMMU_HAL_IDR2_t  *idr2
  )
{
  volatile uint32  *ptr;

  ptr       = (volatile uint32 *)(baseVirtAddr + 40);
  idr2->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727298
uint32_t
SMMUHAL_GetMaxOAS (
  uint32_t  oasVal
  )
{
  if (oasVal > 5) {
    return 32;
  } else {
    return SMMUHAL_GetMaxOAS_IDR_OAS2Size[oasVal];
  }
}

// Original: 0x857272b8
uint32_t
SMMUHAL_GetMaxIAS (
  uint32_t  iasVal
  )
{
  if (iasVal > 5) {
    return 32;
  } else {
    return SMMUHAL_GetMaxOAS_IDR_OAS2Size[iasVal];
  }
}

// Original: 0x857272d8
SMMUResult_t
SMMUHAL_GetSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  *secureCR0
  )
{
  volatile uint32  *ptr;

  ptr            = (volatile uint32 *)baseVirtAddr;
  secureCR0->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857272ec
SMMUResult_t
SMMUHAL_SetSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  secureCR0
  )
{
  volatile SMMU_HAL_CR0_t  *smmuHALCR0;

  smmuHALCR0      = (SMMU_HAL_CR0_t *)baseVirtAddr;
  smmuHALCR0->raw = secureCR0.raw;
  return 0;
}

// Original: 0x857272fc
SMMUResult_t
SMMUHAL_GetNonSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  *nonSecureCR0
  )
{
  volatile uint32  *ptr;

  ptr               = (volatile uint32 *)(baseVirtAddr + 1024);
  nonSecureCR0->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727310
SMMUResult_t
SMMUHAL_SetNonSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  nonSecureCR0
  )
{
  volatile SMMU_HAL_CR0_t  *smmuHALCR0;

  smmuHALCR0      = (volatile SMMU_HAL_CR0_t *)(baseVirtAddr + 1024);
  smmuHALCR0->raw = nonSecureCR0.raw;
  return 0;
}

// Original: 0x85727320
SMMUResult_t
SMMUHAL_GetSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  *secureACR
  )
{
  volatile uint32  *ptr;

  ptr            = (volatile uint32 *)(baseVirtAddr + 16);
  secureACR->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727334
SMMUResult_t
SMMUHAL_SetSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  secureACR
  )
{
  volatile SMMU_HAL_ACR_t  *smmuHALACR;

  smmuHALACR      = (volatile SMMU_HAL_ACR_t *)(baseVirtAddr + 16);
  smmuHALACR->raw = secureACR.raw;
  return 0;
}

// Original: 0x85727344
SMMUResult_t
SMMUHAL_GetNonSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  *nonSecureACR
  )
{
  volatile uint32  *ptr;

  ptr               = (volatile uint32 *)(baseVirtAddr + 1040);
  nonSecureACR->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727358
SMMUResult_t
SMMUHAL_SetNonSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  nonSecureACR
  )
{
  volatile SMMU_HAL_ACR_t  *smmuHALACR;

  smmuHALACR      = (volatile SMMU_HAL_ACR_t *)(baseVirtAddr + 1040);
  smmuHALACR->raw = nonSecureACR.raw;
  return 0;
}

// Original: 0x85727368
SMMUResult_t
SMMUHAL_GetSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  *secureCR2
  )
{
  volatile uint32  *ptr;

  ptr            = (volatile uint32 *)(baseVirtAddr + 8);
  secureCR2->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x8572737c
SMMUResult_t
SMMUHAL_SetSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  secureCR2
  )
{
  volatile SMMU_HAL_CR2_t  *smmuHALCR2;

  smmuHALCR2      = (volatile SMMU_HAL_CR2_t *)(baseVirtAddr + 8);
  smmuHALCR2->raw = secureCR2.raw;
  return 0;
}

// Original: 0x8572738c
SMMUResult_t
SMMUHAL_GetNonSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  *nonSecureCR2
  )
{
  volatile uint32  *ptr;

  ptr               = (volatile uint32 *)(baseVirtAddr + 1032);
  nonSecureCR2->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857273a0
SMMUResult_t
SMMUHAL_SetNonSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  nonSecureCR2
  )
{
  volatile SMMU_HAL_CR2_t  *smmuHALCR2;

  smmuHALCR2      = (volatile SMMU_HAL_CR2_t *)(baseVirtAddr + 1032);
  smmuHALCR2->raw = nonSecureCR2.raw;
  return 0;
}

// Original: 0x857273b0
SMMUResult_t
SMMUHAL_GetSecureCR1 (
  uint32           baseVirtAddr,
  SMMU_HAL_SCR1_t  *secureCR1
  )
{
  volatile uint32  *ptr;

  ptr            = (volatile uint32 *)(baseVirtAddr + 4);
  secureCR1->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857273c4
SMMUResult_t
SMMUHAL_SetSecureCR1 (
  uint32           baseVirtAddr,
  SMMU_HAL_SCR1_t  secureCR1
  )
{
  volatile SMMU_HAL_SCR1_t  *smmuHALSCR1;

  smmuHALSCR1      = (volatile SMMU_HAL_SCR1_t *)(baseVirtAddr + 4);
  smmuHALSCR1->raw = secureCR1.raw;
  return 0;
}

// Original: 0x857273d4
SMMUResult_t
SMMUHAL_GetGFAR (
  uint32  baseVirtAddr,
  uint64  *gfAddr
  )
{
  volatile uint64  *ptr;

  ptr     = (volatile uint64 *)(baseVirtAddr + 64);
  *gfAddr = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857273e8
SMMUResult_t
SMMUHAL_GetGFAR0 (
  uint32  baseVirtAddr,
  uint32  *gfAddr0
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 64);
  *gfAddr0 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857273fc
SMMUResult_t
SMMUHAL_GetGFAR1 (
  uint32  baseVirtAddr,
  uint32  *gfAddr1
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 68);
  *gfAddr1 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727410
SMMUResult_t
SMMUHAL_SetGFAR (
  uint32  baseVirtAddr,
  uint64  gfAddr
  )
{
  volatile uint64  *value;

  value  = (volatile uint64 *)(baseVirtAddr + 64);
  *value = gfAddr;
  return SMMU_ERR_OK;
}

// Original: 0x85727420
SMMUResult_t
SMMUHAL_SetGFAR0 (
  uint32  baseVirtAddr,
  uint32  gfAddr0
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 64);
  *ptr = gfAddr0;
  return SMMU_ERR_OK;
}

// Original: 0x85727430
SMMUResult_t
SMMUHAL_SetGFAR1 (
  uint32  baseVirtAddr,
  uint32  gfAddr1
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 68);
  *ptr = gfAddr1;
  return SMMU_ERR_OK;
}

// Original: 0x85727440
SMMUResult_t
SMMUHAL_GetNSGFAR (
  uint32  baseVirtAddr,
  uint64  *nsgfAddr
  )
{
  volatile uint64  *ptr;

  ptr       = (volatile uint64 *)(baseVirtAddr + 1088);
  *nsgfAddr = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727454
SMMUResult_t
SMMUHAL_GetNSGFAR0 (
  uint32  baseVirtAddr,
  uint32  *nsgfAddr0
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 1088);
  *nsgfAddr0 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727468
SMMUResult_t
SMMUHAL_GetNSGFAR1 (
  uint32  baseVirtAddr,
  uint32  *nsgfAddr1
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 1092);
  *nsgfAddr1 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x8572747c
SMMUResult_t
SMMUHAL_SetNSGFAR (
  uint32  baseVirtAddr,
  uint64  nsgfAddr
  )
{
  volatile uint64  *value;

  value  = (volatile uint64 *)(baseVirtAddr + 1088);
  *value = nsgfAddr;
  return SMMU_ERR_OK;
}

// Original: 0x8572748c
SMMUResult_t
SMMUHAL_SetNSGFAR0 (
  uint32  baseVirtAddr,
  uint32  nsgfAddr0
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 1088);
  *ptr = nsgfAddr0;
  return SMMU_ERR_OK;
}

// Original: 0x8572749c
SMMUResult_t
SMMUHAL_SetNSGFAR1 (
  uint32  baseVirtAddr,
  uint32  nsgfAddr1
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 1092);
  *ptr = nsgfAddr1;
  return SMMU_ERR_OK;
}

// Original: 0x857274ac
SMMUResult_t
SMMUHAL_GetGFSR (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  *gfsr
  )
{
  volatile uint32  *ptr;

  ptr       = (volatile uint32 *)(baseVirtAddr + 72);
  gfsr->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857274c0
SMMUResult_t
SMMUHAL_GetNSGFSR (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  *nsgfsr
  )
{
  volatile uint32  *ptr;

  ptr         = (volatile uint32 *)(baseVirtAddr + 1096);
  nsgfsr->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857274d4
SMMUResult_t
SMMUHAL_SetGFSRRestore (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  gfsr
  )
{
  volatile SMMU_HAL_GFSR_t  *smmuHALGFSR;

  smmuHALGFSR      = (volatile SMMU_HAL_GFSR_t *)(baseVirtAddr + 76);
  smmuHALGFSR->raw = gfsr.raw;
  return 0;
}

// Original: 0x857274e4
SMMUResult_t
SMMUHAL_SetNSGFSRRestore (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  nsgfsr
  )
{
  volatile SMMU_HAL_GFSR_t  *smmuHALGFSR;

  smmuHALGFSR      = (volatile SMMU_HAL_GFSR_t *)(baseVirtAddr + 1100);
  smmuHALGFSR->raw = nsgfsr.raw;
  return 0;
}

// Original: 0x857274f4
SMMUResult_t
SMMUHAL_GetGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  *gfsynr0
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 80);
  *gfsynr0 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727508
SMMUResult_t
SMMUHAL_GetGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  *gfsynr1
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 84);
  *gfsynr1 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x8572751c
SMMUResult_t
SMMUHAL_GetGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  *gfsynr2
  )
{
  volatile uint32  *ptr;

  ptr      = (volatile uint32 *)(baseVirtAddr + 88);
  *gfsynr2 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727530
SMMUResult_t
SMMUHAL_SetGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  gfsynr0
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 80);
  *ptr = gfsynr0;
  return SMMU_ERR_OK;
}

// Original: 0x85727540
SMMUResult_t
SMMUHAL_SetGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  gfsynr1
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 84);
  *ptr = gfsynr1;
  return SMMU_ERR_OK;
}

// Original: 0x85727550
SMMUResult_t
SMMUHAL_SetGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  gfsynr2
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 88);
  *ptr = gfsynr2;
  return SMMU_ERR_OK;
}

// Original: 0x85727560
SMMUResult_t
SMMUHAL_GetNSGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr0
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 1104);
  *nsgfsynr0 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727574
SMMUResult_t
SMMUHAL_GetNSGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr1
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 1108);
  *nsgfsynr1 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85727588
SMMUResult_t
SMMUHAL_GetNSGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr2
  )
{
  volatile uint32  *ptr;

  ptr        = (volatile uint32 *)(baseVirtAddr + 1112);
  *nsgfsynr2 = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x8572759c
SMMUResult_t
SMMUHAL_SetNSGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr0
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 1104);
  *ptr = nsgfsynr0;
  return SMMU_ERR_OK;
}

// Original: 0x857275ac
SMMUResult_t
SMMUHAL_SetNSGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr1
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 1108);
  *ptr = nsgfsynr1;
  return SMMU_ERR_OK;
}

// Original: 0x857275bc
SMMUResult_t
SMMUHAL_SetNSGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr2
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 1112);
  *ptr = nsgfsynr2;
  return SMMU_ERR_OK;
}

// Original: 0x857275cc
SMMUResult_t
SMMUHAL_SetSecureIndex (
  uint32  baseVirtAddr,
  uint32  index
  )
{
  _DWORD  *ptr;

  ptr   = (volatile _DWORD *)(baseVirtAddr + ((index >> 3) & 0x1FFFFFFC) + 0x4000);
  *ptr &= ~(1 << (index & 0x1F));
  return SMMU_ERR_OK;
}

// Original: 0x857275fc
SMMUResult_t
SMMUHAL_ClearSecureIndex (
  uint32  baseVirtAddr,
  uint32  index
  )
{
  _DWORD  *ptr;

  ptr   = (volatile _DWORD *)(baseVirtAddr + ((index >> 3) & 0x1FFFFFFC) + 0x4000);
  *ptr |= 1 << (index & 0x1F);
  return SMMU_ERR_OK;
}

// Original: 0x8572762c
SMMUResult_t
SMMUHAL_GlobalInvalidateSecureTLBAll (
  uint32  baseVirtAddr
  )
{
  volatile uint32  dummy;

  dummy                                     = 0;
  *(volatile uint32 *)(baseVirtAddr + 0x60) = dummy;
  *(volatile uint32 *)(baseVirtAddr + 0x70) = dummy;
  do {
    dummy = *(volatile uint32 *)(baseVirtAddr + 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x8572769c
SMMUResult_t
SMMUHAL_GlobalInvalidateNonSecureTLBVMID (
  uint32  baseVirtAddr,
  uint32  uVMID
  )
{
  volatile uint32  dummy;

  dummy                                     = 0;
  *(volatile uint32 *)(baseVirtAddr + 0x64) = uVMID;
  *(volatile uint32 *)(baseVirtAddr + 0x70) = dummy;
  do {
    dummy = *(volatile uint32 *)(baseVirtAddr + 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x85727708
SMMUResult_t
SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (
  uint32  baseVirtAddr
  )
{
  volatile uint32  dummy;

  dummy                                     = 0;
  *(volatile uint32 *)(baseVirtAddr + 0x68) = dummy;
  *(volatile uint32 *)(baseVirtAddr + 0x70) = dummy;
  do {
    dummy = *(volatile uint32 *)(baseVirtAddr + 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x85727778
SMMUResult_t
SMMUHAL_InvalidateCBTLBAll (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber
  )
{
  volatile uint32  dummy;
  uint32           cb;

  cb                                                                          = baseVirtAddr + (ctxBankNumber << 12);
  dummy                                                                       = 0;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x618) = dummy;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F0) = dummy;
  do {
    dummy = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x85727848
SMMUResult_t
SMMUHAL_InvalidateCBTLBIPAS2 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ipaAddr
  )
{
  volatile uint32  dummy;
  uint32           cb;

  cb                                                                          = baseVirtAddr + (ctxBankNumber << 12);
  dummy                                                                       = 0;
  *(volatile uint64 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x630) = ipaAddr;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F0) = dummy;
  do {
    dummy = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x85727914
SMMUResult_t
SMMUHAL_InvalidateCBTLBSync (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber
  )
{
  volatile uint32  dummy;
  uint32           cb;

  cb                                                                          = baseVirtAddr + (ctxBankNumber << 12);
  dummy                                                                       = 0;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F0) = dummy;
  do {
    dummy = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

// Original: 0x857279bc
SMMUResult_t
SMMUHAL_SetResumeStalledTransaction (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  value
  )
{
  uint32  value2;
  int     value3;

  value2                                                                                                      = baseVirtAddr + (ctxBankNumber << 12);
  value3                                                                                                      = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value2 + (((value3 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value3 >> 28) & 7)) + 8) = value;
  return SMMU_ERR_OK;
}

// Original: 0x857279f4
SMMUResult_t
SMMUHAL_GetFSR (
  uint32              baseVirtAddr,
  uint32              ctxBankNumber,
  SMMU_HAL_CBn_FSR_t  *fsr
  )
{
  int     value;
  uint32  value2;

  value    = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2   = baseVirtAddr + (ctxBankNumber << 12);
  fsr->raw = *(volatile uint32 *)(value2
                                  + (((value >> 31) & 0xF000) + 4096)
                                  * (2 << (((uint32)value >> 28) & 7))
                                  + 88);
  return SMMU_ERR_OK;
}

// Original: 0x85727a30
SMMUResult_t
SMMUHAL_SetFSRRestore (
  uint32              baseVirtAddr,
  uint32              ctxBankNumber,
  SMMU_HAL_CBn_FSR_t  fsr
  )
{
  uint32  value;
  int     value2;

  value                                                                                                                   = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                                  = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile SMMU_HAL_CBn_FSR_t *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 92) = fsr;
  return 0;
}

// Original: 0x85727a68
SMMUResult_t
SMMUHAL_GetFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *far0
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *far0  = *(volatile _QWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 96);
  return SMMU_ERR_OK;
}

// Original: 0x85727aa4
SMMUResult_t
SMMUHAL_GetFAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *far0
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *far0  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 96);
  return SMMU_ERR_OK;
}

// Original: 0x85727ae0
SMMUResult_t
SMMUHAL_GetFAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *far1
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *far1  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 100);
  return SMMU_ERR_OK;
}

// Original: 0x85727b1c
SMMUResult_t
SMMUHAL_SetFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  far0
  )
{
  uint32  value;
  int     value2;

  value                                                                                                       = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                      = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _QWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 96) = far0;
  return SMMU_ERR_OK;
}

// Original: 0x85727b54
SMMUResult_t
SMMUHAL_SetFAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  far0
  )
{
  uint32  value;
  int     value2;

  value                                                                                                       = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                      = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 96) = far0;
  return SMMU_ERR_OK;
}

// Original: 0x85727b8c
SMMUResult_t
SMMUHAL_SetFAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  far1
  )
{
  uint32  value;
  int     value2;

  value                                                                                                        = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                       = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 100) = far1;
  return SMMU_ERR_OK;
}

// Original: 0x85727bc4
SMMUResult_t
SMMUHAL_GetFSYN0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *fsyn0
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *fsyn0 = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 104);
  return SMMU_ERR_OK;
}

// Original: 0x85727c00
SMMUResult_t
SMMUHAL_GetFSYN1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *fsyn1
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *fsyn1 = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 108);
  return SMMU_ERR_OK;
}

// Original: 0x85727c3c
SMMUResult_t
SMMUHAL_SetFSYN0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  fsyn0
  )
{
  uint32  value;
  int     value2;

  value                                                                                                        = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                       = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 104) = fsyn0;
  return SMMU_ERR_OK;
}

// Original: 0x85727c74
SMMUResult_t
SMMUHAL_SetFSYN1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  fsyn1
  )
{
  uint32  value;
  int     value2;

  value                                                                                                        = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                       = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile _DWORD *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 108) = fsyn1;
  return SMMU_ERR_OK;
}

// Original: 0x85727cac
SMMUResult_t
SMMUHAL_GetIPAFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ipafar
  )
{
  int     value;
  uint32  value2;

  value   = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2  = baseVirtAddr + (ctxBankNumber << 12);
  *ipafar = *(volatile _QWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 112);
  return SMMU_ERR_OK;
}

// Original: 0x85727ce8
SMMUResult_t
SMMUHAL_GetPAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *par0
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *par0  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 80);
  return SMMU_ERR_OK;
}

// Original: 0x85727d24
SMMUResult_t
SMMUHAL_GetPAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *par1
  )
{
  int     value;
  uint32  value2;

  value  = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2 = baseVirtAddr + (ctxBankNumber << 12);
  *par1  = *(volatile _DWORD *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 84);
  return SMMU_ERR_OK;
}

// Original: 0x85727d60
SMMUResult_t
SMMUHAL_SetAsid (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint8   asid
  )
{
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + baseVirtAddr + (ctxBankNumber << 12) + 0x34) = asid;
  return SMMU_ERR_OK;
}

// Original: 0x85727d9c
SMMUResult_t
SMMUHAL_SetTTBR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ttAddr
  )
{
  uint32  cb;

  cb                                                                         = baseVirtAddr + (ctxBankNumber << 12);
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x20) = (uint32)ttAddr;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x24) = (uint32)(ttAddr >> 32);
  return SMMU_ERR_OK;
}

// Original: 0x85727dfc
SMMUResult_t
SMMUHAL_GetTTBR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ttAddr
  )
{
  uint32  cb;
  uint32  lo;
  uint32  hi;

  cb      = baseVirtAddr + (ctxBankNumber << 12);
  lo      = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x20);
  hi      = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x24);
  *ttAddr = lo | ((uint64)hi << 32);
  return SMMU_ERR_OK;
}

// Original: 0x85727e60
SMMUResult_t
SMMUHAL_SetTTBR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ttAddr
  )
{
  uint32  cb;

  cb                                                                         = baseVirtAddr + (ctxBankNumber << 12);
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x28) = (uint32)ttAddr;
  *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x2C) = (uint32)(ttAddr >> 32);
  return SMMU_ERR_OK;
}

// Original: 0x85727ec0
SMMUResult_t
SMMUHAL_GetTTBR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ttAddr
  )
{
  uint32  cb;
  uint32  lo;
  uint32  hi;

  cb      = baseVirtAddr + (ctxBankNumber << 12);
  lo      = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x28);
  hi      = *(volatile uint32 *)(SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + cb + 0x2C);
  *ttAddr = lo | ((uint64)hi << 32);
  return SMMU_ERR_OK;
}

// Original: 0x85727f24
SMMUResult_t
SMMUHAL_GetTTBCR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_TTBCR_t  *ttbcr
  )
{
  int     value;
  uint32  value2;

  value      = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2     = baseVirtAddr + (ctxBankNumber << 12);
  ttbcr->raw = *(volatile uint32 *)(value2 + (((value >> 31) & 0xF000) + 4096) * (2 << (((uint32)value >> 28) & 7)) + 48);
  return SMMU_ERR_OK;
}

// Original: 0x85727f60
SMMUResult_t
SMMUHAL_SetTTBCR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_TTBCR_t  ttbcr
  )
{
  uint32  value;
  int     value2;

  value                                                                                                                     = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                                    = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile SMMU_HAL_CBn_TTBCR_t *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 48) = ttbcr;
  return 0;
}

// Original: 0x85727f98
SMMUResult_t
SMMUHAL_GetTCR2 (
  uint32               baseVirtAddr,
  uint32               ctxBankNumber,
  SMMU_HAL_CBn_TCR2_t  *tcr2
  )
{
  int     value;
  uint32  value2;

  value     = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2    = baseVirtAddr + (ctxBankNumber << 12);
  tcr2->raw = *(volatile uint32 *)(value2
                                   + (((value >> 31) & 0xF000) + 4096)
                                   * (2 << (((uint32)value >> 28) & 7))
                                   + 16);
  return SMMU_ERR_OK;
}

// Original: 0x85727fd4
SMMUResult_t
SMMUHAL_SetTCR2 (
  uint32               baseVirtAddr,
  uint32               ctxBankNumber,
  SMMU_HAL_CBn_TCR2_t  tcr2
  )
{
  uint32  value;
  int     value2;

  value                                                                                                                    = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                                   = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile SMMU_HAL_CBn_TCR2_t *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 16) = tcr2;
  return 0;
}

// Original: 0x8572800c
SMMUResult_t
SMMUHAL_GetACTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_ACTLR_t  *actlr
  )
{
  int     value;
  uint32  value2;

  value      = *(volatile _DWORD *)(baseVirtAddr + 36);
  value2     = baseVirtAddr + (ctxBankNumber << 12);
  actlr->raw = *(volatile uint32 *)(value2
                                    + (((value >> 31) & 0xF000) + 4096)
                                    * (2 << (((uint32)value >> 28) & 7))
                                    + 4);
  return SMMU_ERR_OK;
}

// Original: 0x85728048
SMMUResult_t
SMMUHAL_SetACTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_ACTLR_t  actlr
  )
{
  uint32  value;
  int     value2;

  value                                                                                                                    = baseVirtAddr + (ctxBankNumber << 12);
  value2                                                                                                                   = *(volatile _DWORD *)(baseVirtAddr + 36);
  *(volatile SMMU_HAL_CBn_ACTLR_t *)(value + (((value2 >> 31) & 0xF000) + 4096) * (2 << (((uint32)value2 >> 28) & 7)) + 4) = actlr;
  return 0;
}

// Original: 0x85728080
SMMUResult_t
SMMUHAL_SetHTWAReqCtlr (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 24672);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728094
SMMUResult_t
SMMUHAL_SetHUMCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26624);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857280a8
SMMUResult_t
SMMUHAL_SetFilterCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26880);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857280bc
SMMUResult_t
SMMUHAL_SetTLBIFilterCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26884);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857280d0
SMMUResult_t
SMMUHAL_SetTC1SPTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 24688);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857280e4
SMMUResult_t
SMMUHAL_SetTC1SPTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 24692);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857280fc
SMMUResult_t
SMMUHAL_SetTC1BPTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 24816);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728110
SMMUResult_t
SMMUHAL_SetTC1BPTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 24820);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728128
SMMUResult_t
SMMUHAL_SetTC1BTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 24944);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x8572813c
SMMUResult_t
SMMUHAL_SetTC1BTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 24948);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728154
SMMUResult_t
SMMUHAL_SetTC1L0BFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 25072);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728168
SMMUResult_t
SMMUHAL_SetTC1L0BFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 25076);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728180
SMMUResult_t
SMMUHAL_SetTC1GBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 25200);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728194
SMMUResult_t
SMMUHAL_SetTC1GBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 25204);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857281ac
SMMUResult_t
SMMUHAL_SetTC1MBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 25328);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857281c0
SMMUResult_t
SMMUHAL_SetTC1MBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 25332);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857281d8
SMMUResult_t
SMMUHAL_SetTC1KBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 25456);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857281ec
SMMUResult_t
SMMUHAL_SetTC1KBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 25460);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728204
SMMUResult_t
SMMUHAL_SetTC2GBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26496);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728218
SMMUResult_t
SMMUHAL_SetTC2GBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 26500);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728230
SMMUResult_t
SMMUHAL_SetTC1SPTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26528);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728244
SMMUResult_t
SMMUHAL_SetTC1BPTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26532);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728258
SMMUResult_t
SMMUHAL_SetTC1BTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26536);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x8572826c
SMMUResult_t
SMMUHAL_SetTC1GBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26544);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728280
SMMUResult_t
SMMUHAL_SetTC1MBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26548);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728294
SMMUResult_t
SMMUHAL_SetTC1KBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26552);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857282a8
SMMUResult_t
SMMUHAL_SetTC1BTLBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26576);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857282bc
SMMUResult_t
SMMUHAL_SetTC1MBBFBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26588);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857282d0
SMMUResult_t
SMMUHAL_SetTC1KBBFBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26592);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857282e4
SMMUResult_t
SMMUHAL_SetSS2TBn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 4 * index + 27648);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857282fc
SMMUResult_t
SMMUHAL_SetNestedPrefetchEnable0 (
  uint32  baseVirtAddr,
  uint64  value
  )
{
  volatile uint64  *ptr;

  ptr  = (volatile uint64 *)(baseVirtAddr + 26976);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728310
SMMUResult_t
SMMUHAL_SetNestedPrefetchEnablen (
  uint32  baseVirtAddr,
  uint32  index,
  uint64  value
  )
{
  _DWORD  *ptr;

  ptr  = (volatile _DWORD *)(baseVirtAddr + 4 * index + 26976);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728328
SMMUResult_t
SMMUHAL_SetNestedPrefetchCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26916);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x8572833c
SMMUResult_t
SMMUHAL_SetSlotManagerDemandReqCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26920);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728350
SMMUResult_t
SMMUHAL_SetSlotManagerNestedReqCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26928);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728364
SMMUResult_t
SMMUHAL_SetRegSMMUClkCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 24676);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728378
SMMUResult_t
SMMUHAL_SetTLBISCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 26888);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x8572838c
SMMUResult_t
SMMUHAL_SetTHBSctrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27136);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857283a0
SMMUResult_t
SMMUHAL_SetDebugTHBCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27140);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857283b4
SMMUResult_t
SMMUHAL_GetDebugTHBCtrl (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  volatile uint32  *ptr;

  ptr    = (volatile uint32 *)(baseVirtAddr + 27140);
  *value = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857283cc
SMMUResult_t
SMMUHAL_SetDebugTHBStartFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27152);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857283e0
SMMUResult_t
SMMUHAL_SetDebugTHBLogFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27308);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x857283f4
SMMUResult_t
SMMUHAL_SetDebugTHBLogFilterVmid (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27332);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728408
SMMUResult_t
SMMUHAL_SetDebugTHBStopFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27228);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x8572841c
SMMUResult_t
SMMUHAL_SetDebugTHBStopFilterState (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27244);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728430
SMMUResult_t
SMMUHAL_SetDebugTHBWCmd (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  volatile uint32  *ptr;

  ptr  = (volatile uint32 *)(baseVirtAddr + 27144);
  *ptr = value;
  return SMMU_ERR_OK;
}

// Original: 0x85728444
SMMUResult_t
SMMUHAL_SetRegDynClkCtrl (
  uint32                      baseVirtAddr,
  SMMU_HAL_REG_DYNCLK_CTRL_t  dynClkCtrl
  )
{
  volatile SMMU_HAL_REG_DYNCLK_CTRL_t  *smmuHALREGDYNCLKCTRL;

  smmuHALREGDYNCLKCTRL      = (volatile SMMU_HAL_REG_DYNCLK_CTRL_t *)(baseVirtAddr + 24668);
  smmuHALREGDYNCLKCTRL->raw = dynClkCtrl.raw;
  return 0;
}

// Original: 0x85728458
SMMUResult_t
SMMUHAL_GetRegDynClkCtrl (
  uint32                      baseVirtAddr,
  SMMU_HAL_REG_DYNCLK_CTRL_t  *dynClkCtrl
  )
{
  volatile uint32  *ptr;

  ptr             = (volatile uint32 *)(baseVirtAddr + 24668);
  dynClkCtrl->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85728470
SMMUResult_t
SMMUHAL_SetMicroMMUCtrl (
  uint32                     baseVirtAddr,
  SMMU_HAL_MICRO_MMU_CTRL_t  uMMUCtrl
  )
{
  volatile SMMU_HAL_MICRO_MMU_CTRL_t  *smmuHALMICROMMUCTRL;

  smmuHALMICROMMUCTRL      = (volatile SMMU_HAL_MICRO_MMU_CTRL_t *)(baseVirtAddr + 24576);
  smmuHALMICROMMUCTRL->raw = uMMUCtrl.raw;
  return 0;
}

// Original: 0x85728480
SMMUResult_t
SMMUHAL_GetMicroMMUCtrl (
  uint32                     baseVirtAddr,
  SMMU_HAL_MICRO_MMU_CTRL_t  *uMMUCtrl
  )
{
  volatile uint32  *ptr;

  ptr           = (volatile uint32 *)(baseVirtAddr + 24576);
  uMMUCtrl->raw = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x85728494
SMMUResult_t
SMMUHAL_GetTbuPwrStatus (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  volatile uint32  *ptr;

  ptr    = (volatile uint32 *)(baseVirtAddr + 8708);
  *value = *ptr;
  return SMMU_ERR_OK;
}

// Original: 0x857284ac
SMMUResult_t
SMMUHAL_GetStatsSyncInvTbuAck (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  volatile uint32  *ptr;

  ptr    = (volatile uint32 *)(baseVirtAddr + 9692);
  *value = *ptr;
  return SMMU_ERR_OK;
}
