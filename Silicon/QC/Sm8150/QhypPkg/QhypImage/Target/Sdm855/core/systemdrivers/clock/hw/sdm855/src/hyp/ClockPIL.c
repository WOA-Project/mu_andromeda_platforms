/** @file
  QHYP port of core/systemdrivers/clock/hw/sdm855/src/hyp/ClockPIL.c (SM8150 hyp.elf, TZ.XF.5.2.2).

  Clock and reset sequences for the peripheral processors brought up by the
  PIL (LPASS, SSC, SPSS, Turing/CDSP).

  The register accesses follow stock exactly, including the reads stock
  performs and discards: the HW_CTL test of branches without HW_CTL, and
  field writes that cover a whole register.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define HWIO_REG(addr)  (*(volatile uint32 *)(uintnt)(addr))

//
// Read-modify-write: keep the bits in keep, then OR in val.
//
#define CLOCK_PIL_RMW(addr, keep, val)  HWIO_REG (addr) = (HWIO_REG (addr) & (keep)) | (val)

//
// Field write covering the whole register: the current value is read and
// discarded.
//
#define CLOCK_PIL_OUTF(addr, val)  HWIO_REG (addr) = (HWIO_REG (addr) & 0) | (val)

//
// Branch clock control register (CBCR) bits.
//
#define CLOCK_CBCR_CLK_ENABLE  0x1
#define CLOCK_CBCR_HW_CTL      0x2
#define CLOCK_CBCR_NO_HW_CTL   0x0           // branch without HW_CTL
#define CLOCK_CBCR_CLK_OFF     0x80000000

//
// Timeouts: branch enable (us, polled every 1 us), Q6 core start (polled
// every 5 us), and bus halt acknowledge (polled every 5 us).
//
#define CLOCK_PIL_CLK_TIMEOUT      500
#define CLOCK_Q6_SEQUENCE_TIMEOUT  200000
#define CLOCK_Q6_ACK_TIMEOUT       200000

//
// Enable a branch clock (keep: the register bits preserved by the write) and,
// unless it is under hardware control, wait for CLK_OFF to clear. Returns
// FALSE from the calling function on timeout.
//
#define CLOCK_PIL_ENABLE_BRANCH(addr, keep, hwctl)                           \
  CLOCK_PIL_RMW (addr, keep, CLOCK_CBCR_CLK_ENABLE);                         \
  if ((HWIO_REG (addr) & (hwctl)) == 0) {                                    \
    uint32  maxDelay = CLOCK_PIL_CLK_TIMEOUT;                                \
    while ((HWIO_REG (addr) & CLOCK_CBCR_CLK_OFF) != 0) {                    \
      busywait (1);                                                          \
      if (--maxDelay == 0) {                                                 \
        return FALSE;                                                        \
      }                                                                      \
    }                                                                        \
  }

/* 0x858bb480 HYP_ZI */
static ChipInfoVersionType  eChipInfoVersion;

//
// Code
//

