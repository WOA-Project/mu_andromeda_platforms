/** @file
  Framebuffer access for the boot menu (PcdBootShimFrameBuffer*).
  SPDX-License-Identifier: MIT
**/
#include <PiPei.h>
#include <Library/BaseLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/PcdLib.h>
#include "MenuDisplay.h"

EFI_STATUS
EFIAPI
ShimMenuDisplayGetSurface (
  OUT SHIM_MENU_SURFACE  *Surface
  )
{
  UINTN  Width;
  UINTN  Height;

  if (Surface == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  Width = FixedPcdGet32 (PcdBootShimFrameBufferWidth);
  Height = FixedPcdGet32 (PcdBootShimFrameBufferHeight);
  if ((Width < 480) || (Height < 300) ||
      (FixedPcdGet32 (PcdBootShimFrameBufferPixelBpp) != 32) ||
      (Width > MAX_UINTN / Height / sizeof (UINT32)) ||
      (FixedPcdGet64 (PcdBootShimFrameBufferSize) < Width * Height * sizeof (UINT32))) {
    return EFI_UNSUPPORTED;
  }

  Surface->Pixels = (UINT32 *)(UINTN)FixedPcdGet64 (PcdBootShimFrameBufferBase);
  Surface->Width = Width;
  Surface->Height = Height;
  Surface->Stride = Width;
  return EFI_SUCCESS;
}

VOID
EFIAPI
ShimMenuDisplayFlush (
  IN CONST SHIM_MENU_SURFACE  *Surface
  )
{
  WriteBackDataCacheRange (Surface->Pixels, Surface->Stride * Surface->Height * sizeof (UINT32));
  MemoryFence ();
}

CONST CHAR8 *
EFIAPI
ShimMenuDisplayGetHeading (
  VOID
  )
{
  return "Surface Duo";
}
