/** @file
  Layout, SMC and register constants for the Secure Launch setup library.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_CONSTANTS_H_
#define QC_SECURE_LAUNCH_CONSTANTS_H_

// hyp.elf feature query, cached on first use by RESERVE_MEM.
#define QC_SL_FEATURE_SMC_ID      0x02000310
#define QC_SL_FEATURE_PARAM_ID    0x80000000

// hyp.elf RESERVE_MEM argument block, decoded: count (+0x10), entry stride
// (+0x14), entry format version (+0x18) and entry array pointer (+0x20).
// Entry: base (+0x00), base again (+0x08), size (+0x10), perm (+0x18),
// flags (+0x20, read only when version >= 2).
#define QC_SL_ARG_COUNT_OFFSET    0x10
#define QC_SL_ARG_STRIDE_OFFSET   0x14
#define QC_SL_ARG_VERSION_OFFSET  0x18
#define QC_SL_ARG_ENTRIES_OFFSET  0x20
#define QC_SL_ARG_MIN_SIZE        0x28
#define QC_SL_ENTRY_MIN_SIZE      0x28
#define QC_SL_ENTRY_BASE_OFFSET   0x08
#define QC_SL_ENTRY_SIZE_OFFSET   0x10
#define QC_SL_ENTRY_PERM_OFFSET   0x18
#define QC_SL_ENTRY_FLAGS_OFFSET  0x20
#define QC_SL_ENTRY_FLAGS_MIN_VERSION 2
#define QC_SL_ENTRY_SKIP_BIT      BIT0
#define QC_SL_MAX_RECORDS         0x40

// SMMU aperture for the GPU PRR setup. The SoC-version aperture select in hyp
// (tables A and B) resolves to this same base, so it is not repeated.
#define QC_SL_SMMU_BASE_ADDR            0x02CA0000
#define QC_SL_SMMU_IDR1_OFFSET          0x24
#define QC_SL_SMMU_IDR1_PAGED           BIT31
#define QC_SL_SMMU_IDR1_NUMPAGE_SHIFT   28
#define QC_SL_SMMU_IDR1_NUMPAGE_MASK    0x7
#define QC_SL_SMMU_IDR1_NUMCB_MASK      0xFF
// hyp uses a fixed 4 KB index step, independent of the page-size bit.
#define QC_SL_SMMU_CB_INDEX_SHIFT       12
#define QC_SL_SMMU_CB_ACTLR_OFFSET      0x4
#define QC_SL_SMMU_CB_ACTLR_BIT         BIT5

#endif
