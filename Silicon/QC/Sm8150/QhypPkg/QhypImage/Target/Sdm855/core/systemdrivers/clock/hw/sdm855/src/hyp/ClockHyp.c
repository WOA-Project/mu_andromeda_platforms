/** @file
  QHYP port of core/systemdrivers/clock/hw/sdm855/src/hyp/ClockHyp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Clock driver image hooks: initialization at boot and after TZ init.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x857349fc
DALResult
Clock_InitImage (
  ClockDrvCtxtType  *pDrvCtxt
  )
{
  return 0;
}

// Original: 0x85734a04
DALResult
Clock_PostInitImage (
  ClockDrvCtxtType  *pDrvCtxt
  )
{
  return 0;
}
