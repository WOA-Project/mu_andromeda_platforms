/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_nonlocktable.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  SMC IDs that the dispatcher handles without taking the global SMC lock.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x85741f08 HYP_CODE1 */
const uint32  hyp_nonlocking_smcid[32] = {
  0x2000601,
  0x2000102,
  0x4000000,
  0x400000a,
  0x4000001,
  0x4000003,
  0x4000002,
  0x4000004,
  0x4000005,
  0x4000006,
  0x4000007,
  0x4000008,
  0x4000009,
  0x400000b,
  0x400000c,
  0x2000305,
  0x2000310,
  0x4000020,
  0x2000112,
  0x2000501,
  0x2000502,
  0x2000902,
  5,
  0x2000109,
  0x400000f,
  0x4000013,
  0x4000014,
  0x2001502,
  0x2001503,
  0x2000c1f,
  0x7fff
};
