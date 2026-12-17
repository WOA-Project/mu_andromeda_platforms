/** @file
  DualBootLib for SM8350 (Surface Duo 2).

  The secondary OS is selected by the hall effect (lid) sensor: TLMM GPIO 38
  (\_SB.LID0, field LIDR of \_SB.GIO0 in the DSDT), high when the lid is
  open. Same sensor and polarity as on SM8150. (The former prepatched Surface
  Duo 2 kernel read 0x0F100004, GPIO 0, which is not that sensor.)

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/DualBootLib.h>
#include <Tlmm.h>

//
// SM8350 TLMM tile base addresses. The SM8350 TLMM is a single tile: its
// window (\_SB.GIO0) is 0x0F100000, 0x300000, and holds every GPIO.
//
#define TLMM_BASE   0x0F100000u

//
// Dual-boot GPIO: the hall effect (lid) sensor.
//
#define DUALBOOT_GPIO       38
#define DUALBOOT_GPIO_TILE  TLMM_BASE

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
