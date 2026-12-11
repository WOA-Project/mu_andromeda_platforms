/** @file
  Secure Launch RD blob. Fills the RD template embedded in the CSRT table
  (CSRT -> SOCD -> RD blob) from the memory-list ranges for the memory-list
  VMs and from hyp's stage-2 tables for every other VM.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>

#include <IndustryStandard/Acpi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include <Protocol/AcpiTable.h>
#include <Protocol/AcpiSystemDescriptionTable.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchDalValues.h"
#include "QcSecureLaunchInternal.h"

// VMIDs whose RD block is filled from pSharedMemoryTableHead: those with
// ACTypeIs (VmId, 1), i.e. type 1 at +0x0C of their vmidCfgArr entry.
STATIC CONST UINT8  mRdMemListVmids[] = { 0x02, 0x0f, 0x2b };

/**
  This function uses the ACPI SDT protocol to locate an ACPI table.
  It is really only useful for finding tables that only have a single instance,
  e.g. FADT, FACS, MADT, etc.  It is not good for locating SSDT, etc.

  @param[in] Signature           - Pointer to an ASCII string containing the OEM Table ID from the ACPI table header
  @param[in, out] Table          - Updated with a pointer to the table
  @param[in, out] Handle         - AcpiSupport protocol table handle for the table found

  @retval EFI_SUCCESS            - The function completed successfully and the table was found.
  @retval Other                  - Some error occurred or the table was not found.
**/
static
EFI_STATUS
LocateAcpiTableBySignature (
  IN      UINT32                       Signature,
  IN OUT  EFI_ACPI_DESCRIPTION_HEADER  **Table,
  IN OUT  UINTN                        *Handle
  )
{
  EFI_STATUS              Status;
  INTN                    Index;
  EFI_ACPI_TABLE_VERSION  Version;
  EFI_ACPI_SDT_PROTOCOL   *AcpiSdt = NULL;

  Status = gBS->LocateProtocol (&gEfiAcpiSdtProtocolGuid, NULL, (VOID **)&AcpiSdt);

  if (EFI_ERROR (Status) || (AcpiSdt == NULL)) {
    return EFI_NOT_FOUND;
  }

  //
  // Locate table with matching ID
  //
  Version = 0;
  Index   = 0;
  do {
    Status = AcpiSdt->GetAcpiTable (Index, (EFI_ACPI_SDT_HEADER **)Table, &Version, Handle);
    if (EFI_ERROR (Status)) {
      break;
    }

    Index++;
  } while ((*Table)->Signature != Signature);

  //
  // If we found the table, there will be no error.
  //
  return Status;
}

STATIC
BOOLEAN
IsRdMemListVmid (
  IN UINT8  VmId
  )
{
  UINTN  Index;

  for (Index = 0; Index < ARRAY_SIZE (mRdMemListVmids); Index++) {
    if (mRdMemListVmids[Index] == VmId) {
      return TRUE;
    }
  }

  return FALSE;
}

// True when the SOCD VMConfig list has a node for VmId. Limit is the byte distance
// from the blob base to the end of the CSRT table; a malformed list matches nothing.
STATIC
BOOLEAN
IsSocdVmConfigured (
  IN CONST UINT8  *Blob,
  IN UINTN        Limit,
  IN UINT8        VmId
  )
{
  UINT32  NodeCount;
  UINTN   Offset;
  UINT32  NodeLength;
  UINT32  Index;

  if (Limit < QC_SL_SOCD_VMCFG_DATA_OFFSET + sizeof (UINT32)) {
    return FALSE;
  }

  NodeCount = *(CONST UINT32 *)(Blob + QC_SL_SOCD_VMCFG_COUNT_OFFSET);
  Offset    = *(CONST UINT32 *)(Blob + QC_SL_SOCD_VMCFG_DATA_OFFSET);

  for (Index = 0; Index < NodeCount; Index++) {
    if ((Offset > Limit) || (Limit - Offset < QC_SL_VMCFG_MIN_SIZE)) {
      return FALSE;
    }

    NodeLength = *(CONST UINT32 *)(Blob + Offset + QC_SL_VMCFG_LENGTH_OFFSET);
    if ((NodeLength < QC_SL_VMCFG_MIN_SIZE) || (NodeLength > Limit - Offset)) {
      return FALSE;
    }

    if (Blob[Offset + QC_SL_VMCFG_VMID_OFFSET] == VmId) {
      return TRUE;
    }

    Offset += NodeLength;
  }

  return FALSE;
}

