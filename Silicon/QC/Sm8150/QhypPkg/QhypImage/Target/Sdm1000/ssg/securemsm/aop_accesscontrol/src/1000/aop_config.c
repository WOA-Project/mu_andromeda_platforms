/** @file
  QHYP port of ssg/securemsm/aop_accesscontrol/src/1000/aop_config.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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

// Original: 0x857396e4
void
aop_accesscontrol_tgt_init (
  void
  )
{
  if ((LOBYTE (aop_ipa_info_list[0].IPAaddr)
       | (uint16)(BYTE1 (aop_ipa_info_list[0].IPAaddr) << 8)
       | ((uint16)(BYTE2 (aop_ipa_info_list[0].IPAaddr) | (BYTE3 (aop_ipa_info_list[0].IPAaddr) << 8)) << 16)
       | ((uint64)((uint16)(BYTE4 (aop_ipa_info_list[0].IPAaddr)
                            | (BYTE5 (aop_ipa_info_list[0].IPAaddr) << 8))
                   | ((uint16)(BYTE6 (aop_ipa_info_list[0].IPAaddr)
                               | (HIBYTE (aop_ipa_info_list[0].IPAaddr) << 8)) << 16)) << 32)) != (*(volatile uint32 *)0xC3F000CULL))
  {
    aop_ipa_info_list[0].IPAaddr = 2250108928LL;
    aop_ipa_info_list[0].IPAsize = 0x20000;
  }
}
