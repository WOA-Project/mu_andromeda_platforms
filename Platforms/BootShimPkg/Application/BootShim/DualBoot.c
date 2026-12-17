/** @file
  BootShim dual boot.

  An arm64 Linux Image (the Android kernel) may be appended to FD.SHIM
  (cat FD.SHIM Image > kernel). When DualBootLib selects the secondary OS
  (IsSecondaryBoot; on SM8150/SM8350, the dual-boot GPIO), or "Continue to
  Android" is chosen in the boot menu, BootShim boots that kernel, in place,
  with the boot loader's x0-x3, instead of UEFI.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/DualBootLib.h>

#include "BootShim.h"

//
// arm64 Linux Image header (Documentation/arch/arm64/booting.rst).
//
#define LINUX_IMAGE_TEXT_OFFSET  0x08
#define LINUX_IMAGE_IMAGE_SIZE   0x10
#define LINUX_IMAGE_MAGIC        0x38
#define LINUX_IMAGE_MAGIC_ARM64  0x644D5241       // "ARM\x64"
#define LINUX_IMAGE_BASE_ALIGN   0x200000         // base = 2 MiB aligned + text_offset

typedef VOID (*LINUX_ENTRY_POINT)(
  IN UINT64  X0,
  IN UINT64  X1,
  IN UINT64  X2,
  IN UINT64  X3
  );

/**
  Boot the arm64 Linux Image appended to FD.SHIM, if there is one, the way the
  boot loader would have booted it: at the current EL, MMU and D-cache off,
  with the boot loader's x0-x3 (x0 = FDT; ABL already put the command line
  and the ramdisk from the boot image in it).

  A kernel must run at a 2 MiB aligned base + its text_offset. FD.SHIM is
  loaded like a kernel (2 MiB aligned + 0x80000) and its size is a multiple of
  2 MiB, so a kernel with text_offset 0x80000 runs where it was appended.
  Otherwise the kernel is moved down to the closest valid base: by less than
  2 MiB, so it stays above BootShim (FD.SHIM is at least 4 MiB).

  Returns only if no kernel is appended.

  @param[in] ShimBase  Run-time address of FD.SHIM.
  @param[in] BootArgs  x0-x3 from the boot loader.
**/
BOOLEAN
DualBootHasKernel (
  IN UINTN  ShimBase
  )
{
  return (BOOLEAN)(Read32 (ShimBase + SHIM_SIZE + LINUX_IMAGE_MAGIC) == LINUX_IMAGE_MAGIC_ARM64);
}

VOID
DualBootBootKernel (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  )
{
  UINTN   Kernel;
  UINT64  TextOffset;
  UINT64  ImageSize;
  UINTN   Base;

  if (!DualBootHasKernel (ShimBase)) {
    return;
  }

  Kernel = ShimBase + SHIM_SIZE;

  TextOffset = Read64 (Kernel + LINUX_IMAGE_TEXT_OFFSET);
  ImageSize  = Read64 (Kernel + LINUX_IMAGE_IMAGE_SIZE);
  Base       = ((Kernel - TextOffset) & ~(UINTN)(LINUX_IMAGE_BASE_ALIGN - 1)) + TextOffset;

  if (Base != Kernel) {
    //
    // Pre-3.17 kernels leave image_size at 0: their size is unknown, so they
    // can only run in place.
    //
    if (ImageSize == 0) {
      return;
    }

    //
    // Forward copy to a lower, overlapping address. ImageSize covers the
    // file (and the BSS, which the kernel clears itself).
    //
    CopyBytes (Base, Kernel, ImageSize);
  }

  CleanDataCacheRange (Base, (ImageSize != 0) ? ImageSize : LINUX_IMAGE_BASE_ALIGN);
  SyncInstructionCache ();

  ((LINUX_ENTRY_POINT)Base)(BootArgs[0], BootArgs[1], BootArgs[2], BootArgs[3]);
  Halt ();
}

/**
  Boot the appended kernel if DualBootLib selects the secondary OS and there
  is one. Called before anything is copied, installed or reinitialized.

  Returns if UEFI is to be started instead.

  @param[in] ShimBase  Run-time address of FD.SHIM.
  @param[in] BootArgs  x0-x3 from the boot loader.
**/
VOID
DualBootTryKernel (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  )
{
  if (IsSecondaryBoot ()) {
    DualBootBootKernel (ShimBase, BootArgs);
  }
}

