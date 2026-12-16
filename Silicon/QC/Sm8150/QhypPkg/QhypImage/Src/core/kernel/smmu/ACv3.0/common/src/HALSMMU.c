/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/HALSMMU.c (SC8180X hyp.elf, TZ.XF.5.7).

  Register-level SMMUv2 accessors. Every accessor goes through the
  SMMU_HAL_IN/OUT(64) primitives exactly as stock does; stock inlines those
  (and SMMUHAL_GetSecureIDR1/GetMaxOAS) at every call site but also keeps
  out-of-line copies, hence the `extern inline` definitions below (plain
  `inline` follows MSVC semantics on this target and emits no symbol).

  Context-bank registers live at SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) +
  (ctxBankNumber << 12); stock re-derives the bank 0 offset from IDR1 on every
  access, so multi-register accessors read IDR1 once per register.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// SMMU_SSDRn (secure state determination) array, global register space 0.
//
#define SMMU_HAL_SSDR_OFFSET  0x4000

//
// Stock (Snapdragon LLVM 4, -fstack-protector-strong) placed a stack canary
// in every function with a volatile local; current clang only does so for
// address-taken locals. Passing the local to an empty asm as a memory operand
// marks it address-taken, reproducing the canary without changing behaviour.
//
#define SMMU_HAL_STACK_PROTECT(Var)  __asm__ ("" : : "m" (Var))

/**
  Offset of context bank 0 from the SMMU base: the page size (IDR1.PAGESIZE)
  times the number of global register pages (2^(IDR1.NUMPAGENDXB + 1)).

  Inlined into every context-bank accessor in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) uint32
SMMU_HAL_CTX_BANK0_OFFSET (
  uint32  baseAddr
  )
{
  uint32                  uPageSize;
  uint32                  uNumPage;
  SMMU_HAL_Secure_IDR1_t  uIDR1Val;

  SMMUHAL_GetSecureIDR1 (baseAddr, &uIDR1Val);
  uPageSize = uIDR1Val.formatted.PAGESIZE ? 0x10000 : 0x1000;
  uNumPage  = 1u << (uIDR1Val.formatted.NUMPAGENDXB + 1);

  return uPageSize * uNumPage;
}

/**
  Reads a 32-bit SMMU register at smmu_base + reg_space_base + offset.

  Original: 0x85726f1c
**/
extern inline uint32
SMMU_HAL_IN (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset
  )
{
  return *(volatile uint32 *)(reg_space_base + smmu_base + offset);
}

/**
  Writes a 32-bit SMMU register at smmu_base + reg_space_base + offset.

  Original: 0x85726f2c
**/
extern inline void
SMMU_HAL_OUT (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset,
  uint32  value
  )
{
  *(volatile uint32 *)(reg_space_base + smmu_base + offset) = value;
}

/**
  Reads a 64-bit SMMU register at smmu_base + reg_space_base + offset.

  Original: 0x85726f3c
**/
extern inline uint64
SMMU_HAL_IN64 (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset
  )
{
  return *(volatile uint64 *)(reg_space_base + smmu_base + offset);
}

/**
  Writes a 64-bit SMMU register at smmu_base + reg_space_base + offset.

  Original: 0x85726f4c
**/
extern inline void
SMMU_HAL_OUT64 (
  uint32  smmu_base,
  uint32  reg_space_base,
  uint32  offset,
  uint64  value
  )
{
  *(volatile uint64 *)(reg_space_base + smmu_base + offset) = value;
}

/**
  Reads SMMU_CBn_NMRR of context bank ctxBankNumber.

  Original: 0x85726f5c
**/
SMMUResult_t
SMMUHAL_GetNMRR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *nmrr
  )
{
  *nmrr = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x3C);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_PRRR of context bank ctxBankNumber.

  Original: 0x85726f98
**/
SMMUResult_t
SMMUHAL_GetPRRR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *prrr
  )
{
  *prrr = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x38);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_MAIR0 of context bank ctxBankNumber.

  Original: 0x85726fd4
**/
SMMUResult_t
SMMUHAL_SetMAIR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  mair0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x38, mair0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_MAIR1 of context bank ctxBankNumber.

  Original: 0x8572700c
**/
SMMUResult_t
SMMUHAL_SetMAIR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  mair1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x3C, mair1);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_MAIR0 of context bank ctxBankNumber.

  Original: 0x85727044
**/
SMMUResult_t
SMMUHAL_GetMAIR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *mair0
  )
{
  *mair0 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x38);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_MAIR1 of context bank ctxBankNumber.

  Original: 0x85727080
**/
SMMUResult_t
SMMUHAL_GetMAIR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *mair1
  )
{
  *mair1 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x3C);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_SCTLR of context bank ctxBankNumber.

  Original: 0x857270bc
