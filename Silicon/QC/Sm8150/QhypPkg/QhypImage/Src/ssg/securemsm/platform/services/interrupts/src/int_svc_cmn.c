/** @file
  QHYP port of ssg/securemsm/platform/services/interrupts/src/int_svc_cmn.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85725f14
uint32_t
int_mask_at_cpu (
  uint32_t  int_type
  )
{
  short  ic_int_type_to_cpu_exp_mask2;

  ic_int_type_to_cpu_exp_mask2 = ic_int_type_to_cpu_exp_mask (int_type);
  return cpu_exp_mask (ic_int_type_to_cpu_exp_mask2);
}

// Original: 0x85725f28
uint32_t
int_unmask_at_cpu (
  uint32_t  int_type
  )
{
  short  ic_int_type_to_cpu_exp_mask2;

  ic_int_type_to_cpu_exp_mask2 = ic_int_type_to_cpu_exp_mask (int_type);
  return cpu_exp_unmask (ic_int_type_to_cpu_exp_mask2);
}

/**
  Restores the CPU exception mask state saved by the matching disable.

  Original: 0x85725f3c
**/
void
int_restore_at_cpu (
  uint32_t  prev_state
  )
{
  cpu_exp_state_restore (prev_state);
}

// Original: 0x85725f40
uint32_t
int_get_pend_state_at_cpu (
  void
  )
{
  uint32_t  pend_state;

  pend_state = cpu_exp_get_pend_state ();
  return ic_cpu_exp_mask_to_int_type (pend_state);
}
