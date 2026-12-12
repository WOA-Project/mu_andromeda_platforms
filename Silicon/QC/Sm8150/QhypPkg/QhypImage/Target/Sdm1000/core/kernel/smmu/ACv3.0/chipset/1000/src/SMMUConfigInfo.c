/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/1000/src/SMMUConfigInfo.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
validate_and_program_pair (
  uint32_t  baseVirtAddr,
  uint32_t  first_s2cb_idx,
  uint32_t  cb_idx,
  uint32_t  reg_idx
  );

//
// Data
//
static struct aperture_reg_map_element  g_tzbsp_gpu_aperture_reg_map[4];

/* No address: declared in the stock debug info, not placed in the image. */
struct smmu_tlb_info_s  smmu_tlb_info_table[2];

/* No address: declared in the stock debug info, not placed in the image. */
SMMU_CBIntrInfo_t  aSMMU_CBIntrInfo[2];

/* No address: declared in the stock debug info, not placed in the image. */
SMMU_GlbFaultMap_t  aSMMU_GlbFault2DevID[13];

/* No address: declared in the stock debug info, not placed in the image. */
tbu_tlb_info_t  TbuTlbInfo_SMMU_APPS[9];

/* No address: declared in the stock debug info, not placed in the image. */
tbu_tlb_info_t  TbuTlbInfo_SMMU_GPU[2];

/* No address: declared in the stock debug info, not placed in the image. */
tcu_tlb_info_t  TcuTlbInfo_SMMU_APPS[4];

/* No address: declared in the stock debug info, not placed in the image. */
tcu_tlb_info_t  TcuTlbInfo_SMMU_GPU[4];

/* 0x8575f208 HYP_RW */
SMMU_Clock_t  aSMMUClocks[2] = {
  { .szClkName = "gcc_mmu_tcu_clk" }, { .szClkName = "gpucc_gpu_smmu_clk" }
};

/* 0x8575f2c0 HYP_RW */
static struct aperture_reg_map_element  g_tzbsp_gpu_aperture_reg_map[4] = {
  { .reg_addr = 0x2c60000, .cb_idx = 0xffffffff },
  { .reg_addr = 0x2c60004, .cb_idx = 0xffffffff },
  { .reg_addr = 0x206000c, .cb_idx = 0xffffffff },
  { .reg_addr = 0x2060010, .cb_idx = 0xffffffff }
};

//
// Code
//

// Original: 0x857284c4
int
smmu_tz_dyn_gpu_aper_reg_syscall (
  uint32_t  reg_cb_pair_1,
  uint32_t  reg_cb_pair_2,
  uint32_t  reg_cb_pair_3,
  uint32_t  reg_cb_pair_4
  )
{
  uint32_t                 first_s2cb_idx;
  SMMUDeviceConfigEntry_t  **p_SMMUDeviceConfig;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  uint32_t                 baseVirtAddr;
  int64                    value;
  uint32_t                 *i;
  uint32_t                 value2;
  _DWORD                   reg_pairs[3];

  reg_pairs[0]   = reg_cb_pair_2;
  reg_pairs[1]   = reg_cb_pair_3;
  reg_pairs[2]   = reg_cb_pair_4;
  first_s2cb_idx = -1;
  if ((*(volatile _DWORD *)0x1FC8000ULL) >= 0x60060200u) {
    p_SMMUDeviceConfig = &smmuConfigInfoV2[0].SMMUDeviceConfig;
  } else {
    p_SMMUDeviceConfig = &smmuConfigInfo[0].SMMUDeviceConfig;
  }

  pSMMUDeviceConfigEntry = *p_SMMUDeviceConfig;
  baseVirtAddr           = pSMMUDeviceConfigEntry[1].baseVirtAddr;
  do {
    ++first_s2cb_idx;
  } while (pSMMUDeviceConfigEntry[1].ctxBankConfigEntry[first_s2cb_idx].eCBType);

  if (SMMU_enable_clock (SMMU_MMSS_OXILI)) {
    return 14;
  }

  value = 0;
  for (i = reg_pairs; ; ++i) {
    validate_and_program_pair (baseVirtAddr, first_s2cb_idx, (uint8)reg_cb_pair_1, BYTE1 (reg_cb_pair_1));
    validate_and_program_pair (baseVirtAddr, first_s2cb_idx, BYTE2 (reg_cb_pair_1), HIBYTE (reg_cb_pair_1));
    if (++value == 4) {
      break;
    }

    value2        = *i;
    reg_cb_pair_1 = value2;
  }

  if (SMMU_disable_clock (SMMU_MMSS_OXILI)) {
    return 14;
  } else {
    return 0;
  }
}

// Original: 0x857285fc
SMMUDeviceConfigEntry_t *
SMMU_GetDeviceConfigEntry (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  SMMUDeviceConfigEntry_t  **p_SMMUDeviceConfig;

  if ((*(volatile uint32 *)0x1FC8000ULL) >= 0x60060200u) {
    p_SMMUDeviceConfig = &smmuConfigInfoV2[0].SMMUDeviceConfig;
  } else {
    p_SMMUDeviceConfig = &smmuConfigInfo[0].SMMUDeviceConfig;
  }

  return &(*p_SMMUDeviceConfig)[smmuDeviceID];
}

