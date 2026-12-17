//
// BootShim entry point.
//
// The boot loader enters FD.SHIM at offset 0 as an arm64 Linux Image, at EL2
// on SM8150 and at EL1 on SM8350, with the MMU and D-cache off. The header
// code sets x9 to the FD.SHIM base and the stub at offset 0x40 jumps here
// (see BootShim.<soc>.fdf). x0-x3 are left as the boot loader set them (the
// arm64 boot protocol: x0 = FDT, x1-x3 = 0), so they can be handed over
// unchanged to a dual-boot kernel:
//
//   x0-x3 = boot arguments from the boot loader
//   x9    = run-time base address of FD.SHIM
//
// This image runs in place from FD.SHIM, at whatever address the boot loader
// put it: it is linked with equal file and section alignment, and only uses
// PC-relative addressing. The stack and the saved boot arguments live in
// .data, so the file holds them and they are usable at once; C uninitialized
// data (.bss) is zeroed by SelfRelocate before it is used.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//

#define BOOTSHIM_STACK_SIZE  0x10000

  .text
  .balign 4
  .globl _ModuleEntryPoint

_ModuleEntryPoint:
  // Mask interrupts (DAIF)
  msr     daifset, #0xf

  // Save the boot arguments
  adrp    x10, mBootShimBootArgs
  add     x10, x10, :lo12:mBootShimBootArgs
  stp     x0, x1, [x10]
  stp     x2, x3, [x10, #16]

  adrp    x11, mBootShimStackTop
  add     x11, x11, :lo12:mBootShimStackTop
  mov     sp, x11
  mov     x29, xzr

  // VOID BootShimMain (UINTN ShimBase, CONST UINT64 *BootArgs)
  mov     x0, x9
  mov     x1, x10
  bl      BootShimMain

  // Should never return
1:
  wfe
  b       1b

  .data
  .balign 16
mBootShimBootArgs:
  .fill   4, 8, 0
mBootShimStack:
  .fill   BOOTSHIM_STACK_SIZE, 1, 0
mBootShimStackTop:
