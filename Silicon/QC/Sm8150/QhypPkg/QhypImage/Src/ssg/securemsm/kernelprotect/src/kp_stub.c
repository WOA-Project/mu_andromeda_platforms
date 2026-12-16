/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_stub.c (SC8180X hyp.elf, TZ.XF.5.7).

  Kernel protection stub (SDM1000 only): kp_register reports success and
  installs no handlers.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Not part of the SDM855 build. */
#if !QHYP_SDM855

//
// Code
//

/**
  Kernel protection is not supported: registration always fails.

  Original: 0x8573979c
**/
int
kp_register (
  hypxTVMHandler  *trap_handler,
  hypxPFHandler   *pf_handler
  )
{
  return 1;
}

#endif
