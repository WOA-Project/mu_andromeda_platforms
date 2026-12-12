/** @file
  QHYP port of core/mproc/smem/src/smem_target.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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
// 'SIII': marks a valid SMEM target info block.
//
#define SMEM_TARG_INFO_IDENTIFIER  0x49494953u

//
// Code
//

// Original: 0x8572e1ac
uint8 *
smem_targ_base_addr_get (
  void
  )
{
  return (uint8 *)smem_targ_info_ptr->smem_base_phys_addr;
}

// Original: 0x8572e1bc
uint32
smem_targ_size_get (
  void
  )
{
  return smem_targ_info_ptr->smem_size;
}

// Original: 0x8572e1cc
uint16
smem_targ_max_items_get (
  void
  )
{
  if (smem_targ_info_ptr->smem_max_items) {
    return smem_targ_info_ptr->smem_max_items;
  } else {
    return 498;
  }
}

// Original: 0x8572e1e8
void
smem_targ_spin_lock (
  uint8  lock
  )
{
  volatile uint32  *i;

  for (i = smem_targ_mutex_reg_addrs[lock]; *i != 10; *i = 10) {
  }
}

// Original: 0x8572e21c
uint32
smem_targ_spin_lock_get (
  uint8  lock
  )
{
  return *smem_targ_mutex_reg_addrs[lock];
}

// Original: 0x8572e234
void
smem_targ_spin_unlock (
  uint8  lock
  )
{
  int64            value;
  volatile uint32  *ptr;

  value = lock;
  ptr   = smem_targ_mutex_reg_addrs[lock];
  if (*ptr != 10) {
    hyp_log (4u, "Unexpected mutex value %d. Expected %d.", *ptr, 10);
    ptr = smem_targ_mutex_reg_addrs[value];
  }

  *ptr = 0;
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
  uint32               i;
  smem_targ_info_type  *info;

  if (smem_targ_info_ptr) {
    return;
  }

  for (i = 0; i < ARRAY_SIZE (smem_targ_mutex_reg_addrs); i++) {
    smem_targ_mutex_reg_addrs[i] =
      (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_mutex_reg_offsets[i]);
  }

  smem_targ_wonce_reg_addrs[0] =
    (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_wonce_reg_offsets[0]);
  smem_targ_wonce_reg_addrs[1] =
    (volatile uint32 *)(uint64)(smem_targ_hwio_tcsr_base + smem_targ_hwio_wonce_reg_offsets[1]);

  smem_targ_info_addr = *smem_targ_wonce_reg_addrs[0] | ((uint64)*smem_targ_wonce_reg_addrs[1] << 32);
  info                = (smem_targ_info_type *)smem_os_map_memory_va ((void *)smem_targ_info_addr, sizeof (smem_targ_info_type));
  smem_targ_info_ptr  = info;
  if (!info) {
    hyp_log (4u, "SMEM Target info addr=0x%08X memory mapping failed.", smem_targ_info_addr);
    return;
  }

  if (info->identifier != SMEM_TARG_INFO_IDENTIFIER) {
    hyp_log (4u, "SMEM Target info is not present.");
  }
}
