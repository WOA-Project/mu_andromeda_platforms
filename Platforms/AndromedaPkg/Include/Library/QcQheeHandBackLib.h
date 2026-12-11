/** @file
  Platform-neutral interface to the QHEE EL2 hand-back bridge.

  KernelErrataPatcherLib is shared by every Andromeda platform, but handing EL2
  back to QHEE at winload's transfer-to-kernel point is specific to the SM8150
  (Surface Duo 1), where UEFI runs at EL2 in place of QHEE. This library class
  hides that: the SM8150 instance resolves the resident resume inputs and builds
  the AArch64 bridge, while every other platform links a Null instance that
  always reports the hand-back inactive, so the shared errata patch is applied
  unchanged.

  Copyright (c) 2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/

#ifndef QC_QHEE_HANDBACK_LIB_H_
#define QC_QHEE_HANDBACK_LIB_H_

#include <Uefi.h>

//
// Upper bound on the bridge size in 32-bit words, so callers can reserve a
// fixed buffer without knowing the instance's exact encoding. The active
// instance asserts its real size does not exceed this.
//
#define QC_QHEE_HANDBACK_MAX_BRIDGE_WORDS  128

//
// Resolved plan for arming the hand-back bridge this boot. Produced by
// QcQheeHandBackPlan and consumed by QcQheeHandBackBuildBridge. When Active is
// FALSE the caller applies the errata-only transfer patch, exactly as it did
// before this feature existed.
//
typedef struct {
  BOOLEAN                 Active;        // FALSE => errata-only patch
  UINT32                  BridgeWords;   // bridge size in words (0 if inactive)
  UINT64                  Ctx;           // resident resume context address
  UINT64                  TransferHook;  // resident transfer hook address
  EFI_PHYSICAL_ADDRESS    Flag;          // winload hypervisor-launch decision byte
} QC_QHEE_HANDBACK_PLAN;

/**
  Decide whether the QHEE hand-back bridge should be armed for the located
  winload image this boot, resolving the resident resume inputs and the
  decision-byte address.

  Sets Plan->Active = FALSE (so the caller falls back to the errata-only patch)
  when the hand-back is disabled, QHEE is already live (UEFI is not at EL2), the
  resident resume info has not been published, it is not in runtime memory, or
  the decision byte cannot be resolved with confidence.

  @param[in]  ImageBase        Winload image base.
  @param[in]  ImageSize        Winload image size.
  @param[in]  ImageHeaderSize  Winload image header size.
  @param[in]  ImageCodeBase    Winload executable-section base.
  @param[in]  ImageCodeSize    Winload executable-section size.
  @param[out] Plan             Resolved plan; Active is always written.
**/
VOID
EFIAPI
QcQheeHandBackPlan (
  IN  EFI_PHYSICAL_ADDRESS   ImageBase,
  IN  UINTN                  ImageSize,
  IN  UINTN                  ImageHeaderSize,
  IN  EFI_PHYSICAL_ADDRESS   ImageCodeBase,
  IN  UINTN                  ImageCodeSize,
  OUT QC_QHEE_HANDBACK_PLAN  *Plan
  );

/**
  Emit the resolved hand-back bridge for a specific transfer target.

  @param[in]  Plan            Plan from QcQheeHandBackPlan.
  @param[in]  TransferTarget  Address of winload's real transfer routine.
  @param[in]  BridgeBase      Address the bridge will be written to.
  @param[out] Out             Buffer of at least MaxWords 32-bit words.
  @param[in]  MaxWords        Capacity of Out, in words.

  @return  Number of 32-bit words written, or 0 on an inactive plan,
           insufficient capacity, or a build failure.
**/
UINTN
EFIAPI
QcQheeHandBackBuildBridge (
  IN  CONST QC_QHEE_HANDBACK_PLAN  *Plan,
  IN  EFI_PHYSICAL_ADDRESS          TransferTarget,
  IN  EFI_PHYSICAL_ADDRESS          BridgeBase,
  OUT UINT32                       *Out,
  IN  UINTN                         MaxWords
  );

#endif /* QC_QHEE_HANDBACK_LIB_H_ */
