/** @file

  Secure Launch setup replicated from QHEE, performed in-process on the
  ReadyToBoot event, after BDS has patched ACPI. No SMC is issued for the Secure Launch command
  itself: QHEE is not present on this platform, and EL3/TZ do not handle it.

  The RESERVE_MEM argument block has no source yet, so the reserve step is
  skipped until its entries are derived from the loader. The image jump that
  Secure Launch performs at the end is not part of this library. The whole
  setup is gated to EL2.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>
#include <Base.h>
#include <Guid/EventGroup.h>
#include <Library/ArmLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

STATIC EFI_EVENT  mReadyToBootEvent;

// Runs at ReadyToBoot, after the platform has patched ACPI in BDS and before
// ExitBootServices, so allocations and protocol lookups are still allowed.
// The RESERVE step is currently skipped (no entry source), and the ACPI and RD steps still run.
STATIC
VOID
EFIAPI
SecureLaunchReadyToBoot (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  EFI_STATUS  Status;

  gBS->CloseEvent (Event);

  QcSlReadDeviceInputs ();
  QcSlRegisterDiagnostics ();

  // The RESERVE_MEM entries have no source yet. They are not taken from the
  // memory map, so this step is skipped until they are derived from the loader.
  DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RESERVE_MEM entries have no source, skipping reserve\n"));

  QcSlProgramGpuPrr ();
  QcSlPatchCsrtRdBlob ();

  Status = QcSlPublishXsdt ();
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: XSDT republish failed: %r\n", Status));
  }
}

EFI_STATUS
EFIAPI
QcSecureLaunchLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  if (ArmReadCurrentEL () != AARCH64_EL2) {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: not running at EL2, skipping\n"));
    return EFI_SUCCESS;
  }

  return gBS->CreateEventEx (
                EVT_NOTIFY_SIGNAL,
                TPL_CALLBACK,
                SecureLaunchReadyToBoot,
                NULL,
                &gEfiEventReadyToBootGuid,
                &mReadyToBootEvent
                );
}
