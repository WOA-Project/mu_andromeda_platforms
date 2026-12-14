/** @file
  QHYP port of core/peripherals/src/video/video_syscall.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Syscall table entry for video_set_va_ranges.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

extern hyp_syscall_entry_t  hyp_syscall_entry_video_set_va_ranges;

/* 0x85759508 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_video_set_va_ranges = { .smc_id = 0x2000c08, .param_id = 4, .func = video_set_va_ranges };
