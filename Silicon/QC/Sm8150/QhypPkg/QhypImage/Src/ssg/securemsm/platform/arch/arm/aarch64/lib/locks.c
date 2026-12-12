/** @file
  QHYP port of ssg/securemsm/platform/arch/arm/aarch64/lib/locks.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85725e18
int
spinlock_init (
  spinlock_t  *lock
  )
{
  if (!lock) {
    return -2129657755;
  }

  memset (lock, 0, sizeof (spinlock_t));
  return 0;
}

// Original: 0x85725e48
int
spinlock_obtain (
  spinlock_t  *lock
  )
{
  int     logical_cpu_num;
  uint64  v;
  int     result;

  logical_cpu_num = cpu_get_logical_cpu_num ();
  if (!lock) {
    return -2129657754;
  }

  v      = (uint32)(logical_cpu_num + 1);
  result = 0;
  do {
    while (__ldaxr ((uint64 *)&lock->lock)) {
    }
  } while (__stlxr (v, (uint64 *)&lock->lock));

  __dmb (0xFu);
  return result;
}

// Original: 0x85725e98
int
spinlock_release (
  spinlock_t  *lock
  )
{
  int  ret;

  if (!lock) {
    return -2129657753;
  }

  ret = 0;
  __dmb (0xFu);
  lock->lock = 0;
  __dmb (0xFu);
  return ret;
}

// Original: 0x85725ec0
_Bool
spinlock_is_mine (
  spinlock_t  *lock
  )
{
  int  logical_cpu_num;

  logical_cpu_num = cpu_get_logical_cpu_num ();
  return lock && logical_cpu_num + 1 == (uint32)lock->lock;
}
