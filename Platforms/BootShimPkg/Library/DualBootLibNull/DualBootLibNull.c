/** @file
  DualBootLib that never selects the secondary OS.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/DualBootLib.h>

/**
  Read the platform's dual-boot selection.

  @retval FALSE  Always: boot UEFI.
**/
BOOLEAN
EFIAPI
IsSecondaryBoot (
  VOID
  )
{
  return FALSE;
}