// True when a block of BlockSize bytes starting at Start + Used fits both in the
// template capacity and before the end of the CSRT table.
STATIC
BOOLEAN
RdBlockFits (
  IN UINTN  Capacity,
  IN UINTN  Start,
  IN UINTN  Used,
  IN UINTN  Limit,
  IN UINTN  BlockSize
  )
{
  return (Used + BlockSize <= Capacity) && (Start + Used + BlockSize <= Limit);
}

// Acpi_AddACNode's socdata exclusion: a range overlapping
// [QC_SL_HYP_SOCDATA_EXCLUDE_START, QC_SL_HYP_SOCDATA_EXCLUDE_END) gets no record.
STATIC
BOOLEAN
IsSocdataExcluded (
  IN UINT64  Base,
  IN UINT64  Size
  )
{
  if ((Base >= QC_SL_HYP_SOCDATA_EXCLUDE_START) && (Base < QC_SL_HYP_SOCDATA_EXCLUDE_END)) {
    return TRUE;
  }

  return (Base < QC_SL_HYP_SOCDATA_EXCLUDE_END) && (Base + Size > QC_SL_HYP_SOCDATA_EXCLUDE_START);
}

// Perm bit0 is never set: hyp reads an uninitialised byte for it, so its value
// is not derivable.
STATIC
VOID
AppendRdRecord (
  IN OUT UINT8            *Record,
  IN     QC_SL_MEM_RANGE  *Range,
  IN     UINT8            VmId
  )
{
  UINT8  Perm;

  Perm = 0;
  if ((Range->ReadMask & ((UINT64)1 << VmId)) != 0) {
    Perm |= QC_SL_RD_PERM_READ;
  }

  if ((Range->WriteMask & ((UINT64)1 << VmId)) != 0) {
    Perm |= QC_SL_RD_PERM_WRITE;
  }

  *(UINT64 *)(Record + QC_SL_RD_REC_BASE_OFFSET) = Range->Base;
  *(UINT64 *)(Record + QC_SL_RD_REC_SIZE_OFFSET) = Range->Size;
  Record[QC_SL_RD_REC_PERM_OFFSET]               = Perm;
  Record[QC_SL_RD_REC_KIND_OFFSET]               = 0;
  ZeroMem (Record + QC_SL_RD_REC_KIND_OFFSET + 1, 6);
}

// Budget for one VM block: records are written at Record until the block no
// longer fits; later records are dropped, as Acpi_AddACNode drops them.
typedef struct {
  UINT8    *Record;
  UINTN    Count;
  UINTN    Capacity;
  UINTN    Start;
  UINTN    Used;
  UINTN    Limit;
  BOOLEAN  Full;
} QC_SL_RD_BLOCK_CTX;

// Acpi_AddACNode for a stage-2 leaf: PA and size, read/write from S2AP,
// execute unless XN bit 1 is set, and the kind byte by the SC8180X rule
// (QC_SL_RD_STAGE2_KIND, always 0).
STATIC
VOID
AppendStage2Record (
  IN VOID                 *Context,
  IN CONST QC_SL_S2_LEAF  *Leaf
  )
{
  QC_SL_RD_BLOCK_CTX  *Ctx;
  UINT8               *Record;
  UINT8               Perm;

  Ctx = Context;
  if (IsSocdataExcluded (Leaf->Pa, Leaf->Size)) {
    return;
  }

  if (Ctx->Full ||
      !RdBlockFits (Ctx->Capacity, Ctx->Start, Ctx->Used, Ctx->Limit,
                    QC_SL_RD_BLOCK_HDR_SIZE + ((Ctx->Count + 1) * QC_SL_RD_RECORD_SIZE)))
  {
    Ctx->Full = TRUE;
    return;
  }

  Perm = 0;
  if ((Leaf->Attr & QC_SL_S2_ATTR_READ) != 0) {
    Perm |= QC_SL_RD_PERM_READ;
  }

  if ((Leaf->Attr & QC_SL_S2_ATTR_WRITE) != 0) {
    Perm |= QC_SL_RD_PERM_WRITE;
  }

  if ((Leaf->Xn & QC_SL_S2_XN_NO_EXEC) == 0) {
    Perm |= QC_SL_RD_PERM_EXEC;
  }

  Record = Ctx->Record + (Ctx->Count * QC_SL_RD_RECORD_SIZE);
  *(UINT64 *)(Record + QC_SL_RD_REC_BASE_OFFSET) = Leaf->Pa;
  *(UINT64 *)(Record + QC_SL_RD_REC_SIZE_OFFSET) = Leaf->Size;
  Record[QC_SL_RD_REC_PERM_OFFSET]               = Perm;
  Record[QC_SL_RD_REC_KIND_OFFSET]               = (UINT8)QC_SL_RD_STAGE2_KIND (Leaf->Attr);
  ZeroMem (Record + QC_SL_RD_REC_KIND_OFFSET + 1, 6);
  Ctx->Count++;
}