**/
SMMUResult_t
SMMUHAL_GetSCTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_SCTLR_t  *sctlr
  )
{
  sctlr->raw = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_SCTLR of context bank ctxBankNumber.

  Original: 0x857270f4
**/
SMMUResult_t
SMMUHAL_SetSCTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_SCTLR_t  sctlr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x0, sctlr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBARn[index].

  Original: 0x85727128
**/
SMMUResult_t
SMMUHAL_GetCBARn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_CBARn_t  *cbar
  )
{
  cbar->raw = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0x1000);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBARn[index].

  Original: 0x85727140
**/
SMMUResult_t
SMMUHAL_SetCBARn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_CBARn_t  cbar
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x1000, cbar.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBFRSYNRAn[index].

  Original: 0x85727154
**/
SMMUResult_t
SMMUHAL_GetCBFRSYNRAn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  *cbfrsynra
  )
{
  *cbfrsynra = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0x1400);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBFRSYNRAn[index].

  Original: 0x85727170
**/
SMMUResult_t
SMMUHAL_SetCBFRSYNRAn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  cbfrsynra
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x1400, cbfrsynra);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBA2Rn[index].

  Original: 0x85727188
**/
SMMUResult_t
SMMUHAL_GetCBA2Rn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_CBA2Rn_t  *cba2r
  )
{
  cba2r->raw = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0x1800);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBA2Rn[index].

  Original: 0x857271a4
**/
SMMUResult_t
SMMUHAL_SetCBA2Rn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_CBA2Rn_t  cba2r
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x1800, cba2r.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_S2CRn[index].

  Original: 0x857271bc
**/
SMMUResult_t
SMMUHAL_GetS2CRn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_S2CRn_t  *s2cr
  )
{
  s2cr->raw = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0xC00);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_S2CRn[index].

  Original: 0x857271d4
**/
SMMUResult_t
SMMUHAL_SetS2CRn (
  uint32            baseVirtAddr,
  uint32            index,
  SMMU_HAL_S2CRn_t  s2cr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0xC00, s2cr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_AS2CRn[index].

  Original: 0x857271e8
**/
SMMUResult_t
SMMUHAL_GetAS2CRn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_AS2CRn_t  *as2cr
  )
{
  as2cr->raw = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0x2000);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_AS2CRn[index].

  Original: 0x85727200
**/
SMMUResult_t
SMMUHAL_SetAS2CRn (
  uint32             baseVirtAddr,
  uint32             index,
  SMMU_HAL_AS2CRn_t  as2cr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x2000, as2cr.raw);
  return SMMU_ERR_OK;
}

/**
  Programs SMMU_SMRn[index] with stream ID id (mask 0) and sets VALID.

  Original: 0x85727214
**/
SMMUResult_t
SMMUHAL_SetSMRn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  id
  )
{
  SMMU_HAL_SMRn_t  smr;

  smr.raw                                 = 0;
  smr.formatted.smr_type.type_exid0.ID    = id;
  smr.formatted.smr_type.type_exid0.VALID = 1;
  SMMU_HAL_OUT (baseVirtAddr, index << 2, 0x800, smr.raw);

  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SMRN_RAW.

  Original: 0x85727230
**/
SMMUResult_t
SMMUHAL_SetSMRn_raw (
  uint32           baseVirtAddr,
  uint32           index,
  SMMU_HAL_SMRn_t  smr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x800, smr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SMRn[index].

  Original: 0x85727244
**/
SMMUResult_t
SMMUHAL_GetSMRn (
  uint32           baseVirtAddr,
  uint32           index,
  SMMU_HAL_SMRn_t  *smr
  )
{
  smr->raw = SMMU_HAL_IN (baseVirtAddr, (index << 2), 0x800);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SECUREIDR0.

  Original: 0x8572725c
**/
SMMUResult_t
SMMUHAL_GetSecureIDR0 (
  uint32                  baseVirtAddr,
  SMMU_HAL_Secure_IDR0_t  *SecureIdr0
  )
{
  SecureIdr0->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x20);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SECUREIDR1.

  Original: 0x85727270
**/
extern inline SMMUResult_t
SMMUHAL_GetSecureIDR1 (
  uint32                  baseVirtAddr,
  SMMU_HAL_Secure_IDR1_t  *SecureIdr1
  )
{
  SecureIdr1->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x24);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_IDR2.

  Original: 0x85727284
**/
SMMUResult_t
SMMUHAL_GetIDR2 (
  uint32           baseVirtAddr,
  SMMU_HAL_IDR2_t  *idr2
  )
{
  idr2->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x28);
  return SMMU_ERR_OK;
}

/**
  Maps an IDR2.OAS/UBS encoding to an address width in bits (32 if unknown).

  Original: 0x85727298
**/
extern inline uint32_t
SMMUHAL_GetMaxOAS (
  uint32_t  oasVal
  )
{
  static const uint32_t  IDR_OAS2Size[6] = { 32, 36, 40, 42, 44, 48 };

  if (oasVal > 5) {
    return 32;
  }

  return IDR_OAS2Size[oasVal];
}

/**
  Maps an IDR2.IAS encoding to an address width in bits (same table as OAS).

  Original: 0x857272b8
**/
uint32_t
SMMUHAL_GetMaxIAS (
  uint32_t  iasVal
  )
{
  return SMMUHAL_GetMaxOAS (iasVal);
}

/**
  Reads SMMU_SECURECR0.

  Original: 0x857272d8
**/
SMMUResult_t
SMMUHAL_GetSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  *secureCR0
  )
{
  secureCR0->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SECURECR0.

  Original: 0x857272ec
**/
SMMUResult_t
SMMUHAL_SetSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  secureCR0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x0, secureCR0.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NONSECURECR0.

  Original: 0x857272fc
**/
SMMUResult_t
SMMUHAL_GetNonSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  *nonSecureCR0
  )
{
  nonSecureCR0->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x400);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NONSECURECR0.

  Original: 0x85727310
**/
SMMUResult_t
SMMUHAL_SetNonSecureCR0 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR0_t  nonSecureCR0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x400, nonSecureCR0.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SECUREACR.

  Original: 0x85727320
**/
SMMUResult_t
SMMUHAL_GetSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  *secureACR
  )
{
  secureACR->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x10);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SECUREACR.

  Original: 0x85727334
