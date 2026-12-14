/** @file
  QHYP port of core/systemdrivers/busywait/src/busywait_qtimer_nondal.c (SC8180X hyp.elf, TZ.XF.5.7).

  Busy wait in microseconds on the QTimer counter.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// QTimer frame 0 physical count (low word) and its rate.
//
#define QTIMER_CNTPCT_LO  (*(volatile uint32 *)0x17C25000ULL)
#define QTIMER_FREQ_KHZ   19200ULL

//
// QTimer access control: frame 2 access rights.
//
#define QTIMER_AC_CNTACR2     (*(volatile uint32 *)0x17C20048ULL)
#define QTIMER_AC_CNTACR_ALL  0x3Fu

//
// Code
//

/**
  Open QTimer frame 2 to the non-secure world: grant every access right in
  its CNTACR.

  Original: 0x8573177c
**/
void
busywait_init (
  void
  )
{
  QTIMER_AC_CNTACR2 = QTIMER_AC_CNTACR_ALL;
}

/**
  Spin for at least pause_time_us microseconds on the 19.2 MHz QTimer.

  The tick count is (us * 19200 / 8) / 125, i.e. us * 19.2. The 32-bit
  counter difference is unsigned, so a counter wrap is handled.

  Original: 0x85731790
**/
void
busywait (
  uint32  pause_time_us
  )
{
  uint32  start_count;
  uint64  delay_ticks;

  delay_ticks = (((uint64)pause_time_us * QTIMER_FREQ_KHZ) >> 3) / 125;
  start_count = QTIMER_CNTPCT_LO;
  while (delay_ticks > (uint32)(QTIMER_CNTPCT_LO - start_count)) {
  }
}
