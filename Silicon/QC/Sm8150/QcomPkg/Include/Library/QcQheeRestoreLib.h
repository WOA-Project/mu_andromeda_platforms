/** @file
  Recording, undo and replay of the state UEFI changes behind QHEE's back while
  it owns EL2, so EL2 can be handed back to the resident QHEE.

  Recording only happens at EL2; at EL1 QHEE is live and sees every call.

  Hand-back sequence:
    1. QcQheePrepareRestore (at EL2): undoes the journal in reverse order,
       directly against TZ and the hardware.
    2. The caller restores QHEE's EL2 context and drops to EL1.
    3. QcQheeReplayAfterRestore (at EL1): reissues the replayable entries
       through QHEE, so its stage-2 tables and memory lists pick them up.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_QHEE_RESTORE_LIB_H_
#define QC_QHEE_RESTORE_LIB_H_

#include <Uefi.h>
#include <Guid/QcQheeJournal.h>

//
// Resident resume ABI, used by the Windows OS-loader transfer hook.
//
// When winload is about to transfer to the kernel without the Microsoft
// hypervisor (hypervisorlaunchtype=Off, or the load/launch failed), EL2 would
// otherwise be abandoned. To hand EL2 back to the resident QHEE instead, a
// small bridge is injected into winload's transfer routine. Because that runs
// after ExitBootServices, the code it calls must be resident: the pieces below
// live in a DXE_RUNTIME_DRIVER image (QcQheeRestoreDxe), so they survive EBS.
//
// Flow (boot CPU only):
//   1. The injected bridge, still at EL2, saves winload's full register state
//      (x0..x30, SP), the transfer-routine entry it must re-enter, and the
//      resolved decision-byte address into gQcQheeResumeCtx, then calls
//      QcQheeTransferHook.
//   2. QcQheeTransferHook reads the decision byte. If the hypervisor will
//      launch it returns non-zero and the bridge restores the registers and
//      falls through to winload's transfer routine at EL2 (unchanged boot).
//      Otherwise it hands EL2 back to QHEE (QcQheeResumeQheeAtEl2) with the
//      resume shim as the EL1 continuation and never returns.
//   3. QHEE re-establishes EL2 and ERETs to QcQheeResumeShim at EL1, which
//      replays the journal through live QHEE, restores winload's registers and
//      re-enters winload's transfer routine - now at EL1, which is exactly the
//      state winload's own EL1 drop would have produced.
//
#define QC_QHEE_RESUME_CTX_X_COUNT  31   // x0..x30

#pragma pack (1)
typedef struct {
  UINT64    X[QC_QHEE_RESUME_CTX_X_COUNT]; // +0x00  winload x0..x30
  UINT64    Sp;                            // +0xF8  winload SP at the bridge
  UINT64    Target;                        // +0x100 transfer routine to re-enter
  UINT64    Flag;                          // +0x108 decision-byte address
} QC_QHEE_RESUME_CTX;
#pragma pack ()

// Byte offsets the injected bridge uses to fill QC_QHEE_RESUME_CTX. Kept in
// sync with the struct above by the static asserts in the resume source.
#define QC_QHEE_RESUME_CTX_SP_OFFSET      (QC_QHEE_RESUME_CTX_X_COUNT * 8)
#define QC_QHEE_RESUME_CTX_TARGET_OFFSET  (QC_QHEE_RESUME_CTX_SP_OFFSET + 8)
#define QC_QHEE_RESUME_CTX_FLAG_OFFSET    (QC_QHEE_RESUME_CTX_TARGET_OFFSET + 8)

// Config table published by the resident driver so a (non-resident) patcher can
// bake the resident addresses into the injected bridge.
typedef struct {
  UINT64    TransferHook; // address of QcQheeTransferHook
  UINT64    Ctx;          // address of the resident gQcQheeResumeCtx
} QC_QHEE_RESUME_INFO;

// {d6b6c9a1-4f27-4c3e-9a8d-2f1e0b7c6d54}
#define QC_QHEE_RESUME_INFO_GUID \
  { 0xd6b6c9a1, 0x4f27, 0x4c3e, { 0x9a, 0x8d, 0x2f, 0x1e, 0x0b, 0x7c, 0x6d, 0x54 } }

extern EFI_GUID  gQcQheeResumeInfoGuid;

// The resident resume context the injected bridge fills in. Resident.
extern QC_QHEE_RESUME_CTX  gQcQheeResumeCtx;

// Called at EL2 by the injected bridge, after gQcQheeResumeCtx is filled.
// Returns non-zero when the hypervisor will launch (the bridge then restores
// registers and continues winload's EL2 boot). Does not return otherwise: it
// hands EL2 back to QHEE and lets it drop to EL1 at the resume shim.
UINTN
EFIAPI
QcQheeTransferHook (
  VOID
  );

// EL1 continuation QHEE ERETs to after the hand-back. Replays the journal,
// restores winload's registers from gQcQheeResumeCtx and re-enters winload's
// transfer routine at EL1. Implemented in assembly; never returns to its
// caller. Declared so QcQheeTransferHook can pass its address to QHEE.
VOID
EFIAPI
QcQheeResumeShim (
  VOID
  );

// SMC IDs in QHEE's hyp_syscall_entry_* table that the journal treats
// specially. IDs are compared without the SMC64 and fast-call bits.
#define QC_QHEE_SMC_ID_MASK              0x3FFFFFFFU
#define QC_QHEE_SMC_IS_SVC_AVAIL         0x02000601U
#define QC_QHEE_SMC_PIL_IS_SUPPORTED     0x02000207U
#define QC_QHEE_SMC_PIL_IS_MANDATED      0x02000208U
#define QC_QHEE_SMC_PRNG_GETDATA         0x02000A02U
#define QC_QHEE_SMC_HYP_ASSIGN           0x02000C16U
#define QC_QHEE_SMC_SHM_BRIDGE_ENABLE    0x02000C1CU
#define QC_QHEE_SMC_SHM_BRIDGE_DELETE    0x02000C1DU
#define QC_QHEE_SMC_SHM_BRIDGE_CREATE    0x02000C1EU

// TZ_SHM_BRIDGE_DELETE takes the handle as a single value argument.
#define QC_QHEE_SHM_BRIDGE_DELETE_PARAM_ID  TZ_SYSCALL_CREATE_PARAM_ID_1 (TZ_SYSCALL_PARAM_TYPE_VAL)

// Returns the journal, creating and publishing it when Create is TRUE and none
// exists yet. NULL when it does not exist, or when called above TPL_NOTIFY
// before it exists.
QC_QHEE_JOURNAL *
EFIAPI
QcQheeJournalGet (
  IN BOOLEAN  Create
  );

// TRUE when SmcId is one QHEE intercepts (hyp_syscall_entry_* in hyp.elf).
BOOLEAN
EFIAPI
QcQheeIsInterceptedSmc (
  IN UINT32  SmcId
  );

// Records an SCM SIP call that was issued at EL2, bypassing QHEE. Call it after
// the call returns, with its status. Calls QHEE does not intercept, queries
// and failed calls are ignored. Parameters and Results use the
// QCOM_SCM_PROTOCOL.ScmSipSysCall layout.
VOID
EFIAPI
QcQheeJournalScmCall (
  IN UINT32      SmcId,
  IN UINT32      ParamId,
  IN UINT64      *Parameters,
  IN UINT64      *Results,
  IN EFI_STATUS  Status
  );

// Marks a QHEE-intercepted action as impossible to undo.
VOID
EFIAPI
QcQheeJournalIrreversible (
  IN UINT32  SmcId,
  IN UINT32  ParamId,
  IN UINT64  *Parameters OPTIONAL,
  IN UINT64  Result0
  );

// Writes Value to a 32-bit register, recording the old value at EL2.
// Flags: QC_QHEE_JF_GPU_SMMU_CLOCK when the register needs the GPU SMMU clock.
VOID
EFIAPI
QcQheeJournalMmioWrite32 (
  IN UINTN   Address,
  IN UINT32  Value,
  IN UINT32  Flags
  );

// Records an SMMU TLB invalidate and sync for the undo pass. Record it before
// the register writes it should follow on undo.
VOID
EFIAPI
QcQheeJournalSmmuTlbSync (
  IN UINTN  SmmuBase
  );

// hyp_enable_shm_bridge's guard: TRUE once TZ_SHM_BRIDGE_ENABLE has succeeded,
// as recorded in the resident QHEE's bSHMBridgeHypEnabled (or locally when the
// QHEE build is not recognised).
BOOLEAN
EFIAPI
QcQheeShmBridgeEnabled (
  VOID
  );

// Translates a bridge handle created at EL2 into the one QHEE issued on replay.
// Returns Handle unchanged when it is not remapped.
UINT64
EFIAPI
QcQheeRemapShmBridgeHandle (
  IN UINT64  Handle
  );

// gpucc_gpu_smmu_clk enable / disable, in the order of hyp's Clock_EnableClock.
// Uses TimerLib only. Enable returns FALSE on timeout.
BOOLEAN
EFIAPI
QcQheeGpuSmmuClockEnable (
  VOID
  );

VOID
EFIAPI
QcQheeGpuSmmuClockDisable (
  VOID
  );

// Undoes the journal at EL2. Fails with EFI_ACCESS_DENIED when the journal is
// incomplete, or holds irreversible entries and Force is FALSE. Returns the
// first undo error, after attempting every entry.
EFI_STATUS
EFIAPI
QcQheePrepareRestore (
  IN BOOLEAN  Force
  );

// Replays the journal at EL1 once QHEE owns EL2 again.
EFI_STATUS
EFIAPI
QcQheeReplayAfterRestore (
  VOID
  );

// Logs every journal entry.
VOID
EFIAPI
QcQheeJournalDump (
  VOID
  );

// Writes QHEE's EL2 system registers back from the gEl2SavedContextHobGuid HOB
// (captured at the EL1 -> EL2 handoff). SCTLR_EL2 is written last, which
// re-activates QHEE's EL2 MMU with its restored TTBR0_EL2/TCR_EL2: after it
// lands, translation follows QHEE's tables, so this must be the final step of
// a hand-back, with the running code identity mapped or the MMU already off.
// Runs at EL2 only.
EFI_STATUS
EFIAPI
QcQheeRestoreEl2Context (
  VOID
  );

// Hands EL2 back to the resident QHEE and lets it drop to EL1 at the given
// non-secure continuation. Does NOT return on success.
//
// This is the "full QHEE resume" path: it undoes the journal, programs QHEE's
// per-CPU HLOS boot-address and execution-mode tables so hyp_warmboot's ERET
// lands at NsContinuation, then turns the EL2 MMU off and branches to QHEE's
// reset entry. QHEE re-establishes its own EL2 (reloading its saved TTBR0_EL2 /
// TCR_EL2 and re-enabling its MMU) and ERETs to NsContinuation at EL1, so from
// then on QHEE is the live EL2 hypervisor again.
//
// Must be the last EL2 action on the boot CPU: it runs with interrupts masked,
// the MMU is turned off (so the caller's code page must be identity mapped at
// EL2, as the firmware image is), and control never comes back. The journal
// replay cannot run here (QHEE ERETs straight to NsContinuation); NsContinuation
// is expected to be a shim that runs QcQheeReplayAfterRestore at EL1 and then
// jumps to the real kernel-transfer continuation, or the replay must be issued
// from NsContinuation's code.
//
// @param Cpu            Boot CPU index (VMPIDR-derived; usually 0).
// @param NsContinuation EL1 address QHEE should ERET to.
// @param Aarch64        TRUE for an AArch64 EL1 continuation.
//
// @retval EFI_UNSUPPORTED  Not at EL2, or the resident QHEE is not the known build.
// @retval (does not return on success)
EFI_STATUS
EFIAPI
QcQheeResumeQheeAtEl2 (
  IN UINT32   Cpu,
  IN UINT64   NsContinuation,
  IN BOOLEAN  Aarch64
  );

#endif
