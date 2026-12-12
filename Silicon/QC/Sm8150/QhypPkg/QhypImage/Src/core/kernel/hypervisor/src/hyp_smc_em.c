/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_em.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_set_s2_noop_flag;

/* 0x857594c0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_set_s2_noop_flag = { .smc_id = 0x200fd53, .param_id = 1, .func = smc_set_s2_noop_flag };

//
// Code
//

/**
  Syscall: set the stage 2 fatal fault flag (hyp_s2_fatal_flag).

  Only allowed when TZ reports the feature (SMC 0x2000604, response bit 2).

  @retval 0           Flag set.
  @retval 0x80000001  Not supported by TZ.

  Original: 0x85717428
**/
uint64
smc_set_s2_noop_flag (
  el2_reg_t  flag
  )
{
  uint32  fatal_flag;
  _BYTE   features_rsp[24];

  fatal_flag = flag;
  if (hyp_make_smc (0x2000604u, 0x80000000, 0x7FFFFFFFu, 1u, 0, features_rsp) || ((features_rsp[0] & 4) == 0)) {
    return -2147483647;
  }

  hyp_setS2fatalflag (fatal_flag);
  return 0;
}
