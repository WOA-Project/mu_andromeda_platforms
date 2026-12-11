/** @file
  SM8150 QHEE EL2 hand-back: resolve the resident resume inputs and build the
  winload transfer-point bridge.

  On the Surface Duo 1, UEFI owns EL2 in place of QHEE (sde3). When no
  hypervisor will launch, Windows' winload demotes to EL1, and QHEE must be
  handed EL2 back at the transfer-to-kernel point. QcQheeRestoreDxe publishes
  the resident resume info (hook / context) under gQcQheeResumeInfoGuid; this
  library resolves it, confirms it is sound, locates winload's decision byte
  and emits the bridge KernelErrataPatcherLib injects.

  Copyright (c) 2022-2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/

#include <Uefi.h>
#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PcdLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#include <Library/QcQheeHandBackLib.h>
#include <Library/QcQheeRestoreLib.h>

#include "QcQheeHandBackInternal.h"

/**
  Confirm an address lives in memory that survives ExitBootServices
  (EfiRuntimeServicesCode/Data).

  This runs while boot services are still up and the memory map is available.
  It does not - and cannot from here - prove that winload keeps the page mapped
  at its transfer point; it catches the distinct, guaranteed-fatal case where
  the "resident" resume code is not actually resident (e.g. the driver was not
  built as a runtime driver, or the library landed in a boot-services image),
  in which case the bridge's first access would fault after boot services are
  gone.

  @param[in] Addr  Address to classify.

  @retval TRUE   Addr is inside a runtime-services memory region.
  @retval FALSE  It is not, or the memory map could not be read.
**/
STATIC
BOOLEAN
AddressIsResident (
  IN EFI_PHYSICAL_ADDRESS  Addr
  )
{
  EFI_STATUS             Status;
  UINTN                  MapSize  = 0;
  UINTN                  MapKey;
  UINTN                  DescSize = 0;
  UINT32                 DescVer;
  EFI_MEMORY_DESCRIPTOR  *Map     = NULL;
  BOOLEAN                Resident = FALSE;

  Status = gBS->GetMemoryMap (&MapSize, NULL, &MapKey, &DescSize, &DescVer);
  if ((Status != EFI_BUFFER_TOO_SMALL) || (DescSize < sizeof (EFI_MEMORY_DESCRIPTOR))) {
    return FALSE;
  }

  // Allow for the map growing due to this allocation.
  MapSize += 4 * DescSize;
  Map      = AllocatePool (MapSize);
  if (Map == NULL) {
    return FALSE;
  }

  Status = gBS->GetMemoryMap (&MapSize, Map, &MapKey, &DescSize, &DescVer);
  if (!EFI_ERROR (Status)) {
    for (UINT8 *P = (UINT8 *)Map; P < (UINT8 *)Map + MapSize; P += DescSize) {
      EFI_MEMORY_DESCRIPTOR  *D     = (EFI_MEMORY_DESCRIPTOR *)P;
      EFI_PHYSICAL_ADDRESS   Start  = D->PhysicalStart;
      EFI_PHYSICAL_ADDRESS   LimitEnd =
        Start + (EFI_PHYSICAL_ADDRESS)D->NumberOfPages * EFI_PAGE_SIZE;

      if ((Addr >= Start) && (Addr < LimitEnd)) {
        Resident = (D->Type == EfiRuntimeServicesCode ||
                    D->Type == EfiRuntimeServicesData);
        break;
      }
    }
  }

  FreePool (Map);
  return Resident;
}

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
  QC_QHEE_RESUME_INFO   *Resume = NULL;
  QC_QHEE_HB_IMAGE      Image;
  EFI_PHYSICAL_ADDRESS  Flag = 0;

  if (Plan == NULL) {
    return;
  }

  Plan->Active       = FALSE;
  Plan->BridgeWords  = 0;
  Plan->Ctx          = 0;
  Plan->TransferHook = 0;
  Plan->Flag         = 0;

  // Opt-in: the hand-back bridge calls resident firmware from winload's
  // transfer point. Off by default until validated on device.
  if (!FixedPcdGetBool (PcdEnableQheeHandBack)) {
    return;
  }

  // QHEE live (UEFI not at EL2) means no hand-back is needed.
  if (ArmReadCurrentEL () != AARCH64_EL2) {
    return;
  }

  if (EFI_ERROR (EfiGetSystemConfigurationTable (&gQcQheeResumeInfoGuid,
                                                 (VOID **)&Resume)) ||
      (Resume == NULL) || (Resume->TransferHook == 0) || (Resume->Ctx == 0))
  {
    DEBUG ((DEBUG_WARN,
            "QcQheeHandBack: resume info unavailable; errata-only patch\n"));
    return;
  }

  // The hook and context must be in runtime memory, or the bridge would fault
  // after boot services are gone. Also require the hook to begin with a
  // non-zero (plausible) instruction word while it is still mapped here.
  if (!AddressIsResident (Resume->TransferHook) ||
      !AddressIsResident (Resume->Ctx))
  {
    DEBUG ((DEBUG_ERROR,
            "QcQheeHandBack: resume hook/ctx not in runtime memory "
            "(hook %p ctx %p); refusing to arm\n",
            (VOID *)(UINTN)Resume->TransferHook, (VOID *)(UINTN)Resume->Ctx));
    return;
  }

  if (*(volatile UINT32 *)(UINTN)Resume->TransferHook == 0) {
    DEBUG ((DEBUG_ERROR,
            "QcQheeHandBack: resume hook at %p reads as zero; refusing to arm\n",
            (VOID *)(UINTN)Resume->TransferHook));
    return;
  }

  Image.Base       = ImageBase;
  Image.Size       = ImageSize;
  Image.HeaderSize = ImageHeaderSize;
  Image.CodeBase   = ImageCodeBase;
  Image.CodeSize   = ImageCodeSize;

  if (EFI_ERROR (OslFindHypervisorLaunchFlag (&Image, &Flag))) {
    DEBUG ((DEBUG_WARN,
            "QcQheeHandBack: decision byte unresolved; errata-only patch\n"));
    return;
  }

  Plan->Active       = TRUE;
  Plan->BridgeWords  = QHEE_BRIDGE_WORDS;
  Plan->Ctx          = Resume->Ctx;
  Plan->TransferHook = Resume->TransferHook;
  Plan->Flag         = Flag;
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
  if ((Plan == NULL) || !Plan->Active) {
    return 0;
  }

  return OslBuildQheeBridge (Out, MaxWords, Plan->Ctx, Plan->TransferHook,
                             (UINT64)TransferTarget, (UINT64)Plan->Flag,
                             (UINT64)BridgeBase);
}