// Writes one block per VMID that has records, skipping QC_SL_RD_SKIP_VMID. Capacity
// and Start come from the template header; Limit is the byte distance from the blob
// base to the end of the CSRT table. Records beyond the budget are dropped. Returns
// the block count in *BlockCount.
STATIC
EFI_STATUS
BuildRdBlob (
  IN  UINT8   *Blob,
  IN  UINTN   Capacity,
  IN  UINTN   Start,
  IN  UINTN   Limit,
  OUT UINT32  *BlockCount
  )
{
  QC_SL_MEM_RANGE     *Ranges;
  UINTN               RangeCount;
  UINTN               Index;
  UINTN               VmId;
  UINTN               Used;
  UINTN               Count;
  UINTN               BlockSize;
  UINT8               *Block;
  UINT8               *Record;
  EFI_STATUS          Status;
  BOOLEAN             MemListVm;
  QC_SL_RD_BLOCK_CTX  Ctx;

  Status = QcSlGetRuntimeMemoryRanges (&Ranges, &RangeCount);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: memory list unavailable (%r), RD blocks empty\n", Status));
    RangeCount = 0;
  }

  Used        = 0;
  *BlockCount = 0;

  for (VmId = 0; VmId < QC_SL_RD_VM_COUNT; VmId++) {
    if (VmId == QC_SL_RD_SKIP_VMID) {
      continue;
    }

    // The Microsoft hypervisor rejects the whole CSRT if a block names a VM that
    // SOCData does not declare (e.g. QHEE's reserved VMID 0x1C), so skip those.
    if (!IsSocdVmConfigured (Blob, Limit, (UINT8)VmId)) {
      continue;
    }

    MemListVm = IsRdMemListVmid ((UINT8)VmId);
    Count     = 0;
    Block     = Blob + Start + Used;
    Record    = Block + QC_SL_RD_BLOCK_HDR_SIZE;

    // Records that do not fit are dropped, as hyp does.
    if (MemListVm) {
      for (Index = 0; Index < RangeCount; Index++) {
        if (!Ranges[Index].Valid || ((Ranges[Index].VmMask & ((UINT64)1 << VmId)) == 0)) {
          continue;
        }

        if (IsSocdataExcluded (Ranges[Index].Base, Ranges[Index].Size)) {
          continue;
        }

        BlockSize = QC_SL_RD_BLOCK_HDR_SIZE + ((Count + 1) * QC_SL_RD_RECORD_SIZE);
        if (!RdBlockFits (Capacity, Start, Used, Limit, BlockSize)) {
          break;
        }

        AppendRdRecord (Record + (Count * QC_SL_RD_RECORD_SIZE), &Ranges[Index], (UINT8)VmId);
        Count++;
      }
    } else {
      // Other VMs come from hyp's stage-2 tables, as PopulatePageTableEntriesIntoAcpiForVM
      // does. Its status is ignored by hyp, so a VM without tables just gets no block.
      ZeroMem (&Ctx, sizeof (Ctx));
      Ctx.Record   = Record;
      Ctx.Capacity = Capacity;
      Ctx.Start    = Start;
      Ctx.Used     = Used;
      Ctx.Limit    = Limit;
      QcSlWalkHypVmStage2 ((UINT8)VmId, AppendStage2Record, &Ctx);
      if (Ctx.Full) {
        DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RD budget full, VM 0x%x stage-2 records dropped\n", (UINT32)VmId));
      }

      Count = Ctx.Count;
    }

    // VMs without records get no block, and the block index does not advance, as hyp does.
    if (Count == 0) {
      continue;
    }

    BlockSize = QC_SL_RD_BLOCK_HDR_SIZE + (Count * QC_SL_RD_RECORD_SIZE);
    *(UINT32 *)(Block + QC_SL_RD_BLK_SIZE_OFFSET)    = (UINT32)BlockSize;
    Block[QC_SL_RD_BLK_PRESENT_OFFSET]               = 1;
    ZeroMem (Block + QC_SL_RD_BLK_PRESENT_OFFSET + 1, 3);
    Block[QC_SL_RD_BLK_VMID_OFFSET]                  = (UINT8)VmId;
    Block[QC_SL_RD_BLK_MEMLIST_OFFSET]               = MemListVm ? 1 : 0;
    ZeroMem (Block + QC_SL_RD_BLK_MEMLIST_OFFSET + 1, 2);
    *(UINT32 *)(Block + QC_SL_RD_BLK_COUNT_OFFSET)   = (UINT32)Count;
    *(UINT32 *)(Block + QC_SL_RD_BLK_HDRSIZE_OFFSET) = QC_SL_RD_BLOCK_HDR_SIZE;

    Used += BlockSize;
    (*BlockCount)++;
  }

  return EFI_SUCCESS;
}

