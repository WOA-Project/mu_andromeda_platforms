/** @file

  Null EL1 -> EL3 handoff for SoCs without a QSEE handoff.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>
#include <Library/EL3HandoffLib.h>

BOOLEAN
El3Run (
  VOID
  )
{
  return FALSE;
}
