/** @file
  BootShim CPU helpers: caches, exception level, halt.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "BootShim.h"

/**
  Clean a range of the data cache to the point of coherency. The copies are
  done with the D-cache off, so this only matters if the boot loader left it
  on; it is harmless otherwise.
**/
VOID
CleanDataCacheRange (
  IN UINTN  Address,
  IN UINTN  Length
  )
{
  UINT64  Ctr;
  UINTN   LineSize;
  UINTN   End;

  __asm__ __volatile__ ("mrs %0, ctr_el0" : "=r" (Ctr));
  LineSize = (UINTN)4 << ((Ctr >> 16) & 0xF);    // CTR_EL0.DminLine, in words
  End      = Address + Length;

  for (Address &= ~(LineSize - 1); Address < End; Address += LineSize) {
    __asm__ __volatile__ ("dc cvac, %0" : : "r" (Address) : "memory");
  }

  __asm__ __volatile__ ("dsb sy" : : : "memory");
}

/**
  Make the code written so far visible to instruction fetch.
**/
VOID
SyncInstructionCache (
  VOID
  )
{
  __asm__ __volatile__ ("dsb sy" : : : "memory");
  __asm__ __volatile__ ("ic iallu" : : : "memory");
  __asm__ __volatile__ ("dsb sy" : : : "memory");
  __asm__ __volatile__ ("isb" : : : "memory");
}

/**
  Return the current exception level (CurrentEL.EL, bits [3:2]).
**/
UINTN
GetCurrentEl (
  VOID
  )
{
  UINT64  CurrentEl;

  __asm__ __volatile__ ("mrs %0, CurrentEL" : "=r" (CurrentEl));
  return (UINTN)((CurrentEl >> 2) & 0x3);
}

/**
  Stop here for good.
**/
VOID
Halt (
  VOID
  )
{
  for ( ; ;) {
    __asm__ __volatile__ ("wfe");
  }
}
