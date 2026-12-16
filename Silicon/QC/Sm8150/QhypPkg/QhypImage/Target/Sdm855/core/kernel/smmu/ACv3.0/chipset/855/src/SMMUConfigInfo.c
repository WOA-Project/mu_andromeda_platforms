/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/855/src/SMMUConfigInfo.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  SMMU configuration access: device config entry lookup by SoC version, GPU
  aperture and PRR programming, TLB and interrupt info tables, and TZ / SMMU
  device ID mapping.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define DAL_SUCCESS  0

#define TCSR_SOC_HW_VERSION_ADDR  0x01FC8000u
#define SOC_HW_VERSION_V2         0x60030200u /* smmuConfigInfoV2 from this version on */

#define SMMU_GPU_CLOCK_ERR      14  /* SMMU_enable_clock / SMMU_disable_clock failure */
#define GPU_APERTURE_REG_COUNT  4u

#define GPU_APERTURE_CNTL_LO_ADDR  0x02C60000u
#define GPU_APERTURE_CNTL_HI_ADDR  0x02C60004u
#define GPU_APERTURE_CNTL_ADDR     0x02C60008u

#define SMMU_MAX_SECURE_MIDS  21u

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

static void
validate_and_program_pair (
  uint32_t  baseVirtAddr,
  uint32_t  first_s2cb_idx,
  uint32_t  cb_idx,
  uint32_t  reg_idx
  );

//
// The tables below are not referenced by the hypervisor code; stock keeps
// them in the image.
//

/* 0x85767508 HYP_RW */
struct smmu_tlb_info_s  smmu_tlb_info_table[2] = {
  { .num_flows = 0, .max_tc1_tlb = 0,     .max_tc1_bfb = 0,    .max_tc2_bfb = 0    },
  { .num_flows = 2, .max_tc1_tlb = 0x120, .max_tc1_bfb = 0x60, .max_tc2_bfb = 0x30 },
};

/* 0x85767528 HYP_RW: context bank interrupt (bits 15:0) and context bank
   index (bits 31:16) per SMMU, terminated by 0xFFFFFFFF. */
SMMU_CBIntrInfo_t  aSMMU_CBIntrInfo[2] = {
  {
    .aCBIntrInfo ={
      0x004f01b9, 0x004e01b8, 0x004d01b7, 0x004c01b6, 0x004b01b5,
      0x004a01b4, 0x004901b3, 0x004801b2, 0x004701b1, 0x004601b0,
      0x004501af, 0x004401ae, 0x004301ad, 0x004201ac, 0x004101ab,
      0x00400179, 0x003f0178, 0x003e0177, 0x003d0176, 0x003c0175,
      0x003b0174, 0x003a0173, 0x00390172, 0x00380171, 0xffffffff,
    }
  },
  {
    .aCBIntrInfo ={
      0x000702cf, 0x000602ce, 0x000502cd, 0xffffffff,
    }
  },
};

/* 0x857675f0 HYP_RW: global fault status bit to SMMU device (-1: none). */
SMMU_GlbFaultMap_t  aSMMU_GlbFault2DevID[13] = {
  { .bitPos = 0,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 1,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 2,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 3,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 4,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 5,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 6,  .devID = SMMU_MMSS_OXILI    },
  { .bitPos = 7,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 8,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 9,  .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 10, .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 11, .devID = (SMMUDeviceId_t)-1 },
  { .bitPos = 12, .devID = (SMMUDeviceId_t)-1 },
};

/* No address: declared in the stock debug info, not placed in the image. */
tbu_tlb_info_t  TbuTlbInfo_SMMU_APPS[9];

/* No address: declared in the stock debug info, not placed in the image. */
tbu_tlb_info_t  TbuTlbInfo_SMMU_GPU[2];

/* No address: declared in the stock debug info, not placed in the image. */
tcu_tlb_info_t  TcuTlbInfo_SMMU_APPS[4];

/* No address: declared in the stock debug info, not placed in the image. */
tcu_tlb_info_t  TcuTlbInfo_SMMU_GPU[4];

/* 0x85767658 HYP_RW */
SMMU_Clock_t  aSMMUClocks[2] = {
  { .szClkName = "gcc_mmu_tcu_clk" }, { .szClkName = "gpucc_gpu_smmu_clk" }
};

/* 0x85767678 HYP_RW */
static struct aperture_reg_map_element  g_tzbsp_gpu_aperture_reg_map[4] = {
  { .reg_addr = 0x2c60000, .cb_idx = 0xffffffff },
  { .reg_addr = 0x2c60004, .cb_idx = 0xffffffff },
  { .reg_addr = 0x206000c, .cb_idx = 0xffffffff },
  { .reg_addr = 0x2060010, .cb_idx = 0xffffffff }
};

//
// Code
//

