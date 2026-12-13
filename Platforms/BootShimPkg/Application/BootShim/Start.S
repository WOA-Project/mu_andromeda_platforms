//
// BootShim entry point.
//
// The boot loader enters FD.SHIM at offset 0 as an arm64 Linux Image, at EL2
// on SM8150 and at EL1 on SM8350, with the MMU and D-cache off. The header
// code sets x1 to the FD.SHIM base and the stub at offset 0x40 jumps here
// (see BootShim.<soc>.fdf):
//
//   x0 = FDT pointer from the boot loader
//   x1 = run-time base address of FD.SHIM
//
// This image runs in place from FD.SHIM, at whatever address the boot loader
// put it: it is linked with equal file and section alignment, and only uses
// PC-relative addressing. It has no .bss: the stack lives in .data, so the
// file holds it as zeros.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//

#define BOOTSHIM_STACK_SIZE  0x4000

  .text
  .balign 4
  .globl _ModuleEntryPoint

_ModuleEntryPoint:
  mov     x19, x0                     // FDT
  mov     x20, x1                     // FD.SHIM base

  // Mask interrupts (DAIF)
  msr     daifset, #0xf

  adrp    x2, mBootShimStackTop
  add     x2, x2, :lo12:mBootShimStackTop
  mov     sp, x2
  mov     x29, xzr

  // VOID BootShimMain (UINTN ShimBase, VOID *Fdt)
  mov     x0, x20
  mov     x1, x19
  bl      BootShimMain

  // Should never return
1:
  wfe
  b       1b

  .data
  .balign 16
mBootShimStack:
  .fill   BOOTSHIM_STACK_SIZE, 1, 0
mBootShimStackTop:
