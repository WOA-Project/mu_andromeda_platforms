/** @file
  QHYP port of core/kernel/libstd/src/secure_memset_dword.c (SC8180X hyp.elf, TZ.XF.5.7).

  Word-wise memset that the compiler may not optimize away, for device memory.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Fills len bytes at ptr with value, using 64-bit stores where the
  destination is aligned.

  Original: 0x85726ec0
**/
void *
secure_memset_dword (
  void    *ptr,
  int     value,
  size_t  len
  )
{
  uint8_t   *iptr = (uint8_t *)ptr;
  uint64_t  ivalue_dword;
  uint8_t   ivalue_byte;

  ivalue_byte   = (uint8_t)value;
  ivalue_dword  = ivalue_byte | ((uint64_t)ivalue_byte << 8);
  ivalue_dword |= ivalue_dword << 16;
  ivalue_dword |= ivalue_dword << 32;

  while (len) {
    if ((len >= sizeof (uint64_t)) && (((uintptr_t)iptr & (sizeof (uint64_t) - 1)) == 0)) {
      *(uint64_t *)iptr = ivalue_dword;
      iptr             += sizeof (uint64_t);
      len              -= sizeof (uint64_t);
    } else {
      *iptr = ivalue_byte;
      iptr++;
      len--;
    }
  }

  return ptr;
}
