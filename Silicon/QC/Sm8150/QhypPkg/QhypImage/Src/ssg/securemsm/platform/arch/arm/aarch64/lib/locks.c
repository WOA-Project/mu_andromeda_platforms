/** @file
  QHYP port of ssg/securemsm/platform/arch/arm/aarch64/lib/locks.c (SC8180X hyp.elf, TZ.XF.5.7).

  Spinlocks: init, obtain, release and ownership check.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define SPINLOCK_E_INIT_NULL     ((int)0x81100065u)
#define SPINLOCK_E_OBTAIN_NULL   ((int)0x81100066u)
#define SPINLOCK_E_RELEASE_NULL  ((int)0x81100067u)

//
// Code
//

/**
  Initialize a spinlock to the unlocked state.

  @return 0, or SPINLOCK_E_INIT_NULL if lock is NULL.

  Original: 0x85725e18
**/
int
spinlock_init (
  spinlock_t  *lock
  )
{
  if (lock == NULL) {
    return SPINLOCK_E_INIT_NULL;
  }

  memset (lock, 0, sizeof (spinlock_t));

  return 0;
}

/**
  Spin until the lock is taken. The lock word holds the owner's logical CPU
  number plus one, so that 0 means free.

  @return 0, or SPINLOCK_E_OBTAIN_NULL if lock is NULL.

  Original: 0x85725e48
**/
int
spinlock_obtain (
  spinlock_t  *lock
  )
{
  uintptr_t  cpu_num;
  uintptr_t  lock_status;

  cpu_num = cpu_get_logical_cpu_num ();

  if (lock == NULL) {
    return SPINLOCK_E_OBTAIN_NULL;
  }

  lock_status = (uint32)(cpu_num + 1);

  do {
    while (__ldaxr ((uint64 *)&lock->lock)) {
    }
  } while (__stlxr (lock_status, (uint64 *)&lock->lock));

  __dmb (0xFu);

  return 0;
}

/**
  Release the lock.

  @return 0, or SPINLOCK_E_RELEASE_NULL if lock is NULL.

  Original: 0x85725e98
**/
int
spinlock_release (
  spinlock_t  *lock
  )
{
  if (lock == NULL) {
    return SPINLOCK_E_RELEASE_NULL;
  }

  __dmb (0xFu);
  lock->lock = 0;
  __dmb (0xFu);

  return 0;
}

/**
  @return TRUE if the current CPU holds the lock.

  Original: 0x85725ec0
**/
_Bool
spinlock_is_mine (
  spinlock_t  *lock
  )
{
  uint32_t  me;

  me = cpu_get_logical_cpu_num ();

  return (lock != NULL) && ((me + 1) == (uint32)lock->lock);
}
