/** @file
  Internal declarations shared by the SM8150 QcQheeHandBackLib sources.

  Copyright (c) 2022-2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/

#ifndef QC_QHEE_HANDBACK_INTERNAL_H_
#define QC_QHEE_HANDBACK_INTERNAL_H_

#include <Uefi.h>
#include <Library/QcQheeRestoreLib.h>

//
// Minimal winload image description the hand-back scan needs. Mirrors the
// fields KernelErrataPatcherLib resolves and passes in through
// QcQheeHandBackPlan, kept local so this library does not depend on that
// library's internal header.
//
typedef struct {
  EFI_PHYSICAL_ADDRESS    Base;
  UINTN                   Size;
  UINTN                   HeaderSize;
  EFI_PHYSICAL_ADDRESS    CodeBase;
  UINTN                   CodeSize;
} QC_QHEE_HB_IMAGE;

//
// Number of 32-bit instructions the injected hand-back bridge occupies. Must
// not exceed QC_QHEE_HANDBACK_MAX_BRIDGE_WORDS in the public header.
//
#define QHEE_BRIDGE_WORDS  66

/**
  Build the AArch64 hand-back bridge. The bridge saves winload's register
  state into the resident resume context, calls the resident transfer hook and
  (if the hypervisor launches) restores the state and branches to the transfer
  routine; otherwise the hook resumes QHEE and never returns.

  @return  Words written, or 0 if Out is NULL or MaxWords < QHEE_BRIDGE_WORDS.
**/
UINTN
EFIAPI
OslBuildQheeBridge (
  OUT UINT32  *Out,
  IN  UINTN   MaxWords,
  IN  UINT64  CtxAddr,
  IN  UINT64  HookAddr,
  IN  UINT64  TargetAddr,
  IN  UINT64  FlagAddr,
  IN  UINT64  BridgeAddr
  );

/**
  Resolve, at runtime, the address of winload's "hypervisor image loaded"
  decision byte by scanning the located image for the read/write idiom that
  uses it. Fails closed (EFI_NOT_FOUND, writes nothing) when the scan is not
  confident, so callers must not arm the hand-back.
**/
EFI_STATUS
OslFindHypervisorLaunchFlag (
  IN  CONST QC_QHEE_HB_IMAGE  *Image,
  OUT EFI_PHYSICAL_ADDRESS    *FlagAddr
  );

#endif /* QC_QHEE_HANDBACK_INTERNAL_H_ */
