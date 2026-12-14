/** @file
  BootShim boot menu and hardware preparation for UEFI.

  Each feature is enabled at build time by a BootShimPkg PCD, set in
  BootShim.<soc>.dsc.inc:

    PcdBootShimBootMenu          boot menu: Windows (UEFI), Android (the
                                 dual-boot kernel) or the UFS browser
    PcdBootShimDisplayTestImage  color bars for 3 s before UEFI
    PcdBootShimUfsReinit         full UFS reinitialization before UEFI

  A failure that could leave DMA running halts: neither UEFI nor the kernel
  may be started then.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/PcdLib.h>
#include <Library/PlatformReinitLib.h>
#include <Library/ShimBootMenuLib.h>
#include <Library/ShimDisplayLib.h>
#include <Library/ShimUfsLib.h>
#include <Library/TimerLib.h>

#include "BootShim.h"

/**
  Show the boot menu. Boots the dual-boot kernel if "Continue to Android" is
  chosen; returns to start UEFI otherwise.

  @param[in] ShimBase  Run-time address of FD.SHIM.
  @param[in] BootArgs  x0-x3 from the boot loader.
**/
VOID
PlatformBootMenu (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  )
{
  EFI_STATUS        Status;
  SHIM_BOOT_TARGET  Target;

  if (!FixedPcdGetBool (PcdBootShimBootMenu)) {
    return;
  }

  Status = ShimDisplayStart ();
  if (EFI_ERROR (Status)) {
    return;
  }

  Status = ShimUfsPrepareInherited ();
  if (EFI_ERROR (Status)) {
    Halt ();
  }

  Status = ShimBootMenuShow (DualBootHasKernel (ShimBase), &Target);
  if (EFI_ERROR (Status)) {
    Target = ShimBootTargetUefi;
  }

  if (EFI_ERROR (ShimUfsFinish ())) {
    Halt ();
  }

  if (EFI_ERROR (ShimDisplayStop ())) {
    Halt ();
  }

  if (Target == ShimBootTargetAndroid) {
    DualBootBootKernel (ShimBase, BootArgs);
  }
}

/**
  Show color bars for 3 s (PcdBootShimDisplayTestImage).
**/
STATIC
VOID
ShowDisplayTestImage (
  VOID
  )
{
  EFI_STATUS  Status;

  if (!FixedPcdGetBool (PcdBootShimDisplayTestImage)) {
    return;
  }

  Status = ShimDisplayStart ();
  if (EFI_ERROR (Status)) {
    return;
  }

  if (!EFI_ERROR (ShimDisplayTestImage ())) {
    MicroSecondDelay (3000000);
  }

  if (EFI_ERROR (ShimDisplayStop ())) {
    Halt ();
  }
}

/**
  Fully reinitialize UFS (PcdBootShimUfsReinit).
**/
STATIC
VOID
ReinitializeUfs (
  VOID
  )
{
  if (!FixedPcdGetBool (PcdBootShimUfsReinit)) {
    return;
  }

  if (EFI_ERROR (ShimUfsReinitialize ()) || EFI_ERROR (ShimUfsFinish ())) {
    Halt ();
  }
}

EFI_STATUS
EFIAPI
JumpToEL2 (
  VOID
  );

/**
  Prepare the hardware for UEFI. Only called once UEFI is known to start, so
  a dual-boot kernel gets the hardware as the boot loader left it.
**/
VOID
PlatformPrepareUefi (
  VOID
  )
{
  JumpToEL2();

  ShowDisplayTestImage ();
  ReinitializeUfs ();

  //
  // Put the hardware the boot loader left running (SMMU, display, watchdog,
  // GIC...) back into the state UEFI expects.
  //
  PlatformReinit ();
}
