/** @file
  QHEE restore journal: recording, undo and replay. See QcQheeRestoreLib.h and
  Guid/QcQheeJournal.h.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <PiDxe.h>
#include <Uefi.h>
#include <Base.h>
#include <Library/ArmLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/TimerLib.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Library/QcQheeRestoreLib.h>
#include <Library/QcQheeState.h>
#include <Library/QcScmSipLib.h>

#include <Guid/El2SavedContext.h>

#include "QcQheeRestoreInternal.h"

STATIC QC_QHEE_JOURNAL  *mJournal;

// hyp_syscall_entry_* in hyp.elf: every SMC ID QHEE handles itself rather than
// passing straight to TZ.
STATIC CONST UINT32  mQheeInterceptedSmc[] = {
  0x0200010A, // pil_set_state_syscall
  0x0200010F, // smc_mode_switch
  0x02000111, // smc_set_boot_addr
  0x02000201, // pil_init_image_syscall
  0x02000202, // pil_mem_area_syscall
  0x02000205, // pil_auth_reset_syscall
  0x02000206, // pil_unlock_area_syscall
  0x02000207, // pil_is_subsystem_supported_syscall
  0x02000208, // pil_is_subsystem_mandated_syscall
  0x0200030F, // hyp_share_rpm_region
  0x02000403, // hyp_blsp_modify_ownership
  0x02000601, // smc_is_svc_avail
  0x02000908, // SMMU_SetGPUPowerDownFlag
  0x02000A02, // blockHYP_PRNG_GETDATA_ID
  0x02000C08, // video_set_va_ranges
  0x02000C0F, // blockTZ_MEM_PROTECT_SD_CTRL
  0x02000C16, // hyp_assign
  0x02000C17, // blockTZ_MEM_PROTECT_TAGVM
  0x02000C18, // SMMU_DynamicCfgSyscall
  0x02000C19, // blockTZ_ASSIGN_IO_RANGE
  0x02000C1A, // ACAllowAccessToSmmuProtectedRegions
  0x02000C1C, // hyp_enable_shm_bridge
  0x02000C1D, // hyp_delete_shm_bridge
  0x02000C1E, // hyp_create_shm_bridge
  0x02000C1F, // hyp_handle_tlb_fault
  0x02001502, // smmu_hyp_boost_tcu_and_close_s1_gate
  0x02001806, // CameraSS_DynamicPHYProtect
  0x02001807, // CameraSS_DynamicPHYProtectLanes
  0x02001901, // hyp_notify_rtic_dtb_location
  0x02001902, // hyp_share_el2_report_mem_hlos
  0x02001903, // blockTZ_SHARE_EL2_REPORT_MEM_RTIC
  0x02001904, // hyp_enable_hlos_mem_protection
  0x02001905, // hyp_invalidate_el2_report_mem_hlos
  0x02001C01, // blockTZ_GET_KEY_TO_HYP_ID
  0x02001C02, // blockTZ_HYP_TO_TA_SVC_FWD_ID
  0x0200FD53, // smc_set_s2_noop_flag
  0x32000105, // hyp_unmap_apps_region_notif
};

STATIC
BOOLEAN
AtEl2 (
  VOID
  )
{
  return (BOOLEAN)(ArmReadCurrentEL () == AARCH64_EL2);
}

QC_QHEE_JOURNAL *
EFIAPI
QcQheeJournalGet (
  IN BOOLEAN  Create
  )
{
  UINTN                 Index;
  EFI_STATUS            Status;
  EFI_PHYSICAL_ADDRESS  Address;
  QC_QHEE_JOURNAL       *Journal;
  EFI_TPL               OldTpl;

  if (mJournal != NULL) {
    return mJournal;
  }

  if (gST == NULL) {
    return NULL;
  }

  for (Index = 0; Index < gST->NumberOfTableEntries; Index++) {
    if (CompareGuid (&gST->ConfigurationTable[Index].VendorGuid, &gQcQheeJournalGuid)) {
      Journal = gST->ConfigurationTable[Index].VendorTable;
      if ((Journal != NULL) && (Journal->Signature == QC_QHEE_JOURNAL_SIGNATURE) &&
          (Journal->Version == QC_QHEE_JOURNAL_VERSION))
      {
        mJournal = Journal;
        return mJournal;
      }
    }
  }

  if (!Create || (gBS == NULL)) {
    return NULL;
  }

  // InstallConfigurationTable needs TPL_NOTIFY or lower.
  OldTpl = gBS->RaiseTPL (TPL_HIGH_LEVEL);
  gBS->RestoreTPL (OldTpl);
  if (OldTpl > TPL_NOTIFY) {
    return NULL;
  }

  // EfiReservedMemoryType: identity-mapped and never reclaimed, so it outlives
  // ExitBootServices and stays valid for the hand-back.
  Status = gBS->AllocatePages (AllocateAnyPages, EfiReservedMemoryType, QC_QHEE_JOURNAL_PAGES, &Address);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: journal allocation failed: %r\n", Status));
    return NULL;
  }

  Journal = (QC_QHEE_JOURNAL *)(UINTN)Address;
  ZeroMem (Journal, EFI_PAGES_TO_SIZE (QC_QHEE_JOURNAL_PAGES));
  Journal->Signature = QC_QHEE_JOURNAL_SIGNATURE;
  Journal->Version   = QC_QHEE_JOURNAL_VERSION;
  Journal->Capacity  = (UINT32)((EFI_PAGES_TO_SIZE (QC_QHEE_JOURNAL_PAGES) - OFFSET_OF (QC_QHEE_JOURNAL, Entries)) /
                                sizeof (QC_QHEE_JOURNAL_ENTRY));
  Journal->State = QcQheeJournalActive;

  Status = gBS->InstallConfigurationTable (&gQcQheeJournalGuid, Journal);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: journal publish failed: %r\n", Status));
    gBS->FreePages (Address, QC_QHEE_JOURNAL_PAGES);
    return NULL;
  }

  DEBUG ((DEBUG_INFO, "QcQheeRestoreLib: journal at %p, %u entries\n", Journal, Journal->Capacity));
  mJournal = Journal;
  return mJournal;
}

// Appends an entry with interrupts masked. Returns NULL, and marks the journal
// incomplete, when it is full or missing.
STATIC
QC_QHEE_JOURNAL_ENTRY *
JournalAppend (
  IN UINT32  Type,
  IN UINT32  SmcId,
  IN UINT32  Flags
  )
{
  QC_QHEE_JOURNAL        *Journal;
  QC_QHEE_JOURNAL_ENTRY  *Entry;
  BOOLEAN                Interrupts;

  Journal = QcQheeJournalGet (TRUE);
  if (Journal == NULL) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: no journal, SMC %08x / type %u not recorded\n", SmcId, Type));
    return NULL;
  }

  Interrupts = SaveAndDisableInterrupts ();
  if (Journal->State != QcQheeJournalActive) {
    // Recording after the undo pass would leave state the hand-back missed.
    Journal->Overflow = 1;
    Entry             = NULL;
  } else if (Journal->Count >= Journal->Capacity) {
    Journal->Overflow = 1;
    Entry             = NULL;
  } else {
    Entry = &Journal->Entries[Journal->Count++];
    ZeroMem (Entry, sizeof (*Entry));
    Entry->Type  = Type;
    Entry->SmcId = SmcId;
    Entry->Flags = Flags;
    if (Type == QcQheeJournalIrreversibleSmc) {
      Journal->IrreversibleCount++;
    }
  }

  SetInterruptState (Interrupts);

  if (Entry == NULL) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: journal closed or full, SMC %08x / type %u not recorded\n", SmcId, Type));
  }

  return Entry;
}

BOOLEAN
EFIAPI
QcQheeIsInterceptedSmc (
  IN UINT32  SmcId
  )
{
  UINTN  Index;

  SmcId &= QC_QHEE_SMC_ID_MASK;
  for (Index = 0; Index < ARRAY_SIZE (mQheeInterceptedSmc); Index++) {
    if (mQheeInterceptedSmc[Index] == SmcId) {
      return TRUE;
    }
  }

  return FALSE;
}

VOID
EFIAPI
QcQheeJournalIrreversible (
  IN UINT32  SmcId,
  IN UINT32  ParamId,
  IN UINT64  *Parameters OPTIONAL,
  IN UINT64  Result0
  )
{
  QC_QHEE_JOURNAL_ENTRY  *Entry;

  if (!AtEl2 ()) {
    return;
  }

  Entry = JournalAppend (QcQheeJournalIrreversibleSmc, SmcId & QC_QHEE_SMC_ID_MASK, 0);
  if (Entry == NULL) {
    return;
  }

  Entry->u.Raw.ParamId = ParamId;
  Entry->u.Raw.Result0 = Result0;
  if (Parameters != NULL) {
    CopyMem (Entry->u.Raw.Params, Parameters, sizeof (Entry->u.Raw.Params));
  }

  DEBUG ((DEBUG_WARN, "QcQheeRestoreLib: SMC %08x cannot be undone; QHEE restore now needs Force\n", SmcId));
}

// Copies a hyp_assign request (pointers into caller memory) into the journal.
STATIC
VOID
JournalMemAssign (
  IN UINT32  SmcId,
  IN UINT32  ParamId,
  IN UINT64  *Parameters
  )
{
  CONST hyp_memprot_assign_t  *Assign;
  QC_QHEE_JOURNAL_ENTRY       *Entry;
  UINT64                      RangeCount;
  UINT64                      SrcCount;
  UINT64                      DstCount;

  Assign     = (CONST hyp_memprot_assign_t *)Parameters;
  RangeCount = Assign->IPAinfolistsize / sizeof (hyp_memprot_ipa_info_t);
  SrcCount   = Assign->srcVMlistsize / sizeof (UINT32);
  DstCount   = Assign->destVMlistsize / sizeof (hyp_memprot_dstVM_perm_info_t);

  if ((RangeCount == 0) || (RangeCount > QC_QHEE_ASSIGN_MAX_RANGES) ||
      (SrcCount == 0) || (SrcCount > QC_QHEE_ASSIGN_MAX_VMS) ||
      (DstCount == 0) || (DstCount > QC_QHEE_ASSIGN_MAX_VMS) ||
      (Assign->IPAinfolist == 0) || (Assign->sourceVMlist == 0) || (Assign->destVMlist == 0))
  {
    DEBUG ((
      DEBUG_ERROR,
      "QcQheeRestoreLib: hyp_assign with %lu ranges / %lu src / %lu dst does not fit the journal\n",
      RangeCount,
      SrcCount,
      DstCount
      ));
    QcQheeJournalIrreversible (SmcId, ParamId, Parameters, 0);
    return;
  }

  Entry = JournalAppend (QcQheeJournalMemAssign, SmcId, 0);
  if (Entry == NULL) {
    return;
  }

  Entry->u.Assign.RangeCount = (UINT32)RangeCount;
  Entry->u.Assign.SrcCount   = (UINT32)SrcCount;
  Entry->u.Assign.DstCount   = (UINT32)DstCount;
  CopyMem (Entry->u.Assign.Ranges, (VOID *)(UINTN)Assign->IPAinfolist, (UINTN)RangeCount * sizeof (hyp_memprot_ipa_info_t));
  CopyMem (Entry->u.Assign.SrcVm, (VOID *)(UINTN)Assign->sourceVMlist, (UINTN)SrcCount * sizeof (UINT32));
  CopyMem (Entry->u.Assign.Dst, (VOID *)(UINTN)Assign->destVMlist, (UINTN)DstCount * sizeof (hyp_memprot_dstVM_perm_info_t));
}

// hyp_enable_shm_bridge's state update: bSHMBridgeHypEnabled = 1 after TZ success.
STATIC
VOID
JournalShmBridgeEnabled (
  IN UINT32  SmcId
  )
{
  if (QcQheeStateValid ()) {
    *(volatile UINT32 *)(UINTN)QHEE_B_SHM_BRIDGE_HYP_ENABLED_ADDR = 1;
    WriteBackDataCacheRange ((VOID *)(UINTN)QHEE_B_SHM_BRIDGE_HYP_ENABLED_ADDR, sizeof (UINT32));
  } else {
    DEBUG ((DEBUG_WARN, "QcQheeRestoreLib: QHEE build not recognised, bSHMBridgeHypEnabled not mirrored\n"));
  }

  JournalAppend (QcQheeJournalShmBridgeEnable, SmcId, 0);
}

BOOLEAN
EFIAPI
QcQheeShmBridgeEnabled (
  VOID
  )
{
  QC_QHEE_JOURNAL  *Journal;
  UINT32           Index;

  if (QcQheeStateValid ()) {
    return (BOOLEAN)(QHEE_READ32 (QHEE_B_SHM_BRIDGE_HYP_ENABLED_ADDR) != 0);
  }

  Journal = QcQheeJournalGet (FALSE);
  if (Journal == NULL) {
    return FALSE;
  }

  for (Index = 0; Index < Journal->Count; Index++) {
    if (Journal->Entries[Index].Type == QcQheeJournalShmBridgeEnable) {
      return TRUE;
    }
  }

  return FALSE;
}

STATIC
QC_QHEE_JOURNAL_ENTRY *
FindShmBridge (
  IN UINT64   Handle,
  IN BOOLEAN  ByNewHandle
  )
{
  QC_QHEE_JOURNAL        *Journal;
  QC_QHEE_JOURNAL_ENTRY  *Entry;
  UINT32                 Index;

  Journal = QcQheeJournalGet (FALSE);
  if (Journal == NULL) {
    return NULL;
  }

  for (Index = Journal->Count; Index-- > 0;) {
    Entry = &Journal->Entries[Index];
    if ((Entry->Type != QcQheeJournalShmBridge) || ((Entry->Flags & QC_QHEE_JF_CANCELLED) != 0)) {
      continue;
    }

    if ((ByNewHandle ? Entry->u.ShmBridge.NewHandle : Entry->u.ShmBridge.Handle) == Handle) {
      return Entry;
    }
  }

  return NULL;
}

UINT64
EFIAPI
QcQheeRemapShmBridgeHandle (
  IN UINT64  Handle
  )
{
  QC_QHEE_JOURNAL_ENTRY  *Entry;

  Entry = FindShmBridge (Handle, FALSE);
  if ((Entry != NULL) && ((Entry->Flags & QC_QHEE_JF_REPLAYED) != 0)) {
    return Entry->u.ShmBridge.NewHandle;
  }

  return Handle;
}

VOID
EFIAPI
QcQheeJournalScmCall (
  IN UINT32      SmcId,
  IN UINT32      ParamId,
  IN UINT64      *Parameters,
  IN UINT64      *Results,
  IN EFI_STATUS  Status
  )
{
  QC_QHEE_JOURNAL_ENTRY  *Entry;

  SmcId &= QC_QHEE_SMC_ID_MASK;
  if (!AtEl2 () || EFI_ERROR (Status) || !QcQheeIsInterceptedSmc (SmcId)) {
    return;
  }

  switch (SmcId) {
    // Queries: QHEE answers or forwards them without changing state.
    case QC_QHEE_SMC_IS_SVC_AVAIL:
    case QC_QHEE_SMC_PIL_IS_SUPPORTED:
    case QC_QHEE_SMC_PIL_IS_MANDATED:
    case QC_QHEE_SMC_PRNG_GETDATA:
      return;

    case QC_QHEE_SMC_HYP_ASSIGN:
      JournalMemAssign (SmcId, ParamId, Parameters);
      return;

    case QC_QHEE_SMC_SHM_BRIDGE_ENABLE:
      JournalShmBridgeEnabled (SmcId);
      return;

    case QC_QHEE_SMC_SHM_BRIDGE_CREATE:
      Entry = JournalAppend (QcQheeJournalShmBridge, SmcId, 0);
      if (Entry != NULL) {
        // hyp_create_shm_bridge returns the handle in the second result.
        Entry->u.ShmBridge.Handle  = Results[1];
        Entry->u.ShmBridge.ParamId = ParamId;
        CopyMem (Entry->u.ShmBridge.Params, Parameters, sizeof (Entry->u.ShmBridge.Params));
      }

      return;

    case QC_QHEE_SMC_SHM_BRIDGE_DELETE:
      // Deleted again before the hand-back: the pair cancels out.
      Entry = FindShmBridge (Parameters[0], FALSE);
      if (Entry != NULL) {
        Entry->Flags |= QC_QHEE_JF_CANCELLED;
      }

      return;

    default:
      QcQheeJournalIrreversible (SmcId, ParamId, Parameters, Results[0]);
      return;
  }
}

VOID
EFIAPI
QcQheeJournalMmioWrite32 (
  IN UINTN   Address,
  IN UINT32  Value,
  IN UINT32  Flags
  )
{
  QC_QHEE_JOURNAL_ENTRY  *Entry;

  if (AtEl2 ()) {
    Entry = JournalAppend (QcQheeJournalMmio32, 0, Flags & QC_QHEE_JF_GPU_SMMU_CLOCK);
    if (Entry != NULL) {
      Entry->u.Mmio32.Address  = Address;
      Entry->u.Mmio32.OldValue = MmioRead32 (Address);
      Entry->u.Mmio32.NewValue = Value;
    }
  }

  MmioWrite32 (Address, Value);
}

VOID
EFIAPI
QcQheeJournalSmmuTlbSync (
  IN UINTN  SmmuBase
  )
{
  QC_QHEE_JOURNAL_ENTRY  *Entry;

  if (!AtEl2 ()) {
    return;
  }

  Entry = JournalAppend (QcQheeJournalTlbSync, 0, 0);
  if (Entry != NULL) {
    Entry->u.TlbSync.SmmuBase = SmmuBase;
  }
}

BOOLEAN
EFIAPI
QcQheeGpuSmmuClockEnable (
  VOID
  )
{
  UINT32  Count;

  MmioOr32 (QC_QHEE_GPU_SMMU_CBCR_ADDR, QC_QHEE_GPU_SMMU_CBCR_ENABLE);
  MmioAnd32 (QC_QHEE_GPU_SMMU_PD_CTRL_ADDR, ~QC_QHEE_GPU_SMMU_PD_OFF);

  for (Count = 0; Count < QC_QHEE_GPU_SMMU_POLL_COUNT; Count++) {
    MicroSecondDelay (1);
    if ((MmioRead32 (QC_QHEE_GPU_SMMU_PD_CTRL_ADDR) & QC_QHEE_GPU_SMMU_PD_ON_STATUS) != 0) {
      break;
    }
  }

  if (Count == QC_QHEE_GPU_SMMU_POLL_COUNT) {
    return FALSE;
  }

  // HAL_clk_WaitForClockOn returns at once when the branch is hardware-controlled.
  if ((MmioRead32 (QC_QHEE_GPU_SMMU_CBCR_ADDR) & QC_QHEE_GPU_SMMU_CBCR_HW_CTL) != 0) {
    return TRUE;
  }

  for (Count = 0; Count < QC_QHEE_GPU_SMMU_CLK_POLL_COUNT; Count++) {
    if ((MmioRead32 (QC_QHEE_GPU_SMMU_CBCR_ADDR) & QC_QHEE_GPU_SMMU_CBCR_CLK_OFF) == 0) {
      return TRUE;
    }

    MicroSecondDelay (1);
  }

  return FALSE;
}

VOID
EFIAPI
QcQheeGpuSmmuClockDisable (
  VOID
  )
{
  MmioAnd32 (QC_QHEE_GPU_SMMU_CBCR_ADDR, ~QC_QHEE_GPU_SMMU_CBCR_ENABLE);
  MmioOr32 (QC_QHEE_GPU_SMMU_PD_CTRL_ADDR, QC_QHEE_GPU_SMMU_PD_OFF);
}

STATIC
EFI_STATUS
SmmuTlbSync (
  IN UINTN  SmmuBase
  )
{
  UINT32  Count;

  MmioWrite32 (SmmuBase + QC_QHEE_SMMU_TLBIALLNSNH_OFFSET, 0);
  MmioWrite32 (SmmuBase + QC_QHEE_SMMU_STLBGSYNC_OFFSET, 0);

  for (Count = 0; Count < QC_QHEE_SMMU_TLB_SYNC_POLL_COUNT; Count++) {
    if ((MmioRead32 (SmmuBase + QC_QHEE_SMMU_STLBGSTATUS_OFFSET) & QC_QHEE_SMMU_STLBGSTATUS_GSACTIVE) == 0) {
      return EFI_SUCCESS;
    }

    MicroSecondDelay (1);
  }

  return EFI_TIMEOUT;
}

// Issues an assign built in the journal scratch area. The lists must already
// be in Journal->Scratch.
STATIC
EFI_STATUS
IssueAssign (
  IN QC_QHEE_JOURNAL  *Journal,
  IN UINT32           RangeCount,
  IN UINT32           SrcCount,
  IN UINT32           DstCount
  )
{
  UINT64                Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64                Results[SCM_MAX_NUM_RESULTS];
  hyp_memprot_assign_t  *Assign;

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));

  Assign                  = (hyp_memprot_assign_t *)Parameters;
  Assign->IPAinfolist     = (UINT64)(UINTN)Journal->Scratch.Ranges;
  Assign->IPAinfolistsize = RangeCount * sizeof (hyp_memprot_ipa_info_t);
  Assign->sourceVMlist    = (UINT64)(UINTN)Journal->Scratch.SrcVm;
  Assign->srcVMlistsize   = SrcCount * sizeof (UINT32);
  Assign->destVMlist      = (UINT64)(UINTN)Journal->Scratch.Dst;
  Assign->destVMlistsize  = DstCount * sizeof (hyp_memprot_dstVM_perm_info_t);
  Assign->spare           = 0;

  QcCleanInvalidateRangeEL2 (&Journal->Scratch, sizeof (Journal->Scratch));

  // A plain SMC: at EL2 it reaches TZ directly, at EL1 QHEE traps it.
  return QcScmSipSysCallEL2 (HYP_MEM_PROTECT_ASSIGN, HYP_MEM_PROTECT_ASSIGN_PARAM_ID, Parameters, Results);
}

// Inverse of a recorded assign: the ranges go from the destination VMs back to
// the source VMs. The source VMs' permissions before the assign are not part of
// the request; they are restored as RWX, the permission HLOS holds on its own
// memory in QHEE (VM_PERM_DEFAULT).
STATIC
EFI_STATUS
UndoMemAssign (
  IN QC_QHEE_JOURNAL        *Journal,
  IN QC_QHEE_JOURNAL_ENTRY  *Entry
  )
{
  UINT32  Index;

  ZeroMem (&Journal->Scratch, sizeof (Journal->Scratch));
  CopyMem (Journal->Scratch.Ranges, Entry->u.Assign.Ranges, Entry->u.Assign.RangeCount * sizeof (hyp_memprot_ipa_info_t));

  for (Index = 0; Index < Entry->u.Assign.DstCount; Index++) {
    Journal->Scratch.SrcVm[Index] = Entry->u.Assign.Dst[Index].dstVM;
  }

  for (Index = 0; Index < Entry->u.Assign.SrcCount; Index++) {
    Journal->Scratch.Dst[Index].dstVM     = Entry->u.Assign.SrcVm[Index];
    Journal->Scratch.Dst[Index].dstVMperm = VM_PERM_RWX;
  }

  return IssueAssign (Journal, Entry->u.Assign.RangeCount, Entry->u.Assign.DstCount, Entry->u.Assign.SrcCount);
}

STATIC
EFI_STATUS
ReplayMemAssign (
  IN QC_QHEE_JOURNAL        *Journal,
  IN QC_QHEE_JOURNAL_ENTRY  *Entry
  )
{
  ZeroMem (&Journal->Scratch, sizeof (Journal->Scratch));
  CopyMem (Journal->Scratch.Ranges, Entry->u.Assign.Ranges, Entry->u.Assign.RangeCount * sizeof (hyp_memprot_ipa_info_t));
  CopyMem (Journal->Scratch.SrcVm, Entry->u.Assign.SrcVm, Entry->u.Assign.SrcCount * sizeof (UINT32));
  CopyMem (Journal->Scratch.Dst, Entry->u.Assign.Dst, Entry->u.Assign.DstCount * sizeof (hyp_memprot_dstVM_perm_info_t));

  return IssueAssign (Journal, Entry->u.Assign.RangeCount, Entry->u.Assign.SrcCount, Entry->u.Assign.DstCount);
}

STATIC
EFI_STATUS
UndoShmBridge (
  IN QC_QHEE_JOURNAL_ENTRY  *Entry
  )
{
  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64  Results[SCM_MAX_NUM_RESULTS];

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Parameters[0] = Entry->u.ShmBridge.Handle;

  return QcScmSipSysCallEL2 (QC_QHEE_SMC_SHM_BRIDGE_DELETE, QC_QHEE_SHM_BRIDGE_DELETE_PARAM_ID, Parameters, Results);
}

STATIC
EFI_STATUS
ReplayShmBridge (
  IN QC_QHEE_JOURNAL_ENTRY  *Entry
  )
{
  EFI_STATUS  Status;
  UINT64      Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64      Results[SCM_MAX_NUM_RESULTS];

  CopyMem (Parameters, Entry->u.ShmBridge.Params, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));

  Status = QcScmSipSysCallEL2 (QC_QHEE_SMC_SHM_BRIDGE_CREATE, Entry->u.ShmBridge.ParamId, Parameters, Results);
  if (!EFI_ERROR (Status)) {
    Entry->u.ShmBridge.NewHandle = Results[1];
  }

  return Status;
}

EFI_STATUS
EFIAPI
QcQheePrepareRestore (
  IN BOOLEAN  Force
  )
{
  QC_QHEE_JOURNAL        *Journal;
  QC_QHEE_JOURNAL_ENTRY  *Entry;
  UINT32                 Index;
  BOOLEAN                GpuClock;
  EFI_STATUS             Status;
  EFI_STATUS             FirstError;
  BOOLEAN                Interrupts;

  if (!AtEl2 ()) {
    return EFI_UNSUPPORTED;
  }

  if (!QcQheeStateValid ()) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: resident QHEE is not the known build, refusing restore\n"));
    return EFI_UNSUPPORTED;
  }

  Journal = QcQheeJournalGet (FALSE);
  if (Journal == NULL) {
    // Nothing was ever recorded.
    return EFI_SUCCESS;
  }

  if (Journal->State != QcQheeJournalActive) {
    return EFI_ALREADY_STARTED;
  }

  QcQheeJournalDump ();

  if (Journal->Overflow != 0) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: journal incomplete, refusing restore\n"));
    return EFI_ACCESS_DENIED;
  }

  if ((Journal->IrreversibleCount != 0) && !Force) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: %u irreversible entries, refusing restore\n", Journal->IrreversibleCount));
    return EFI_ACCESS_DENIED;
  }

  // Close the journal first, so nothing is recorded behind the undo pass.
  Interrupts     = SaveAndDisableInterrupts ();
  Journal->State = QcQheeJournalUndone;
  SetInterruptState (Interrupts);

  GpuClock = FALSE;
  for (Index = 0; Index < Journal->Count; Index++) {
    if ((Journal->Entries[Index].Flags & QC_QHEE_JF_GPU_SMMU_CLOCK) != 0) {
      GpuClock = TRUE;
    }
  }

  FirstError = EFI_SUCCESS;
  if (GpuClock && !QcQheeGpuSmmuClockEnable ()) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: GPU SMMU clock did not come up, GPU SMMU registers not restored\n"));
    FirstError = EFI_TIMEOUT;
  }

  for (Index = Journal->Count; Index-- > 0;) {
    Entry = &Journal->Entries[Index];
    if ((Entry->Flags & (QC_QHEE_JF_CANCELLED | QC_QHEE_JF_UNDONE)) != 0) {
      continue;
    }

    switch (Entry->Type) {
      case QcQheeJournalMemAssign:
        Status = UndoMemAssign (Journal, Entry);
        break;

      case QcQheeJournalMmio32:
        if (((Entry->Flags & QC_QHEE_JF_GPU_SMMU_CLOCK) != 0) && (FirstError == EFI_TIMEOUT)) {
          Status = EFI_NOT_READY;
          break;
        }

        MmioWrite32 ((UINTN)Entry->u.Mmio32.Address, Entry->u.Mmio32.OldValue);
        Status = EFI_SUCCESS;
        break;

      case QcQheeJournalTlbSync:
        Status = SmmuTlbSync ((UINTN)Entry->u.TlbSync.SmmuBase);
        break;

      case QcQheeJournalShmBridge:
        Status = UndoShmBridge (Entry);
        break;

      case QcQheeJournalShmBridgeEnable:
      case QcQheeJournalIrreversibleSmc:
      default:
        // Nothing to undo: the enable is mirrored into QHEE, and the rest
        // cannot be undone (Force was given).
        Status = EFI_SUCCESS;
        break;
    }

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: undo of entry %u (type %u, SMC %08x) failed: %r\n", Index, Entry->Type, Entry->SmcId, Status));
      if (!EFI_ERROR (FirstError)) {
        FirstError = Status;
      }
    } else {
      Entry->Flags |= QC_QHEE_JF_UNDONE;
    }
  }

  if (GpuClock) {
    QcQheeGpuSmmuClockDisable ();
  }

  WriteBackDataCacheRange (Journal, EFI_PAGES_TO_SIZE (QC_QHEE_JOURNAL_PAGES));
  DEBUG ((DEBUG_INFO, "QcQheeRestoreLib: undo pass done: %r\n", FirstError));
  return FirstError;
}

EFI_STATUS
EFIAPI
QcQheeReplayAfterRestore (
  VOID
  )
{
  QC_QHEE_JOURNAL        *Journal;
  QC_QHEE_JOURNAL_ENTRY  *Entry;
  UINT32                 Index;
  EFI_STATUS             Status;
  EFI_STATUS             FirstError;

  // The replay must be trapped by QHEE, so it has to come from EL1.
  if (AtEl2 ()) {
    return EFI_UNSUPPORTED;
  }

  Journal = QcQheeJournalGet (FALSE);
  if (Journal == NULL) {
    return EFI_SUCCESS;
  }

  if (Journal->State != QcQheeJournalUndone) {
    return EFI_NOT_READY;
  }

  FirstError = EFI_SUCCESS;
  for (Index = 0; Index < Journal->Count; Index++) {
    Entry = &Journal->Entries[Index];
    if (((Entry->Flags & QC_QHEE_JF_UNDONE) == 0) || ((Entry->Flags & QC_QHEE_JF_REPLAYED) != 0)) {
      continue;
    }

    switch (Entry->Type) {
      case QcQheeJournalMemAssign:
        Status = ReplayMemAssign (Journal, Entry);
        break;

      case QcQheeJournalShmBridge:
        Status = ReplayShmBridge (Entry);
        break;

      default:
        // Register writes are QHEE's to redo at its own launch; the enable
        // is already mirrored.
        continue;
    }

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: replay of entry %u (type %u, SMC %08x) failed: %r\n", Index, Entry->Type, Entry->SmcId, Status));
      if (!EFI_ERROR (FirstError)) {
        FirstError = Status;
      }
    } else {
      Entry->Flags |= QC_QHEE_JF_REPLAYED;
    }
  }

  Journal->State = QcQheeJournalReplayed;
  DEBUG ((DEBUG_INFO, "QcQheeRestoreLib: replay pass done: %r\n", FirstError));
  return FirstError;
}

EFI_STATUS
EFIAPI
QcQheeRestoreEl2Context (
  VOID
  )
{
  EL2_SAVED_CONTEXT  *Ctx;
  VOID               *Hob;

  if (!AtEl2 ()) {
    return EFI_UNSUPPORTED;
  }

  Hob = GetFirstGuidHob (&gEl2SavedContextHobGuid);
  if (Hob == NULL) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: no saved EL2 context HOB\n"));
    return EFI_NOT_FOUND;
  }

  Ctx = GET_GUID_HOB_DATA (Hob);
  if (Ctx->Signature != EL2_SAVED_CONTEXT_SIGNATURE) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: saved EL2 context signature bad\n"));
    return EFI_NOT_FOUND;
  }

  DEBUG ((
    DEBUG_INFO,
    "QcQheeRestoreLib: restoring QHEE EL2 context (SCTLR_EL2 %lx, HCR_EL2 %lx, TTBR0_EL2 %lx)\n",
    Ctx->SctlrEl2,
    Ctx->HcrEl2,
    Ctx->Ttbr0El2
    ));

  // Configuration and trap registers, and the stage-2 base, first.
  __asm__ volatile (
    "msr hcr_el2, %0\n"
    "msr cptr_el2, %1\n"
    "msr mdcr_el2, %2\n"
    "msr tcr_el2, %3\n"
    "msr vtcr_el2, %4\n"
    "msr hstr_el2, %5\n"
    "msr vttbr_el2, %6\n"
    "msr ttbr0_el2, %7\n"
    "msr mair_el2, %8\n"
    "msr amair_el2, %9\n"
    :
    : "r" (Ctx->HcrEl2), "r" (Ctx->CptrEl2), "r" (Ctx->MdcrEl2),
      "r" (Ctx->TcrEl2), "r" (Ctx->VtcrEl2), "r" (Ctx->HstrEl2),
      "r" (Ctx->VttbrEl2), "r" (Ctx->Ttbr0El2), "r" (Ctx->MairEl2),
      "r" (Ctx->AmairEl2)
    : "memory"
    );

  // Timer and GIC EL2 state.
  __asm__ volatile (
    "msr cntvoff_el2, %0\n"
    "msr cnthp_ctl_el2, %1\n"
    "msr cnthp_cval_el2, %2\n"
    "msr ich_hcr_el2, %3\n"
    :
    : "r" (Ctx->CntvoffEl2), "r" (Ctx->CnthpCtlEl2),
      "r" (Ctx->CnthpCvalEl2), "r" (Ctx->IchHcrEl2)
    : "memory"
    );

  // SCTLR_EL2 last: it re-activates QHEE's EL2 MMU with the TTBR0_EL2/TCR_EL2
  // just restored, so VA translation switches to QHEE's tables here.
  __asm__ volatile (
    "dsb sy\n"
    "isb\n"
    "msr sctlr_el2, %0\n"
    "isb\n"
    "tlbi alle2\n"
    "dsb sy\n"
    "isb\n"
    :
    : "r" (Ctx->SctlrEl2)
    : "memory"
    );

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
QcQheeResumeQheeAtEl2 (
  IN UINT32   Cpu,
  IN UINT64   NsContinuation,
  IN BOOLEAN  Aarch64
  )
{
  if (!AtEl2 ()) {
    return EFI_UNSUPPORTED;
  }

  if (!QcQheeStateValid ()) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: resident QHEE is not the known build, cannot resume\n"));
    return EFI_UNSUPPORTED;
  }

  if (Cpu >= QHEE_HLOS_MAX_CPUS) {
    return EFI_INVALID_PARAMETER;
  }

  // Undo our side effects first, while boot services / our MMU are still up.
  // Force past any irreversible entries: we are committing to the hand-back.
  QcQheePrepareRestore (TRUE);

  // Program QHEE's per-CPU HLOS entry so hyp_warmboot's ERET lands at our
  // continuation, in the requested EL1 execution mode. Write both the warm and
  // cold tables so either boot-marker state resolves to the same target.
  *(volatile UINT64 *)(UINTN)(QHEE_HLOS_WARM_START_ADDR + (UINTN)Cpu * sizeof (UINT64)) = NsContinuation;
  *(volatile UINT64 *)(UINTN)(QHEE_HLOS_COLD_START_ADDR + (UINTN)Cpu * sizeof (UINT64)) = NsContinuation;
  *(volatile UINT64 *)(UINTN)(QHEE_HLOS_EXEC_MODE_ADDR + (UINTN)Cpu * sizeof (UINT64)) = Aarch64 ? 1 : 0;

  // Push those writes out: QHEE re-reads them with its own (freshly re-enabled)
  // MMU, and we are about to run with caches off.
  WriteBackDataCacheRange ((VOID *)(UINTN)QHEE_HLOS_WARM_START_ADDR, QHEE_HLOS_MAX_CPUS * sizeof (UINT64));
  WriteBackDataCacheRange ((VOID *)(UINTN)QHEE_HLOS_COLD_START_ADDR, QHEE_HLOS_MAX_CPUS * sizeof (UINT64));
  WriteBackDataCacheRange ((VOID *)(UINTN)QHEE_HLOS_EXEC_MODE_ADDR, QHEE_HLOS_MAX_CPUS * sizeof (UINT64));

  DEBUG ((
    DEBUG_INFO,
    "QcQheeRestoreLib: entering QHEE resume, CPU %u -> EL1 %a at %lx\n",
    Cpu,
    Aarch64 ? "AArch64" : "AArch32",
    NsContinuation
    ));

  // Mask interrupts, turn the EL2 MMU and caches off (so the branch to QHEE's
  // physical reset entry resolves identity), and jump. X1 = context id 0 selects
  // the warm boot-address table; X0/X2 = 0 (warm path ignores X0, X2 = 0 lets
  // hyp_mm_warm_init run). Does not return: QHEE re-takes EL2 and ERETs to EL1.
  __asm__ volatile (
    "msr daifset, #0xf\n"
    "mrs x9, sctlr_el2\n"
    "bic x9, x9, #1\n"          // M
    "bic x9, x9, #4\n"          // C
    "bic x9, x9, #0x1000\n"     // I
    "dsb sy\n"
    "msr sctlr_el2, x9\n"
    "isb\n"
    "ic iallu\n"
    "dsb sy\n"
    "isb\n"
    "mov x0, xzr\n"
    "mov x1, xzr\n"
    "mov x2, xzr\n"
    "mov x9, %0\n"
    "br x9\n"
    :
    : "r" ((UINT64)QHEE_RESET_ENTRY)
    : "x0", "x1", "x2", "x9", "memory"
    );

  CpuDeadLoop ();
  return EFI_DEVICE_ERROR;
}

VOID
EFIAPI
QcQheeJournalDump (
  VOID
  )
{
  QC_QHEE_JOURNAL        *Journal;
  QC_QHEE_JOURNAL_ENTRY  *Entry;
  UINT32                 Index;

  Journal = QcQheeJournalGet (FALSE);
  if (Journal == NULL) {
    DEBUG ((DEBUG_INFO, "QcQheeRestoreLib: no journal\n"));
    return;
  }

  DEBUG ((
    DEBUG_INFO,
    "QcQheeRestoreLib: journal state %u, %u/%u entries, %u irreversible, overflow %u\n",
    Journal->State,
    Journal->Count,
    Journal->Capacity,
    Journal->IrreversibleCount,
    Journal->Overflow
    ));

  for (Index = 0; Index < Journal->Count; Index++) {
    Entry = &Journal->Entries[Index];
    switch (Entry->Type) {
      case QcQheeJournalMemAssign:
        DEBUG ((
          DEBUG_INFO,
          "  [%u] assign %lx+%lx src %u -> dst %u/%x (%u ranges, %u src, %u dst) flags %x\n",
          Index,
          Entry->u.Assign.Ranges[0].IPAaddr,
          Entry->u.Assign.Ranges[0].IPAsize,
          Entry->u.Assign.SrcVm[0],
          Entry->u.Assign.Dst[0].dstVM,
          Entry->u.Assign.Dst[0].dstVMperm,
          Entry->u.Assign.RangeCount,
          Entry->u.Assign.SrcCount,
          Entry->u.Assign.DstCount,
          Entry->Flags
          ));
        break;

      case QcQheeJournalMmio32:
        DEBUG ((
          DEBUG_INFO,
          "  [%u] mmio %lx: %08x -> %08x flags %x\n",
          Index,
          Entry->u.Mmio32.Address,
          Entry->u.Mmio32.OldValue,
          Entry->u.Mmio32.NewValue,
          Entry->Flags
          ));
        break;

      case QcQheeJournalTlbSync:
        DEBUG ((DEBUG_INFO, "  [%u] smmu tlb sync %lx flags %x\n", Index, Entry->u.TlbSync.SmmuBase, Entry->Flags));
        break;

      case QcQheeJournalShmBridge:
        DEBUG ((
          DEBUG_INFO,
          "  [%u] shm bridge %lx (new %lx) flags %x\n",
          Index,
          Entry->u.ShmBridge.Handle,
          Entry->u.ShmBridge.NewHandle,
          Entry->Flags
          ));
        break;

      case QcQheeJournalShmBridgeEnable:
        DEBUG ((DEBUG_INFO, "  [%u] shm bridge enable\n", Index));
        break;

      default:
        DEBUG ((
          DEBUG_INFO,
          "  [%u] IRREVERSIBLE SMC %08x param %08x p0 %lx result %lx\n",
          Index,
          Entry->SmcId,
          Entry->u.Raw.ParamId,
          Entry->u.Raw.Params[0],
          Entry->u.Raw.Result0
          ));
        break;
    }
  }
}

//
// Resident resume glue. The objects below are only meaningful when this library
// is linked into a DXE_RUNTIME_DRIVER (QcQheeRestoreDxe): the driver image, and
// therefore these symbols, then survive ExitBootServices so the injected
// winload bridge can call into them after boot services are gone.
//

// Keep the hand-built bridge's offsets in step with the struct.
STATIC_ASSERT (
  OFFSET_OF (QC_QHEE_RESUME_CTX, Sp) == QC_QHEE_RESUME_CTX_SP_OFFSET,
  "QC_QHEE_RESUME_CTX.Sp offset drifted from the bridge constant"
  );
STATIC_ASSERT (
  OFFSET_OF (QC_QHEE_RESUME_CTX, Target) == QC_QHEE_RESUME_CTX_TARGET_OFFSET,
  "QC_QHEE_RESUME_CTX.Target offset drifted from the bridge constant"
  );
STATIC_ASSERT (
  OFFSET_OF (QC_QHEE_RESUME_CTX, Flag) == QC_QHEE_RESUME_CTX_FLAG_OFFSET,
  "QC_QHEE_RESUME_CTX.Flag offset drifted from the bridge constant"
  );

// Filled by the injected bridge (at EL2) just before it calls the hook, then
// read back by the bridge (EL2 fall-through) and by QcQheeResumeShim (EL1).
QC_QHEE_RESUME_CTX  gQcQheeResumeCtx;

// Private EL1 stack for the resume shim: after QHEE ERETs to EL1 the inherited
// SP is not ours to trust, and the journal replay needs a valid stack. 16 KiB,
// 16-byte aligned. gQcQheeResumeShimStackTop is referenced from the asm shim.
#define QC_QHEE_RESUME_SHIM_STACK_SIZE  0x4000
STATIC UINT8  mQcQheeResumeShimStack[QC_QHEE_RESUME_SHIM_STACK_SIZE]
  __attribute__ ((aligned (16)));
UINT64  gQcQheeResumeShimStackTop =
  (UINT64)(UINTN)&mQcQheeResumeShimStack[QC_QHEE_RESUME_SHIM_STACK_SIZE];

UINTN
EFIAPI
QcQheeTransferHook (
  VOID
  )
{
  volatile UINT8  *Flag;

  // Must be at EL2: this runs from winload's transfer routine before any EL
  // change. If we are already at EL1 something is wrong - do nothing and let
  // winload continue.
  if (!AtEl2 ()) {
    return 1;
  }

  Flag = (volatile UINT8 *)(UINTN)gQcQheeResumeCtx.Flag;
  if ((Flag == NULL) || (*Flag != 0)) {
    // Hypervisor will launch (or we cannot read the decision): leave EL2 to
    // winload. The bridge restores registers and falls through to the kernel
    // transfer at EL2, exactly as an unpatched boot.
    DEBUG ((DEBUG_INFO, "QcQheeRestoreLib: hypervisor launching, EL2 left to winload\n"));
    return 1;
  }

  DEBUG ((
    DEBUG_WARN,
    "QcQheeRestoreLib: no hypervisor - handing EL2 back to QHEE, re-enter winload at %lx (EL1)\n",
    gQcQheeResumeCtx.Target
    ));

  // The resume runs with caches off and the EL1 shim reads this context after
  // QHEE re-enables its MMU; push it to memory so it is seen coherently.
  WriteBackDataCacheRange (&gQcQheeResumeCtx, sizeof (gQcQheeResumeCtx));

  // Hand EL2 back to QHEE and have it drop to EL1 at the resume shim, which
  // replays the journal and re-enters winload's transfer routine. Does not
  // return. If it does (unknown QHEE build etc.), fall back to letting winload
  // keep EL2 rather than leaving the device wedged.
  QcQheeResumeQheeAtEl2 (0, (UINT64)(UINTN)QcQheeResumeShim, TRUE);

  DEBUG ((DEBUG_ERROR, "QcQheeRestoreLib: QHEE resume refused - continuing without hand-back\n"));
  return 1;
}
