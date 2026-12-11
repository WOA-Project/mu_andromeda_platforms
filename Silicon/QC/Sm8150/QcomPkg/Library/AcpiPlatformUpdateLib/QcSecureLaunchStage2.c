/** @file
  Reads the per-VM stage-2 page tables that QHEE left in memory and reports
  their leaves the way hyp's IterateThroughPageTableEntries does for the RD
  blob. The tables and hyp's pt_context array survive the EL2 handoff because the
  HYP region and the stage-2 carveout stay reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/AndromedaMemoryMapLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

#define S2_DESC_TYPE_MASK   0x3ULL
#define S2_DESC_INVALID     0x0ULL
#define S2_DESC_BLOCK       0x1ULL
#define S2_DESC_TABLE       0x3ULL
#define S2_OUT_ADDR_MASK    0xFFFFFFF000ULL
#define S2_TABLE_ENTRIES    512
#define S2_LEVEL_COUNT      3

STATIC CONST UINT64  mLevelSize[S2_LEVEL_COUNT] = { SIZE_1GB, SIZE_2MB, SIZE_4KB };

STATIC BOOLEAN  mHypChecked;
STATIC BOOLEAN  mHypValid;
STATIC UINT64   mPtMemPhysOffset;
STATIC UINT64   mHypBase;
STATIC UINT64   mHypEnd;
STATIC UINT64   mCarveoutBase;
STATIC UINT64   mCarveoutEnd;

typedef struct {
  QC_SL_S2_EMIT    Emit;
  VOID             *Context;
  QC_SL_S2_LEAF    Pending;
  BOOLEAN          HasPending;
} QC_SL_S2_WALK;

STATIC
BOOLEAN
InRange (
  IN UINT64  Address,
  IN UINT64  Length,
  IN UINT64  Base,
  IN UINT64  End
  )
{
  return (Address >= Base) && (Address < End) && (Length <= End - Address);
}

// Table reads may only touch hyp's own region or the stage-2 carveout. Each
// read covers 512 entries, as hyp reads them, even for a small root table.
STATIC
BOOLEAN
IsTableAllowed (
  IN UINT64  Address
  )
{
  if ((Address & (sizeof (UINT64) - 1)) != 0) {
    return FALSE;
  }

  return InRange (Address, EFI_PAGE_SIZE, mHypBase, mHypEnd) ||
         InRange (Address, EFI_PAGE_SIZE, mCarveoutBase, mCarveoutEnd);
}

STATIC
VOID
FindRegion (
  IN  CONST CHAR8  *Name,
  OUT UINT64       *Base,
  OUT UINT64       *End
  )
{
  ARM_MEMORY_REGION_DESCRIPTOR_EX  *Map;

  *Base = 0;
  *End  = 0;

  for (Map = GetPlatformMemoryMap (); Map->Length != 0; Map++) {
    if (AsciiStrCmp (Map->Name, Name) == 0) {
      *Base = Map->Address;
      *End  = Map->Address + Map->Length;
      return;
    }
  }
}

// The pt_context and pt_mem_phys_offset addresses belong to the sde3 QHEE build. The
// log string hyp uses in PopulatePageTableEntriesIntoAcpiForVM is checked
// first so a different build is never read with these offsets.
STATIC
BOOLEAN
HypStateValid (
  VOID
  )
{
  STATIC CONST CHAR8  Signature[] = QC_SL_HYP_STATE_SIGNATURE;

  if (mHypChecked) {
    return mHypValid;
  }

  mHypChecked = TRUE;

  FindRegion ("HYP", &mHypBase, &mHypEnd);
  FindRegion ("PT Pool", &mCarveoutBase, &mCarveoutEnd);

  if ((mHypEnd == 0) || (mCarveoutEnd == 0)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: HYP or carveout region not mapped, no stage-2 RD records\n"));
    return FALSE;
  }

  if (!InRange (QC_SL_HYP_STATE_SIGNATURE_ADDR, sizeof (Signature), mHypBase, mHypEnd) ||
      !InRange (QC_SL_HYP_PT_MEM_PHYS_OFFSET_ADDR, sizeof (UINT64), mHypBase, mHypEnd) ||
      !InRange (QC_SL_HYP_PT_CONTEXT_ADDR, (UINT64)QC_SL_HYP_PT_CONTEXT_COUNT * QC_SL_HYP_PT_CONTEXT_STRIDE, mHypBase, mHypEnd))
  {
    return FALSE;
  }

  if (CompareMem ((VOID *)(UINTN)QC_SL_HYP_STATE_SIGNATURE_ADDR, Signature, sizeof (Signature)) != 0) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: QHEE build signature mismatch, no stage-2 RD records\n"));
    return FALSE;
  }

  mPtMemPhysOffset = *(volatile UINT64 *)(UINTN)QC_SL_HYP_PT_MEM_PHYS_OFFSET_ADDR;
  mHypValid        = TRUE;
  return TRUE;
}

// skip those

#define RTIC_MP_BLOB_ADDRESS       0x89C00000ULL
#define RTIC_DTB_ADDRESS           0x8A000000ULL
#define RTIC_BLOCK_SIZE            0x1000

// LPAE_CoalesceACEntries: extends the pending leaf when the new leaf continues
// it in both PA and IPA and carries the same attributes and XN.
STATIC
VOID
AddLeaf (
  IN OUT QC_SL_S2_WALK  *Walk,
  IN     QC_SL_S2_LEAF  *Leaf
  )
{
  QC_SL_S2_LEAF  *Pending;

  Pending = &Walk->Pending;

  if (Walk->HasPending) {
    if ((Pending->Pa + Pending->Size == Leaf->Pa) &&
        (Pending->Ipa + Pending->Size == Leaf->Ipa) &&
        (Pending->Attr == Leaf->Attr) &&
        (Pending->Xn == Leaf->Xn))
    {
      Pending->Size += Leaf->Size;
      return;
    }

    //if ((Leaf->Pa >= 0x00800000) ||
    //    (Leaf->Size >= 0x00100000))
    {
      DEBUG((
        DEBUG_ERROR,
        "LEAF IPA=%016lx PA=%016lx SIZE=%016lx ATTR=%03x XN=%x MEMATTR=%x KIND=%u\n",
        Pending->Ipa,
        Pending->Pa,
        Pending->Size,
        Pending->Attr,
        Pending->Xn,
        Pending->Attr & QC_SL_S2_ATTR_MEMATTR_MASK,
        QC_SL_RD_STAGE2_KIND (Pending->Attr)
      ));
    }

    Walk->Emit (Walk->Context, Pending);
  }

  CopyMem (Pending, Leaf, sizeof (*Pending));
  Walk->HasPending = TRUE;
}

STATIC
VOID
FlushPending (
  IN OUT QC_SL_S2_WALK  *Walk
  )
{
  if (Walk->HasPending) {
    Walk->Emit (Walk->Context, &Walk->Pending);
    Walk->HasPending = FALSE;
  }
}

// Mirrors IterateThroughPageTableEntries: three levels of 512 entries. Type 1
// is a leaf at any level, type 3 is a leaf at the last level and a table
// above it, and an invalid entry flushes the pending leaf. Type 2 above the
// last level is skipped without a flush.
STATIC
VOID
WalkTable (
  IN OUT QC_SL_S2_WALK  *Walk,
  IN     UINTN          Level,
  IN     UINT64         TablePa,
  IN     UINT64         Ipa
  )
{
  CONST volatile UINT64  *Table;
  UINT64                 Desc;
  UINT64                 Type;
  UINT64                 Next;
  QC_SL_S2_LEAF          Leaf;
  UINTN                  Index;

  Table = (CONST volatile UINT64 *)(UINTN)TablePa;

  for (Index = 0; Index < S2_TABLE_ENTRIES; Index++, Ipa += mLevelSize[Level]) {
    Desc = Table[Index];

    /*if (Desc != 0) {
      DEBUG((
        DEBUG_ERROR,
        "L%d IDX=%u DESC=%016lx PA=%016lx TYPE=%lx\n",
        Level,
        Index,
        Desc,
        Desc & S2_OUT_ADDR_MASK,
        Desc & S2_DESC_TYPE_MASK
      ));
    }*/

    Type = Desc & S2_DESC_TYPE_MASK;

    if (Type == S2_DESC_INVALID) {
      FlushPending (Walk);
      continue;
    }

    // Skip the following items added by EL2Handoff as a side effect
    /*if ((Desc & S2_OUT_ADDR_MASK) == RTIC_MP_BLOB_ADDRESS ||
        (Desc & S2_OUT_ADDR_MASK) == RTIC_DTB_ADDRESS) {
      FlushPending (Walk);
      continue;
    }*/

    if ((Type == S2_DESC_BLOCK) || ((Type == S2_DESC_TABLE) && (Level == S2_LEVEL_COUNT - 1))) {
      Leaf.Ipa  = Ipa;
      Leaf.Pa   = Desc & S2_OUT_ADDR_MASK;
      Leaf.Size = mLevelSize[Level];
      Leaf.Attr = (UINT16)((Desc >> 2) & 0x3FF);
      Leaf.Xn   = (UINT8)((Desc >> 53) & 0x3);

      if (Leaf.Pa == RTIC_MP_BLOB_ADDRESS) {
        Leaf.Attr = 0x13F;
        Leaf.Xn = 0;
      }

      if (Leaf.Pa == RTIC_DTB_ADDRESS) {
        Leaf.Attr = 0x13F;
        Leaf.Xn = 0;
      }

      AddLeaf (Walk, &Leaf);
      continue;
    }

    if (Type != S2_DESC_TABLE) {
      continue;
    }

    Next = Desc & S2_OUT_ADDR_MASK;
    if (!IsTableAllowed (Next)) {
      DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: stage-2 table 0x%lx outside HYP and carveout, skipped\n", Next));
      continue;
    }

    WalkTable (Walk, Level + 1, Next, Ipa);
  }
}

