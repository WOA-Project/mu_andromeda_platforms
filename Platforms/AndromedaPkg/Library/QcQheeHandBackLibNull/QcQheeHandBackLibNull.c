/** @file
  Null QcQheeHandBackLib: no QHEE EL2 hand-back.

  Linked on every platform that does not run UEFI at EL2 in place of QHEE (all
  but the SM8150 / Surface Duo 1). The plan is always inactive, so
  KernelErrataPatcherLib applies only its errata transfer patch.

  Copyright (c) 2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/

#include <Uefi.h>
#include <Library/QcQheeHandBackLib.h>

VOID
EFIAPI
QcQheeHandBackPlan (
  IN  EFI_PHYSICAL_ADDRESS   ImageBase,
  IN  UINTN                  ImageSize,
  IN  UINTN                  ImageHeaderSize,
  IN  EFI_PHYSICAL_ADDRESS   ImageCodeBase,
  IN  UINTN                  ImageCodeSize,
  OUT QC_QHEE_HANDBACK_PLAN  *Plan
  )
{
  if (Plan == NULL) {
    return;
  }

  Plan->Active       = FALSE;
  Plan->BridgeWords  = 0;
  Plan->Ctx          = 0;
  Plan->TransferHook = 0;
  Plan->Flag         = 0;
}

UINTN
EFIAPI
QcQheeHandBackBuildBridge (
  IN  CONST QC_QHEE_HANDBACK_PLAN  *Plan,
  IN  EFI_PHYSICAL_ADDRESS          TransferTarget,
  IN  EFI_PHYSICAL_ADDRESS          BridgeBase,
  OUT UINT32                       *Out,
  IN  UINTN                         MaxWords
  )
{
  return 0;
}
