/** @file

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#ifndef QC_SCM_SIP_LIB_H_
#define QC_SCM_SIP_LIB_H_

#include <Uefi.h>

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

// Same contract as QCOM_SCM_PROTOCOL.ScmSipSysCall, issued as a plain SMC. From
// EL2 it reaches TZ directly; from EL1 the resident hypervisor traps it, which
// QcQheeReplayAfterRestore relies on.
EFI_STATUS
QcScmSipSysCallEL2 (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64  Results[SCM_MAX_NUM_RESULTS]
  );

// QcScmSipSysCallEL2 with the fast-call bit (31) clear: a standard (yielding)
// SMC64 call, as hyp_make_smc issues when its fast-call argument is 0.
EFI_STATUS
QcScmSipSysCallEL2Std (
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
