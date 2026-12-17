/** @file
  BootShim: the UEFI FD and its boot configuration.

  The UEFI FD is entered at its base with:

    x0 = boot configuration address
    x1 = boot configuration size in bytes

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "BootShim.h"

//
// The UEFI boot configuration is plain UTF-8 text of at most 0xFFFF bytes
// (ANDROMEDA_BOOT_CONFIG_MAX_SIZE). In FD.SHIM it is followed by the region
// padding, 0xFF (ErasePolarity = 1), which never occurs in UTF-8.
//
#define BOOT_CONFIG_MAX_SIZE  0xFFFF

typedef VOID (*UEFI_ENTRY_POINT)(
  IN UINT64  BootConfigBuffer,
  IN UINT64  BootConfigSize
  );

/**
  Size of the boot configuration text: up to the first NUL or 0xFF byte.
**/
STATIC
UINTN
GetBootConfigSize (
  IN UINTN  Config,
  IN UINTN  RegionSize
  )
{
  UINTN  Size;
  UINT8  Byte;

  if (RegionSize > BOOT_CONFIG_MAX_SIZE) {
    RegionSize = BOOT_CONFIG_MAX_SIZE;
  }

  for (Size = 0; Size < RegionSize; Size++) {
    Byte = *(volatile CONST UINT8 *)(Config + Size);
    if ((Byte == 0x00) || (Byte == 0xFF)) {
      break;
    }
  }

  return Size;
}

/**
  Copy the UEFI FD and the boot configuration out of FD.SHIM to their
  run-time addresses.

  @param[in] ShimBase  Run-time address of FD.SHIM.

  @return Size of the boot configuration in bytes.
**/
UINTN
LoadUefi (
  IN UINTN  ShimBase
  )
{
  UINTN  BootConfigSize;

  CopyBytes (SHIM_FD_TARGET_ADDR, ShimBase + SHIM_FD_OFFSET, SHIM_FD_SIZE);
  CleanDataCacheRange (SHIM_FD_TARGET_ADDR, SHIM_FD_SIZE);

  BootConfigSize = GetBootConfigSize (ShimBase + SHIM_CONFIG_OFFSET, SHIM_CONFIG_SIZE);
  CopyBytes (SHIM_CONFIG_TARGET_ADDR, ShimBase + SHIM_CONFIG_OFFSET, BootConfigSize);
  CleanDataCacheRange (SHIM_CONFIG_TARGET_ADDR, BootConfigSize);

  return BootConfigSize;
}

/**
  Enter the UEFI FD (loaded by LoadUefi) at the current EL. Does not return.

  @param[in] BootConfigSize  Size of the boot configuration in bytes.
**/
VOID
StartUefi (
  IN UINTN  BootConfigSize
  )
{
  SyncInstructionCache ();
  ((UEFI_ENTRY_POINT)SHIM_FD_TARGET_ADDR)(SHIM_CONFIG_TARGET_ADDR, BootConfigSize);
  Halt ();
}