/**
  Returns the configuration entry of an SMMU instance, from the table that
  matches the SoC hardware version.

  Original: 0x8572a170. Also inlined into smmu_tz_dyn_gpu_aper_reg_syscall
  and SMMU_Program_GPU_PRR in stock.
**/
__attribute__ ((always_inline))
SMMUDeviceConfigEntry_t *
SMMU_GetDeviceConfigEntry (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  uint32  socVersion;

  socVersion = *(volatile uint32 *)(uintptr_t)TCSR_SOC_HW_VERSION_ADDR;

  if (socVersion < SOC_HW_VERSION_V2) {
    return &smmuConfigInfo[0].SMMUDeviceConfig[smmuDeviceID];
  }

  return &smmuConfigInfoV2[0].SMMUDeviceConfig[smmuDeviceID];
}

/**
  Syscall: points GPU aperture registers at GPU SMMU S1 context banks.

  Each reg_cb_pair_n packs two (context bank, aperture register) pairs:
  cb1 in bits 7:0, reg1 in 15:8, cb2 in 23:16, reg2 in 31:24.

  Original: 0x8572a040
**/
int
smmu_tz_dyn_gpu_aper_reg_syscall (
  uint32_t  reg_cb_pair_1,
  uint32_t  reg_cb_pair_2,
  uint32_t  reg_cb_pair_3,
  uint32_t  reg_cb_pair_4
  )
{
  uint32_t                 reg_pairs[4] = { reg_cb_pair_1, reg_cb_pair_2, reg_cb_pair_3, reg_cb_pair_4 };
  uint32_t                 first_s2cb_idx;
  SMMUAddr_t               baseVirtAddr;
  uint32_t                 reg2;
  uint32_t                 cb2;
  uint32_t                 cb1;
  uint32_t                 reg1;
  uint32_t                 i;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_MMSS_OXILI);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  //
  // S1 context banks come first; the first S2 bank ends the valid range.
  //
  first_s2cb_idx = 0;
  while (pSMMUDeviceConfigEntry->ctxBankConfigEntry[first_s2cb_idx].eCBType != SMMU_CB_S2_CTX) {
    first_s2cb_idx++;
  }

  if (SMMU_enable_clock (SMMU_MMSS_OXILI) != 0) {
    return SMMU_GPU_CLOCK_ERR;
  }

  for (i = 0; i < 4; i++) {
    cb1  = reg_pairs[i] & 0xFF;
    reg1 = (reg_pairs[i] >> 8) & 0xFF;
    cb2  = (reg_pairs[i] >> 16) & 0xFF;
    reg2 = reg_pairs[i] >> 24;

    validate_and_program_pair (baseVirtAddr, first_s2cb_idx, cb1, reg1);
    validate_and_program_pair (baseVirtAddr, first_s2cb_idx, cb2, reg2);
  }

  if (SMMU_disable_clock (SMMU_MMSS_OXILI) != 0) {
    return SMMU_GPU_CLOCK_ERR;
  }

  return 0;
}

/**
  Returns the offset of context bank 0 from the SMMU base: the global
  register space is (2 << NUMPAGENDXB) pages of 4 KB or 64 KB.

  Inlined into validate_and_program_pair in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
uint32
SMMU_HAL_CTX_BANK0_OFFSET (
  uint32  baseAddr
  )
{
  uint32                  uNumPage;
  uint32                  uPageSize;
  SMMU_HAL_Secure_IDR1_t  uIDR1Val;

  uIDR1Val.raw = 0;
  SMMUHAL_GetSecureIDR1 (baseAddr, &uIDR1Val);
  uPageSize = uIDR1Val.formatted.PAGESIZE ? 0x10000 : 0x1000;
  uNumPage  = 2 << uIDR1Val.formatted.NUMPAGENDXB;

  return uPageSize * uNumPage;
}

/**
  Points GPU aperture register reg_idx at S1 context bank cb_idx, when the
  bank is an S1 bank and the register exists.

  Original: 0x8572a1b4
**/
static void
validate_and_program_pair (
  uint32_t  baseVirtAddr,
  uint32_t  first_s2cb_idx,
  uint32_t  cb_idx,
  uint32_t  reg_idx
  )
{
  uint32_t  s1cboffset;
  uint32_t  s1cbaddr;
  uint64_t  regaddr;

  s1cboffset = cb_idx << 12;
  s1cbaddr   = baseVirtAddr + SMMU_HAL_CTX_BANK0_OFFSET (baseVirtAddr) + s1cboffset;

  if ((cb_idx < first_s2cb_idx) && (reg_idx < GPU_APERTURE_REG_COUNT)) {
    regaddr                                      = g_tzbsp_gpu_aperture_reg_map[reg_idx].reg_addr;
    *(volatile uint32_t *)(uintptr_t)regaddr     = s1cbaddr;
    g_tzbsp_gpu_aperture_reg_map[reg_idx].cb_idx = cb_idx;
  }
}

