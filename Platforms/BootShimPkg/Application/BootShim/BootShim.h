/** @file
  BootShim internal interfaces.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef BOOTSHIM_H_
#define BOOTSHIM_H_

#include <Base.h>

//
// Layout, from BootShim.<soc>.dsc.inc.
//
#ifndef SHIM_SIZE
  #error "SHIM_SIZE must be defined by BootShim.<soc>.dsc.inc"
#endif

#ifndef SHIM_LOADER_OFFSET
  #error "SHIM_LOADER_OFFSET must be defined by BootShim.<soc>.dsc.inc"
#endif

#ifndef SHIM_LOADER_SIZE
  #error "SHIM_LOADER_SIZE must be defined by BootShim.<soc>.dsc.inc"
#endif

#ifndef SHIM_FD_OFFSET
  #error "SHIM_FD_OFFSET must be defined by BootShim.<soc>.dsc.inc"
#endif

#ifndef SHIM_CONFIG_OFFSET
  #error "SHIM_CONFIG_OFFSET must be defined by BootShim.<soc>.dsc.inc"
#endif

#ifdef ENABLE_HYP
  #ifndef SHIM_HYP_OFFSET
    #error "SHIM_HYP_OFFSET must be defined by BootShim.<soc>.dsc.inc when ENABLE_HYP is set"
  #endif
#endif

//
// A kernel appended for dual boot starts at FD.SHIM + SHIM_SIZE (DualBoot.c).
//
#if (SHIM_SIZE < 0x400000) || ((SHIM_SIZE % 0x200000) != 0)
  #error "FD.SHIM must be a multiple of 2 MiB, at least 4 MiB (DualBootBootKernel)"
#endif

//
// Main.c: C entry point, called from Start.S.
//

VOID
BootShimMain (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

VOID
BootShimMainNoKernel (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

//
// Memory.c: Device-memory access (the MMU is off: no unaligned accesses).
//

UINT32
Read16 (
  IN UINTN  Address
  );

UINT32
Read32 (
  IN UINTN  Address
  );

UINT64
Read64 (
  IN UINTN  Address
  );

VOID
Write32 (
  IN UINTN   Address,
  IN UINT32  Value
  );

VOID
Write64 (
  IN UINTN   Address,
  IN UINT64  Value
  );

VOID
CopyBytes (
  IN UINTN  Destination,
  IN UINTN  Source,
  IN UINTN  Length
  );

VOID
ZeroBytes (
  IN UINTN  Destination,
  IN UINTN  Length
  );

//
// Cpu.c: caches, exception level, halt.
//

VOID
CleanDataCacheRange (
  IN UINTN  Address,
  IN UINTN  Length
  );

VOID
SyncInstructionCache (
  VOID
  );

UINTN
GetCurrentEl (
  VOID
  );

VOID
Halt (
  VOID
  );

//
// PeCoff.c: BootShim's own relocation.
//

VOID
SelfRelocate (
  IN UINTN  Image
  );

//
// Uefi.c: the UEFI FD and its boot configuration.
//

UINTN
LoadUefi (
  IN UINTN  ShimBase
  );

VOID
StartUefi (
  IN UINTN  BootConfigSize
  );

//
// Hypervisor.c: Qhyp (ENABLE_HYP).
//

VOID
StartHypervisor (
  IN UINTN  ShimBase,
  IN UINTN  BootConfigSize
  );

//
// DualBoot.c: appended kernel, selected by DualBootLib.
//

/**
  TRUE if an arm64 Linux Image is appended to FD.SHIM.
**/
BOOLEAN
DualBootHasKernel (
  IN UINTN  ShimBase
  );

/**
  Boot the arm64 Linux Image appended to FD.SHIM with the boot loader's
  x0-x3. Returns only if there is none (or it cannot be placed).
**/
VOID
DualBootBootKernel (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

VOID
DualBootTryKernel (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

//
// Platform.c: the boot menu and the hardware preparation for UEFI.
//

/**
  Show the boot menu (PcdBootShimBootMenu). Boots the dual-boot kernel if
  "Continue to Android" is chosen; returns to start UEFI otherwise.
**/
VOID
PlatformBootMenu (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

/**
  Prepare the hardware for UEFI: display test image and UFS
  reinitialization (PCD-gated), then PlatformReinitLib.
**/
VOID
PlatformPrepareUefi (
  VOID
  );

//
// EL2Handoff.c: appended kernel, selected by DualBootLib.
//

EFI_STATUS
EFIAPI
JumpToEL2 (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  );

#endif // BOOTSHIM_H_
