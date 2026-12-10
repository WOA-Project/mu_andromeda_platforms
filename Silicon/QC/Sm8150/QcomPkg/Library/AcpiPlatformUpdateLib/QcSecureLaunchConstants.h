/** @file
  Layout, SMC and register constants for the Secure Launch setup library.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_CONSTANTS_H_
#define QC_SECURE_LAUNCH_CONSTANTS_H_

// CSRT -> SOCD (at CSRT+0x5c, signature "QCOM" at +4) -> RD blob (at SOCD+0x18).
#define QC_SL_CSRT_SOCD_OFFSET    0x5c
#define QC_SL_SOCD_RD_OFFSET      0x18
#define QC_SL_SOCD_SIG_OFFSET     0x04
// The u32 at 0x38 is the capacity on entry and the block count on exit, as hyp does.
#define QC_SL_RD_CAPACITY_OFFSET  0x38
#define QC_SL_RD_COUNT_OFFSET     0x38
#define QC_SL_RD_DATA_OFFSET      0x3c
// VMConfig node list in the same blob: count (+0x18), offset from the blob (+0x1c).
// Each node starts with its u32 length and carries its VMID in the byte at +0x08.
// The Microsoft hypervisor registers one VM per node and fails CSRT parsing with
// HV_STATUS 0x10 when an RD block names a VMID that has no node.
#define QC_SL_SOCD_VMCFG_COUNT_OFFSET  0x18
#define QC_SL_SOCD_VMCFG_DATA_OFFSET   0x1c
#define QC_SL_VMCFG_LENGTH_OFFSET      0x00
#define QC_SL_VMCFG_VMID_OFFSET        0x08
#define QC_SL_VMCFG_MIN_SIZE           0x0c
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

#endif
