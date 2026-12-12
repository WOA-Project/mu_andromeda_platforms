/** @file
  QHYP port of core/mproc/smem/src/spinlock_stubs.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMEM spinlock stubs: the hypervisor does not take the SMEM hardware
  spinlocks.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Initializes the SMEM spinlocks.

  Original: 0x8572e43c
**/
void
smem_spin_lock_init (
  void
  )
{
}

/**
  Acquires an SMEM spinlock.

  Original: 0x8572e440
**/
void
smem_spin_lock (
  uint8  lock
  )
{
}

/**
  Releases an SMEM spinlock.

  Original: 0x8572e444
**/
void
smem_spin_unlock (
  uint8  lock
  )
{
}

/**
  Releases every SMEM spinlock held by host.

  Original: 0x8572e448
**/
void
smem_spin_locks_clear (
  smem_host_type  host
  )
{
}
