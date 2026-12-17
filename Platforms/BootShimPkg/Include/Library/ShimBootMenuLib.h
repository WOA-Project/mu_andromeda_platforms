/** @file
  ShimBootMenuLib: the BootShim boot menu (PcdBootShimBootMenu), drawn on
  the panel and driven with the buttons: continue to Windows (UEFI), to
  Android (the dual-boot kernel appended to FD.SHIM), or browse UFS.

  Runs in BootShim: MMU and D-cache off, no constructors, at EL2 or EL1.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_BOOT_MENU_LIB_H_
#define SHIM_BOOT_MENU_LIB_H_

#include <Uefi.h>

typedef enum {
  ShimBootTargetUefi,
  ShimBootTargetAndroid
} SHIM_BOOT_TARGET;

/**
  Show the boot menu until a target is selected. The display must be
  started (ShimDisplayStart) and UFS prepared (ShimUfsPrepareInherited).
  The framebuffer content is restored on return.

  @param[in]  AndroidAvailable  An Android kernel is appended to FD.SHIM.
  @param[out] Target            Selected target (UEFI on error).
**/
EFI_STATUS
EFIAPI
ShimBootMenuShow (
  IN  BOOLEAN           AndroidAvailable,
  OUT SHIM_BOOT_TARGET  *Target
  );

#endif
