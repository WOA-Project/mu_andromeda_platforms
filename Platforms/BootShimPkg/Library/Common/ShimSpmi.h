/** @file
  Polling SPMI register reads through the APPS observer channels of the
  Qualcomm PMIC arbiter v5, for the boot menu buttons.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_SPMI_H_
#define SHIM_SPMI_H_

#include <Uefi.h>

/**
  Check the PMIC arbiter is a v5 one.
**/
EFI_STATUS
ShimSpmiInitialize (
  VOID
  );

/**
  Find the observer channel of a PMIC peripheral.

  @param[in]  Ppid     Peripheral ID: SID << 8 | peripheral address.
  @param[out] Channel  Observer channel register base.
**/
EFI_STATUS
ShimSpmiFindChannel (
  IN  UINT16  Ppid,
  OUT UINTN   *Channel
  );

/**
  Read one register of a peripheral through its observer channel.
**/
EFI_STATUS
ShimSpmiRead (
  IN  UINTN  Channel,
  IN  UINT8  Register,
  OUT UINT8  *Value
  );

#endif
