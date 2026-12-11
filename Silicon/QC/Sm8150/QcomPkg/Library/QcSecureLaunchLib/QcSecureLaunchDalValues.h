/** @file
  DAL hypervisor property values for the Surface Duo 1 (SM8150) QHEE-equivalent
  Secure Launch setup.

  Values were decoded from the on-device devcfg_b partition (64 KB ELF image)
  and are hardcoded per platform. The values are byte-verified against devcfg_b
  and match devcfg_a. The GPU PRR write order is verified against the hyp.elf
  SMMU_Program_GPU_PRR disassembly. The register and base meanings are not
  verified against hardware.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_DAL_VALUES_H_
#define QC_SECURE_LAUNCH_DAL_VALUES_H_

#define QC_SL_DAL_HYP_MDP_DB_START              0x80400000ULL
#define QC_SL_DAL_HYP_MDP_DB_LEN                0x00960000ULL

// /dev/hyp_config_oem properties hyp_gpu_prr_config_reg_addr,
// hyp_gpu_prr_base_addr_phys_lo and hyp_gpu_prr_base_addr_phys_hi (values from
// devcfg_b). SMMU_Program_GPU_PRR writes _lo at config reg +4, then _hi at +0,
// matching QcSlProgramGpuPrr. The register itself is not
// verified against hardware.
#define QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR   0x02CA6008ULL
#define QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_LO      0x85F40000ULL
#define QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_HI      0x00000000ULL

// gpucc_gpu_smmu_clk branch control (CBCR) and the GPU SMMU power domain
// control register. SMMU_Program_GPU_PRR wraps the PRR write in a
// Clock_EnableClock / Clock_DisableClock pair on this branch. Clock_EnableClock
// enables the branch (CBCR bit 0) then brings the power domain up; the branch is
// considered on once CBCR CLK_OFF (bit 31) clears, or immediately when the
// branch is under hardware control (CBCR HW_CTL, bit 1).
#define QC_SL_DAL_GPU_SMMU_CBCR_ADDR            0x02C92000ULL
#define QC_SL_DAL_GPU_SMMU_CBCR_ENABLE          0x00000001U
#define QC_SL_DAL_GPU_SMMU_CBCR_HW_CTL          0x00000002U
#define QC_SL_DAL_GPU_SMMU_CBCR_CLK_OFF         0x80000000U
#define QC_SL_DAL_GPU_SMMU_PD_CTRL_ADDR         0x02C92004ULL
#define QC_SL_DAL_GPU_SMMU_PD_OFF               0x00000001U
#define QC_SL_DAL_GPU_SMMU_PD_ON_STATUS         0x80000000U
#define QC_SL_DAL_GPU_SMMU_POLL_COUNT           10000
#define QC_SL_DAL_GPU_SMMU_CLK_POLL_COUNT       100

// Verified in devcfg_b (hyp_num_uncached_ranges = 2). hyp.elf copies this many
// {start, size} u32 pairs from the hyp_uncached_ranges array.
#define QC_SL_DAL_HYP_NUM_UNCACHED_RANGES       2
#define QC_SL_DAL_HYP_UNCACHED_RANGES           { 0x8B700000ULL, 0x0E600000ULL, 0x9E400000ULL, 0x01400000ULL }

// hyp_num_protected_ranges = 0 in devcfg_b and the protected array has no
// entries. hyp.elf has no reference to hyp_protected_ranges, so no protected
// ranges are programmed.
#define QC_SL_DAL_HYP_NUM_PROTECTED_RANGES      0

#endif
