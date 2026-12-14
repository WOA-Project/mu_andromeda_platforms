/** @file
  QHYP port of ssg/securemsm/aop_accesscontrol/src/1000/aop_config.c (SC8180X hyp.elf, TZ.XF.5.7).

  AOP access control: the AOP memory region and the VMs it is shared with.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define AOP_CMD_DB_ADDR_REG      0x0C3F000Cu /* AOP message RAM: published command DB address */
#define AOP_CMD_DB_DEFAULT_ADDR  0x861DF000u
#define AOP_CMD_DB_SIZE          0x20000u

//
// Data
//

/* 0x85774950 HYP_RW */
hyp_memprot_ipa_info_t  aop_ipa_info_list[1] = {
  { .IPAaddr = 0x85f20000ULL, .IPAsize = 0x20000 }
};

/* 0x85774960 HYP_RW */
hyp_memprot_dstVM_perm_info_t  aop_dest_list[9] = {
  { .dstVM = 1,    .dstVMperm = 4 },
  { .dstVM = 0xf,  .dstVMperm = 4 },
  { .dstVM = 2,    .dstVMperm = 4 },
  { .dstVM = 5,    .dstVMperm = 4 },
  { .dstVM = 3,    .dstVMperm = 4 },
  { .dstVM = 6,    .dstVMperm = 4 },
  { .dstVM = 0x1a, .dstVMperm = 4 },
  { .dstVM = 0x1e, .dstVMperm = 4 },
  { .dstVM = 0x16, .dstVMperm = 4 }
};

/* 0x85774a38 HYP_RW */
uint32  uNumDestinations_aop = 9;

/* 0x85774a3c HYP_RW */
uint32  uNumMappings_aop = 1;

//
// Code
//

/**
  Points the AOP region at the command DB that AOP publishes, falling back to
  the default location when it moved.

  As in stock, the default address is used whenever the published one
  differs from the current entry.

  Original: 0x857396e4
**/
void
aop_accesscontrol_tgt_init (
  void
  )
{
  uint64  cmd_db_addr;

  cmd_db_addr = *(volatile uint32 *)(uintptr_t)AOP_CMD_DB_ADDR_REG;

  if (aop_ipa_info_list[0].IPAaddr != cmd_db_addr) {
    aop_ipa_info_list[0].IPAaddr = AOP_CMD_DB_DEFAULT_ADDR;
    aop_ipa_info_list[0].IPAsize = AOP_CMD_DB_SIZE;
  }
}
