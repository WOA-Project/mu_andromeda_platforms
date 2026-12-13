/** @file
  BootShim: the first code of our firmware, entered by the boot loader as an
  arm64 Linux Image (FD.SHIM, see BootShim.<soc>.fdf), at EL2 on SM8150 and
  at EL1 on SM8350. It runs in place, with the MMU and D-cache off.

  Boot flow (BootShimMain):

  1. If DualBootLib selects the secondary OS (IsSecondaryBoot) and an arm64
     Linux Image is appended to FD.SHIM, boot it with the boot loader's
     x0-x3. Nothing else is touched in that case (DualBoot.c).
  2. Apply BootShim's own base relocations (PeCoff.c).
  3. Reinitialize the platform for UEFI (PlatformReinitLib): only now that
     UEFI is known to boot, so the kernel above gets the boot loader's state.
  4. Copy the UEFI FD and the boot configuration to their run-time addresses
     (Uefi.c).
  5. ENABLE_HYP, entered at EL2: install the Qhyp hypervisor and start it at
     EL2; it enters UEFI at EL1 (Hypervisor.c).
  6. Otherwise: enter UEFI at the current EL (Uefi.c).

  Source files:

    Main.c        boot flow
    DualBoot.c    appended kernel (DualBootLib)
    Uefi.c        UEFI FD and boot configuration
    Hypervisor.c  Qhyp hypervisor (ENABLE_HYP)
    PeCoff.c      PE32+ parsing and base relocations
    Memory.c      Device-memory access
    Cpu.c         caches, exception level, halt

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PlatformReinitLib.h>

#include "BootShim.h"

/**
  BootShim C entry point, called from Start.S at EL2 or EL1.

  @param[in] ShimBase  Run-time address of FD.SHIM.
  @param[in] BootArgs  x0-x3 from the boot loader (x0 = FDT).
**/
VOID
BootShimMain (
  IN UINTN         ShimBase,
  IN CONST UINT64  *BootArgs
  )
{
  UINTN  BootConfigSize;

  //
  // Dual boot: DualBootLib selects the appended kernel (Android) over UEFI.
  // Checked first, so nothing is copied or installed for the kernel.
  //
  DualBootTryKernel (ShimBase, BootArgs);

  SelfRelocate (ShimBase + SHIM_LOADER_OFFSET);

  //
  // UEFI is booted from here on: put the hardware the boot loader left
  // running (SMMU, display, watchdog, GIC...) back into the state UEFI
  // expects. Never done for the dual-boot kernel, which gets it untouched.
  //
  PlatformReinit ();

  BootConfigSize = LoadUefi (ShimBase);

 #ifdef ENABLE_HYP
  //
  // UEFI at EL1 under Qhyp. Returns only if not running at EL2.
  //
  StartHypervisor (ShimBase, BootConfigSize);
 #endif

  StartUefi (BootConfigSize);
}
