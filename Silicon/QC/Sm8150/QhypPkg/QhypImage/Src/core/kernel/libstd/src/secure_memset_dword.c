/** @file
  QHYP port of core/kernel/libstd/src/secure_memset_dword.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85726ec0
void *
secure_memset_dword (
  void    *ptr,
  int     value,
  size_t  len
  )
{
  _BYTE   *iptr;
  uint32  value2;
  uint64  ivalue_dword;
  int64   value3;
  int64   value4;

  if (len) {
    iptr   = ptr;
    value2 = (uint16)((uint8)value | ((uint8)value << 8))
             | ((uint16)((uint8)value | ((uint8)value << 8)) << 16);
    ivalue_dword = value2 | ((uint64)value2 << 32);
    do {
      if ((len < 8) || (((uint8)iptr & 7) != 0)) {
        value3 = -1;
        *iptr  = value;
        value4 = 1;
      } else {
        value3          = -8;
        *(_QWORD *)iptr = ivalue_dword;
        value4          = 8;
      }

      len  += value3;
      iptr += value4;
    } while (len);
  }

  return ptr;
}
