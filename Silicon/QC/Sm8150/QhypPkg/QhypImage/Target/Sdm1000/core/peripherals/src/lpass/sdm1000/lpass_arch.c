/** @file
  QHYP port of core/peripherals/src/lpass/sdm1000/lpass_arch.c (SC8180X hyp.elf, TZ.XF.5.7).

  Audio DSP (LPASS) boot address programming.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571f03c
void
lpass_program_boot_addr (
  uint64_t  addr
  )
{
  (*(volatile uint32 *)0x17300010ULL) = ((uint32)addr >> 4) & 0xFFFFFF0;
  __dsb (0xFu);
}
