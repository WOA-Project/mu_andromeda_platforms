/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/1000/src/SMMUConfig.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x85746458 HYP_CODE1 */
const uint8_t  CB_AVAIL = 1;

/* 0x8575f300 HYP_RW */
SMMUDeviceConfigEntry_t  smmuDeviceConfigData[2] = {
  {
    .baseVirtAddr        = 0x15000000,
    .szDevName           = "APPS_TCU",
    .smmuArch            = SMMU_ARCH_MMU500,
    .numNonSecureCBs     = 0x7f,
    .numSecureCBs        = 1,
    .numSMRGroupOverride = 0xd4,
    .numCBGroupOverride  = 0x7f,
    .numIRPTOverride     = 0xff,
    .secureMastersList   = {
      0x7fe,
      0x4e2,
      0x500,
      0x501,
      0x502,
      0x503,
      0x50c,
      0x50d,
      0x50e,
      0x50f,
      0x510,
      0x511,
      0x602,
      0x7a2,
      0x480,
      0x5e0,
      0xffff
    },
    .BPAttrCtrlConfigEntry ={
      {
        .clientVMID  = AC_VM_NONE,
        .uMaskedSIDs ={
          0x82c00404,
          0x80010400,
          0x80000440,
          0x80000480,
          0x81810424,
          0x80000526,
          0x80000581,
          0x800007a4,
          0xffffffff
        }
      },
      { .clientVMID = AC_VM_TZ,   .uMaskedSIDs   = { 0x80000480, 0x800005e0, 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0x1f,
        .uMaskedSIDs      = {
          0x80000000,
          0x80000060,
          0x800004c3,
          0x800004d6,
          0x80000140,
          0x80000160,
          0x800002e0,
          0x80000300,
          0x800004e3,
          0x80130504,
          0x80010508,
          0x80000512,
          0x80050518,
          0x8000051f,
          0x80000520,
          0x80000521,
          0x80000522,
          0x800005a1,
          0x800005a2,
          0x800005a3,
          0x80000603,
          0x80000616,
          0x800f0620,
          0x80010640,
          0x800006a0,
          0x800006c0,
          0x80000760,
          0x800007a3,
          0x800007b6,
          0x800007c0,
          0x800007e0
        }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 2,
        .uMaskedSIDs      = { 0x80000513, 0x8000051e }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 9,
        .uMaskedSIDs      = {
          0x84601001,
          0x84601002,
          0x84601003,
          0x84601004,
          0x84601005,
          0x84601006,
          0x84601007,
          0x84601008,
          0x84001081
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 2,
        .uMaskedSIDs      = { 0x84601009, 0x84001084 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 4,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xc,
        .uMaskedSIDs      = {
          0x80001b21,
          0x80001b23,
          0x80001b24,
          0x80001b25,
          0x80001b2f,
          0x80081b46,
          0x80021b4d,
          0x80011b50,
          0x80001b53,
          0x80001b58,
          0x80011b5c,
          0x80001b5e
        }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 5,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xb,
        .uMaskedSIDs      = {
          0x84200800,
          0x84e00a00,
          0x80002000,
          0x80002040,
          0x80002042,
          0x80202100,
          0x80202140,
          0x83202080,
          0x80602300,
          0x830020c0,
          0x830020e0
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 6,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x84200801, 0x80002041, 0x80202303 }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 7,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80042301 }
      },
      {
        .clientVMID       = AC_VM_CP_NON_PIXEL,
        .interruptIndex   = 8,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6a,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80602304 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 9,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 4,
        .uMaskedSIDs      = { 0x807f1c80, 0x807f1d00, 0x807f1d80, 0x807f1e00 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0xa,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_NESTED,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 4,
        .uMaskedSIDs    = { 0x80000021, 0x80000023, 0x800004a0, 0x800005e0 }
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xb,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xc,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xd,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xe,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0xf,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x10,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x11,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x12,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x13,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x14,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x15,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x16,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x17,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x18,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x19,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x34,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x35,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x36,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x37,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x38,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x39,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      { .clientVMID = AC_VM_NONE,.eCBType     = SMMU_CB_S1_CTX_S2_BYPASS, .uIPABitWidth = 0x24},
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x40,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x41,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x42,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x43,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x44,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x45,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x46,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x47,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x48,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x49,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x50,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x51,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x52,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x53,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x54,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x55,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x56,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x57,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x58,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x59,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x60,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x61,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x62,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x63,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x64,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x65,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x66,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x67,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x68,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x69,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_NON_PIXEL,
        .interruptIndex = 0x6a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 0x6b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0x6c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA_PREVIEW,
        .interruptIndex = 0x6d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_TOUCH,
        .interruptIndex = 0x6e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_SECDISP,
        .interruptIndex = 0x6f,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_WLAN,
        .interruptIndex = 0x70,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000642 }
      },
      {
        .clientVMID     = AC_VM_WLAN_COPYENG,
        .interruptIndex = 0x71,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000643 }
      },
      {
        .clientVMID     = RESERVED2,
        .interruptIndex = 0x72,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_VIDEO_FW,
        .interruptIndex = 0x73,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80002342 }
      },
      {
        .clientVMID     = AC_VM_SPSS_NONSP,
        .interruptIndex = 0x74,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SPSS_SP,
        .interruptIndex = 0x75,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x800705c0 }
      },
      {
        .clientVMID     = AC_VM_SSC_Q6_ELF,
        .interruptIndex = 0x76,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x800004e0, 0x800004eb, 0x800005a0 }
      },
      {
        .clientVMID     = AC_VM_CP_NPU,
        .interruptIndex = 0x77,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0x84011082, 0x84001085 }
      },
      {
        .clientVMID     = AC_VM_NPU_FW,
        .interruptIndex = 0x78,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001080 }
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA,
        .interruptIndex = 0x79,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x85e00a01, 0x80002001, 0x8f602081 }
      },
      {
        .clientVMID     = AC_VM_CP_CDSP,
        .interruptIndex = 0x7a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x8400104a }
      },
      {
        .clientVMID     = AC_VM_CDSP_Q6_ELF,
        .interruptIndex = 0x7b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001040 }
      },
      {
        .clientVMID     = AC_VM_LPASS,
        .interruptIndex = 0x7c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 0xe,
        .uMaskedSIDs    = {
          0x82c00405,
          0x8c11010a,
          0x800007a5,
          0x922b0940,
          0x8a911144,
          0x80001b47,
          0x80001b4c,
          0x80001b52,
          0x92210956,
          0x80001b59,
          0x92a1095a,
          0x80001b80,
          0x9b230088,
          0x8241198c
        }
      },
      {
        .clientVMID     = AC_VM_ADSP_Q6_ELF,
        .interruptIndex = 0x7d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80001b20 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0x7e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000460 }
      },
      {
        .clientVMID     = AC_VM_TZ,
        .interruptIndex = 0x7f,
        .Valid          = 1,
        .secure         = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 6,
        .uMaskedSIDs    = { 0x82600482, 0x82030500, 0x8383040c, 0x80c10510, 0x80000602, 0x800007a2 }
      }
    }
  },
  {
    .baseVirtAddr          = 0x2ca0000,
    .szDevName             = "GPU",
    .smmuArch              = SMMU_ARCH_MMU500,
    .numNonSecureCBs       = 8,
    .numSMRGroupOverride   = 0xffff,
    .numCBGroupOverride    = 0xff,
    .numIRPTOverride       = 0xff,
    .secureMastersList     = { 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff },
    .BPAttrCtrlConfigEntry ={
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c010000 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 6,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000002 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000004 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000005 }
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 4,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SHARED_GPU_PIL,
        .interruptIndex = 5,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x8c000003 }
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 6,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 7,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 8,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 9,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xa,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xb,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xc,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xd,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xe,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xf,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x10,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x11,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x12,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x13,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x14,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x15,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x16,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x17,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x18,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x19,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x34,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x35,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x36,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x37,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x38,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x39,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x40,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x41,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x42,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x43,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x44,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x45,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x46,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x47,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x48,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x49,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x64,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x65,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x66,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x67,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x68,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x69,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x70,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x71,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x72,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x73,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x74,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x75,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x76,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x77,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x78,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x79,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      }
    }
  }
};