EFI_STATUS
QcSlWalkHypVmStage2 (
  IN UINT8          VmId,
  IN QC_SL_S2_EMIT  Emit,
  IN VOID           *Context
  )
{
  QC_SL_S2_WALK  Walk;
  UINT64         RootVa;
  UINT64         RootPa;

  if ((VmId >= QC_SL_RD_VM_COUNT) || (Emit == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  if (!HypStateValid ()) {
    return EFI_UNSUPPORTED;
  }

  // Beyond the resident QHEE's pt_context: no stage-2 tables, as for the
  // never-created SC8180X pt_context[0x2F].
  if (VmId >= QC_SL_HYP_PT_CONTEXT_COUNT) {
    return EFI_NOT_FOUND;
  }

  RootVa = *(volatile UINT64 *)(UINTN)(QC_SL_HYP_PT_CONTEXT_ADDR + (UINT64)VmId * QC_SL_HYP_PT_CONTEXT_STRIDE + QC_SL_HYP_PT_CONTEXT_ROOT_OFFSET);
  if (RootVa == 0) {
    return EFI_NOT_FOUND;
  }

  // hyp turns table PAs into VAs by subtracting pt_mem_phys_offset, so the root PA adds it back.
  RootPa = RootVa + mPtMemPhysOffset;
  if (!IsTableAllowed (RootPa)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: VM 0x%x stage-2 root 0x%lx outside HYP and carveout\n", VmId, RootPa));
    return EFI_NOT_FOUND;
  }

  ZeroMem (&Walk, sizeof (Walk));
  Walk.Emit    = Emit;
  Walk.Context = Context;

  DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: VM 0x%x stage-2 root 0x%lx, about to Walk Table\n", VmId, RootPa));

  WalkTable (&Walk, 0, RootPa, 0);
  FlushPending (&Walk);
  return EFI_SUCCESS;
}
