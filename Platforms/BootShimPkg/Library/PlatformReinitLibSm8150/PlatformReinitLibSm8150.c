/** @file
  PlatformReinitLib for SM8150 (Surface Duo):

  - stop the DSI controllers the boot loader left scanning out;
  - disable the APSS watchdog;
  - detach the APPS SMMU streams, except PcdBootShimSmmuStreamIdsToKeep.

  Addresses are those of the SM8150 memory map (AndromedaMemoryMapLib).

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT
**/

#include <BootShimMmio.h>
#include <Library/PcdLib.h>
#include <Library/PlatformReinitLib.h>
#include <Library/SmmuDetachLib.h>

//
// MDSS ("MDSS") and its DSI controllers.
//
#define MDSS_BASE                     0x0AE00000u
#define MDSS_DSI0                     0x94000u
#define MDSS_DSI1                     0x96000u
#define DSI_CTRL                      0x4
#define DSI_CTRL_ENABLE               BIT0
#define DSI_CTRL_VIDEO_MODE_ENABLE    BIT1
#define DSI_CTRL_COMMAND_MODE_ENABLE  BIT2

//
// APSS watchdog ("APSS_WDT_TMR1").
//
#define APSS_WDT_TMR1_BASE  0x17C10000u
#define APSS_WDT_ENABLE     0x8

//
// APPS SMMU ("SMMU").
//
#define APPS_SMMU_BASE  0x15000000u

/**
  Stop a DSI controller: clear its enable and video/command mode bits.
**/
STATIC
VOID
DisableDsiController (
  IN UINTN  DsiBase
  )
{
  ShimMmioAnd32 (
    DsiBase + DSI_CTRL,
    ~(UINT32)(DSI_CTRL_ENABLE | DSI_CTRL_VIDEO_MODE_ENABLE | DSI_CTRL_COMMAND_MODE_ENABLE)
    );
}

/**
  Reinitialize the platform for UEFI.
**/
VOID
EFIAPI
PlatformReinit (
  VOID
  )
{
  UINTN  KeepSize;

  DisableDsiController (MDSS_BASE + MDSS_DSI0);
  DisableDsiController (MDSS_BASE + MDSS_DSI1);

  ShimMmioWrite32 (APSS_WDT_TMR1_BASE + APSS_WDT_ENABLE, 0);

  //
  // PcdBootShimSmmuStreamIdsToKeep is an array of UINT16 stream IDs; any other size
  // (the SM8150 default {0x0} is 1 byte) keeps none.
  //
  KeepSize = FixedPcdGetSize (PcdBootShimSmmuStreamIdsToKeep);
  SmmuDetach (
    APPS_SMMU_BASE,
    (CONST UINT16 *)FixedPcdGetPtr (PcdBootShimSmmuStreamIdsToKeep),
    ((KeepSize % sizeof (UINT16)) == 0) ? KeepSize / sizeof (UINT16) : 0
    );
}
