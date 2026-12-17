/** @file
  DualBootLib for SM8150 (Surface Duo).

  The secondary OS is selected by the hall effect (lid) sensor: TLMM GPIO 121
  (\_SB.LID0, field GPH0 of \_SB.GIO0 in the DSDT), high when the lid is
  open. Same GPIO and polarity as the former prepatched dual-boot kernel.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/DualBootLib.h>
#include <Tlmm.h>

//
// SM8150 TLMM tile base addresses (inside the TLMM window, \_SB.GIO0:
// 0x03000000, 0xDDC000).
//
#define TLMM_WEST   0x03100000u
#define TLMM_EAST   0x03500000u
#define TLMM_NORTH  0x03900000u
#define TLMM_SOUTH  0x03D00000u

//
// Dual-boot GPIO: the hall effect (lid) sensor.
//
#define DUALBOOT_GPIO       121
#define DUALBOOT_GPIO_TILE  TLMM_SOUTH

/**
  Read the platform's dual-boot selection.

  @retval TRUE   Boot the secondary OS (the GPIO input is high).
  @retval FALSE  Boot UEFI.
**/
BOOLEAN
EFIAPI
IsSecondaryBoot (
  VOID
  )
{
  UINTN  GpioInOut;

  GpioInOut = DUALBOOT_GPIO_TILE + TLMM_GPIO_OFFSET (DUALBOOT_GPIO, TLMM_GPIO_IN_OUT);
  return (*(volatile CONST UINT32 *)GpioInOut & TLMM_GPIO_IN) != 0;
}
