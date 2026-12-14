/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/855/src/SMMUConfig.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  SMMU instance configuration: per-device context bank layout, master SID
  assignments and device config tables (V1 and V2 silicon).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x8574efd0 HYP_CODE1 */
const uint8_t  CB_AVAIL = 1;

/* 0x857676b8 HYP_RW */
SMMUDeviceConfigEntry_t  smmuDeviceConfigData[2] = {
  {
    .baseVirtAddr        = 0x15000000,
    .szDevName           = "APPS_TCU",
    .smmuArch            = SMMU_ARCH_MMU500,
    .numNonSecureCBs     = 0x4f,
    .numSecureCBs        = 1,
    .numSMRGroupOverride = 0x95,
    .numCBGroupOverride  = 0x4f,
    .numIRPTOverride     = 0xff,
    .secureMastersList   = {
      0xc2,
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
      0x51c,
      0x51d,
      0x51e,
      0x51f,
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
          0x800000c4,
          0x86010000,
          0x80000440,
          0x800004a0,
          0x80810524,
          0x80000526,
          0x80000581,
          0x80000604,
          0x800007a4,
          0xffffffff
        }
      },
      { .clientVMID = AC_VM_TZ,   .uMaskedSIDs     = { 0x80000480, 0x800005e0, 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs     = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs     = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0x1d,
        .uMaskedSIDs      = {
          0x800000d6,
          0x800000c3,
          0x80000140,
          0x80000160,
          0x80000300,
          0x800003c0,
          0x800004e3,
          0x800004f6,
          0x80110504,
          0x80110506,
          0x80110508,
          0x80000512,
          0x80000520,
          0x80000521,
          0x80000522,
          0x800005a1,
          0x800005a2,
          0x800005a3,
          0x80000616,
          0x80000603,
          0x80000620,
          0x80010640,
          0x800006a0,
          0x800006c0,
          0x800006e0,
          0x80000760,
          0x800007b6,
          0x800007a3,
          0x800f0620
        }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80000513 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0x12,
        .uMaskedSIDs      = {
          0xa0401401,
          0xb4400002,
          0xb4400003,
          0xb4400004,
          0xb4400005,
          0xb4600006,
          0xb4600007,
          0xb4600008,
          0x80001421,
          0xb4000022,
          0xb4000023,
          0xb4000024,
          0xb4000025,
          0xb4000061,
          0x84202001,
          0x80002041,
          0x80001423,
          0x80002023
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 6,
        .uMaskedSIDs      = { 0xb4600009, 0xb4000064, 0x8000142a, 0x8000200a, 0x8000202a, 0x8000140a }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 4,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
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
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xa,
        .uMaskedSIDs      = {
          0x80601300,
          0x80001000,
          0x80201080,
          0x80001222,
          0x80201180,
          0x800010c0,
          0x800010e0,
          0x80201100,
          0x80001140,
          0x80001160
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 6,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80201303 }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 7,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80041301 }
      },
      {
        .clientVMID       = AC_VM_CP_NON_PIXEL,
        .interruptIndex   = 8,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3a,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80601304 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 9,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xe,
        .uMaskedSIDs      = {
          0x803f1d80,
          0x801f1dc0,
          0x800f1de0,
          0x80071df0,
          0x80031df8,
          0x80011dfc,
          0x80001dfe,
          0x803f1e00,
          0x801f1e40,
          0x800f1e60,
          0x80071e70,
          0x80031e78,
          0x80011e7c,
          0x80001e7e
        }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xa,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x86200840 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xb,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84200800 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xc,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80001040 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xd,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x802011c0 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 0xe,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84200801 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 0xf,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80001041 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0x10,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 2,
        .uMaskedSIDs      = { 0x80000021, 0x80000023 }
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
        .clientVMID     = AC_VM_DSP_EXT,
        .interruptIndex = 0x38,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_FUSION_MODEM,
        .interruptIndex = 0x39,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x83801c7f }
      },
      {
        .clientVMID     = AC_VM_CP_NON_PIXEL,
        .interruptIndex = 0x3a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 0x3b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0x3c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA_PREVIEW,
        .interruptIndex = 0x3d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_TOUCH,
        .interruptIndex = 0x3e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_SECDISP,
        .interruptIndex = 0x3f,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_WLAN,
        .interruptIndex = 0x40,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000642 }
      },
      {
        .clientVMID     = AC_VM_WLAN_COPYENG,
        .interruptIndex = 0x41,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000643 }
      },
      {
        .clientVMID     = RESERVED2,
        .interruptIndex = 0x42,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_VIDEO_FW,
        .interruptIndex = 0x43,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80001342 }
      },
      {
        .clientVMID     = AC_VM_SPSS_NONSP,
        .interruptIndex = 0x44,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SPSS_SP,
        .interruptIndex = 0x45,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x800705c0 }
      },
      {
        .clientVMID     = AC_VM_SSC_Q6_ELF,
        .interruptIndex = 0x46,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x800004e0, 0x800004eb, 0x800005a0 }
      },
      {
        .clientVMID     = AC_VM_CP_NPU,
        .interruptIndex = 0x47,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0xb4010062, 0xb4000065 }
      },
      {
        .clientVMID     = AC_VM_NPU_FW,
        .interruptIndex = 0x48,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0x80001460, 0x80002060 }
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA,
        .interruptIndex = 0x49,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 4,
        .uMaskedSIDs    = { 0x87a00841, 0x89a01001, 0x9b2000c1, 0x90a00141 }
      },
      {
        .clientVMID     = AC_VM_CP_CDSP,
        .interruptIndex = 0x4a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0xb400004a }
      },
      {
        .clientVMID     = AC_VM_CDSP_Q6_ELF,
        .interruptIndex = 0x4b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0x80001440, 0x80002040 }
      },
      {
        .clientVMID     = AC_VM_LPASS,
        .interruptIndex = 0x4c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 0xe,
        .uMaskedSIDs    = {
          0x800000c5,
          0x8c11010a,
          0x80000605,
          0x800007a5,
          0x86241940,
          0x90460b01,
          0x92900942,
          0x98c30308,
          0x80001b4c,
          0x91c30a14,
          0x80001b59,
          0x8c01135a,
          0x80001b80,
          0x9a81010c
        }
      },
      {
        .clientVMID     = AC_VM_ADSP_Q6_ELF,
        .interruptIndex = 0x4d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80001b20 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0x4e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000460 }
      },
      {
        .clientVMID     = AC_VM_TZ,
        .interruptIndex = 0x4f,
        .Valid          = 1,
        .secure         = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 6,
        .uMaskedSIDs    = { 0x842000c2, 0x82110500, 0x86410102, 0x8613010c, 0x80000602, 0x800007a2 }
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
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x84010000, 0x84000007, 0x84000009 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 6,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000002 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000004 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000005 }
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
        .uMaskedSIDs    = { 0x84000003 }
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      }
    }
  }
};

