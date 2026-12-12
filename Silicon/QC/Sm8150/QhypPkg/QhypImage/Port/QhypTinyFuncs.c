/** @file
  Functions and data with no stock compile unit to live in.

  The asm-owned words at the start of Image$$HYP_RW, and single-instruction
  stock functions that have no DWARF compile unit. Each body is checked
  against the SC8180X hyp.elf (TZ.XF.5.7) disassembly at the listed address.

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

//
// Code
//

/**
  Commits pending stage 2 mapping updates of vmid.

  Original: 0x8571cfd4 (stock: a single B)
**/
IxErrnoType
VMCommitMappings (
  ACVirtualMachineId  vmid
  )
{
  return LPAE_Post_Update (vmid);
}

/**
  Writes a character to the hyp log (printf backend).

  Original: 0x85714f84 (stock: a single B)
**/
void
term_put (
  char  character
  )
{
  hyp_log_put_ch (character);
}

/**
  Writes a character to the hyp log.

  Original: 0x85714f88 (stock: a single B)
**/
void
char_out (
  char  c
  )
{
  hyp_log_put_ch (c);
}
