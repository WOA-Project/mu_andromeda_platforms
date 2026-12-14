/** @file
  PlatformReinitLib: puts the hardware the previous boot stages left running
  back into the state UEFI expects (SMMU, display, watchdog, GIC...).

  BootShim calls it once it knows it is starting UEFI, never before booting
  a dual-boot kernel: that kernel gets the hardware as the boot loader left
  it. Each SoC has its own instance (Library/PlatformReinitLib<Soc>),
  selected by BootShim.<soc>.dsc.inc.

  Instances run in BootShim: MMU and D-cache off (Device memory, aligned
  accesses only), no constructors, no other libraries, at EL2 or EL1.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PLATFORM_REINIT_LIB_H_
#define PLATFORM_REINIT_LIB_H_

#include <Base.h>

/**
  Reinitialize the platform for UEFI.
**/
VOID
EFIAPI
PlatformReinit (
  VOID
  );

#endif // PLATFORM_REINIT_LIB_H_
