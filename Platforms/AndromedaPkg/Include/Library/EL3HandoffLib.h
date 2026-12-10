/** @file

  Interface for jumping from EL1 to EL3 on QSEE from PrePi.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef EL3_HANDOFF_LIB_H_
#define EL3_HANDOFF_LIB_H_

#include <Uefi/UefiBaseType.h>

BOOLEAN
El3Run (
  VOID
  );

#endif
