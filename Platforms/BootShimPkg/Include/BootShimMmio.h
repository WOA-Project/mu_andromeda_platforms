/** @file
  MMIO register access for BootShim libraries.

  BootShim runs with the MMU off and uses no other library (no IoLib): these
  are plain aligned 32-bit accesses to Device memory, with a barrier after
  each write so register writes complete in order.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef BOOTSHIM_MMIO_H_
#define BOOTSHIM_MMIO_H_

#include <Base.h>

STATIC
inline
UINT32
ShimMmioRead32 (
  IN UINTN  Address
  )
{
  return *(volatile CONST UINT32 *)Address;
}

STATIC
inline
VOID
ShimMmioWrite32 (
  IN UINTN   Address,
  IN UINT32  Value
  )
{
  *(volatile UINT32 *)Address = Value;
  __asm__ __volatile__ ("dsb sy" : : : "memory");
}

STATIC
inline
VOID
ShimMmioAnd32 (
  IN UINTN   Address,
  IN UINT32  AndMask
  )
{
  ShimMmioWrite32 (Address, ShimMmioRead32 (Address) & AndMask);
}

#endif // BOOTSHIM_MMIO_H_
