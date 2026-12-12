/** @file
  Data with no stock compile unit to live in: the asm-owned words at the
  start of Image$$HYP_RW (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Asm-owned data (stock: defined in the assembly HYP_RW area).
//

/* 0x8575a008 */
uint64  hyp_config_bmsk;

/* 0x8575a010 */
uint64  tlb_conflict_cnt;

/* 0x8575a018 */
uint8  hyp_is_init;

/* 0x8575a019 */
uint8  hyp_s2_fatal_flag;
