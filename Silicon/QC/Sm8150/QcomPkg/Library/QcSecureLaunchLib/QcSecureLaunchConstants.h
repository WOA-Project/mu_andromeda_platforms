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

#define QC_SL_APPS_SMMU_BASE_ADDR        0x15000000
#define QC_SL_SMMU_IDR0_OFFSET           0x20
#define QC_SL_SMMU_IDR0_NUMSMRG_MASK     0xFF
#define QC_SL_SMMU_TLBIALLNSNH_OFFSET    0x68
#define QC_SL_SMMU_STLBGSYNC_OFFSET      0x70
#define QC_SL_SMMU_STLBGSTATUS_OFFSET    0x74
#define QC_SL_SMMU_STLBGSTATUS_GSACTIVE  BIT0
#define QC_SL_SMMU_SMR(n)                (0x800 + 4 * (n))
#define QC_SL_SMMU_S2CR(n)               (0xC00 + 4 * (n))
#define QC_SL_SMMU_GR1_CBAR(n)           (4 * (n))
#define QC_SL_SMMU_GR1_CBA2R(n)          (0x800 + 4 * (n))
#define QC_SL_SMMU_SMR_VALID             BIT31
#define QC_SL_SMMU_S2CR_TYPE(v)          (((v) >> 16) & 3)
#define QC_SL_SMMU_S2CR_CBNDX(v)         ((v) & 0xFF)
#define QC_SL_SMMU_CBA2R_VA64            BIT0
#define QC_SL_SMMU_CBAR_TYPE(v)          (((v) >> 16) & 3)
#define QC_SL_SMMU_CBAR_TYPE_S2          0
#define QC_SL_SMMU_CBAR_TYPE_S1_BYPASS   1
#define QC_SL_SMMU_CBAR_TYPE_S1_FAULT    2
#define QC_SL_SMMU_CBAR_TYPE_NESTED      3
#define QC_SL_SMMU_CBAR_IRPTNDX_MASK     0xFF000000
#define QC_SL_SMMU_TLB_SYNC_POLL_COUNT   1000

#define QC_SL_DISPLAY_SID                0x0800
#define QC_SL_DISPLAY_SID_MASK           0x0420
// AC_VM_HLOS; the hypervisor requires VMID 3 on NESTED adopted streams.
#define QC_SL_DISPLAY_VMID               3

#endif
