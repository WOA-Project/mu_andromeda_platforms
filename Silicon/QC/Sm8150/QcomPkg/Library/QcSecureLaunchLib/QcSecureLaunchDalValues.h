/** @file
  DAL hypervisor (/dev/hyp_config_oem) property values for the Surface Duo 1
  (SM8150) QHEE-equivalent Secure Launch setup.

  The values are inherited from the SC8180X Hyper-V devcfg
  (WP sc8180x HypV_Devcfg/devcfg.mbn), the configuration QHEE runs with on
  Windows devices that launch the Microsoft hypervisor. Stock values are those
  of the device's devcfg_b (byte-identical to devcfg_a and to the SM8150 BSP
  devcfg images). Every value that differs from stock is marked
  "Deviation from stock" together with the stock value. The rest of the UEFI
  follows the same values (AndromedaMemoryMapLib for the memory ranges,
  QcSecureLaunchMor.c for secure MOR).

  The GPU PRR write order follows the SC8180X hyp.elf SMMU_Program_GPU_PRR
  disassembly (see QcSecureLaunchGpu.c). It is not verified on hardware.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_DAL_VALUES_H_
#define QC_SECURE_LAUNCH_DAL_VALUES_H_

// hyp_secure_launch_enabled. The Secure Launch replay always runs at EL2.
#define QC_SL_DAL_HYP_SECURE_LAUNCH_ENABLED     1   // Deviation from stock (stock: not defined)

// hyp_secure_mor_enabled. Gates secure MOR in QcSlSecureMor (QcSecureLaunchMor.c),
// the sec halt status query included. Keep it at 1: TZ accepts PSCI
// MEM_PROTECT only after that query, and the Microsoft hypervisor bugchecks
// without it.
#define QC_SL_DAL_HYP_SECURE_MOR_ENABLED        1   // Deviation from stock (stock: 0)

// hyp_mdp_db_start / hyp_mdp_db_len: the display buffer region. It is exactly
// the "Display Reserved" region of the UEFI memory map.
#define QC_SL_DAL_HYP_MDP_DB_START              0x80600000ULL   // Deviation from stock (stock: 0x80400000)
#define QC_SL_DAL_HYP_MDP_DB_LEN                0x02400000ULL   // Deviation from stock (stock: 0x00960000)

// hyp_gpu_prr_config_reg_addr, hyp_gpu_prr_base_addr_phys_lo and
// hyp_gpu_prr_base_addr_phys_hi. Same as stock. QcSlProgramGpuPrr writes them in
// the SC8180X SMMU_Program_GPU_PRR order: _lo at config reg +0, then _hi at +4.
// The SM8150 QHEE writes _lo at +4 and _hi at +0.
#define QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR   0x02CA6008ULL
#define QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_LO 0x85F40000ULL
#define QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_HI 0x00000000ULL

// The gpucc_gpu_smmu_clk / GPUSMMUPowerDomain registers live in QcQheeRestoreLib
// (QcQheeGpuSmmuClockEnable), which the undo pass also needs.

// hyp_clean_evict_SWA_flag. Same as stock.
#define QC_SL_DAL_HYP_CLEAN_EVICT_SWA_FLAG      1

// hyp_num_sk_map_reserved_ranges / hyp_sk_map_reserved_ranges: {start, size}
// pairs: the whole PIL region, MPSS EFS and TGCM. The HypV devcfg has no
// hyp_uncached_ranges; this list takes its place.
#define QC_SL_DAL_HYP_NUM_SK_MAP_RESERVED_RANGES  3   // Deviation from stock (stock: not defined; hyp_num_uncached_ranges = 2)
#define QC_SL_DAL_HYP_SK_MAP_RESERVED_RANGES      { 0x8B700000ULL, 0x0F400000ULL, 0x85D00000ULL, 0x00200000ULL, 0x9E400000ULL, 0x01400000ULL }   // Deviation from stock (stock: not defined; hyp_uncached_ranges = { 0x8B700000, 0x0E600000, 0x9E400000, 0x01400000 })

// hyp_num_protected_ranges: not defined in the HypV devcfg, so QHEE's default
// (0) applies. hyp.elf has no reference to hyp_protected_ranges, so no
// protected ranges are programmed. Same effective value as stock (0).
#define QC_SL_DAL_HYP_NUM_PROTECTED_RANGES      0

// hyp_tz_reserved_start / hyp_tz_reserved_len: the TZ-owned DDR span (SMEM,
// QTEE, TZ apps, up to the PIL region). secure_mor_zero leaves it untouched.
// When the property is missing, hyp_mm_cold_init's DALSYS_GetPropertyValue
// lookup fails and the zero-initialised globals stay 0 (an empty exclusion).
#define QC_SL_DAL_HYP_TZ_RESERVED_START         0x86000000ULL   // Deviation from stock (stock: not defined, 0)
#define QC_SL_DAL_HYP_TZ_RESERVED_LEN           0x05700000ULL   // Deviation from stock (stock: not defined, 0)

// Debug properties. The SC8180X hyp.elf (TZ.XF.5.7) map_oem_debug_ranges maps
// the debug ranges into QHEE's own HLOS stage-2 (VM 3) when the flag is set and
// hyp_debug_disble_fuse_flag is clear; with the Microsoft hypervisor there is no
// QHEE stage-2, so nothing in the UEFI consumes them. hyp_enable_smc_log is
// stored but never read by the sde3 QHEE.
#define QC_SL_DAL_HYP_ENABLE_SMC_LOG            1   // Deviation from stock (stock: not defined)
#define QC_SL_DAL_HYP_MAP_DEBUG_RANGES_FLAG     1   // Deviation from stock (stock: not defined)
#define QC_SL_DAL_HYP_NUM_DEBUG_RANGES          2   // Deviation from stock (stock: not defined)
#define QC_SL_DAL_HYP_DEBUG_RANGES              { 0x09200000ULL, 0x003F0000ULL, 0x09680000ULL, 0x00070000ULL }   // Deviation from stock (stock: not defined)

// hyp_socdata_exclude_range: two UINT64 values (low word first), the window
// [0x400000000, 0x700000000). The SC8180X Acpi_AddACNode drops CSRT AC nodes
// overlapping it; AcpiPlatformUpdateLib applies it to the RD blob
// (QC_SL_HYP_SOCDATA_EXCLUDE_START/END).
#define QC_SL_DAL_HYP_NUM_SOCDATA_EXCLUDE_RANGE 2   // Deviation from stock (stock: not defined)
#define QC_SL_DAL_HYP_SOCDATA_EXCLUDE_RANGE     { 0x0ULL, 0x4ULL, 0x0ULL, 0x7ULL }   // Deviation from stock (stock: not defined)

// Stock only, not in the HypV devcfg (deviation from stock: dropped):
// hyp_secure_mor_APPS_start = 0x85F00000, hyp_secure_mor_APPS_len = 0x000C0000.
// No image reads them.

#endif
