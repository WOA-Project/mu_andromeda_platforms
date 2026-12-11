/** @file

  Generic SCM SIP dispatch, shared by the RFS and Secure Launch libraries.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include <Uefi.h>

#include <Library/ArmLib.h>
#include <Library/DebugLib.h>
#include <Library/QcScmSipLib.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS
EFIAPI
QcScmSipCall (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  *Parameters,
  OUT UINT64  *Results
  )
{
  EFI_STATUS          Status;
  QCOM_SCM_PROTOCOL   *pQcomScmProtocol = NULL;

  if (ArmReadCurrentEL () == AARCH64_EL2) {
    return QcScmSipSysCallEL2 (SmcId, ParamId, Parameters, Results);
  }

  Status = gBS->LocateProtocol (&gQcomScmProtocolGuid, NULL, (VOID **)&pQcomScmProtocol);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  return pQcomScmProtocol->ScmSipSysCall (pQcomScmProtocol, SmcId, ParamId, Parameters, Results);
}