/**
  LPASS: enable the Q6 and LPASS core clocks.
  Inlined into Clock_SetupProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Setup_LPASSProcessor (
  void
  )
{
  CLOCK_PIL_ENABLE_BRANCH (0x0014700C, 0x80100006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x17014098, 0x80000002, CLOCK_CBCR_HW_CTL);

  HWIO_REG (0x17014004) = 0;
  HWIO_REG (0x17014000) = 1;

  while ((HWIO_REG (0x17014000) & 1) != 0) {
    busywait (1);
  }

  CLOCK_PIL_ENABLE_BRANCH (0x17033000, 0x80000002, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x17026000, 0x80000002, CLOCK_CBCR_HW_CTL);

  CLOCK_PIL_RMW (0x17300038, 0x80000000, 1);
  CLOCK_PIL_RMW (0x1730003C, 0x80000000, 1);
  CLOCK_PIL_RMW (0x17300020, 0x80000000, 1);
  CLOCK_PIL_RMW (0x1701E000, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x17017018, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x17018018, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x17016098, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x17049000, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x17049004, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x1704E014, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x1704E018, 0x80007F03, 0x10);
  CLOCK_PIL_RMW (0x1700B000, 0xF8FF0FFF, 0x5000);

  return TRUE;
}

/**
  SSC: enable the SSC clocks, reset the SSC bus and Q6, and enable the Q6
  core clocks.
  Inlined into Clock_SetupProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Setup_SSCProcessor (
  void
  )
{
  uint32  nQ6DbgVal;
  uint32  nMpmRegVal;

  if ((HWIO_REG (0x00163014) & CLOCK_CBCR_CLK_OFF) != 0) {
    CLOCK_PIL_RMW (0x00163014, 0x80000004, CLOCK_CBCR_CLK_ENABLE);
  }

  CLOCK_PIL_ENABLE_BRANCH (0x00163008, 0x80107FF6, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00163004, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x0016300C, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00163010, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x02B1902C, 0x80000006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x02B19028, 0x80000006, CLOCK_CBCR_HW_CTL);

  nQ6DbgVal = HWIO_REG (0x02400018);
  HWIO_REG (0x00163020) = 0;
  busywait (250);
  CLOCK_PIL_RMW (0x02B05020, 3, 0);
  CLOCK_PIL_RMW (0x02B05014, 3, 0);
  CLOCK_PIL_RMW (0x02B05018, 3, 0);
  CLOCK_PIL_RMW (0x02B0501C, 3, 0);
  busywait (200);
  HWIO_REG (0x00163020) = 1;
  busywait (200);

  nMpmRegVal            = HWIO_REG (0x0C240008);
  nMpmRegVal           &= ~0x80000000;
  HWIO_REG (0x0C240008) = nMpmRegVal;

  CLOCK_PIL_OUTF (0x00163020, 0);
  busywait (200);
  HWIO_REG (0x0C2D1000) = 1;
  busywait (100);
  HWIO_REG (0x0C2D1000) = 0;
  busywait (100);

  CLOCK_PIL_ENABLE_BRANCH (0x02B1902C, 0x80000006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x02B19028, 0x80000006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x02B1A008, 0x80007FF4, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x02B1A010, 0x80000004, CLOCK_CBCR_NO_HW_CTL);

  CLOCK_PIL_RMW (0x02400038, 0x80000000, 1);
  CLOCK_PIL_RMW (0x0240003C, 0x80000000, 1);
  HWIO_REG (0x02400018) = nQ6DbgVal & 0xFFFF0002;
  CLOCK_PIL_RMW (0x02400020, 0x80000000, 1);
  HWIO_REG (0x0C240008) |= 4;
  CLOCK_PIL_RMW (0x02B1F008, 0x80000001, 4);
  CLOCK_PIL_RMW (0x02B1F00C, 0x80000003, 4);
  CLOCK_PIL_OUTF (0x02B1F000, 0);

  return TRUE;
}

/**
  SPSS: enable the SPSS clocks.
  Inlined into Clock_SetupProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Setup_SPSSProcessor (
  void
  )
{
  uint32  nVal;

  CLOCK_PIL_ENABLE_BRANCH (0x00172024, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00172008, 0x80100006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x0017200C, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00172000, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00172018, 0x80000004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00172004, 0x80100004, CLOCK_CBCR_NO_HW_CTL);

  nVal                  = HWIO_REG (0x01881018);
  nVal                  = (nVal & 8) | 7;
  HWIO_REG (0x01881018) = nVal;

  return TRUE;
}

/**
  Turing (CDSP): enable the Turing clocks and the Q6 core clocks.
  Inlined into Clock_SetupProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Setup_TURINGProcessor (
  void
  )
{
  CLOCK_PIL_ENABLE_BRANCH (0x00145018, 0x80100006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x0010502C, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00145010, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x00145014, 0x80100004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x08005098, 0x80000004, CLOCK_CBCR_NO_HW_CTL);
  HWIO_REG (0x08005004) &= 0x0011001F;
  CLOCK_PIL_ENABLE_BRANCH (0x08010000, 0x80000004, CLOCK_CBCR_NO_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x08009000, 0x80000006, CLOCK_CBCR_HW_CTL);
  CLOCK_PIL_ENABLE_BRANCH (0x0800B000, 0x80000004, CLOCK_CBCR_NO_HW_CTL);

  CLOCK_PIL_RMW (0x08300038, 0x80000000, 1);
  CLOCK_PIL_RMW (0x0830003C, 0x80000000, 1);
  CLOCK_PIL_RMW (0x08300020, 0x80000000, 1);

  return TRUE;
}

/**
  Turn on the clocks a peripheral processor needs before its image is
  loaded. FALSE if a clock fails to turn on or the processor is unknown.

  Original: 0x85733fec
**/
boolean
Clock_SetupProcessor (
  ClockProcessorType  eProcessorType
  )
{
  boolean  bRetVal;

  bRetVal = FALSE;

  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      bRetVal = Setup_LPASSProcessor ();
      break;

    case CLOCK_PROCESSOR_SSC:
      bRetVal = Setup_SSCProcessor ();
      break;

    case CLOCK_PROCESSOR_SPSS:
      bRetVal = Setup_SPSSProcessor ();
      break;

    case CLOCK_PROCESSOR_TURING:
      bRetVal = Setup_TURINGProcessor ();
      break;

    default:
      break;
  }

  return bRetVal;
}

