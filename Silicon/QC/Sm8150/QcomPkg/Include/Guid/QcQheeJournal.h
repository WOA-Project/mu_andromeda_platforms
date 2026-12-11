/** @file
  QHEE restore journal, shared by every module that changes state behind
  QHEE's back while UEFI owns EL2.

  QHEE (sde3) stays resident in the HYP region, so EL2 can later be handed back
  to it. For that hand-back to be sound, everything done at EL2 that QHEE would
  have seen (an SMC in its hyp_syscall_entry_* table) or that it shadows (SMMU
  registers) is recorded here. QcQheeRestoreLib undoes it in reverse order
  before the hand-back, and replays the replayable part through QHEE after it.

  The journal is one physically contiguous EfiReservedMemoryType buffer,
  published as a configuration table under gQcQheeJournalGuid. Undo and replay
  use only SMCs, MMIO and TimerLib, so they also work after ExitBootServices.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_QHEE_JOURNAL_H_
#define QC_QHEE_JOURNAL_H_

#include <Uefi.h>
#include <Protocol/EFIScm.h>
#include <Protocol/scm_sip_interface.h>

#define QC_QHEE_JOURNAL_GUID \
  { 0x3ed224fe, 0x2aae, 0x4eca, { 0xa5, 0x65, 0x91, 0xb6, 0x62, 0x1e, 0x98, 0x4d } }

extern EFI_GUID  gQcQheeJournalGuid;

#define QC_QHEE_JOURNAL_SIGNATURE    SIGNATURE_32 ('Q', 'H', 'J', 'L')
#define QC_QHEE_JOURNAL_VERSION      1
#define QC_QHEE_JOURNAL_PAGES        8
#define QC_QHEE_ASSIGN_MAX_RANGES    4
#define QC_QHEE_ASSIGN_MAX_VMS       4

typedef enum {
  QcQheeJournalFree = 0,
  // HYP_MEM_PROTECT_ASSIGN (hyp_assign). QHEE would have updated its VM
  // stage-2 tables and memory lists. Undo: inverse assign to TZ. Replay: the
  // original assign through QHEE.
  QcQheeJournalMemAssign,
  // A 32-bit register write to hardware QHEE owns or shadows. Undo: write back
  // the old value. Never replayed: QHEE reprograms what it needs itself.
  QcQheeJournalMmio32,
  // SMMU TLBIALLNSNH + STLBGSYNC on SmmuBase. Recorded before a group of
  // Mmio32 writes, so the undo pass syncs after reverting them.
  QcQheeJournalTlbSync,
  // TZ_SHM_BRIDGE_CREATE. QHEE would have marked the range in its memory list
  // (ACMarkMemoryAsSHMBridge). Undo: TZ_SHM_BRIDGE_DELETE. Replay: create
  // through QHEE; the new handle is kept for remapping later deletes.
  QcQheeJournalShmBridge,
  // TZ_SHM_BRIDGE_ENABLE. bSHMBridgeHypEnabled is mirrored into QHEE when it
  // succeeds, so nothing is undone or replayed.
  QcQheeJournalShmBridgeEnable,
  // A QHEE-intercepted SMC that cannot be undone. Restore refuses to proceed
  // while one is present, unless forced.
  QcQheeJournalIrreversibleSmc
} QC_QHEE_JOURNAL_TYPE;

// Entry flags.
#define QC_QHEE_JF_UNDONE          BIT0
#define QC_QHEE_JF_REPLAYED        BIT1
// Cancelled by a later matching entry (e.g. a bridge deleted at EL2).
#define QC_QHEE_JF_CANCELLED       BIT2
// Mmio32: the register sits behind gpucc_gpu_smmu_clk / GPUSMMUPowerDomain.
#define QC_QHEE_JF_GPU_SMMU_CLOCK  BIT3

typedef struct {
  UINT32                           RangeCount;
  UINT32                           SrcCount;
  UINT32                           DstCount;
  UINT32                           Reserved;
  hyp_memprot_ipa_info_t           Ranges[QC_QHEE_ASSIGN_MAX_RANGES];
  UINT32                           SrcVm[QC_QHEE_ASSIGN_MAX_VMS];
  hyp_memprot_dstVM_perm_info_t    Dst[QC_QHEE_ASSIGN_MAX_VMS];
} QC_QHEE_JOURNAL_ASSIGN;

typedef struct {
  UINT64    Address;
  UINT32    OldValue;
  UINT32    NewValue;
} QC_QHEE_JOURNAL_MMIO32;

typedef struct {
  UINT64    SmmuBase;
} QC_QHEE_JOURNAL_TLB_SYNC;

typedef struct {
  UINT64    Handle;
  UINT64    NewHandle;
  UINT32    ParamId;
  UINT32    Reserved;
  UINT64    Params[SCM_MAX_NUM_PARAMETERS];
} QC_QHEE_JOURNAL_SHM_BRIDGE;

typedef struct {
  UINT32    ParamId;
  UINT32    Reserved;
  UINT64    Params[4];
  UINT64    Result0;
} QC_QHEE_JOURNAL_RAW;

typedef struct {
  UINT32    Type;
  UINT32    Flags;
  // Originating SMC ID; 0 for register writes.
  UINT32    SmcId;
  UINT32    Reserved;
  union {
    QC_QHEE_JOURNAL_ASSIGN        Assign;
    QC_QHEE_JOURNAL_MMIO32        Mmio32;
    QC_QHEE_JOURNAL_TLB_SYNC      TlbSync;
    QC_QHEE_JOURNAL_SHM_BRIDGE    ShmBridge;
    QC_QHEE_JOURNAL_RAW           Raw;
  } u;
} QC_QHEE_JOURNAL_ENTRY;

typedef enum {
  QcQheeJournalActive = 0,  // UEFI owns EL2 and records
  QcQheeJournalUndone,      // undo pass done, ready for the hand-back
  QcQheeJournalReplayed     // QHEE owns EL2 again and the replay pass ran
} QC_QHEE_JOURNAL_STATE;

// Scratch for building SMC argument buffers during undo and replay, so neither
// needs an allocator.
typedef struct {
  hyp_memprot_ipa_info_t           Ranges[QC_QHEE_ASSIGN_MAX_RANGES];
  UINT32                           SrcVm[QC_QHEE_ASSIGN_MAX_VMS];
  hyp_memprot_dstVM_perm_info_t    Dst[QC_QHEE_ASSIGN_MAX_VMS];
} QC_QHEE_JOURNAL_SCRATCH;

typedef struct {
  UINT32                     Signature;
  UINT32                     Version;
  UINT32                     Capacity;
  UINT32                     Count;
  // Set when an entry could not be recorded: the journal is then incomplete
  // and restore is refused.
  UINT32                     Overflow;
  UINT32                     IrreversibleCount;
  UINT32                     State;
  UINT32                     Reserved;
  QC_QHEE_JOURNAL_SCRATCH    Scratch;
  QC_QHEE_JOURNAL_ENTRY      Entries[];
} QC_QHEE_JOURNAL;

#endif
