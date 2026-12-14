/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_util.c (SC8180X hyp.elf, TZ.XF.5.7).

  Secure physical timer helpers: QTimer counter reads and uptime in
  microseconds and seconds.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* No address: declared in the stock debug info, not placed in the image. */
uint32  pt_freeze_state;

//
// Code
//

/**
  Read the 64-bit QTimer count (CNTPCT, frame at 0x17C23000).

  Original: 0x857174b0
**/
uint64
hyp_read_cntps_val (
  void
  )
{
  return (*(volatile uint32 *)0x17C23000ULL) | ((uint64)(*(volatile uint32 *)0x17C23004ULL) << 32);
}

/**
  Convert 19.2 MHz QTimer ticks to microseconds.

  Original: 0x857174dc
**/
uint64
hyp_ticks_to_us_qtimer (
  uint64  ticks
  )
{
  return 10 * ticks / 0xC0;
}

/**
  Microseconds since the QTimer started.

  Original: 0x857174f8
**/
uint64
hyp_get_uptime_usecs (
  void
  )
{
  return 10 * ((*(volatile uint32 *)0x17C23000ULL) | ((uint64)(*(volatile uint32 *)0x17C23004ULL) << 32)) / 0xC0;
}

/**
  Seconds since the QTimer started (count / 19 200 000).

  Original: 0x8571753c
**/
uint64
hyp_get_uptime_secs (
  void
  )
{
  return (uint64)(((((5 * ((*(volatile uint32 *)0x17C23000ULL) | ((uint64)(*(volatile uint32 *)0x17C23004ULL) << 32))) >> 11) & 0xFFFFFFFFFFFFFLL)
                   * (__uint128_t)0xB2F4FC0794909uLL) >> 64) >> 3;
}
