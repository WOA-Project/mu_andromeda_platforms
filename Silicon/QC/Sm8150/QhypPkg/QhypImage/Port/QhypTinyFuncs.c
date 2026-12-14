/** @file
  Data with no stock compile unit to live in: the asm-owned words at the
  start of Image$$HYP_RW (SC8180X hyp.elf, TZ.XF.5.7).

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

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

#if QHYP_SDM855

/* SDM855 0x85761020: per gold-core (CPU 4-7) SSBD state, set by the
   SMCCC_ARCH_WORKAROUND_2 path and reapplied by QhypEntrySdm855.S before entering EL1. */
uint32  spv4_flag[4];

#endif