/**
  SPSS: release the processor.
  Inlined into Clock_EnableProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Enable_SPSSProcessor (
  void
  )
{
  CLOCK_PIL_RMW (0x01881018, 7, 8);
  return TRUE;
}

/**
  Start a peripheral processor. The Q6 start sequences wait up to 1 s for
  the core to report it is running; as in stock, a timeout is not reported.

  Original: 0x85734a78
**/
boolean
Clock_EnableProcessor (
  ClockProcessorType  eProcessorType
  )
{
  uint32   nQ6SequenceTimeout;
  boolean  bRetVal;

  bRetVal            = FALSE;
  nQ6SequenceTimeout = CLOCK_Q6_SEQUENCE_TIMEOUT;

  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      CLOCK_PIL_OUTF (0x17300400, 1);
      HWIO_REG (0x17300404) = 1;

      while (((HWIO_REG (0x17300408) & 1) == 0) && (nQ6SequenceTimeout != 0)) {
        nQ6SequenceTimeout--;
        busywait (5);
      }

      busywait (5);
      bRetVal = TRUE;
      break;

    case CLOCK_PROCESSOR_SSC:
      CLOCK_PIL_OUTF (0x02400400, 1);
      HWIO_REG (0x02400404) = 1;

      while (((HWIO_REG (0x02400408) & 1) == 0) && (nQ6SequenceTimeout != 0)) {
        nQ6SequenceTimeout--;
        busywait (5);
      }

      busywait (5);
      bRetVal = TRUE;
      break;

    case CLOCK_PROCESSOR_SPSS:
      bRetVal = Enable_SPSSProcessor ();
      break;

    case CLOCK_PROCESSOR_TURING:
      CLOCK_PIL_OUTF (0x08300400, 1);
      busywait (5);
      HWIO_REG (0x08300404) = 1;

      while (((HWIO_REG (0x08300408) & 1) == 0) && (nQ6SequenceTimeout != 0)) {
        nQ6SequenceTimeout--;
        busywait (5);
      }

      busywait (5);
      bRetVal = TRUE;
      break;

    default:
      break;
  }

  return bRetVal;
}

/**
  Silicon before v2 needs the subsystem NoC drained around the block reset.
**/
#define CLOCK_PIL_CHIP_V2  0x20000

#define CLOCK_PIL_NOC_TIMEOUT  100

/**
  Wait for every NoC master port of a subsystem to go idle, clear its
  pending transactions and switch the NoC to the halt mode. FALSE when a
  port stays busy.

  Port helper of the sequence stock inlines into every Reset_*Processor.
**/
static inline __attribute__ ((always_inline)) boolean
Clock_PIL_NocHalt (
  uintnt  base
  )
{
  uint32  nPorts;
  uint32  i;
  uint32  nTimeout;

  nPorts = (HWIO_REG (base + 0x1004) >> 8) & 0xF;
  if (nPorts != 0) {
    for (i = 0; i < nPorts; i++) {
      nTimeout = CLOCK_PIL_NOC_TIMEOUT;

      while ((HWIO_REG (base + 0x1300 + i * 0xC8) & 1) != 0) {
        busywait (100);

        if (--nTimeout == 0) {
          return FALSE;
        }
      }
    }

    for (i = 0; i < nPorts; i++) {
      HWIO_REG (base + 0x5504 + i * 0xC8) = 0;
    }
  }

  CLOCK_PIL_RMW (base + 0x4530, ~3u, 2);
  CLOCK_PIL_RMW (base + 0x4534, ~3u, 2);
  busywait (10000);

  return TRUE;
}

