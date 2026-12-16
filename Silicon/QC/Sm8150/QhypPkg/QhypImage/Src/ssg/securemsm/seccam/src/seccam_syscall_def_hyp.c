/** @file
  QHYP port of ssg/securemsm/seccam/src/seccam_syscall_def_hyp.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  Syscall table entries for the camera PHY protection services.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

/* 0x85760ea0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_CameraSS_DynamicPHYProtect = { .smc_id = 0x2001806, .param_id = 2, .func = (hyp_syscall_func_t)CameraSS_DynamicPHYProtect };

/* 0x85760eb8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_CameraSS_DynamicPHYProtectLanes = { .smc_id = 0x2001807, .param_id = 2, .func = (hyp_syscall_func_t)CameraSS_DynamicPHYProtectLanes };

#endif
