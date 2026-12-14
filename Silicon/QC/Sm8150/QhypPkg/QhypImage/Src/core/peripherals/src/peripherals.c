/** @file
  QHYP port of core/peripherals/src/peripherals.c (SC8180X hyp.elf, TZ.XF.5.7).

  Registration of the peripheral (subsystem) callbacks with PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Find the PIL subsystem descriptor for an image ID, or NULL.

  Original: 0x85720c50
**/
PILSubsys *
peripheral_register (
  tz_pil_proc_e_type  subsys
  )
{
  int  i;

  for (i = 0; i < subsys_info_size; i++) {
    if (PILSubsys_getImageID (&subsys_info[i]) == subsys) {
      return &subsys_info[i];
    }
  }

  return NULL;
}