**/
SMMUResult_t
SMMUHAL_SetSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  secureACR
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x10, secureACR.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NONSECUREACR.

  Original: 0x85727344
**/
SMMUResult_t
SMMUHAL_GetNonSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  *nonSecureACR
  )
{
  nonSecureACR->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x410);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NONSECUREACR.

  Original: 0x85727358
**/
SMMUResult_t
SMMUHAL_SetNonSecureACR (
  uint32          baseVirtAddr,
  SMMU_HAL_ACR_t  nonSecureACR
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x410, nonSecureACR.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SECURECR2.

  Original: 0x85727368
**/
SMMUResult_t
SMMUHAL_GetSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  *secureCR2
  )
{
  secureCR2->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x8);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SECURECR2.

  Original: 0x8572737c
**/
SMMUResult_t
SMMUHAL_SetSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  secureCR2
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x8, secureCR2.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NONSECURECR2.

  Original: 0x8572738c
**/
SMMUResult_t
SMMUHAL_GetNonSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  *nonSecureCR2
  )
{
  nonSecureCR2->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x408);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NONSECURECR2.

  Original: 0x857273a0
**/
SMMUResult_t
SMMUHAL_SetNonSecureCR2 (
  uint32          baseVirtAddr,
  SMMU_HAL_CR2_t  nonSecureCR2
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x408, nonSecureCR2.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_SECURECR1.

  Original: 0x857273b0
**/
SMMUResult_t
SMMUHAL_GetSecureCR1 (
  uint32           baseVirtAddr,
  SMMU_HAL_SCR1_t  *secureCR1
  )
{
  secureCR1->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x4);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SECURECR1.

  Original: 0x857273c4
**/
SMMUResult_t
SMMUHAL_SetSecureCR1 (
  uint32           baseVirtAddr,
  SMMU_HAL_SCR1_t  secureCR1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x4, secureCR1.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFAR.

  Original: 0x857273d4
**/
SMMUResult_t
SMMUHAL_GetGFAR (
  uint32  baseVirtAddr,
  uint64  *gfAddr
  )
{
  *gfAddr = SMMU_HAL_IN64 (baseVirtAddr, 0, 0x40);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFAR0.

  Original: 0x857273e8
**/
SMMUResult_t
SMMUHAL_GetGFAR0 (
  uint32  baseVirtAddr,
  uint32  *gfAddr0
  )
{
  *gfAddr0 = SMMU_HAL_IN (baseVirtAddr, 0, 0x40);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFAR1.

  Original: 0x857273fc
**/
SMMUResult_t
SMMUHAL_GetGFAR1 (
  uint32  baseVirtAddr,
  uint32  *gfAddr1
  )
{
  *gfAddr1 = SMMU_HAL_IN (baseVirtAddr, 0, 0x44);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFAR.

  Original: 0x85727410
**/
SMMUResult_t
SMMUHAL_SetGFAR (
  uint32  baseVirtAddr,
  uint64  gfAddr
  )
{
  SMMU_HAL_OUT64 (baseVirtAddr, 0, 0x40, gfAddr);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFAR0.

  Original: 0x85727420
**/
SMMUResult_t
SMMUHAL_SetGFAR0 (
  uint32  baseVirtAddr,
  uint32  gfAddr0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x40, gfAddr0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFAR1.

  Original: 0x85727430
**/
SMMUResult_t
SMMUHAL_SetGFAR1 (
  uint32  baseVirtAddr,
  uint32  gfAddr1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x44, gfAddr1);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFAR.

  Original: 0x85727440
**/
SMMUResult_t
SMMUHAL_GetNSGFAR (
  uint32  baseVirtAddr,
  uint64  *nsgfAddr
  )
{
  *nsgfAddr = SMMU_HAL_IN64 (baseVirtAddr, 0, 0x440);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFAR0.

  Original: 0x85727454
**/
SMMUResult_t
SMMUHAL_GetNSGFAR0 (
  uint32  baseVirtAddr,
  uint32  *nsgfAddr0
  )
{
  *nsgfAddr0 = SMMU_HAL_IN (baseVirtAddr, 0, 0x440);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFAR1.

  Original: 0x85727468
**/
SMMUResult_t
SMMUHAL_GetNSGFAR1 (
  uint32  baseVirtAddr,
  uint32  *nsgfAddr1
  )
{
  *nsgfAddr1 = SMMU_HAL_IN (baseVirtAddr, 0, 0x444);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFAR.

  Original: 0x8572747c
**/
SMMUResult_t
SMMUHAL_SetNSGFAR (
  uint32  baseVirtAddr,
  uint64  nsgfAddr
  )
{
  SMMU_HAL_OUT64 (baseVirtAddr, 0, 0x440, nsgfAddr);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFAR0.

  Original: 0x8572748c
**/
SMMUResult_t
SMMUHAL_SetNSGFAR0 (
  uint32  baseVirtAddr,
  uint32  nsgfAddr0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x440, nsgfAddr0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFAR1.

  Original: 0x8572749c
**/
SMMUResult_t
SMMUHAL_SetNSGFAR1 (
  uint32  baseVirtAddr,
  uint32  nsgfAddr1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x444, nsgfAddr1);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFSR.

  Original: 0x857274ac
**/
SMMUResult_t
SMMUHAL_GetGFSR (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  *gfsr
  )
{
  gfsr->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x48);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFSR.

  Original: 0x857274c0
**/
SMMUResult_t
SMMUHAL_GetNSGFSR (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  *nsgfsr
  )
{
  nsgfsr->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x448);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFSRRESTORE.

  Original: 0x857274d4
**/
SMMUResult_t
SMMUHAL_SetGFSRRestore (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  gfsr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x4C, gfsr.raw);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFSRRESTORE.

  Original: 0x857274e4
**/
SMMUResult_t
SMMUHAL_SetNSGFSRRestore (
  uint32           baseVirtAddr,
  SMMU_HAL_GFSR_t  nsgfsr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x44C, nsgfsr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFSYNR0.

  Original: 0x857274f4
**/
SMMUResult_t
SMMUHAL_GetGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  *gfsynr0
  )
{
  *gfsynr0 = SMMU_HAL_IN (baseVirtAddr, 0, 0x50);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFSYNR1.

  Original: 0x85727508
**/
SMMUResult_t
SMMUHAL_GetGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  *gfsynr1
  )
{
  *gfsynr1 = SMMU_HAL_IN (baseVirtAddr, 0, 0x54);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_GFSYNR2.

  Original: 0x8572751c
**/
SMMUResult_t
SMMUHAL_GetGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  *gfsynr2
  )
{
  *gfsynr2 = SMMU_HAL_IN (baseVirtAddr, 0, 0x58);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFSYNR0.

  Original: 0x85727530
**/
SMMUResult_t
SMMUHAL_SetGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  gfsynr0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x50, gfsynr0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFSYNR1.

  Original: 0x85727540
**/
SMMUResult_t
SMMUHAL_SetGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  gfsynr1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x54, gfsynr1);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_GFSYNR2.

  Original: 0x85727550
**/
SMMUResult_t
SMMUHAL_SetGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  gfsynr2
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x58, gfsynr2);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFSYNR0.

  Original: 0x85727560
**/
SMMUResult_t
SMMUHAL_GetNSGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr0
  )
{
  *nsgfsynr0 = SMMU_HAL_IN (baseVirtAddr, 0, 0x450);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFSYNR1.

  Original: 0x85727574
**/
SMMUResult_t
SMMUHAL_GetNSGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr1
  )
{
  *nsgfsynr1 = SMMU_HAL_IN (baseVirtAddr, 0, 0x454);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_NSGFSYNR2.

  Original: 0x85727588
**/
SMMUResult_t
SMMUHAL_GetNSGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  *nsgfsynr2
  )
{
  *nsgfsynr2 = SMMU_HAL_IN (baseVirtAddr, 0, 0x458);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFSYNR0.

  Original: 0x8572759c
**/
SMMUResult_t
SMMUHAL_SetNSGFSYNR0 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x450, nsgfsynr0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFSYNR1.

  Original: 0x857275ac
**/
SMMUResult_t
SMMUHAL_SetNSGFSYNR1 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x454, nsgfsynr1);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NSGFSYNR2.

  Original: 0x857275bc
**/
SMMUResult_t
SMMUHAL_SetNSGFSYNR2 (
  uint32  baseVirtAddr,
  uint32  nsgfsynr2
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x458, nsgfsynr2);
  return SMMU_ERR_OK;
}

/**
  Marks stream index index as secure in SMMU_SSDRn (a clear SSD bit
  means secure).

  Original: 0x857275cc
**/
SMMUResult_t
SMMUHAL_SetSecureIndex (
  uint32  baseVirtAddr,
  uint32  index
  )
{
  uint32  ssdRegBit;
  uint32  ssdRegVal;
  uint32  ssdRegNum;
  uint32  ssdRegMask;

  ssdRegNum  = index >> 5;
  ssdRegBit  = index & 0x1F;
  ssdRegMask = 1u << ssdRegBit;
  ssdRegVal  = *(volatile uint32 *)(baseVirtAddr + (ssdRegNum << 2) + SMMU_HAL_SSDR_OFFSET);
  ssdRegVal &= ~ssdRegMask;
  SMMU_HAL_OUT (baseVirtAddr, ssdRegNum << 2, SMMU_HAL_SSDR_OFFSET, ssdRegVal);

  return SMMU_ERR_OK;
}

/**
  Unmarks stream index index as secure in SMMU_SSDRn (a clear SSD bit
  means secure).

  Original: 0x857275fc
**/
SMMUResult_t
SMMUHAL_ClearSecureIndex (
  uint32  baseVirtAddr,
  uint32  index
  )
{
  uint32  ssdRegBit;
  uint32  ssdRegVal;
  uint32  ssdRegNum;
  uint32  ssdRegMask;

  ssdRegNum  = index >> 5;
  ssdRegBit  = index & 0x1F;
  ssdRegMask = 1u << ssdRegBit;
  ssdRegVal  = *(volatile uint32 *)(baseVirtAddr + (ssdRegNum << 2) + SMMU_HAL_SSDR_OFFSET);
  ssdRegVal |= ssdRegMask;
  SMMU_HAL_OUT (baseVirtAddr, ssdRegNum << 2, SMMU_HAL_SSDR_OFFSET, ssdRegVal);

  return SMMU_ERR_OK;
}

/**
  Issues the GlobalInvalidateSecureTLBAll TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x8572762c
**/
SMMUResult_t
SMMUHAL_GlobalInvalidateSecureTLBAll (
  uint32  baseVirtAddr
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x60, dummy);
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x70, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, 0, 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Issues the GlobalInvalidateNonSecureTLBVMID TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x8572769c
**/
SMMUResult_t
SMMUHAL_GlobalInvalidateNonSecureTLBVMID (
  uint32  baseVirtAddr,
  uint32  uVMID
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x64, uVMID);
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x70, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, 0, 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Issues the GlobalInvalidateNonSecureNonHypTLBAll TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x85727708
**/
SMMUResult_t
SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (
  uint32  baseVirtAddr
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x68, dummy);
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x70, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, 0, 0x74);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Issues the InvalidateCBTLBAll TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x85727778
**/
SMMUResult_t
SMMUHAL_InvalidateCBTLBAll (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x618, dummy);
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F0, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Issues the InvalidateCBTLBIPAS2 TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x85727848
**/
SMMUResult_t
SMMUHAL_InvalidateCBTLBIPAS2 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ipaAddr
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT64 (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x630, ipaAddr);
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F0, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Issues the InvalidateCBTLBSync TLB maintenance operation and spins on the matching
  TLBSTATUS until the sync completes.

  Original: 0x85727914
**/
SMMUResult_t
SMMUHAL_InvalidateCBTLBSync (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber
  )
{
  volatile uint32  dummy;

  SMMU_HAL_STACK_PROTECT (dummy);
  dummy = 0;
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F0, dummy);

  do {
    dummy = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x7F4);
  } while (dummy);

  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_RESUMESTALLEDTRANSACTION of context bank ctxBankNumber.

  Original: 0x857279bc
**/
SMMUResult_t
SMMUHAL_SetResumeStalledTransaction (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x8, value);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FSR of context bank ctxBankNumber.

  Original: 0x857279f4
**/
SMMUResult_t
SMMUHAL_GetFSR (
  uint32              baseVirtAddr,
  uint32              ctxBankNumber,
  SMMU_HAL_CBn_FSR_t  *fsr
  )
{
  fsr->raw = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x58);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FSRRESTORE of context bank ctxBankNumber.

  Original: 0x85727a30
**/
SMMUResult_t
SMMUHAL_SetFSRRestore (
  uint32              baseVirtAddr,
  uint32              ctxBankNumber,
  SMMU_HAL_CBn_FSR_t  fsr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x5C, fsr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FAR of context bank ctxBankNumber.

  Original: 0x85727a68
**/
SMMUResult_t
SMMUHAL_GetFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *far0
  )
{
  *far0 = SMMU_HAL_IN64 (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x60);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FAR0 of context bank ctxBankNumber.

  Original: 0x85727aa4
**/
SMMUResult_t
SMMUHAL_GetFAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *far0
  )
{
  *far0 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x60);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FAR1 of context bank ctxBankNumber.

  Original: 0x85727ae0
**/
SMMUResult_t
SMMUHAL_GetFAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *far1
  )
{
  *far1 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x64);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FAR of context bank ctxBankNumber.

  Original: 0x85727b1c
**/
SMMUResult_t
SMMUHAL_SetFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  far0
  )
{
  SMMU_HAL_OUT64 (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x60, far0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FAR0 of context bank ctxBankNumber.

  Original: 0x85727b54
**/
SMMUResult_t
SMMUHAL_SetFAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  far0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x60, far0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FAR1 of context bank ctxBankNumber.

  Original: 0x85727b8c
**/
SMMUResult_t
SMMUHAL_SetFAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  far1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x64, far1);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FSYN0 of context bank ctxBankNumber.

  Original: 0x85727bc4
**/
SMMUResult_t
SMMUHAL_GetFSYN0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *fsyn0
  )
{
  *fsyn0 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x68);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_FSYN1 of context bank ctxBankNumber.

  Original: 0x85727c00
**/
SMMUResult_t
SMMUHAL_GetFSYN1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *fsyn1
  )
{
  *fsyn1 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x6C);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FSYN0 of context bank ctxBankNumber.

  Original: 0x85727c3c
**/
SMMUResult_t
SMMUHAL_SetFSYN0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  fsyn0
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x68, fsyn0);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_FSYN1 of context bank ctxBankNumber.

  Original: 0x85727c74
**/
SMMUResult_t
SMMUHAL_SetFSYN1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  fsyn1
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x6C, fsyn1);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_IPAFAR of context bank ctxBankNumber.

  Original: 0x85727cac
**/
SMMUResult_t
SMMUHAL_GetIPAFAR (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ipafar
  )
{
  *ipafar = SMMU_HAL_IN64 (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x70);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_PAR0 of context bank ctxBankNumber.

  Original: 0x85727ce8
**/
SMMUResult_t
SMMUHAL_GetPAR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *par0
  )
{
  *par0 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x50);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_PAR1 of context bank ctxBankNumber.

  Original: 0x85727d24
**/
SMMUResult_t
SMMUHAL_GetPAR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint32  *par1
  )
{
  *par1 = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x54);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_ASID of context bank ctxBankNumber.

  Original: 0x85727d60
**/
SMMUResult_t
SMMUHAL_SetAsid (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint8   asid
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x34, asid);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_TTBR0 of context bank ctxBankNumber.

  Original: 0x85727d9c
**/
SMMUResult_t
SMMUHAL_SetTTBR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ttAddr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x20, (uint32)ttAddr);
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x24, (uint32)(ttAddr >> 32));

  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_TTBR0 of context bank ctxBankNumber.

  Original: 0x85727dfc
