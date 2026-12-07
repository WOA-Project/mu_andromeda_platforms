/** @file

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#ifndef QC_SCM_SIP_LIB_H_
#define QC_SCM_SIP_LIB_H_

#include <Uefi.h>

#include <Library/ArmSmcLib.h>
#include <Protocol/EFIScm.h>
#include <Protocol/scm_sip_interface.h>

// Issues a SIP call through the EL1 SCM protocol, or the EL2 transport when running at EL2.
EFI_STATUS
EFIAPI
QcScmSipCall (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  *Parameters,
  OUT UINT64  *Results
  );

// Assigns [Base, Base + Size) from HLOS to HLOS with the given VM permissions.
// Passing VM_PERM_RWX restores full HLOS access to a previously assigned range.
EFI_STATUS
EFIAPI
QcHypAssignRegionToHlos (
  IN UINT64  Base,
  IN UINT64  Size,
  IN UINT32  Perm
  );

// Same contract as QCOM_SCM_PROTOCOL.ScmSipSysCall, issued directly from EL2.
EFI_STATUS
QcScmSipSysCallEL2 (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64  Results[SCM_MAX_NUM_RESULTS]
  );

VOID
QcCleanInvalidateRangeEL2 (
  IN VOID   *Start,
  IN UINTN  Size
  );

#endif
