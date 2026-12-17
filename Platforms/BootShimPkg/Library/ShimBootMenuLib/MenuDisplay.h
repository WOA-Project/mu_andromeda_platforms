/** @file
  Framebuffer access for the boot menu.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_MENU_DISPLAY_H_
#define SHIM_MENU_DISPLAY_H_

#include <Uefi.h>

typedef struct {
  UINT32  *Pixels;
  UINTN   Width;
  UINTN   Height;
  UINTN   Stride;
} SHIM_MENU_SURFACE;

// Pixels are linear XRGB8888. Stride is measured in pixels.
EFI_STATUS EFIAPI ShimMenuDisplayGetSurface (OUT SHIM_MENU_SURFACE *Surface);
// Returns a non-NULL ASCII heading for this platform.
CONST CHAR8 *EFIAPI ShimMenuDisplayGetHeading (VOID);
VOID EFIAPI ShimMenuDisplayFlush (IN CONST SHIM_MENU_SURFACE *Surface);

#endif
