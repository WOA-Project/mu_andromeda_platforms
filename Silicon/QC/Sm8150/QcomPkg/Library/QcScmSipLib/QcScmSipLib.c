/** @file

  Generic SCM SIP dispatch and hypervisor memory-protect assign. Shared by the
  RFS and Secure Launch libraries.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include <Uefi.h>

#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/QcScmSipLib.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS
EFIAPI
QcHypAssignRegionToHlos (
  IN UINT64  Base,
  IN UINT64  Size,
  IN UINT32  Perm
  )
{
  BOOLEAN                         InEL2 = (ArmReadCurrentEL () == AARCH64_EL2);
  EFI_STATUS                      Status;
  QCOM_SCM_PROTOCOL               *pQcomScmProtocol = NULL;
  hyp_memprot_ipa_info_t          ipaInfo;
  hyp_memprot_dstVM_perm_info_t   dstVM;
  UINT32                          sourceVM = AC_VM_HLOS;
  UINT64                          results[SCM_MAX_NUM_RESULTS]     = {0};
  UINT64                          parameterArray[SCM_MAX_NUM_PARAMETERS] = {0};
  hyp_memprot_assign_t            *assign = (hyp_memprot_assign_t *)parameterArray;
  UINT32                          dataSize;
  VOID                            *data;

  if (!InEL2) {
    Status = gBS->LocateProtocol (&gQcomScmProtocolGuid, NULL, (VOID **)&pQcomScmProtocol);
    if (EFI_ERROR (Status)) {
      return Status;
    }
  }

  // hyp.elf accepts only read-only (4) or read-write (6) for the masked permission bits.
  if (((Perm & 6) != VM_PERM_R) && ((Perm & 6) != (VM_PERM_R | VM_PERM_W))) {
    return EFI_INVALID_PARAMETER;
  }

  ipaInfo.IPAaddr = Base;
  ipaInfo.IPAsize = Size;

  dstVM.dstVM     = AC_VM_HLOS;
  dstVM.dstVMperm = Perm;
  dstVM.ctx       = (UINT64)NULL;
  dstVM.ctxsize   = 0;
  dstVM.reserved  = 0;

  dataSize = sizeof (hyp_memprot_ipa_info_t) + sizeof (sourceVM) + 4 + sizeof (dstVM);
  data     = AllocateZeroPool (dataSize);
  if (data == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  CopyMem (data, &ipaInfo, sizeof (hyp_memprot_ipa_info_t));
  assign->IPAinfolist     = (UINT64)(UINTN)data;
  assign->IPAinfolistsize = sizeof (hyp_memprot_ipa_info_t);

  assign->sourceVMlist = (UINT64)(UINTN)data + sizeof (hyp_memprot_ipa_info_t);
  CopyMem ((VOID *)(UINTN)assign->sourceVMlist, &sourceVM, sizeof (sourceVM));
  assign->srcVMlistsize = sizeof (sourceVM);

  assign->destVMlist = (UINT64)(UINTN)data + sizeof (hyp_memprot_ipa_info_t) + sizeof (sourceVM) + 4;
  CopyMem ((VOID *)(UINTN)assign->destVMlist, &dstVM, sizeof (dstVM));
  assign->destVMlistsize = sizeof (dstVM);
  assign->spare          = 0;

  if (InEL2) {
    QcCleanInvalidateRangeEL2 (data, dataSize);
    Status = QcScmSipSysCallEL2 (
               HYP_MEM_PROTECT_ASSIGN,
               HYP_MEM_PROTECT_ASSIGN_PARAM_ID,
               parameterArray,
               results
               );
  } else {
    Status = pQcomScmProtocol->ScmSipSysCall (
               pQcomScmProtocol,
               HYP_MEM_PROTECT_ASSIGN,
               HYP_MEM_PROTECT_ASSIGN_PARAM_ID,
               parameterArray,
               results
               );
  }

  FreePool (data);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcScmSipLib: HYP_MEM_PROTECT_ASSIGN failed: %r\n", Status));
  }

  return Status;
}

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
