/** @file
  QHYP port of core/systemdrivers/clock/hw/sdm855/src/hyp/ClockHyp.c (SM8150 hyp.elf, TZ.XF.5.2.2).

  Clock driver image hooks: initialization at boot and after TZ init.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85732794
DALResult
Clock_InitImage (
  ClockDrvCtxtType  *pDrvCtxt
  )
{
  return 0;
}

// Original: 0x8573279c
DALResult
Clock_PostInitImage (
  ClockDrvCtxtType  *pDrvCtxt
  )
{
  return 0;
}