**/
SMMUResult_t
SMMUHAL_GetTTBR0 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ttAddr
  )
{
  *ttAddr = (uint64)SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x20)
            | ((uint64)SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x24) << 32);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_TTBR1 of context bank ctxBankNumber.

  Original: 0x85727e60
**/
SMMUResult_t
SMMUHAL_SetTTBR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  ttAddr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x28, (uint32)ttAddr);
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x2C, (uint32)(ttAddr >> 32));

  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_TTBR1 of context bank ctxBankNumber.

  Original: 0x85727ec0
**/
SMMUResult_t
SMMUHAL_GetTTBR1 (
  uint32  baseVirtAddr,
  uint32  ctxBankNumber,
  uint64  *ttAddr
  )
{
  *ttAddr = (uint64)SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x28)
            | ((uint64)SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x2C) << 32);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_TTBCR of context bank ctxBankNumber.

  Original: 0x85727f24
**/
SMMUResult_t
SMMUHAL_GetTTBCR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_TTBCR_t  *ttbcr
  )
{
  ttbcr->raw = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x30);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_TTBCR of context bank ctxBankNumber.

  Original: 0x85727f60
**/
SMMUResult_t
SMMUHAL_SetTTBCR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_TTBCR_t  ttbcr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x30, ttbcr.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_TCR2 of context bank ctxBankNumber.

  Original: 0x85727f98