/**
  Programs the GPU SMMU PRR (partially resident) page address from the OEM
  devcfg and enables PRR in every context bank.

  @retval 0                   Success.
  @retval -1 .. -4            OEM devcfg handle or property missing.
  @retval SMMU_GPU_CLOCK_ERR  SMMU clock failure.

  Original: 0x8572a268
**/
int
SMMU_Program_GPU_PRR (
  void
  )
{
  DevCfgMemAddr            hProps_oem[2];
  uint32_t                 prr_base_addr_phys_hi;
  uint32_t                 prr_base_addr_phys_lo;
  SMMUAddr_t               baseVirtAddr;
  DALSYSPropertyVar        PropVar;
  SMMU_HAL_Secure_IDR1_t   idr1Val;
  int                      i;
  SMMU_HAL_CBn_ACTLR_t     actlr;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  volatile uint32_t        *prr_cfg_reg_addr_lo;
  volatile uint32_t        *prr_cfg_reg_addr_hi;

  idr1Val.raw = 0;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_MMSS_OXILI);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  if (DALSYS_GetDALPropertyHandleStrEx ("/dev/hyp_config_oem", hProps_oem, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
    return -1;
  }

  if (DALSYS_GetPropertyValue (hProps_oem, "hyp_gpu_prr_config_reg_addr", 0, &PropVar) != DAL_SUCCESS) {
    return -2;
  }

  prr_cfg_reg_addr_lo = (volatile uint32_t *)(uintptr_t)PropVar.Val.dwVal;
  prr_cfg_reg_addr_hi = prr_cfg_reg_addr_lo + 1;

  if (DALSYS_GetPropertyValue (hProps_oem, "hyp_gpu_prr_base_addr_phys_hi", 0, &PropVar) != DAL_SUCCESS) {
    return -3;
  }

  prr_base_addr_phys_hi = PropVar.Val.dwVal;

  if (DALSYS_GetPropertyValue (hProps_oem, "hyp_gpu_prr_base_addr_phys_lo", 0, &PropVar) != DAL_SUCCESS) {
    return -4;
  }

  prr_base_addr_phys_lo = PropVar.Val.dwVal;

  if (SMMU_enable_clock (SMMU_MMSS_OXILI) != 0) {
    return SMMU_GPU_CLOCK_ERR;
  }

  //
  // SM8150 stock writes the halves crossed: the high word goes to the low
  // register and vice versa.
  //
  *prr_cfg_reg_addr_hi = prr_base_addr_phys_lo;
  *prr_cfg_reg_addr_lo = prr_base_addr_phys_hi;

  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &idr1Val);

  for (i = 0; i < idr1Val.formatted.NUMCB; i++) {
    SMMUHAL_GetACTLR (baseVirtAddr, i, &actlr);
    actlr.formatted.PRR_ENABLE = 1;
    SMMUHAL_SetACTLR (baseVirtAddr, i, actlr);
  }

  if (SMMU_disable_clock (SMMU_MMSS_OXILI) != 0) {
    return SMMU_GPU_CLOCK_ERR;
  }

  return 0;
}

/**
  Programs the GPU aperture control registers.

  Original: 0x8572a410
**/
void
SMMU_ProgramGPUAPRegisters (
  void
  )
{
  *(volatile uint32 *)(uintptr_t)GPU_APERTURE_CNTL_LO_ADDR = 0x02CA8000;
  *(volatile uint32 *)(uintptr_t)GPU_APERTURE_CNTL_HI_ADDR = 0x02CA9000;
  *(volatile uint32 *)(uintptr_t)GPU_APERTURE_CNTL_ADDR    = 0;
}

/**
  Returns the number of secure SMMU masters.

  Original: 0x8572a430
**/
uint32
SMMU_GetMaxSecureMIDs (
  void
  )
{
  return SMMU_MAX_SECURE_MIDS;
}

/**
  Maps a TZ device to the SMMU instance that translates it.

  Original: 0x8572a438
**/
SMMUDeviceId_t
SMMU_map_tzDev_to_smmuDev (
  tz_device_e_type  tzDev
  )
{
  switch (tzDev) {
    case TZ_DEVICE_VIDEO:
    case TZ_DEVICE_MDSS:
    case TZ_DEVICE_LPASS:
    case TZ_DEVICE_LPASS_CORE:
    case TZ_DEVICE_PCIE_0:
    case TZ_DEVICE_PCIE_1:
    case TZ_DEVICE_ROT:
    case TZ_DEVICE_VFE:
    case TZ_DEVICE_ANOC1:
    case TZ_DEVICE_ANOC2:
    case TZ_DEVICE_CPP:
    case TZ_DEVICE_JPEG:
      return SMMU_APPS_TCU;
    case TZ_DEVICE_GPU:
      return SMMU_MMSS_OXILI;
    default:
      return SMMU_MASTER_DEV_ID_COUNT;
  }
}

/**
  Maps an SMMU instance back to its TZ device (only the GPU SMMU has one).

  Original: 0x8572a458
**/
tz_device_e_type
SMMU_map_smmuDev_to_tzDev (
  SMMUDeviceId_t  sDev
  )
{
  if (sDev == SMMU_MMSS_OXILI) {
    return TZ_DEVICE_GPU;
  }

  return TZ_DEVICE_COUNT;
}