// Original: 0x85728640
void
validate_and_program_pair (
  uint32_t  baseVirtAddr,
  uint32_t  first_s2cb_idx,
  uint32_t  cb_idx,
  uint32_t  reg_idx
  )
{
  aperture_reg_map_element  *regaddr;
  SMMU_HAL_Secure_IDR1_t    uIDR1Val;

  uIDR1Val.raw = 0;
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &uIDR1Val);
  if ((cb_idx < first_s2cb_idx) && (reg_idx <= 3)) {
    regaddr                      = &g_tzbsp_gpu_aperture_reg_map[reg_idx];
    *(_DWORD *)regaddr->reg_addr = (baseVirtAddr
                                    + (cb_idx << 12)
                                    + ((((int)uIDR1Val.raw >> 31) & 0xF000) + 4096) * (2 << ((uIDR1Val.raw >> 28) & 7)))
                                   & 0xFFFFF;
    regaddr->cb_idx = cb_idx;
  }
}

// Original: 0x857286f8
int
SMMU_Program_GPU_PRR (
  void
  )
{
  SMMUDeviceConfigEntry_t  **p_SMMUDeviceConfig;
  uint32                   baseVirtAddr;
  uint32                   *dwVal;
  uint32                   value;
  uint32                   value2;
  int                      ctxBankNumber;
  SMMU_HAL_Secure_IDR1_t   SecureIdr1;
  DALSYSPropertyVar        pDALPropVar;
  SMMU_HAL_CBn_ACTLR_t     actlr;
  DALSYSMemAddr            hDALProps[2];

  SecureIdr1.raw     = 0;
  p_SMMUDeviceConfig = &smmuConfigInfoV2[0].SMMUDeviceConfig;
  if ((*(volatile _DWORD *)0x1FC8000ULL) < 0x60060200u) {
    p_SMMUDeviceConfig = &smmuConfigInfo[0].SMMUDeviceConfig;
  }

  baseVirtAddr = (*p_SMMUDeviceConfig)[1].baseVirtAddr;
  if (DALSYS_GetDALPropertyHandleStrEx ("/dev/hyp_config_oem", hDALProps, DEVCFG_PROP_INFO_OEM)) {
    return -1;
  }

  if (DALSYS_GetPropertyValue (hDALProps, "hyp_gpu_prr_config_reg_addr", 0, &pDALPropVar)) {
    return -2;
  }

  dwVal = (uint32 *)pDALPropVar.Val.dwVal;
  if (DALSYS_GetPropertyValue (hDALProps, "hyp_gpu_prr_base_addr_phys_hi", 0, &pDALPropVar)) {
    return -3;
  }

  value = pDALPropVar.Val.dwVal;
  if (DALSYS_GetPropertyValue (hDALProps, "hyp_gpu_prr_base_addr_phys_lo", 0, &pDALPropVar)) {
    return -4;
  }

  value2 = pDALPropVar.Val.dwVal;
  if (SMMU_enable_clock (SMMU_MMSS_OXILI)) {
    return 14;
  }

  *dwVal   = value2;
  dwVal[1] = value;
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &SecureIdr1);
  if (SecureIdr1.raw) {
    ctxBankNumber = 0;
    do {
      SMMUHAL_GetACTLR (baseVirtAddr, ctxBankNumber, &actlr);
      actlr.raw |= 0x20u;
      SMMUHAL_SetACTLR (baseVirtAddr, ctxBankNumber++, actlr);
    } while (ctxBankNumber < LOBYTE (SecureIdr1.raw));
  }

  if (SMMU_disable_clock (SMMU_MMSS_OXILI)) {
    return 14;
  } else {
    return 0;
  }
}

// Original: 0x857288a4
void
SMMU_ProgramGPUAPRegisters (
  void
  )
{
  (*(volatile uint32 *)0x2C60000ULL) = 688128;
  (*(volatile uint32 *)0x2C60004ULL) = 692224;
  (*(volatile uint32 *)0x2C60008ULL) = 0;
}

// Original: 0x857288c4
uint32
SMMU_GetMaxSecureMIDs (
  void
  )
{
  return 20;
}

// Original: 0x857288cc
SMMUDeviceId_t
SMMU_map_tzDev_to_smmuDev (
  tz_device_e_type  tzDev
  )
{
  if ((uint32)tzDev > TZ_DEVICE_JPEG) {
    return SMMU_MASTER_DEV_ID_COUNT;
  }

  if (((1 << tzDev) & 0xF600047) != 0) {
    return SMMU_APPS_TCU;
  }

  if (tzDev == TZ_DEVICE_GPU) {
    return SMMU_MMSS_OXILI;
  } else {
    return SMMU_MASTER_DEV_ID_COUNT;
  }
}

// Original: 0x8572890c
tz_device_e_type
SMMU_map_smmuDev_to_tzDev (
  SMMUDeviceId_t  sDev
  )
{
  if (sDev == SMMU_MMSS_OXILI) {
    return TZ_DEVICE_GPU;
  } else {
    return TZ_DEVICE_COUNT;
  }
}
