/** @file
  Journals third-party SCM calls issued while UEFI owns EL2.

  At EL1, QHEE traps every SMC and handles the IDs in its hyp_syscall_entry_*
  table itself. With UEFI at EL2, ScmDxe's SMCs go straight to TZ, so QHEE never
  sees them. This driver runs from the DXE APRIORI list before ShmBridgeDxe and
  ScmDxe. It creates the QHEE restore journal and, once ScmDxe installs
  QCOM_SCM_PROTOCOL, wraps ScmSipSysCall so every QHEE-intercepted call is
  recorded. It also applies the QHEE handler behaviour that changes the result
  the caller sees:

    hyp_enable_shm_bridge  returns success without an SMC once
                           bSHMBridgeHypEnabled is set.
    hyp_delete_shm_bridge  after a hand-back, handles of bridges re-created
                           through QHEE are translated to the new ones.

  Not covered: SMCs that ScmDxe issues internally before installing the
  protocol, the legacy ScmSysCall / ScmSendCommand paths, and drivers issuing
  SMC instructions themselves.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#include <Protocol/EFIScm.h>
#include <Library/QcQheeRestoreLib.h>

STATIC QCOM_SCM_PROTOCOL      *mScm;
STATIC QCOM_SCM_SIP_SYS_CALL  mOriginalScmSipSysCall;
STATIC VOID                   *mScmRegistration;

// Resident (this is a DXE_RUNTIME_DRIVER, so its globals survive
// ExitBootServices). Published as a config table so the winload patcher in
// BdsDxe - which is reclaimed at EBS - can bake these resident addresses into
// the bridge it injects.
STATIC QC_QHEE_RESUME_INFO  mResumeInfo;

STATIC
EFI_STATUS
EFIAPI
JournaledScmSipSysCall (
  IN QCOM_SCM_PROTOCOL  *This,
  IN UINT32             SmcId,
  IN UINT32             ParamId,
  IN UINT64             Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64            Results[SCM_MAX_NUM_RESULTS]
  )
{
  EFI_STATUS  Status;
  UINT32      Id;
  BOOLEAN     AtEl2;

  Id    = SmcId & QC_QHEE_SMC_ID_MASK;
  AtEl2 = (BOOLEAN)(ArmReadCurrentEL () == AARCH64_EL2);

  if (AtEl2 && (Id == QC_QHEE_SMC_SHM_BRIDGE_ENABLE) && QcQheeShmBridgeEnabled ()) {
    if (Results != NULL) {
      ZeroMem (Results, SCM_MAX_NUM_RESULTS * sizeof (UINT64));
    }

    return EFI_SUCCESS;
  }

  if (!AtEl2 && (Id == QC_QHEE_SMC_SHM_BRIDGE_DELETE) && (Parameters != NULL)) {
    Parameters[0] = QcQheeRemapShmBridgeHandle (Parameters[0]);
  }

  Status = mOriginalScmSipSysCall (This, SmcId, ParamId, Parameters, Results);

  if (AtEl2 && (Parameters != NULL) && (Results != NULL)) {
    QcQheeJournalScmCall (SmcId, ParamId, Parameters, Results, Status);
  } else if (AtEl2 && QcQheeIsInterceptedSmc (Id) && !EFI_ERROR (Status)) {
    QcQheeJournalIrreversible (Id, ParamId, NULL, 0);
  }

  return Status;
}

STATIC
VOID
EFIAPI
ScmProtocolInstalled (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  EFI_STATUS         Status;
  QCOM_SCM_PROTOCOL  *Scm;

  Status = gBS->LocateProtocol (&gQcomScmProtocolGuid, mScmRegistration, (VOID **)&Scm);
  if (EFI_ERROR (Status) || (Scm == mScm)) {
    return;
  }

  if (mScm != NULL) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreDxe: second QCOM_SCM_PROTOCOL instance %p not wrapped\n", Scm));
    return;
  }

  mScm                   = Scm;
  mOriginalScmSipSysCall = Scm->ScmSipSysCall;
  Scm->ScmSipSysCall     = JournaledScmSipSysCall;

  DEBUG ((DEBUG_INFO, "QcQheeRestoreDxe: QCOM_SCM_PROTOCOL.ScmSipSysCall journaled\n"));
}

EFI_STATUS
EFIAPI
QcQheeRestoreDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_EVENT   Event;
  EFI_STATUS  Status;

  // At EL1 QHEE is live and sees every call itself.
  if (ArmReadCurrentEL () != AARCH64_EL2) {
    return EFI_SUCCESS;
  }

  if (QcQheeJournalGet (TRUE) == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  // Publish the resident resume entry points for the winload transfer patcher.
  mResumeInfo.TransferHook = (UINT64)(UINTN)QcQheeTransferHook;
  mResumeInfo.Ctx          = (UINT64)(UINTN)&gQcQheeResumeCtx;

  Status = gBS->InstallConfigurationTable (&gQcQheeResumeInfoGuid, &mResumeInfo);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreDxe: cannot publish resume info: %r\n", Status));
  } else {
    DEBUG ((
      DEBUG_INFO,
      "QcQheeRestoreDxe: resume info hook %lx ctx %lx\n",
      mResumeInfo.TransferHook,
      mResumeInfo.Ctx
      ));
  }

  // Also signals once at creation, in case ScmDxe was dispatched first.
  Event = EfiCreateProtocolNotifyEvent (
            &gQcomScmProtocolGuid,
            TPL_CALLBACK,
            ScmProtocolInstalled,
            NULL,
            &mScmRegistration
            );
  if (Event == NULL) {
    DEBUG ((DEBUG_ERROR, "QcQheeRestoreDxe: cannot watch for QCOM_SCM_PROTOCOL\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  return EFI_SUCCESS;
}