UINT8
QcSlChecksum (
  IN CONST VOID  *Data,
  IN UINTN       Size
  )
{
  CONST UINT8  *Bytes = Data;
  UINT8        Sum    = 0;
  UINTN        Index;

  for (Index = 0; Index < Size; Index++) {
    Sum = (UINT8)(Sum + Bytes[Index]);
  }

  return Sum;
}

// Fills the RD blob in the firmware CSRT table in place and fixes its checksum.
VOID
QcSlPatchCsrtRdBlob (
  VOID
  )
{
  UINTN                        Handle;
  EFI_ACPI_DESCRIPTION_HEADER  *Csrt;
  UINT8                        *Socd;
  UINT8                        *Blob;
  UINTN                        Capacity;
  UINTN                        Start;
  UINTN                        Limit;
  UINT32                       BlockCount;
  EFI_STATUS                   Status;

  Handle = 0;
  Status = LocateAcpiTableBySignature (
             EFI_ACPI_6_0_CORE_SYSTEM_RESOURCE_TABLE_SIGNATURE,
             (EFI_ACPI_DESCRIPTION_HEADER **)&Csrt,
             &Handle
             );
  if (EFI_ERROR (Status) || (Csrt == NULL) || (Csrt->Length <= QC_SL_CSRT_SOCD_OFFSET + QC_SL_SOCD_RD_OFFSET)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: CSRT not found, RD not patched\n"));
    return;
  }

  Socd = (UINT8 *)Csrt + QC_SL_CSRT_SOCD_OFFSET;
  if (*(UINT32 *)(Socd + QC_SL_SOCD_SIG_OFFSET) != SIGNATURE_32 ('Q', 'C', 'O', 'M')) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: SOCD signature invalid, RD not patched\n"));
    return;
  }

  Blob     = Socd + QC_SL_SOCD_RD_OFFSET;
  Capacity = *(UINT32 *)(Blob + QC_SL_RD_CAPACITY_OFFSET);
  Start    = *(UINT32 *)(Blob + QC_SL_RD_DATA_OFFSET);
  Limit    = (UINTN)Csrt + Csrt->Length - (UINTN)Blob;

  if ((Start == 0) || (Start > Limit)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RD template start invalid, RD not patched\n"));
    return;
  }

  Status = BuildRdBlob (Blob, Capacity, Start, Limit, &BlockCount);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: RD blob build failed: %r\n", Status));
    return;
  }

  *(UINT32 *)(Blob + QC_SL_RD_COUNT_OFFSET) = BlockCount;

  Csrt->Checksum = 0;
  Csrt->Checksum = (UINT8)(0 - QcSlChecksum (Csrt, Csrt->Length));

  WriteBackInvalidateDataCacheRange (Csrt, Csrt->Length);
  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: RD blob written with %d VM blocks\n", BlockCount));
}
