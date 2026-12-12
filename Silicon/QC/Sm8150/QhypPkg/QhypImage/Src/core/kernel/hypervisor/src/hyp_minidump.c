/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_minidump.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* No address: declared in the stock debug info, not placed in the image. */
static uint32  hyp_add_minidump_region_seq_num;

/* No address: declared in the stock debug info, not placed in the image. */
md_hyp_info_type  g_hyp_md_info;

/* No address: declared in the stock debug info, not placed in the image. */
md_ss_region  mdssreg[1];