/* 0x8576cda0 HYP_RW */
SMMUDeviceConfigEntry_t  smmuDeviceConfigDataV2[2] = {
  {
    .baseVirtAddr        = 0x15000000,
    .szDevName           = "APPS_TCU",
    .smmuArch            = SMMU_ARCH_MMU500,
    .numNonSecureCBs     = 0x4f,
    .numSecureCBs        = 1,
    .numSMRGroupOverride = 0x95,
    .numCBGroupOverride  = 0x4f,
    .numIRPTOverride     = 0xff,
    .secureMastersList   = {
      0xc2,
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
      0x7a2,
      0xffff
    },
    .BPAttrCtrlConfigEntry ={
      {
        .clientVMID  = AC_VM_NONE,
        .uMaskedSIDs ={
          0x800000c4,
          0x86010000,
          0x80000440,
          0x80810524,
          0x80000526,
          0x84010180,
          0x80000604,
          0x800007a4,
          0xffffffff
        }
      },
      { .clientVMID = AC_VM_TZ,   .uMaskedSIDs     = { 0x80000480, 0x800005e0, 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs     = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs     = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0x1d,
        .uMaskedSIDs      = {
          0x800000d6,
          0x800000c3,
          0x80000140,
          0x80000160,
          0x80000300,
          0x800003c0,
          0x800004e3,
          0x800004f6,
          0x80110504,
          0x80110506,
          0x80000512,
          0x80010518,
          0x8000051f,
          0x80000520,
          0x80000521,
          0x80000522,
          0x800005a1,
          0x800005a2,
          0x800005a3,
          0x80000616,
          0x80000603,
          0x800f0620,
          0x80010640,
          0x800006a0,
          0x800006c0,
          0x800006e0,
          0x80000760,
          0x800007b6,
          0x800007a3
        }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x80000513, 0x8001051c, 0x8000051e }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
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
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 4,
        .uMaskedSIDs      = { 0x84601009, 0x8020140a, 0x84001084, 0x8020100a }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 4,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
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
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xa,
        .uMaskedSIDs      = {
          0x80002000,
          0x80202080,
          0x800020c0,
          0x800020e0,
          0x80202100,
          0x80002140,
          0x80002160,
          0x80202180,
          0x80602300,
          0x80002222
        }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 6,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80202303 }
      },
      {
        .clientVMID       = AC_VM_CP_BITSTREAM,
        .interruptIndex   = 7,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3c,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80042301 }
      },
      {
        .clientVMID       = AC_VM_CP_NON_PIXEL,
        .interruptIndex   = 8,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3a,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80602304 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 9,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 0xe,
        .uMaskedSIDs      = {
          0x803f1d80,
          0x801f1dc0,
          0x800f1de0,
          0x80071df0,
          0x80031df8,
          0x80011dfc,
          0x80001dfe,
          0x803f1e00,
          0x801f1e40,
          0x800f1e60,
          0x80071e70,
          0x80031e78,
          0x80011e7c,
          0x80001e7e
        }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xa,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x86200840 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xb,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84200800 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xc,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80002040 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0xd,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x802021c0 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 0xe,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84200801 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 0xf,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x3b,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x80002041 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 0x10,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 0x4e,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 4,
        .uMaskedSIDs      = { 0x80000021, 0x80000023, 0x800005e0, 0x800004a0 }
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
        .clientVMID     = AC_VM_DSP_EXT,
        .interruptIndex = 0x38,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_FUSION_MODEM,
        .interruptIndex = 0x39,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x83801c7f }
      },
      {
        .clientVMID     = AC_VM_CP_NON_PIXEL,
        .interruptIndex = 0x3a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_PIXEL,
        .interruptIndex = 0x3b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_BITSTREAM,
        .interruptIndex = 0x3c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA_PREVIEW,
        .interruptIndex = 0x3d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_TOUCH,
        .interruptIndex = 0x3e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_CP_SECDISP,
        .interruptIndex = 0x3f,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_WLAN,
        .interruptIndex = 0x40,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000642 }
      },
      {
        .clientVMID     = AC_VM_WLAN_COPYENG,
        .interruptIndex = 0x41,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000643 }
      },
      {
        .clientVMID     = RESERVED2,
        .interruptIndex = 0x42,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_VIDEO_FW,
        .interruptIndex = 0x43,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80002342 }
      },
      {
        .clientVMID     = AC_VM_SPSS_NONSP,
        .interruptIndex = 0x44,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_SPSS_SP,
        .interruptIndex = 0x45,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x800705c0 }
      },
      {
        .clientVMID     = AC_VM_SSC_Q6_ELF,
        .interruptIndex = 0x46,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 3,
        .uMaskedSIDs    = { 0x800004e0, 0x800004eb, 0x800005a0 }
      },
      {
        .clientVMID     = AC_VM_CP_NPU,
        .interruptIndex = 0x47,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 2,
        .uMaskedSIDs    = { 0x84011082, 0x84001085 }
      },
      {
        .clientVMID     = AC_VM_NPU_FW,
        .interruptIndex = 0x48,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001080 }
      },
      {
        .clientVMID     = AC_VM_CP_CAMERA,
        .interruptIndex = 0x49,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 5,
        .uMaskedSIDs    = { 0x86200841, 0x89a02001, 0x800020c1, 0x8b802061, 0x80002141 }
      },
      {
        .clientVMID     = AC_VM_CP_CDSP,
        .interruptIndex = 0x4a,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x8400104a }
      },
      {
        .clientVMID     = AC_VM_CDSP_Q6_ELF,
        .interruptIndex = 0x4b,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x84001040 }
      },
      {
        .clientVMID     = AC_VM_LPASS,
        .interruptIndex = 0x4c,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 0xe,
        .uMaskedSIDs    = {
          0x800000c5,
          0x8c11010a,
          0x80000605,
          0x800007a5,
          0x8e0b1140,
          0x8a911144,
          0x80001b47,
          0x80001b4c,
          0x94e80b12,
          0x93c10816,
          0x91420a19,
          0x80001b80,
          0x9b230088,
          0x9a81010c
        }
      },
      {
        .clientVMID     = AC_VM_ADSP_Q6_ELF,
        .interruptIndex = 0x4d,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80001b20 }
      },
      {
        .clientVMID     = AC_VM_HLOS,
        .interruptIndex = 0x4e,
        .Valid          = 1,
        .eCBType        = SMMU_CB_S2_CTX,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 1,
        .uMaskedSIDs    = { 0x80000460 }
      },
      {
        .clientVMID     = AC_VM_TZ,
        .interruptIndex = 0x4f,
        .Valid          = 1,
        .secure         = 1,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24,
        .uNumCfgSIDs    = 7,
        .uMaskedSIDs    = { 0x84600082, 0x82030500, 0x80a10508, 0x8063050c, 0x87a10010, 0x80000602, 0x800007a2 }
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
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } },
      { .clientVMID = 0xffffffff, .uMaskedSIDs   = { 0xffffffff } }
    },
    .ctxBankConfigEntry ={
      {
        .clientVMID       = AC_VM_HLOS,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 3,
        .uMaskedSIDs      = { 0x84010000, 0x84000007, 0x84000009 }
      },
      {
        .clientVMID       = AC_VM_CP_PIXEL,
        .interruptIndex   = 1,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 6,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000002 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 2,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000004 }
      },
      {
        .clientVMID       = AC_VM_HLOS,
        .interruptIndex   = 3,
        .Valid            = 1,
        .eCBType          = SMMU_CB_S1_CTX_S2_NESTED,
        .uS2NestedCBIndex = 7,
        .uIPABitWidth     = 0x24,
        .uNumCfgSIDs      = 1,
        .uMaskedSIDs      = { 0x84000005 }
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
        .uMaskedSIDs    = { 0x84000003 }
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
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
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      },
      {
        .clientVMID     = AC_VM_NONE,
        .interruptIndex = 0x3e,
        .eCBType        = SMMU_CB_S1_CTX_S2_BYPASS,
        .uIPABitWidth   = 0x24
      }
    }
  }
};

