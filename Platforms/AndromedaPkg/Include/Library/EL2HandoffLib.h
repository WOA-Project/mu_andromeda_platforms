/** @file

  Interface for jumping from EL1 to EL2 on QHEE from PrePi.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef EL2_HANDOFF_LIB_H_
#define EL2_HANDOFF_LIB_H_

#include <Uefi/UefiBaseType.h>

/**
  Move PrePi to EL2 on QHEE, using QHEE's syscall dispatch.

  Must be called at EL1. On success the call does not return: a payload runs
  at EL2 from QHEE's syscall slot, turns off the EL2 MMU, restores the syscall
  handler, and enters PrePi's entry point at EL2. PrePi then sets up its own
  EL2 MMU and continues there.

  The RTIC notify step is one-shot per boot. A second call returns an error
  until the device is rebooted.

  @retval EFI_UNSUPPORTED        Not called at EL1.
  @retval EFI_BAD_BUFFER_SIZE    The payload does not fit in the QHEE slot.
  @retval EFI_DEVICE_ERROR       QHEE refused a step, or the trigger returned
                                 without a takeover.
**/
EFI_STATUS
EFIAPI
JumpToEL2 (
  VOID
  );

#endif
