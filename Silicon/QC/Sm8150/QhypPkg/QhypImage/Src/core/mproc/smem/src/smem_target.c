/** @file
  QHYP port of core/mproc/smem/src/smem_target.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMEM target layer: the target info block left by boot (SMEM base, size,
  item count) and the TCSR hardware mutexes.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define HYP_LOG_FATAL  4u

//
// 'SIII': marks a valid SMEM target info block.
//
#define SMEM_TARG_INFO_IDENTIFIER  0x49494953u

//
// TCSR mutex values: the hypervisor's lock owner id, and free.
//
#define SMEM_SPINLOCK_PID_HYP  10u
#define SMEM_SPINLOCK_FREE     0u

//
// Data
//

/* 0x85776fc8 HYP_RW */
uint64  smem_targ_info_addr;

/* 0x85776fd0 HYP_RW */
smem_targ_info_type  *smem_targ_info_ptr;

/* 0x85776fd8 HYP_RW */
volatile uint32  *smem_targ_mutex_reg_addrs[8];

/* 0x85777018 HYP_RW */
volatile uint32  *smem_targ_wonce_reg_addrs[2];

//
// Code
//

/**
  Physical base of SMEM.

  Original: 0x8572e1ac
**/
uint8 *
smem_targ_base_addr_get (
  void
  )
{
  uint8  *base_addr;

  base_addr = (uint8 *)smem_targ_info_ptr->smem_base_phys_addr;

  return base_addr;
}

/**
  Size of SMEM.

  Original: 0x8572e1bc
**/
uint32
smem_targ_size_get (
  void
  )
{
  uint32  smem_size;

  smem_size = smem_targ_info_ptr->smem_size;

  return smem_size;
}

/**
  Number of SMEM items (SMEM_INVALID when boot left it at 0).

  Original: 0x8572e1cc
**/
uint16
smem_targ_max_items_get (
  void
  )
{
  uint16  max_items;

  max_items = smem_targ_info_ptr->smem_max_items;
  if (max_items == 0) {
    max_items = SMEM_INVALID;
  }

  return max_items;
}

/**
  Take a TCSR mutex: write the owner id until it reads back.

  Original: 0x8572e1e8
**/
void
smem_targ_spin_lock (
  uint8  lock
  )
{
  if (smem_targ_spin_lock_get (lock) != SMEM_SPINLOCK_PID_HYP) {
    do {
      *smem_targ_mutex_reg_addrs[lock] = SMEM_SPINLOCK_PID_HYP;
    } while (*smem_targ_mutex_reg_addrs[lock] != SMEM_SPINLOCK_PID_HYP);
  }
}

/**
  Release a TCSR mutex, logging if the hypervisor did not hold it.

  Original: 0x8572e234
**/
void
smem_targ_spin_unlock (
  uint8  lock
  )
{
  uint32  spinlock_value;

  spinlock_value = smem_targ_spin_lock_get (lock);
  if (spinlock_value != SMEM_SPINLOCK_PID_HYP) {
    hyp_log (HYP_LOG_FATAL, "Unexpected mutex value %d. Expected %d.", spinlock_value, SMEM_SPINLOCK_PID_HYP);
  }

  *smem_targ_mutex_reg_addrs[lock] = SMEM_SPINLOCK_FREE;
}

/**
  Current value of a TCSR mutex.

  Also inlined into smem_targ_spin_lock and smem_targ_spin_unlock in stock.

  Original: 0x8572e21c
**/
__attribute__ ((always_inline)) uint32
smem_targ_spin_lock_get (
  uint8  lock
  )
{
  return *smem_targ_mutex_reg_addrs[lock];
}

/**
  Resolve the TCSR mutex and write-once registers from the target tables,
  then map the SMEM target info block whose address the boot loader left
  in the two write-once registers.

  Original: 0x8572e284
**/
void
smem_targ_init (
  void
  )
{
  uint32  idx;
  uint32  targ_info_identifier;

  if (smem_targ_info_ptr != NULL) {
    return;
  }

  for (idx = 0; idx < ARRAY_SIZE (smem_targ_mutex_reg_addrs); idx++) {
    smem_targ_mutex_reg_addrs[idx] =
      (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_mutex_reg_offsets[idx]);
  }

  smem_targ_wonce_reg_addrs[0] =
    (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_wonce_reg_offsets[0]);
  smem_targ_wonce_reg_addrs[1] =
    (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_wonce_reg_offsets[1]);

  smem_targ_info_addr = *smem_targ_wonce_reg_addrs[0] | ((uint64)*smem_targ_wonce_reg_addrs[1] << 32);

  smem_targ_info_ptr = (smem_targ_info_type *)smem_os_map_memory_va ((void *)smem_targ_info_addr, sizeof (smem_targ_info_type));
  if (smem_targ_info_ptr == NULL) {
    hyp_log (HYP_LOG_FATAL, "SMEM Target info addr=0x%08X memory mapping failed.", smem_targ_info_addr);
    return;
  }

  targ_info_identifier = smem_targ_info_ptr->identifier;
  if (targ_info_identifier != SMEM_TARG_INFO_IDENTIFIER) {
    hyp_log (HYP_LOG_FATAL, "SMEM Target info is not present.");
  }
}
