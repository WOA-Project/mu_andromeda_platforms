/**
  Destroys the PIL environment state; nothing to release.

  Original: 0x85725138
**/
void
pil_env_state_vars_dtor (
  pil_env_state_t  *env_state
  )
{
}

/** @file
  QHYP port of ssg/securemsm/pil/src/img/hyp/pil_env.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8572513c
int
PIL_authImage (
  _PIL        *subsys,
  const void  *image_buf,
  const void  *buf,
  size_t      sz
  )
{
  return 0;
}

// Original: 0x85725144
int
PIL_verifySegments (
  _PIL  *me
  )
{
  return 0;
}