/* 0x85768508 HYP_RW */
SMMUDeviceConfigEntry_t  smmuDeviceConfigDataV2[2] = {
  {
    .baseVirtAddr        = 0x15000000,
    .szDevName           = "APPS_TCU",
    .smmuArch            = SMMU_ARCH_MMU500,
    .numNonSecureCBs     = 0x7f,
    .numSecureCBs        = 1,
    .numSMRGroupOverride = 0xd4,
    .numCBGroupOverride  = 0x7f,
    .numIRPTOverride     = 0xff,
    .secureMastersList   = {
      0x4c2,
      0x4e2,
      0x500,
      0x501,
      0x502,
      0x503,
      0x508,
      0x509,
      0x50c,
      0x50d,
      0x50e,
      0x50f,
      0x510,
      0x511,
      0x602,
      0x7fe,
      0x7a2,
      0x480,
      0x5e0,
      0xffff
    },
    .BPAttrCtrlConfigEntry ={
      {
        .clientVMID  = AC_VM_NONE,
        .uMaskedSIDs ={
          0x800004c4,
          0x82010400,
          0x80000440,
          0x80000480,
          0x81810424,
          0x80000526,
          0x80010580,
          0x81e00604,
          0xffffffff
        }
      },
      { .clientVMID = AC_VM_TZ,   .uMaskedSIDs   = { 0x80000480, 0x800005e0, 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0x1d,
        .uMaskedSIDs      = {
          0x80000000,
          0x80000060,
          0x800004c3,
          0x800004d6,
          0x80000140,
          0x80000160,
          0x800002e0,
          0x80000300,
          0x800004e3,
          0x80130504,
          0x80000512,
          0x80010518,
          0x8000051f,
          0x80000520,
          0x80000521,
          0x80000522,
          0x800005a1,
          0x800005a2,
          0x800005a3,
          0x80000603,
          0x80000616,
          0x80000620,
          0x80010640,
          0x800006a0,
          0x800006c0,
          0x800007a3,
          0x800007b6,
          0x800007c0,
          0x800007e0
        }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x80000513, 0x8000051e, 0x8001051c }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 9,
        .uMaskedSIDs      = {
          0x84601001,
          0x84601002,
          0x84601003,
          0x84601004,
          0x84601005,
          0x84601006,
          0x84601007,
          0x84601008,
          0x84001081
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 2,
        .uMaskedSIDs      = { 0x84601009, 0x84001084 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 4,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xc,
        .uMaskedSIDs      = {
          0x80001b21,
          0x80001b23,
          0x80001b24,
          0x80001b25,
          0x80001b2f,
          0x80081b46,
          0x80021b4d,
          0x80011b50,
          0x80001b53,
          0x80001b58,
          0x80011b5c,
          0x80001b5e
        }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 5,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xb,
        .uMaskedSIDs      = {
          0x84200800,
          0x84e00a00,
          0x80002000,
          0x80002040,
          0x80002042,
          0x80202100,
          0x80202140,
          0x83202080,
          0x80602300,
          0x830020c0,
          0x830020e0
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 6,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x84200801, 0x80002041, 0x80202303 }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 7,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80042301 }
      },
      {
        .clientVMID       = AC_VM_CP_NON_PIXEL,
        .interruptIndex   = 8,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x6a,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80602304 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 9,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x7e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 4,
        .uMaskedSIDs      = { 0x807f1c80, 0x807f1d00, 0x807f1d80, 0x807f1e00 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0xa,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_NESTED,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 4,
        .uMaskedSIDs    = { 0x80000021, 0x80000023, 0x800004a0, 0x800005e0 }
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xb,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xc,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xd,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xe,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0xf,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x10,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x11,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x12,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x13,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x14,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x15,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x16,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x17,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x18,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x19,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x34,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x35,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x36,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x37,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x38,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x39,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      { .clientVMID = AC_VM_NONE,.eCBType     = SMMU_CB_S1_CTX_S2_BYPASS,.uIPABitWidth = 0x24 },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x40,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x41,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x42,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x43,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x44,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x45,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x46,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x47,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x48,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x49,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x50,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x51,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x52,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x53,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x54,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x55,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x56,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x57,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x58,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x59,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x5f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x60,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x61,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x62,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x63,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x64,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x65,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x66,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x67,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x68,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x69,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_NON_PIXEL,
        .interruptIndex = 0x6a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 0x6b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0x6c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA_PREVIEW,
        .interruptIndex = 0x6d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_TOUCH,
        .interruptIndex = 0x6e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_SECDISP,
        .interruptIndex = 0x6f,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_WLAN,
        .interruptIndex = 0x70,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000642 }
      },
      {
        .clientVMID     = AC_VM_WLAN_COPYENG,
        .interruptIndex = 0x71,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000643 }
      },
      {
        .clientVMID     = RESERVED2,
        .interruptIndex = 0x72,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_VIDEO_FW,
        .interruptIndex = 0x73,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80002342 }
      },
      {
        .clientVMID     = AC_VM_SPSS_NONSP,
        .interruptIndex = 0x74,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SPSS_SP,
        .interruptIndex = 0x75,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x800705c0 }
      },
      {
        .clientVMID     = AC_VM_SSC_Q6_ELF,
        .interruptIndex = 0x76,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x800004e0, 0x800004eb, 0x800005a0 }
      },
      {
        .clientVMID     = AC_VM_CP_NPU,
        .interruptIndex = 0x77,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0x84011082, 0x84001085 }
      },
      {
        .clientVMID     = AC_VM_NPU_FW,
        .interruptIndex = 0x78,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001080 }
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA,
        .interruptIndex = 0x79,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x85e00a01, 0x80002001, 0x8b602081 }
      },
      {
        .clientVMID     = AC_VM_CP_CDSP,
        .interruptIndex = 0x7a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x8400104a }
      },
      {
        .clientVMID     = AC_VM_CDSP_Q6_ELF,
        .interruptIndex = 0x7b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001040 }
      },
      {
        .clientVMID     = AC_VM_LPASS,
        .interruptIndex = 0x7c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 0xe,
        .uMaskedSIDs    = {
          0x800004c5,
          0x8c11010a,
          0x85a00205,
          0x922b0940,
          0x8a911144,
          0x8a901147,
          0x922b0940,
          0x80001b4c,
          0x82481912,
          0x80001b56,
          0x9c620319,
          0x80001b80,
          0x9b230088,
          0x81a11a0c
        }
      },
      {
        .clientVMID     = AC_VM_ADSP_Q6_ELF,
        .interruptIndex = 0x7d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80001b20 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0x7e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000460 }
      },
      {
        .clientVMID     = AC_VM_TZ,
        .interruptIndex = 0x7f,
        .Valid          = 1,
        .secure         = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 7,
        .uMaskedSIDs    = { 0x80e00402, 0x82430500, 0x83610408, 0x8283050c, 0x80a10510, 0x81a00602, 0x80000760 }
      }
    }
  },
  {
    .baseVirtAddr          = 0x2ca0000,
    .szDevName             = "GPU",
    .smmuArch              = SMMU_ARCH_MMU500,
    .numNonSecureCBs       = 8,
    .numSMRGroupOverride   = 0xffff,
    .numCBGroupOverride    = 0xff,
    .numIRPTOverride       = 0xff,
    .secureMastersList     = { 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff },
    .BPAttrCtrlConfigEntry ={
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c010000 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 6,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000002 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000004 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x8c000005 }
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 4,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SHARED_GPU_PIL,
        .interruptIndex = 5,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x8c000003 }
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 6,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 7,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 8,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 9,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xa,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xb,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xc,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xd,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xe,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0xf,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x10,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x11,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x12,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x13,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x14,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x15,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x16,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x17,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x18,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x19,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x1f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x34,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x35,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x36,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x37,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x38,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x39,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x40,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x41,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x42,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x43,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x44,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x45,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x46,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x47,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x48,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x49,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x4f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x20,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x21,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x22,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x23,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x24,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x25,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x26,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x27,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x28,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x29,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x2f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x30,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x31,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x32,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x33,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x64,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x65,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x66,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x67,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x68,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x69,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x6f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x70,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x71,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x72,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x73,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x74,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x75,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x76,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x77,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x78,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x79,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7a,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7b,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7c,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7d,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x7f,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      }
    }
  }
};

/* 0x85771710 HYP_RW */
SMMUConfig_t  smmuConfigInfo[1] = {
  { .numDevices = 2, .SMMUDeviceConfig = &smmuDeviceConfigData }
};

/* 0x85771720 HYP_RW */
SMMUConfig_t  smmuConfigInfoV2[1] = {
  { .numDevices = 2, .SMMUDeviceConfig = &smmuDeviceConfigDataV2 }
};

/* 0x85771730 HYP_RW */
smmu_dev_cb_info_t  smmu_dev_cb_info[2] = {
  { .cb_info = {
                                                   { .cb_idx  = 0x80 }
                                                 }
  },                                           { .cb_info = {
                                                   { .cb_idx  = 0x80 }
                                                 }
  }
};

/* 0x858be600 HYP_ZI */
smmu_master_sid_info_t  smmu_master_sid_info[1];
