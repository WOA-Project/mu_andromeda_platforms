/** @file
  DualBootLib: decides whether BootShim starts the secondary OS (the Android
  kernel appended to FD.SHIM) instead of UEFI.

  Each SoC has its own instance (Library/DualBootLib<Soc>), selected by
  BootShim.<soc>.dsc; DualBootLibNull never selects the secondary OS.

  Instances run in BootShim, before anything else: MMU and D-cache off (all
  accesses to Device memory, aligned only), no constructors, no other
  libraries, at EL2 or EL1.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef DUAL_BOOT_LIB_H_
#define DUAL_BOOT_LIB_H_

#include <Base.h>

/**
  Read the platform's dual-boot selection.

  @retval TRUE   Boot the secondary OS (the appended kernel).
  @retval FALSE  Boot UEFI.
**/
BOOLEAN
EFIAPI
IsSecondaryBoot (
  VOID
  );

#endif // DUAL_BOOT_LIB_H_
