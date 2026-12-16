/** @file
  QHYP port of core/systemdebug/sysdbg/hyp/src/target/sdm855/dcc_lists_cfg.c (SM8150 hyp.elf, TZ.XF.5.7): data only.

  DCC linked-list configuration and lock register offsets.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x85771880 HYP_RW */
uint32  DCC_LL_CONFIGn[6] = { 0x10a2020, 0x10a20a0, 0x10a2120, 0x10a21a0, 0x10a2220, 0x10a22a0 };

/* 0x857718a0 HYP_RW */
uint32  DCC_LL_LOCKn[6] = { 0x10a201c, 0x10a209c, 0x10a211c, 0x10a219c, 0x10a221c, 0x10a229c };