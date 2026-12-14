/** @file
  Surface Duo UEFI setup at PrePi lifecycle boundaries.
  SPDX-License-Identifier: MIT
**/
#include <PiPei.h>
#include <Library/ArmPlatformLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/PrePiPlatformHooksLib.h>

VOID
EFIAPI
PrePiExecutePriorToDxeCoreHandoff (
  VOID
  )
{
  RETURN_STATUS Status;

  // Initialize the platform specific controllers
  Status = ArmPlatformInitialize (0);
  if (RETURN_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "PrePi platform initialization failed: %r\n", Status));
    CpuDeadLoop ();
  }
}
