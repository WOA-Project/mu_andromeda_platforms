/** @file
  QHYP port of core/pmic/spmi/src/core/hal/SpmiHal.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI HAL initialization.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  No HAL setup is needed in this environment.

  Original: 0x8573108c
**/
Spmi_Result
SpmiHal_Init (
  void
  )
{
  return SPMI_SUCCESS;
}
