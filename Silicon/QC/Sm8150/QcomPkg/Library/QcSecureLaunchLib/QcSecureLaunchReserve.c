/** @file
  Secure Launch region reserve. Walks the TZ RESERVE_MEM argument block,
  records skipped entries and assigns the others to HLOS when the feature
  query reports support.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/QcScmSipLib.h>
#include <Protocol/EFIScm.h>
#include <Protocol/scm_sip_interface.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

// hyp.elf record array: stride 0x30, base at +0x08, page count at +0x18, flags at +0x28.
typedef struct {
  UINT64    Reserved0;
  UINT64    Base;
  UINT64    Reserved1;
  UINT64    Pages;
  UINT64    Reserved2;
  UINT64    Flags;
} QC_SL_RECORD;

STATIC QC_SL_RECORD  mRecords[QC_SL_MAX_RECORDS];
STATIC UINTN         mRecordCount;
STATIC BOOLEAN       mFeatureQueried;
STATIC BOOLEAN       mFeatureEnabled;

// A fault in the feature query leaves the feature disabled.
STATIC
BOOLEAN
QueryFeatureEnabled (
  VOID
  )
{
  EFI_STATUS  Status;
  UINT64      Parameters[SCM_MAX_NUM_PARAMETERS] = { 0 };
  UINT64      Results[SCM_MAX_NUM_RESULTS]       = { 0 };

  if (!mFeatureQueried) {
    mFeatureQueried = TRUE;
    Status          = QcScmSipCall (QC_SL_FEATURE_SMC_ID, QC_SL_FEATURE_PARAM_ID, Parameters, Results);
    mFeatureEnabled = !EFI_ERROR (Status) && (Results[0] != 0);
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: feature query %r, enabled %d\n", Status, mFeatureEnabled));
  }

  return mFeatureEnabled;
}

// Assigns the entry array read-only. Skipped entries are recorded. Non-skipped
// entries are assigned to HLOS only when the feature query is enabled.
EFI_STATUS
QcSlReserveRegions (
  IN UINT8  *Arg,
  IN UINTN  ArgSize
  )
{
  EFI_STATUS  Status;
  UINT32      Count;
  UINT32      Stride;
  UINT32      Version;
  UINT64      EntriesAddr;
  UINT8       *Entries;
  UINT8       *Entry;
  UINT64      EntriesSize;
  UINT64      Base;
  UINT64      Size;
  UINT32      Perm;
  UINT64      Flags;
  UINTN       Index;
  BOOLEAN     FeatureEnabled;

  if (ArgSize < QC_SL_ARG_MIN_SIZE) {
    return EFI_INVALID_PARAMETER;
  }

  Count       = *(UINT32 *)(Arg + QC_SL_ARG_COUNT_OFFSET);
  Stride      = *(UINT32 *)(Arg + QC_SL_ARG_STRIDE_OFFSET);
  Version     = *(UINT32 *)(Arg + QC_SL_ARG_VERSION_OFFSET);
  EntriesAddr = *(UINT64 *)(Arg + QC_SL_ARG_ENTRIES_OFFSET);

  if ((Count == 0) || (Stride < QC_SL_ENTRY_MIN_SIZE) || (EntriesAddr == 0)) {
    return EFI_INVALID_PARAMETER;
  }

  if ((UINT64)Count > (MAX_UINT64 / Stride)) {
    return EFI_INVALID_PARAMETER;
  }

  EntriesSize = (UINT64)Count * Stride;
  Entries     = (UINT8 *)(UINTN)EntriesAddr;

  Status = QcHypAssignRegionToHlos ((UINT64)(UINTN)Entries, EntriesSize, VM_PERM_R);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  FeatureEnabled = QueryFeatureEnabled ();

  mRecordCount = 0;
  for (Index = 0; Index < Count; Index++) {
    Entry = Entries + (Index * Stride);
    Base  = *(UINT64 *)(Entry + QC_SL_ENTRY_BASE_OFFSET);
    Size  = *(UINT64 *)(Entry + QC_SL_ENTRY_SIZE_OFFSET);
    Perm  = *(UINT32 *)(Entry + QC_SL_ENTRY_PERM_OFFSET);
    Flags = (Version >= QC_SL_ENTRY_FLAGS_MIN_VERSION) ? *(UINT64 *)(Entry + QC_SL_ENTRY_FLAGS_OFFSET) : 0;

    if ((Flags & QC_SL_ENTRY_SKIP_BIT) != 0) {
      if (mRecordCount >= QC_SL_MAX_RECORDS) {
        return EFI_OUT_OF_RESOURCES;
      }

      mRecords[mRecordCount].Base  = Base;
      mRecords[mRecordCount].Pages = EFI_SIZE_TO_PAGES (Size);
      mRecords[mRecordCount].Flags = Flags;
      mRecordCount++;
      continue;
    }

    if (!FeatureEnabled) {
      continue;
    }

    Status = QcHypAssignRegionToHlos (Base, Size, Perm);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: region assign %d failed: %r\n", Index, Status));
      return Status;
    }
  }

  return EFI_SUCCESS;
}