/* 0x85772488 HYP_RW */
SMMUConfig_t  smmuConfigInfo[1] = {
  { .numDevices = 2, .SMMUDeviceConfig = &smmuDeviceConfigData }
};

/* 0x85772498 HYP_RW */
SMMUConfig_t  smmuConfigInfoV2[1] = {
  { .numDevices = 2, .SMMUDeviceConfig = &smmuDeviceConfigDataV2 }
};

/* 0x857724a8 HYP_RW */
smmu_master_sid_info_t  smmu_master_sid_info[9] = {
  { .masterId = SMMU_MASTER_QUP0_HLOS_GSI,    .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800000d6 },
  { .masterId = SMMU_MASTER_QUP0_HLOS_SE,     .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800000c3 },
  { .masterId = SMMU_MASTER_QUP1_HLOS_GSI,    .devid = SMMU_APPS_TCU, .uMaskedSID = 0x80000616 },
  { .masterId = SMMU_MASTER_QUP1_HLOS_SE,     .devid = SMMU_APPS_TCU, .uMaskedSID = 0x80000603 },
  { .masterId = SMMU_MASTER_QUP2_HLOS_GSI,    .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800007b6 },
  { .masterId = SMMU_MASTER_QUP2_HLOS_SE,     .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800007a3 },
  { .masterId = SMMU_MASTER_QUP_SSC_HLOS_GSI, .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800004f6 },
  { .masterId = SMMU_MASTER_QUP_SSC_HLOS_SE,  .devid = SMMU_APPS_TCU, .uMaskedSID = 0x800004e3 }
};

/* 0x85772538 HYP_RW */
smmu_dev_cb_info_t  smmu_dev_cb_info[2] = {
  { .cb_info   = {
          { .available = 1, .cb_idx = 0x42 }, { .cb_idx = 0x50 }
        }
  },
  { .cb_info   = {
          { .cb_idx    = 0x50 }
        }
  }
};
