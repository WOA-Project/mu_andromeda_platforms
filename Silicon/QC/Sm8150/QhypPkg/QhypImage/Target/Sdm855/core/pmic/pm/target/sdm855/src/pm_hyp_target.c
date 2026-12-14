/** @file
  QHYP port of core/pmic/pm/target/sdm855/src/pm_hyp_target.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  PMIC peripherals that the secure UI takes away from HLOS on this target.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x857725ec HYP_RW */
static pm_sui_periph_type  sui_periph_data[] = {
  { .sid = 5, .periph = 0xd8 },
  { .sid = 5, .periph = 0xd9 },
  { .sid = 5, .periph = 0xdc },
  { .sid = 5, .periph = 0xde },
  { .sid = 5, .periph = 0xe0 },
  { .sid = 5, .periph = 0xec },
};

//
// Code
//

/**
  Original: (SM8150: 0x85730b7c, no stock symbol)
**/
const pm_sui_periph_type *
pm_get_sui_periph_data (
  uint32  *count
  )
{
  *count = sizeof (sui_periph_data) / sizeof (sui_periph_data[0]);
  return sui_periph_data;
}
