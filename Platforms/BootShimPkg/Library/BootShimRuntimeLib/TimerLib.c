/** @file
  TimerLib for BootShim, on the ARM generic timer (CNTPCT_EL0). No
  constructor: the frequency is read from CNTFRQ_EL0 on each use.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/TimerLib.h>

//
// Generic timer frequency to assume if CNTFRQ_EL0 was left at 0 (XO clock).
//
#define DEFAULT_TIMER_FREQUENCY  19200000ULL

STATIC
UINT64
TimerFrequency (
  VOID
  )
{
  UINT64  Frequency;

  __asm__ __volatile__ ("mrs %0, cntfrq_el0" : "=r" (Frequency));
  return (Frequency != 0) ? Frequency : DEFAULT_TIMER_FREQUENCY;
}

UINT64
EFIAPI
GetPerformanceCounter (
  VOID
  )
{
  UINT64  Counter;

  __asm__ __volatile__ ("isb; mrs %0, cntpct_el0" : "=r" (Counter) : : "memory");
  return Counter;
}

UINT64
EFIAPI
GetPerformanceCounterProperties (
  OUT UINT64  *StartValue  OPTIONAL,
  OUT UINT64  *EndValue    OPTIONAL
  )
{
  if (StartValue != NULL) {
    *StartValue = 0;
  }

  if (EndValue != NULL) {
    *EndValue = MAX_UINT64;
  }

  return TimerFrequency ();
}

UINT64
EFIAPI
GetTimeInNanoSecond (
  IN UINT64  Ticks
  )
{
  UINT64  Frequency;

  Frequency = TimerFrequency ();
  return (Ticks / Frequency) * 1000000000ULL +
         ((Ticks % Frequency) * 1000000000ULL) / Frequency;
}

STATIC
VOID
DelayTicks (
  IN UINT64  Ticks
  )
{
  UINT64  Start;

  Start = GetPerformanceCounter ();
  while (GetPerformanceCounter () - Start < Ticks) {
  }
}

UINTN
EFIAPI
MicroSecondDelay (
  IN UINTN  MicroSeconds
  )
{
  DelayTicks ((TimerFrequency () * MicroSeconds + 999999ULL) / 1000000ULL);
  return MicroSeconds;
}

UINTN
EFIAPI
NanoSecondDelay (
  IN UINTN  NanoSeconds
  )
{
  DelayTicks ((TimerFrequency () * NanoSeconds + 999999999ULL) / 1000000000ULL);
  return NanoSeconds;
}
