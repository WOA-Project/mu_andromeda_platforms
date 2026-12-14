/** @file
  SM8350 inherited single-framebuffer display: the boot loader leaves the
  panel scanning out PcdBootShimFrameBufferBase, nothing to start or stop.
  SPDX-License-Identifier: MIT
**/
#include <PiPei.h>
#include <Library/BaseLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/PcdLib.h>
#include <Library/ShimDisplayLib.h>

STATIC UINT32   *mFramebuffer;
STATIC UINTN    mWidth;
STATIC UINTN    mHeight;
STATIC UINTN    mFramebufferSize;

EFI_STATUS
ShimDisplayStart (
  VOID
  )
{
  UINT64  Address;
  UINT64  Length;
  UINTN   Width;
  UINTN   Height;

  if (mFramebuffer != NULL) {
    return EFI_ALREADY_STARTED;
  }

  Address = FixedPcdGet64 (PcdBootShimFrameBufferBase);
  Length  = FixedPcdGet64 (PcdBootShimFrameBufferSize);

  Width = FixedPcdGet32 (PcdBootShimFrameBufferWidth);
  Height = FixedPcdGet32 (PcdBootShimFrameBufferHeight);
  if ((Address == 0) || (Address > MAX_UINTN) ||
      ((Address & (sizeof (UINT32) - 1)) != 0) ||
      (Width == 0) || (Height == 0) ||
      (FixedPcdGet32 (PcdBootShimFrameBufferPixelBpp) != 32) ||
      (Width > MAX_UINTN / Height / sizeof (UINT32)) ||
      (Length < Width * Height * sizeof (UINT32)) ||
      (Address > MAX_UINTN - Width * Height * sizeof (UINT32))) {
    return EFI_UNSUPPORTED;
  }

  mFramebuffer = (UINT32 *)(UINTN)Address;
  mWidth = Width;
  mHeight = Height;
  mFramebufferSize = Width * Height * sizeof (UINT32);
  return EFI_SUCCESS;
}

EFI_STATUS
ShimDisplayTestImage (
  VOID
  )
{
  STATIC CONST UINT32 Colors[] = {
    0x00FFFFFF, 0x00FFFF00, 0x0000FFFF, 0x0000FF00,
    0x00FF00FF, 0x00FF0000, 0x000000FF, 0x00000000
  };
  UINTN X;
  UINTN Y;

  if (mFramebuffer == NULL) {
    return EFI_NOT_STARTED;
  }

  for (Y = 0; Y < mHeight; Y++) {
    for (X = 0; X < mWidth; X++) {
      mFramebuffer[Y * mWidth + X] = Colors[(X * ARRAY_SIZE (Colors)) / mWidth];
    }
  }

  WriteBackDataCacheRange (mFramebuffer, mFramebufferSize);
  MemoryFence ();
  return EFI_SUCCESS;
}

EFI_STATUS
ShimDisplayStop (
  VOID
  )
{
  if (mFramebuffer == NULL) {
    return EFI_NOT_STARTED;
  }

  mFramebuffer = NULL;
  return EFI_SUCCESS;
}
