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

VOID
CleanInvalidateDataCacheAll (
  VOID
  )
{
  __asm__ __volatile__ (
    "  mrs   x0, clidr_el1\n"
    "  and   w3, w0, #0x07000000\n"   // LoC in CLIDR_EL1[26:24]
    "  lsr   w3, w3, #23\n"           // w3 = LoC * 2 (loop bound)
    "  cbz   w3, 5f\n"                // no cache at all -> done
    "  mov   w10, #0\n"               // w10 = 2 * current level
    "  mov   w8, #1\n"
    "1:\n"
    "  add   w2, w10, w10, lsr #1\n"  // w2 = 3 * level (CLIDR Ctype field shift)
    "  lsr   w1, w0, w2\n"
    "  and   w1, w1, #7\n"            // w1 = cache type at this level
    "  cmp   w1, #2\n"
    "  b.lt  4f\n"                    // < 2: no data/unified cache here
    "  msr   csselr_el1, x10\n"       // select this level, data side
    "  isb\n"
    "  mrs   x1, ccsidr_el1\n"
    "  and   w2, w1, #7\n"
    "  add   w2, w2, #4\n"            // w2 = log2(line length in bytes)
    "  ubfx  w4, w1, #3, #10\n"       // w4 = associativity - 1 (max way)
    "  clz   w5, w4\n"                // w5 = way field shift
    "  lsl   w9, w4, w5\n"            // w9 = max way << shift
    "  lsl   w16, w8, w5\n"           // w16 = 1 << way shift
    "2:\n"
    "  ubfx  w7, w1, #13, #15\n"      // w7 = number of sets - 1 (max set)
    "  lsl   w7, w7, w2\n"            // w7 = max set << set shift
    "  lsl   w17, w8, w2\n"           // w17 = 1 << set shift
    "3:\n"
    "  orr   w11, w10, w9\n"          // level | way
    "  orr   w11, w11, w7\n"          // level | way | set
    "  dc    cisw, x11\n"             // clean & invalidate by set/way
    "  subs  w7, w7, w17\n"
    "  b.ge  3b\n"
    "  subs  x9, x9, x16\n"
    "  b.ge  2b\n"
    "4:\n"
    "  add   w10, w10, #2\n"          // next level
    "  cmp   w3, w10\n"
    "  dsb   sy\n"                    // ordering between levels
    "  b.gt  1b\n"
    "5:\n"
    "  msr   csselr_el1, xzr\n"
    "  dsb   sy\n"
    "  isb\n"
    :
    :
    : "x0", "x1", "x2", "x3", "x4", "x5", "x7", "x8",
      "x9", "x10", "x11", "x16", "x17", "memory"
    );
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
