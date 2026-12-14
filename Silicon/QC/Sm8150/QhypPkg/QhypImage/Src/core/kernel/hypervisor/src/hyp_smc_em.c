/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_em.c (SC8180X hyp.elf, TZ.XF.5.7).

  Syscall that sets the stage 2 fatal fault flag (hyp_s2_fatal_flag), accepted
  only when TZ reports the S2 no-op bit in its secure state.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define TZ_INFO_GET_SECURE_STATE_ID     0x02000604u
#define TZ_INFO_GET_SECURE_STATE_PARAM  1u
#define TZ_SECURE_STATE_S2_NOOP_BIT     0x4u
#define HYP_SMC_ERR_NOT_SUPPORTED       (-2147483647) /* 0x80000001, sign-extended as in stock */

//
// Data
//

/* 0x857594c0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_set_s2_noop_flag = { .smc_id = 0x200fd53, .param_id = 1, .func = smc_set_s2_noop_flag };

//
// Code
//

/**
  Syscall: set the stage 2 fatal fault flag (hyp_s2_fatal_flag).

  Only allowed when TZ reports the feature in its secure state word.

  @retval 0                   Flag set.
  @retval 0xFFFFFFFF80000001  Not supported by TZ.

  Original: 0x85717428
**/
uint64
smc_set_s2_noop_flag (
  el2_reg_t  flag
  )
{
  hyp_smc_rsp_t  rsp;

  if ((hyp_make_smc (TZ_INFO_GET_SECURE_STATE_ID, 0x80000000u, 0x7FFFFFFFu, TZ_INFO_GET_SECURE_STATE_PARAM, 0, &rsp) == 0) &&
      ((rsp.data[0] & TZ_SECURE_STATE_S2_NOOP_BIT) != 0))
  {
    hyp_setS2fatalflag ((uint8)flag);
    return 0;
  }

  return HYP_SMC_ERR_NOT_SUPPORTED;
}
