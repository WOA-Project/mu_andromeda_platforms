/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_stub.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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
