/** @file
  SM8350 boot menu buttons: PMK8350 PON (power, volume down) and PM8350
  GPIO 6 (volume up), read over SPMI.

  SPDX-License-Identifier: MIT
**/

#define SHIM_SPMI_SM8350
#define SHIM_BUTTONS_SM8350
#include "../Common/ShimSpmi.c"
#include "../Common/ShimMenuButtonsCore.c"
