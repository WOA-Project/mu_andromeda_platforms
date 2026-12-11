/** @file
  APPS SMMU handoff of the live MDP scanout stream.

  The hypervisor's SMMU takeover clears every SMR it has not adopted. The
  display SMR (SID 0x800, mask 0x420) is live while UEFI scans out, so clearing
  it hard-resets the device. The hypervisor only adopts a translate-type SMR
  whose context bank is nested (CBAR type 3) and names a stage-2 context bank
  in CBAR[15:8]; with CB2 left as S1-with-S2-bypass (type 1), adoption fails
  with STATUS_NOT_FOUND.

  This converts the display context bank into that nested layout. A spare
  context bank becomes the stage-2 bank. Both stages keep SCTLR.M = 0, so
  scanout addresses still pass through unchanged.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/QcQheeRestoreLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

#define APPS_SMMU  ((UINTN)QC_SL_APPS_SMMU_BASE_ADDR)

STATIC
VOID
AppsSmmuTlbSync (
  VOID
  )
{
  UINT32  Count;

  MmioWrite32 (APPS_SMMU + QC_SL_SMMU_TLBIALLNSNH_OFFSET, 0);
  MmioWrite32 (APPS_SMMU + QC_SL_SMMU_STLBGSYNC_OFFSET, 0);

  for (Count = 0; Count < QC_SL_SMMU_TLB_SYNC_POLL_COUNT; Count++) {
    if ((MmioRead32 (APPS_SMMU + QC_SL_SMMU_STLBGSTATUS_OFFSET) & QC_SL_SMMU_STLBGSTATUS_GSACTIVE) == 0) {
      return;
    }

    gBS->Stall (1);
  }

  DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: APPS SMMU TLB sync timed out\n"));
}

VOID
QcSlPrepareDisplaySmmuForHandoff (
  VOID
  )
{
  UINT32  Idr0;
  UINT32  Idr1;
  UINT32  NumSmr;
  UINT32  NumCb;
  UINTN   PageSize;
  UINTN   Gr1;
  UINTN   CbSpace;
  UINT32  Index;
  UINT32  Smr;
  UINT32  S2cr;
  UINT32  Cbar;
  UINT32  DispSmr;
  UINT32  DispCb;
  UINT32  S2Cb;
  UINT8   CbInUse[256];

  Idr0     = MmioRead32 (APPS_SMMU + QC_SL_SMMU_IDR0_OFFSET);
  Idr1     = MmioRead32 (APPS_SMMU + QC_SL_SMMU_IDR1_OFFSET);
  NumSmr   = Idr0 & QC_SL_SMMU_IDR0_NUMSMRG_MASK;
  NumCb    = Idr1 & QC_SL_SMMU_IDR1_NUMCB_MASK;
  PageSize = ((Idr1 & QC_SL_SMMU_IDR1_PAGED) != 0) ? SIZE_64KB : SIZE_4KB;
  Gr1      = APPS_SMMU + PageSize;
  CbSpace  = APPS_SMMU + PageSize * ((UINTN)2 << ((Idr1 >> QC_SL_SMMU_IDR1_NUMPAGE_SHIFT) & QC_SL_SMMU_IDR1_NUMPAGE_MASK));
  DispSmr  = MAX_UINT32;

  // Mark every CB that any translate-type S2CR points to, valid SMR or not:
  // the disabled SMRs 0x6B..0x94 own CB57..78. Also mark every stage-2 CB
  // that a nested CBAR already references.
  ZeroMem (CbInUse, sizeof (CbInUse));
  for (Index = 0; Index < NumSmr; Index++) {
    Smr  = MmioRead32 (APPS_SMMU + QC_SL_SMMU_SMR (Index));
    S2cr = MmioRead32 (APPS_SMMU + QC_SL_SMMU_S2CR (Index));

    if (QC_SL_SMMU_S2CR_TYPE (S2cr) == 0) {
      CbInUse[QC_SL_SMMU_S2CR_CBNDX (S2cr)] = 1;
    }

    if (((Smr & QC_SL_SMMU_SMR_VALID) != 0) &&
        ((Smr & 0x7FFF) == QC_SL_DISPLAY_SID) &&
        (((Smr >> 16) & 0x7FFF) == QC_SL_DISPLAY_SID_MASK))
    {
      DispSmr = Index;
    }
  }

  for (Index = 0; Index < NumCb; Index++) {
    Cbar = MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (Index));
    if (QC_SL_SMMU_CBAR_TYPE (Cbar) == QC_SL_SMMU_CBAR_TYPE_NESTED) {
      CbInUse[(Cbar >> 8) & 0xFF] = 1;
    }
  }

  if (DispSmr == MAX_UINT32) {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: no live display SMR, nothing to hand off\n"));
    return;
  }

  S2cr = MmioRead32 (APPS_SMMU + QC_SL_SMMU_S2CR (DispSmr));
  if (QC_SL_SMMU_S2CR_TYPE (S2cr) != 0) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: display S2CR%d %08x is not translate type\n", DispSmr, S2cr));
    return;
  }

  DispCb = QC_SL_SMMU_S2CR_CBNDX (S2cr);
  if (DispCb >= NumCb) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: display CB%d out of range (%d CBs)\n", DispCb, NumCb));
    return;
  }

  Cbar = MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (DispCb));

  if (QC_SL_SMMU_CBAR_TYPE (Cbar) == QC_SL_SMMU_CBAR_TYPE_NESTED) {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: display CB%d already nested (CBAR %08x)\n", DispCb, Cbar));
    return;
  }

  if (QC_SL_SMMU_CBAR_TYPE (Cbar) != QC_SL_SMMU_CBAR_TYPE_S1_BYPASS) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: display CB%d unexpected CBAR %08x\n", DispCb, Cbar));
    return;
  }

  // Pick an unreferenced, unused (CBAR type 2) CB as the stage-2 bank,
  // searching downward to stay clear of the hypervisor's low-index allocations.
  for (S2Cb = NumCb; S2Cb-- > 0;) {
    if ((CbInUse[S2Cb] == 0) && (S2Cb != DispCb) &&
        (QC_SL_SMMU_CBAR_TYPE (MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (S2Cb))) == QC_SL_SMMU_CBAR_TYPE_S1_FAULT))
    {
      break;
    }
  }

  if (S2Cb >= NumCb) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: no free CB for display stage 2\n"));
    return;
  }

  DEBUG ((
    DEBUG_INFO,
    "QcSecureLaunchLib: display SMR%d %08x -> CB%d CBAR %08x SCTLR %08x, stage-2 CB%d CBAR %08x\n",
    DispSmr,
    MmioRead32 (APPS_SMMU + QC_SL_SMMU_SMR (DispSmr)),
    DispCb,
    Cbar,
    MmioRead32 (CbSpace + ((UINTN)DispCb << QC_SL_SMMU_CB_INDEX_SHIFT)),
    S2Cb,
    MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (S2Cb))
    ));

  // Every write below is journaled for a QHEE hand-back. The undo pass runs in
  // reverse: the display CB leaves nested mode before the stage-2 bank is
  // reset, and this TLB sync marker, recorded first, runs last.
  QcQheeJournalSmmuTlbSync (APPS_SMMU);

  // 1. Fully configure the stage-2 bank first: translation off (identity),
  //    AArch64, stage-2 only, VMID HLOS.
  QcQheeJournalMmioWrite32 (CbSpace + ((UINTN)S2Cb << QC_SL_SMMU_CB_INDEX_SHIFT), 0, 0);
  QcQheeJournalMmioWrite32 (Gr1 + QC_SL_SMMU_GR1_CBA2R (S2Cb), QC_SL_SMMU_CBA2R_VA64, 0);
  QcQheeJournalMmioWrite32 (
    Gr1 + QC_SL_SMMU_GR1_CBAR (S2Cb),
    (QC_SL_SMMU_CBAR_TYPE_S2 << 16) | QC_SL_DISPLAY_VMID,
    0
    );
  ArmDataSynchronizationBarrier ();

  // 2. Switch the live display CB to nested in a single write, keeping IRPTNDX.
  //    Its SCTLR.M stays 0, so stage 1 stays identity.
  QcQheeJournalMmioWrite32 (
    Gr1 + QC_SL_SMMU_GR1_CBAR (DispCb),
    (Cbar & QC_SL_SMMU_CBAR_IRPTNDX_MASK) | (QC_SL_SMMU_CBAR_TYPE_NESTED << 16) | (S2Cb << 8),
    0
    );
  ArmDataSynchronizationBarrier ();

  AppsSmmuTlbSync ();

  DEBUG ((
    DEBUG_INFO,
    "QcSecureLaunchLib: display CB%d CBAR now %08x, stage-2 CB%d CBAR %08x\n",
    DispCb,
    MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (DispCb)),
    S2Cb,
    MmioRead32 (Gr1 + QC_SL_SMMU_GR1_CBAR (S2Cb))
    ));
}
