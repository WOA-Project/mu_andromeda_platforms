/** @file
  QHYP port of ssg/securemsm/pil/src/img/hyp/pilsubsys_syscall.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Syscall table entries for the PIL subsystem services.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

extern hyp_syscall_entry_t  hyp_syscall_entry_pil_init_image_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_auth_reset_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_mem_area_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_unlock_area_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_supported_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_mandated_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_set_state_syscall;

/* 0x85759598 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_init_image_syscall = { .smc_id = 0x2000201, .param_id = 0x82, .func = pil_init_image_syscall };

/* 0x857595b0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_auth_reset_syscall = { .smc_id = 0x2000205, .param_id = 1, .func = pil_auth_reset_syscall };

/* 0x857595c8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_mem_area_syscall = { .smc_id = 0x2000202, .param_id = 3, .func = pil_mem_area_syscall };

/* 0x857595e0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_unlock_area_syscall = { .smc_id = 0x2000206, .param_id = 1, .func = pil_unlock_area_syscall };

/* 0x857595f8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_supported_syscall = { .smc_id = 0x2000207, .param_id = 1, .func = pil_is_subsystem_supported_syscall };

/* 0x85759610 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_mandated_syscall = { .smc_id = 0x2000208, .param_id = 1, .func = pil_is_subsystem_mandated_syscall };

/* 0x85759628 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_pil_set_state_syscall = { .smc_id = 0x200010a, .param_id = 2, .func = pil_set_state_syscall };
