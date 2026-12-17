/** @file
  Polling graphical menu drawn on the active framebuffer.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_MENU_H_
#define SHIM_MENU_H_

#include <Uefi.h>

/**
  Display caller-provided ASCII entries until the power button is pressed.
  The caller must have started the display and must serialize access
  to the framebuffer and platform button hardware. All buttons must be
  released before the menu accepts input. Selection is an input/output index.
**/
EFI_STATUS
EFIAPI
ShimMenuShow (
  IN CONST CHAR8        *Title,
  IN CONST CHAR8 *CONST *Entries,
  IN UINTN              EntryCount,
  IN OUT UINTN          *Selection
  );

#endif
