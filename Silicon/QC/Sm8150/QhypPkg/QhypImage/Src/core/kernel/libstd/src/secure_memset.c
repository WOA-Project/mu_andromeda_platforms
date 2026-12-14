/** @file
  QHYP port of core/kernel/libstd/src/secure_memset.c (SC8180X hyp.elf, TZ.XF.5.7).

  memset that the compiler may not optimize away.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  memset that cannot be optimized away.

  Original: 0x85726e94
**/
void *
secure_memset (
  void    *ptr,
  int     value,
  size_t  len
  )
{
  if (len) {
    memset (ptr, value, len);
  }

  return ptr;
}
