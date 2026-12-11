/** @file

  Interface for jumping from EL1 to EL2 on QHEE from PrePi.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef EL2_HANDOFF_LIB_H_
#define EL2_HANDOFF_LIB_H_

#include <Uefi/UefiBaseType.h>

typedef UINT64 (EFIAPI *EL2_SANDBOX_ENTRY) (UINT64 Arg);

/**
  Move PrePi to EL2 on QHEE, using QHEE's syscall dispatch.

  Must be called at EL1. On success the call does not return: a payload runs
  at EL2 from QHEE's syscall slot, turns off the EL2 MMU, and enters PrePi's
  entry point at EL2. PrePi then sets up its own EL2 MMU and continues there.

  QHEE's RTIC notify step is normally one-shot per boot. RunAtEl2() clears
  the gate after every run, so a sandbox run followed by JumpToEL2() (or
  repeated sandbox runs) works without a reboot.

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

/**
  Run one function at EL2 and return, leaving QHEE in charge.

  Unlike JumpToEL2(), this does not enter PrePi: QHEE's EL2 state is
  snapshotted, the function executes at EL2 with the EL2 MMU temporarily off
  (the firmware image is identity mapped), and every EL2 system register,
  the hijacked syscall range and the one-shot RTIC notify gate are restored
  before returning to EL1. The call can be repeated.

  Must be called at EL1, on the boot core, with the firmware image still
  identity mapped. The function runs with the MMU off: it must only touch
  identity mapped memory and must follow AAPCS64. Memory it writes is left in
  DRAM, so invalidate those ranges before reading them afterwards.

  @param[in]  Entry  Function to execute at EL2. Its return value is logged.
  @param[in]  Arg    Single argument passed to Entry.

  @retval EFI_UNSUPPORTED        Not called at EL1.
  @retval EFI_INVALID_PARAMETER  Entry is NULL.
  @retval EFI_DEVICE_ERROR       QHEE refused a step, or the payload did not run.
**/
EFI_STATUS
EFIAPI
RunAtEl2 (
  IN EL2_SANDBOX_ENTRY  Entry,
  IN UINT64             Arg
  );

/**
  Run the EL2 sandbox once with a trivial payload.

  Exercises the full open / trigger / restore path (including the RTIC gate
  reset) without touching PrePi. Failures are logged and returned.

  @retval EFI_SUCCESS  The EL2 payload ran and returned the expected value.
  @retval Others       See RunAtEl2().
**/
EFI_STATUS
EFIAPI
RunEl2SandboxSelfTest (
  VOID
  );

/**
  Publish the EL2 system-register context QHEE held, which the EL1 -> EL2
  handoff captured just before overwriting it, as the gEl2SavedContextHobGuid
  HOB (EL2_SAVED_CONTEXT). RestoreEl2Context () later writes it back.

  Call once from PrePi after the HOB list is up. Does nothing if EL2 was not
  entered through the handoff (nothing was captured).
**/
VOID
EFIAPI
SaveEl2ContextHob (
  VOID
  );

#endif
