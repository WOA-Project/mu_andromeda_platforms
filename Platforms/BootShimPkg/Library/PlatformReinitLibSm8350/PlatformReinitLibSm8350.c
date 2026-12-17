/** @file
  PlatformReinitLib for SM8350 (Surface Duo 2):

  - wake the GIC redistributors of the CPUs XBL brought up;
  - detach the APPS SMMU streams, except PcdBootShimSmmuStreamIdsToKeep.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT
**/

#include <BootShimMmio.h>
#include <Library/PcdLib.h>
#include <Library/PlatformReinitLib.h>
#include <Library/SmmuDetachLib.h>

//
// GIC redistributors: one 128 KiB frame (RD + SGI) per CPU.
//
#define GICR_FRAME_SIZE           0x20000u
#define GICR_WAKER                0x0014
#define GICR_WAKER_PROCESSORSLEEP BIT1

//
// CPUs kept active by XBL, including the boot core: EarlyInitCoreCnt of
// BootConfig/UefiPlatZeta[NoSb].cfg. Keep in sync with those files.
//
#define EARLY_INIT_CORE_COUNT  2

//
// APPS SMMU ("SMMU").
//
#define APPS_SMMU_BASE  0x15000000u

/**
  Reinitialize the platform for UEFI.
**/
VOID
EFIAPI
PlatformReinit (
  VOID
  )
{
  UINTN  Cpu;
  UINTN  KeepSize;

  //
  // The Gunyah version used on Lahaina does not wake the GIC redistributor
  // of a CPU that was brought up, turned off, then powered on again: wake
  // those of the CPUs that were online in this boot session ourselves, or
  // they get no interrupts.
  //
  for (Cpu = 0; Cpu < EARLY_INIT_CORE_COUNT; Cpu++) {
    ShimMmioAnd32 (
      (UINTN)FixedPcdGet64 (PcdBootShimGicRedistributorsBase) + Cpu * GICR_FRAME_SIZE + GICR_WAKER,
      ~(UINT32)GICR_WAKER_PROCESSORSLEEP
      );
  }

  KeepSize = FixedPcdGetSize (PcdBootShimSmmuStreamIdsToKeep);
  SmmuDetach (
    APPS_SMMU_BASE,
    (CONST UINT16 *)FixedPcdGetPtr (PcdBootShimSmmuStreamIdsToKeep),
    ((KeepSize % sizeof (UINT16)) == 0) ? KeepSize / sizeof (UINT16) : 0
    );
}