**/
SMMUResult_t
SMMUHAL_GetTCR2 (
  uint32               baseVirtAddr,
  uint32               ctxBankNumber,
  SMMU_HAL_CBn_TCR2_t  *tcr2
  )
{
  tcr2->raw = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x10);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_TCR2 of context bank ctxBankNumber.

  Original: 0x85727fd4
**/
SMMUResult_t
SMMUHAL_SetTCR2 (
  uint32               baseVirtAddr,
  uint32               ctxBankNumber,
  SMMU_HAL_CBn_TCR2_t  tcr2
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x10, tcr2.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_CBn_ACTLR of context bank ctxBankNumber.

  Original: 0x8572800c
**/
SMMUResult_t
SMMUHAL_GetACTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_ACTLR_t  *actlr
  )
{
  actlr->raw = SMMU_HAL_IN (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x4);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_CBn_ACTLR of context bank ctxBankNumber.

  Original: 0x85728048
**/
SMMUResult_t
SMMUHAL_SetACTLR (
  uint32                baseVirtAddr,
  uint32                ctxBankNumber,
  SMMU_HAL_CBn_ACTLR_t  actlr
  )
{
  SMMU_HAL_OUT (baseVirtAddr, SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + (ctxBankNumber << 12), 0x4, actlr.raw);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_HTWAREQCTLR.

  Original: 0x85728080
**/
SMMUResult_t
SMMUHAL_SetHTWAReqCtlr (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6060, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_HUMCFG.

  Original: 0x85728094
**/
SMMUResult_t
SMMUHAL_SetHUMCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6800, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_FILTERCFG.

  Original: 0x857280a8
**/
SMMUResult_t
SMMUHAL_SetFilterCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6900, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TLBIFILTERCFG.

  Original: 0x857280bc
**/
SMMUResult_t
SMMUHAL_SetTLBIFilterCfg (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6904, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1SPTLBLOWERPTRS_0.

  Original: 0x857280d0
**/
SMMUResult_t
SMMUHAL_SetTC1SPTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6070, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1SPTLBLOWERPTRSn[index].

  Original: 0x857280e4
**/
SMMUResult_t
SMMUHAL_SetTC1SPTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6074, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BPTLBLOWERPTRS_0.

  Original: 0x857280fc
**/
SMMUResult_t
SMMUHAL_SetTC1BPTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x60F0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BPTLBLOWERPTRSn[index].

  Original: 0x85728110
**/
SMMUResult_t
SMMUHAL_SetTC1BPTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x60F4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BTLBLOWERPTRS_0.

  Original: 0x85728128
**/
SMMUResult_t
SMMUHAL_SetTC1BTLBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6170, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BTLBLOWERPTRSn[index].

  Original: 0x8572813c
**/
SMMUResult_t
SMMUHAL_SetTC1BTLBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6174, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1L0BFBLOWERPTRS_0.

  Original: 0x85728154
**/
SMMUResult_t
SMMUHAL_SetTC1L0BFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x61F0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1L0BFBLOWERPTRSn[index].

  Original: 0x85728168
**/
SMMUResult_t
SMMUHAL_SetTC1L0BFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x61F4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1GBBFBLOWERPTRS_0.

  Original: 0x85728180
**/
SMMUResult_t
SMMUHAL_SetTC1GBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6270, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1GBBFBLOWERPTRSn[index].

  Original: 0x85728194
**/
SMMUResult_t
SMMUHAL_SetTC1GBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6274, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1MBBFBLOWERPTRS_0.

  Original: 0x857281ac
**/
SMMUResult_t
SMMUHAL_SetTC1MBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x62F0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1MBBFBLOWERPTRSn[index].

  Original: 0x857281c0
**/
SMMUResult_t
SMMUHAL_SetTC1MBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x62F4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1KBBFBLOWERPTRS_0.

  Original: 0x857281d8
**/
SMMUResult_t
SMMUHAL_SetTC1KBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6370, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1KBBFBLOWERPTRSn[index].

  Original: 0x857281ec
**/
SMMUResult_t
SMMUHAL_SetTC1KBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6374, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC2GBBFBLOWERPTRS_0.

  Original: 0x85728204
**/
SMMUResult_t
SMMUHAL_SetTC2GBBFBLowerPtrs_0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6780, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC2GBBFBLOWERPTRSn[index].

  Original: 0x85728218
**/
SMMUResult_t
SMMUHAL_SetTC2GBBFBLowerPtrsn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6784, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1SPTLBSRAMBASEADDR0.

  Original: 0x85728230
**/
SMMUResult_t
SMMUHAL_SetTC1SPTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67A0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BPTLBSRAMBASEADDR0.

  Original: 0x85728244
**/
SMMUResult_t
SMMUHAL_SetTC1BPTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67A4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BTLBSRAMBASEADDR0.

  Original: 0x85728258
**/
SMMUResult_t
SMMUHAL_SetTC1BTLBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67A8, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1GBBFBSRAMBASEADDR0.

  Original: 0x8572826c
**/
SMMUResult_t
SMMUHAL_SetTC1GBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67B0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1MBBFBSRAMBASEADDR0.

  Original: 0x85728280
**/
SMMUResult_t
SMMUHAL_SetTC1MBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67B4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1KBBFBSRAMBASEADDR0.

  Original: 0x85728294
**/
SMMUResult_t
SMMUHAL_SetTC1KBBFBSRAMBaseAddr0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67B8, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1BTLBWIDTH0.

  Original: 0x857282a8
**/
SMMUResult_t
SMMUHAL_SetTC1BTLBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67D0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1MBBFBWIDTH0.

  Original: 0x857282bc
**/
SMMUResult_t
SMMUHAL_SetTC1MBBFBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67DC, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TC1KBBFBWIDTH0.

  Original: 0x857282d0
**/
SMMUResult_t
SMMUHAL_SetTC1KBBFBWidth0 (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x67E0, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SS2TBn[index].

  Original: 0x857282e4
**/
SMMUResult_t
SMMUHAL_SetSS2TBn (
  uint32  baseVirtAddr,
  uint32  index,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6C00, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NESTEDPREFETCHENABLE0.

  Original: 0x857282fc
**/
SMMUResult_t
SMMUHAL_SetNestedPrefetchEnable0 (
  uint32  baseVirtAddr,
  uint64  value
  )
{
  SMMU_HAL_OUT64 (baseVirtAddr, 0, 0x6960, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NESTEDPREFETCHENABLEn[index].

  Original: 0x85728310
**/
SMMUResult_t
SMMUHAL_SetNestedPrefetchEnablen (
  uint32  baseVirtAddr,
  uint32  index,
  uint64  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, (index << 2), 0x6960, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_NESTEDPREFETCHCTRL.

  Original: 0x85728328
**/
SMMUResult_t
SMMUHAL_SetNestedPrefetchCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6924, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SLOTMANAGERDEMANDREQCTRL.

  Original: 0x8572833c
**/
SMMUResult_t
SMMUHAL_SetSlotManagerDemandReqCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6928, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_SLOTMANAGERNESTEDREQCTRL.

  Original: 0x85728350
**/
SMMUResult_t
SMMUHAL_SetSlotManagerNestedReqCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6930, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_REGSMMUCLKCTRL.

  Original: 0x85728364
**/
SMMUResult_t
SMMUHAL_SetRegSMMUClkCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6064, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_TLBISCTRL.

  Original: 0x85728378
**/
SMMUResult_t
SMMUHAL_SetTLBISCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6908, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_THBSCTRL.

  Original: 0x8572838c
**/
SMMUResult_t
SMMUHAL_SetTHBSctrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A00, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBCTRL.

  Original: 0x857283a0
**/
SMMUResult_t
SMMUHAL_SetDebugTHBCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A04, value);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_DEBUGTHBCTRL.

  Original: 0x857283b4
**/
SMMUResult_t
SMMUHAL_GetDebugTHBCtrl (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  *value = SMMU_HAL_IN (baseVirtAddr, 0, 0x6A04);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBSTARTFILTERCTRL.

  Original: 0x857283cc
**/
SMMUResult_t
SMMUHAL_SetDebugTHBStartFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A10, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBLOGFILTERCTRL.

  Original: 0x857283e0
**/
SMMUResult_t
SMMUHAL_SetDebugTHBLogFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6AAC, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBLOGFILTERVMID.

  Original: 0x857283f4
**/
SMMUResult_t
SMMUHAL_SetDebugTHBLogFilterVmid (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6AC4, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBSTOPFILTERCTRL.

  Original: 0x85728408
**/
SMMUResult_t
SMMUHAL_SetDebugTHBStopFilterCtrl (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A5C, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBSTOPFILTERSTATE.

  Original: 0x8572841c
**/
SMMUResult_t
SMMUHAL_SetDebugTHBStopFilterState (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A6C, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_DEBUGTHBWCMD.

  Original: 0x85728430
**/
SMMUResult_t
SMMUHAL_SetDebugTHBWCmd (
  uint32  baseVirtAddr,
  uint32  value
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6A08, value);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_REGDYNCLKCTRL.

  Original: 0x85728444
**/
SMMUResult_t
SMMUHAL_SetRegDynClkCtrl (
  uint32                      baseVirtAddr,
  SMMU_HAL_REG_DYNCLK_CTRL_t  dynClkCtrl
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x605C, dynClkCtrl.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_REGDYNCLKCTRL.

  Original: 0x85728458
**/
SMMUResult_t
SMMUHAL_GetRegDynClkCtrl (
  uint32                      baseVirtAddr,
  SMMU_HAL_REG_DYNCLK_CTRL_t  *dynClkCtrl
  )
{
  dynClkCtrl->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x605C);
  return SMMU_ERR_OK;
}

/**
  Writes SMMU_MICROMMUCTRL.

  Original: 0x85728470
**/
SMMUResult_t
SMMUHAL_SetMicroMMUCtrl (
  uint32                     baseVirtAddr,
  SMMU_HAL_MICRO_MMU_CTRL_t  uMMUCtrl
  )
{
  SMMU_HAL_OUT (baseVirtAddr, 0, 0x6000, uMMUCtrl.raw);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_MICROMMUCTRL.

  Original: 0x85728480
**/
SMMUResult_t
SMMUHAL_GetMicroMMUCtrl (
  uint32                     baseVirtAddr,
  SMMU_HAL_MICRO_MMU_CTRL_t  *uMMUCtrl
  )
{
  uMMUCtrl->raw = SMMU_HAL_IN (baseVirtAddr, 0, 0x6000);
  return SMMU_ERR_OK;
}

#if !QHYP_SDM855

/**
  Reads SMMU_TBUPWRSTATUS.

  Original: 0x85728494
**/
SMMUResult_t
SMMUHAL_GetTbuPwrStatus (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  *value = SMMU_HAL_IN (baseVirtAddr, 0, 0x2204);
  return SMMU_ERR_OK;
}

/**
  Reads SMMU_STATSSYNCINVTBUACK.

  Original: 0x857284ac
**/
SMMUResult_t
SMMUHAL_GetStatsSyncInvTbuAck (
  uint32  baseVirtAddr,
  uint32  *value
  )
{
  *value = SMMU_HAL_IN (baseVirtAddr, 0, 0x25DC);
  return SMMU_ERR_OK;
}

#endif
