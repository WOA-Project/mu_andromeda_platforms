/** @file

  Null EL1 -> EL2 handoff for SoCs without a QHEE handoff.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>
#include <Library/EL2HandoffLib.h>

/**
  Reports that the EL1 -> EL2 handoff is not available on this SoC.

  @retval EFI_UNSUPPORTED  The handoff is not implemented for this SoC.
**/
EFI_STATUS
EFIAPI
JumpToEL2 (
  VOID
  )
{
  return EFI_UNSUPPORTED;
}

/**
  No EL2 handoff happened, so there is no QHEE EL2 context to publish.
**/
VOID
EFIAPI
SaveEl2ContextHob (
  VOID
  )
{
}
