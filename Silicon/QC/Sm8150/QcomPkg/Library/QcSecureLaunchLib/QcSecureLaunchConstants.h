/** @file
  Layout, SMC and register constants for the Secure Launch setup library.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_CONSTANTS_H_
#define QC_SECURE_LAUNCH_CONSTANTS_H_

// History: hyp.elf's LAUNCH path copies only six tables into the XSDT it builds:
// IORT, APIC, CSRT, GTDT, FACP, MCFG (signatures looked up via 0x85721250).
// The library no longer filters by signature and copies every firmware XSDT
// entry instead (see QcSlPublishXsdt). This list is kept for reference only.

#define QC_SL_XSDT_OEM_TABLE_ID   "QCOMEDK2"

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

// CSRT -> SOCD (at CSRT+0x5c, signature "QCOM" at +4) -> RD blob (at SOCD+0x18).
#define QC_SL_CSRT_SOCD_OFFSET    0x5c
#define QC_SL_SOCD_RD_OFFSET      0x18
#define QC_SL_SOCD_SIG_OFFSET     0x04
// The u32 at 0x38 is the capacity on entry and the block count on exit, as hyp does.
#define QC_SL_RD_CAPACITY_OFFSET  0x38
#define QC_SL_RD_COUNT_OFFSET     0x38
#define QC_SL_RD_DATA_OFFSET      0x3c
// hyp loops VMIDs 0..0x2e inclusive, which is wider than its 35-entry VM table.
#define QC_SL_RD_VM_COUNT         0x2F
#define QC_SL_RD_SKIP_VMID        4
#define QC_SL_RD_BLOCK_HDR_SIZE   0x14
#define QC_SL_RD_RECORD_SIZE      0x18
// RD block header: size (+0x00), present flag (+0x04), VMID (+0x08),
// memory-list flag (+0x09), record count (+0x0c), header size (+0x10).
#define QC_SL_RD_BLK_SIZE_OFFSET     0x00
#define QC_SL_RD_BLK_PRESENT_OFFSET  0x04
#define QC_SL_RD_BLK_VMID_OFFSET     0x08
#define QC_SL_RD_BLK_MEMLIST_OFFSET  0x09
#define QC_SL_RD_BLK_COUNT_OFFSET    0x0c
#define QC_SL_RD_BLK_HDRSIZE_OFFSET  0x10
// RD record: base (+0x00), size (+0x08), perm (+0x10).
#define QC_SL_RD_REC_BASE_OFFSET     0x00
#define QC_SL_RD_REC_SIZE_OFFSET     0x08
#define QC_SL_RD_REC_PERM_OFFSET     0x10
#define QC_SL_RD_REC_KIND_OFFSET     0x11

// sde3 QHEE (TZ.XF.5.2-577283) state read for the stage-2 RD records:
// PopulatePageTableEntriesIntoAcpiForVM 0x8571D218 indexes the VM array
// 0x858A8788 (stride 0x170, root table VA at +0x10), and
// IterateThroughPageTableEntries 0x8571CF18 turns table PAs into VAs by
// subtracting the u64 at 0x858A6748. The signature is that function's log string.
#define QC_SL_HYP_VM_TABLE_ADDR          0x858A8788ULL
#define QC_SL_HYP_VM_STRIDE              0x170
#define QC_SL_HYP_VM_ROOT_OFFSET         0x10
#define QC_SL_HYP_PA_VA_OFFSET_ADDR      0x858A6748ULL
#define QC_SL_HYP_STATE_SIGNATURE_ADDR   0x8574BDD9ULL
#define QC_SL_HYP_STATE_SIGNATURE        "PopulatePageTableEntriesIntoAcpiForVM() VMId=0x%x"

// Stage-2 leaf attribute bits, from descriptor bits [11:2]: MemAttr in
// bits [3:0], S2AP read in bit 4 and write in bit 5. XN is descriptor
// bits [54:53]; XN bit 1 set removes execute.
#define QC_SL_S2_ATTR_MEMATTR_MASK   0xF
#define QC_SL_S2_ATTR_READ           BIT4
#define QC_SL_S2_ATTR_WRITE          BIT5
#define QC_SL_S2_XN_NO_EXEC          BIT1

// Read/write bits of an RD record perm byte.
#define QC_SL_RD_PERM_EXEC        BIT0
#define QC_SL_RD_PERM_WRITE       BIT1
#define QC_SL_RD_PERM_READ        BIT2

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
