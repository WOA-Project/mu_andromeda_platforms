/** @file
  ShimMenuButtonsLib: the buttons driving the boot menu (volume up, volume
  down, power), read from the PMIC over SPMI. One instance per SoC
  (Library/ShimMenuButtonsLib<Soc>).

  Runs in BootShim: MMU and D-cache off, no constructors, at EL2 or EL1.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_MENU_BUTTONS_LIB_H_
#define SHIM_MENU_BUTTONS_LIB_H_

#include <Uefi.h>

#define SHIM_MENU_BUTTON_UP      BIT0
#define SHIM_MENU_BUTTON_DOWN    BIT1
#define SHIM_MENU_BUTTON_SELECT  BIT2

EFI_STATUS EFIAPI ShimMenuButtonsInitialize (VOID);
EFI_STATUS EFIAPI ShimMenuButtonsRead (OUT UINT32 *Buttons);

#endif