/**
  Leave the NoC halt mode entered by Clock_PIL_NocHalt.

  Port helper of the sequence stock inlines into every Reset_*Processor.
**/
static inline __attribute__ ((always_inline)) void
Clock_PIL_NocResume (
  uintnt  base
  )
{
  CLOCK_PIL_RMW (base + 0x4530, ~3u, 0);
  CLOCK_PIL_RMW (base + 0x4534, ~3u, 0);
}

/**
  LPASS: stop the Q6, halt its bus port and pulse the block reset.
  Inlined into Clock_ResetProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Reset_LPASSProcessor (
  void
  )
{
  uint32  nQ6ACKTimeout;

  nQ6ACKTimeout = CLOCK_Q6_ACK_TIMEOUT;
  CLOCK_PIL_OUTF (0x1730001C, 1);
  CLOCK_PIL_RMW (0x0014700C, 0x80100006, 0);

  if (((HWIO_REG (0x01F62010) & 1) != 0) && ((HWIO_REG (0x01F62008) & 1) == 0)) {
    HWIO_REG (0x01F62000) = 1;

    while (((HWIO_REG (0x01F62004) & 1) == 0) && (nQ6ACKTimeout != 0)) {
      busywait (5);
      nQ6ACKTimeout--;
    }

    if (nQ6ACKTimeout != 0) {
      (void)HWIO_REG (0x01F62008);
    }
  }

  if (eChipInfoVersion >= CLOCK_PIL_CHIP_V2) {
    CLOCK_PIL_RMW (0x0B2E0100, 0x3FB, 4);
    HWIO_REG (0x0C2D0000) = 1;
    busywait (200);
    busywait (10000);
    CLOCK_PIL_RMW (0x0B2E0100, 0x3FB, 0);
    HWIO_REG (0x0C2D0000) = 0;

    return TRUE;
  }

  if (!Clock_PIL_NocHalt (0x0B240000)) {
    return FALSE;
  }

  CLOCK_PIL_RMW (0x0B2E0100, 0x3FB, 4);
  HWIO_REG (0x0C2D0000) = 1;
  busywait (200);
  HWIO_REG (0x01F62000) = 0;
  CLOCK_PIL_RMW (0x0B2E0100, 0x3FB, 0);
  Clock_PIL_NocResume (0x0B240000);
  HWIO_REG (0x0C2D0000) = 0;
  busywait (200);

  return TRUE;
}

/**
  SSC: halt the SSC bus port, hold the Q6 and pulse the block reset.
  Inlined into Clock_ResetProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Reset_SSCProcessor (
  void
  )
{
  uint32  nQ6ACKTimeout;
  uint32  nMpmRegVal;

  nQ6ACKTimeout          = CLOCK_Q6_ACK_TIMEOUT;
  HWIO_REG (0x0C240008) &= ~4u;

  if (((HWIO_REG (0x01F66010) & 1) != 0) && ((HWIO_REG (0x01F66008) & 1) == 0)) {
    HWIO_REG (0x01F66000) = 1;

    while (((HWIO_REG (0x01F66004) & 1) == 0) && (nQ6ACKTimeout != 0)) {
      busywait (5);
      nQ6ACKTimeout--;
    }

    if (nQ6ACKTimeout != 0) {
      (void)HWIO_REG (0x01F66008);
    }
  }

  nMpmRegVal            = HWIO_REG (0x0C240008);
  nMpmRegVal           |= 0x80000000;
  HWIO_REG (0x0C240008) = nMpmRegVal;
  CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 8);
  CLOCK_PIL_OUTF (0x00163020, 1);
  memory_barrier ();
  busywait (200);
  CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 0);

  if (eChipInfoVersion >= CLOCK_PIL_CHIP_V2) {
    CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 8);
    HWIO_REG (0x0C2D1000) = 1;
    busywait (200);
    busywait (10000);
    CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 0);
    HWIO_REG (0x0C2D1000) = 0;
  } else {
    if (!Clock_PIL_NocHalt (0x0B250000)) {
      return FALSE;
    }

    CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 8);
    HWIO_REG (0x0C2D1000) = 1;
    busywait (200);
    CLOCK_PIL_RMW (0x0B2E0100, 0x3F7, 0);
    Clock_PIL_NocResume (0x0B250000);
    HWIO_REG (0x0C2D1000) = 0;
    busywait (200);
  }

  CLOCK_PIL_OUTF (0x00163020, 0);
  memory_barrier ();
  busywait (200);

  return TRUE;
}

/**
  SPSS: hold the processor and pulse the block reset.
  Inlined into Clock_ResetProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Reset_SPSSProcessor (
  void
  )
{
  CLOCK_PIL_RMW (0x01881018, 7, 0);
  CLOCK_PIL_OUTF (0x0188201C, 1);

  if (eChipInfoVersion >= CLOCK_PIL_CHIP_V2) {
    CLOCK_PIL_RMW (0x0B2E0100, 0x3FD, 2);
    HWIO_REG (0x0C2D2000) = 1;
    busywait (200);
    HWIO_REG (0x01881024) = 0xFFFFFFFF;
    busywait (10000);
    CLOCK_PIL_RMW (0x0B2E0100, 0x3FD, 0);
    HWIO_REG (0x0C2D2000) = 0;
  } else {
    if (!Clock_PIL_NocHalt (0x0B230000)) {
      return FALSE;
    }

    CLOCK_PIL_RMW (0x0B2E0100, 0x3FD, 2);
    HWIO_REG (0x0C2D2000) = 1;
    busywait (200);
    HWIO_REG (0x01881024) = 0xFFFFFFFF;
    CLOCK_PIL_RMW (0x0B2E0100, 0x3FD, 0);
    Clock_PIL_NocResume (0x0B230000);
    HWIO_REG (0x0C2D2000) = 0;
    busywait (200);
  }

  HWIO_REG (0x01885020) = 0xDEAD;

  return TRUE;
}

/**
  Turing (CDSP): stop the Q6, halt its bus port if it is up and pulse the
  block reset.
  Inlined into Clock_ResetProcessor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
Reset_TURINGProcessor (
  void
  )
{
  uint32  nQ6ACKTimeout;

  nQ6ACKTimeout = CLOCK_Q6_ACK_TIMEOUT;
  CLOCK_PIL_OUTF (0x0830001C, 1);
  CLOCK_PIL_RMW (0x00145018, 0x80100006, 0);

  if (((HWIO_REG (0x01F7400C) & 1) != 0) && ((HWIO_REG (0x01F74008) & 1) == 0)) {
    CLOCK_PIL_OUTF (0x01F74000, 1);

    while (((HWIO_REG (0x01F74004) & 1) == 0) && (nQ6ACKTimeout != 0)) {
      busywait (5);
      nQ6ACKTimeout--;
    }
  }

  if (eChipInfoVersion >= CLOCK_PIL_CHIP_V2) {
    CLOCK_PIL_RMW (0x0B2E0100, 0x2FF, 0x100);
    HWIO_REG (0x0C2E0000) = 1;
    busywait (200);
    CLOCK_PIL_OUTF (0x01F74000, 0);
    busywait (10000);
    CLOCK_PIL_RMW (0x0B2E0100, 0x2FF, 0);
    HWIO_REG (0x0C2E0000) = 0;

    return TRUE;
  }

  if (!Clock_PIL_NocHalt (0x0B2A0000)) {
    return FALSE;
  }

  CLOCK_PIL_RMW (0x0B2E0100, 0x2FF, 0x100);
  HWIO_REG (0x0C2E0000) = 1;
  busywait (200);
  HWIO_REG (0x01F74000) = 0;
  CLOCK_PIL_RMW (0x0B2E0100, 0x2FF, 0);
  Clock_PIL_NocResume (0x0B2A0000);
  HWIO_REG (0x0C2E0000) = 0;
  busywait (200);

  return TRUE;
}

/**
  Put a peripheral processor back into reset, after letting the QUP
  driver handle the subsystem restart. FALSE if the processor is unknown or
  its NoC does not drain.

  Original: 0x85734bb4
**/
boolean
Clock_ResetProcessor (
  ClockProcessorType  eProcessorType
  )
{
  boolean  bRetVal;

  eChipInfoVersion = ChipInfo_GetChipVersion ();
  hyp_blsp_handle_ssr (eProcessorType);

  bRetVal = FALSE;

  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      bRetVal = Reset_LPASSProcessor ();
      break;

    case CLOCK_PROCESSOR_SSC:
      bRetVal = Reset_SSCProcessor ();
      break;

    case CLOCK_PROCESSOR_SPSS:
      bRetVal = Reset_SPSSProcessor ();
      break;

    case CLOCK_PROCESSOR_TURING:
      bRetVal = Reset_TURINGProcessor ();
      break;

    default:
      break;
  }

  return bRetVal;
}
