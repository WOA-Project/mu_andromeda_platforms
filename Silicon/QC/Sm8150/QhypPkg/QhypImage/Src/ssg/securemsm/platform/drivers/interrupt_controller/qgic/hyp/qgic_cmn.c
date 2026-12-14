/** @file
  QHYP port of ssg/securemsm/platform/drivers/interrupt_controller/qgic/hyp/qgic_cmn.c (SC8180X hyp.elf, TZ.XF.5.7).

  Conversion between GIC interrupt types and CPU exception masks.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Convert a CPU exception mask (DAIF bits) to interrupt types.

  Original: 0x85725efc
**/
uint32_t
ic_cpu_exp_mask_to_int_type (
  uint32_t  exp_mask
  )
{
  return (exp_mask >> 5) & 0xC;
}

/**
  Convert interrupt types to a CPU exception mask (DAIF bits).

  Original: 0x85725f08
**/
uint32_t
ic_int_type_to_cpu_exp_mask (
  uint32_t  int_type
  )
{
  return (32 * int_type) & 0x180;
}
