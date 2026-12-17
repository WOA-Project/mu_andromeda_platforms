/** @file
  ShimDisplayLib: drive the panel(s) the boot loader left on, for the boot
  menu and the display test image, then hand them back before UEFI or the
  dual-boot kernel starts. One instance per SoC (Library/ShimDisplayLib<Soc>).

  Runs in BootShim: MMU and D-cache off, no constructors, at EL2 or EL1.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_DISPLAY_LIB_H_
#define SHIM_DISPLAY_LIB_H_

#include <Uefi.h>

/**
  Start scanning out the framebuffer (PcdBootShimFrameBufferBase).
**/
EFI_STATUS
ShimDisplayStart (
  VOID
  );

/**
  Draw color bars on the framebuffer. The display must be started.
**/
EFI_STATUS
ShimDisplayTestImage (
  VOID
  );

/**
  Stop the display started by ShimDisplayStart and release its DMA, so the
  next stage can take it over.
**/
EFI_STATUS
ShimDisplayStop (
  VOID
  );

#endif
