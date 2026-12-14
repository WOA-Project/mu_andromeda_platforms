/** @file
  QHYP port of core/kernel/libstd/src/memscpy.c (SC8180X hyp.elf, TZ.XF.5.7).

  Size-bounded memcpy: copies at most the smaller of the two sizes.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Copy at most dst_size bytes.

  @return The number of bytes copied.

  Original: 0x85726e64
**/
size_t
memscpy (
  void        *dst,
  size_t      dst_size,
  const void  *src,
  size_t      src_size
  )
{
  size_t  n;

  if (dst_size > src_size) {
    n = src_size;
  } else {
    n = dst_size;
  }

  memcpy (dst, src, n);

  return n;
}
