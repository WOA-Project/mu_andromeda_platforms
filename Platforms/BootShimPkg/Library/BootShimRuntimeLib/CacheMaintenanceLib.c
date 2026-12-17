/** @file
  CacheMaintenanceLib data cache range functions for BootShim.

  BootShim runs with the D-cache off, so these mostly keep DMA code correct
  if lines were left dirty by the previous stage: maintenance by VA to the
  point of coherency, then a full barrier.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/CacheMaintenanceLib.h>

#define DC_CVAC   0
#define DC_IVAC   1
#define DC_CIVAC  2

STATIC
VOID *
DataCacheRange (
  IN VOID   *Address,
  IN UINTN  Length,
  IN UINTN  Operation
  )
{
  UINT64  Ctr;
  UINTN   LineSize;
  UINTN   Line;
  UINTN   End;

  if (Length == 0) {
    return Address;
  }

  __asm__ __volatile__ ("mrs %0, ctr_el0" : "=r" (Ctr));
  LineSize = (UINTN)4 << ((Ctr >> 16) & 0xF);     // DminLine, in words

  End = (UINTN)Address + Length;
  for (Line = (UINTN)Address & ~(LineSize - 1); Line < End; Line += LineSize) {
    switch (Operation) {
      case DC_CVAC:
        __asm__ __volatile__ ("dc cvac, %0" : : "r" (Line) : "memory");
        break;
      case DC_IVAC:
        __asm__ __volatile__ ("dc ivac, %0" : : "r" (Line) : "memory");
        break;
      default:
        __asm__ __volatile__ ("dc civac, %0" : : "r" (Line) : "memory");
        break;
    }
  }

  __asm__ __volatile__ ("dsb sy" ::: "memory");
  return Address;
}

VOID *
EFIAPI
WriteBackDataCacheRange (
  IN VOID   *Address,
  IN UINTN  Length
  )
{
  return DataCacheRange (Address, Length, DC_CVAC);
}

VOID *
EFIAPI
InvalidateDataCacheRange (
  IN VOID   *Address,
  IN UINTN  Length
  )
{
  //
  // Clean and invalidate: a partial first or last line may hold data that
  // is not part of the range.
  //
  return DataCacheRange (Address, Length, DC_CIVAC);
}

VOID *
EFIAPI
WriteBackInvalidateDataCacheRange (
  IN VOID   *Address,
  IN UINTN  Length
  )
{
  return DataCacheRange (Address, Length, DC_CIVAC);
}
