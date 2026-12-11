/** @file

  EL2 SMC transport for the SCM SIP interface. Used only when running at EL2,
  where the TrustZone SCM protocol is not available and the SMC is issued directly.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include <Uefi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>

#include <Library/QcScmSipLib.h>

#define S2_CACHE_LINE_SIZE 64

VOID
QcCleanInvalidateRangeEL2 (
  IN VOID   *Start,
  IN UINTN  Size
  )
{
  UINTN  Addr = (UINTN)Start;
  UINTN  End  = Addr + Size;

  for ( ; Addr < End; Addr += S2_CACHE_LINE_SIZE) {
    __asm__ volatile ("dc civac, %0" :: "r" (Addr) : "memory");
  }

  __asm__ volatile ("dsb sy" ::: "memory");
}

// SMC interface return codes from tz_syscall_pub.h that the transport handles itself.
#ifndef SMC_INTERRUPTED
#define SMC_INTERRUPTED  1
#endif
#ifndef SMC_ERR_BUSY
#define SMC_ERR_BUSY     (-12)
#endif

#define QC_SMC_BUSY_MAX_RETRIES  20
#define QC_SMC_BUSY_DELAY_US     30000

// Issues one SMC with x0-x7 from Regs and writes x0-x7 back. TZ may change x6
// (resume context) besides the x0-x3 results, so all eight are returned.
STATIC
VOID
QcSmcRaw (
  IN OUT UINT64  Regs[8]
  )
{
  register UINT64  X0 __asm__ ("x0") = Regs[0];
  register UINT64  X1 __asm__ ("x1") = Regs[1];
  register UINT64  X2 __asm__ ("x2") = Regs[2];
  register UINT64  X3 __asm__ ("x3") = Regs[3];
  register UINT64  X4 __asm__ ("x4") = Regs[4];
  register UINT64  X5 __asm__ ("x5") = Regs[5];
  register UINT64  X6 __asm__ ("x6") = Regs[6];
  register UINT64  X7 __asm__ ("x7") = Regs[7];

  __asm__ volatile (
    "smc #0"
    : "+r" (X0), "+r" (X1), "+r" (X2), "+r" (X3),
      "+r" (X4), "+r" (X5), "+r" (X6), "+r" (X7)
    :
    : "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "memory"
    );

  Regs[0] = X0;
  Regs[1] = X1;
  Regs[2] = X2;
  Regs[3] = X3;
  Regs[4] = X4;
  Regs[5] = X5;
  Regs[6] = X6;
  Regs[7] = X7;
}

// Register layout follows QHEE's hyp_make_smc. With up to four parameters they
// all go in x2-x5; with more, parameters 0-2 go in x2-x4 and x5 holds the address
// of parameters 3.., which TZ reads from memory. x6 starts at 0. The parameter
// count is the low nibble of ParamId, and bit 31 of ParamId is not passed.
//
// Interruptible TZ calls (most SIP calls, e.g. tz_assign; see hyp_isLockSyscall)
// can return SMC_INTERRUPTED with a session ID in x6. TZ's SMC entry looks every
// call up with tzbsp_get_interrupted_ctxt (x6) and resumes the matching
// context, so the call is resumed by issuing the SMC again with
// x0 = SMC_INTERRUPTED, the same x1-x5 and the returned x6, as Linux's qcom_scm
// does. New calls and retries carry x6 = 0. SMC_ERR_BUSY is retried with the
// original registers. QHEE tests it on the low 32 bits (hyp_query_tz_busy), as
// this does.
STATIC
EFI_STATUS
QcScmSipSysCallEL2Common (
  IN  UINT32   SmcId,
  IN  UINT32   ParamId,
  IN  UINT64   Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64   Results[SCM_MAX_NUM_RESULTS],
  IN  BOOLEAN  FastCall
  )
{
  UINT64  Call[8];
  UINT64  Regs[8];
  UINTN   ParamCount;
  UINTN   Index;
  UINTN   Busy;

  ParamCount = ParamId & 0xF;
  if (ParamCount > SCM_MAX_NUM_PARAMETERS) {
    return EFI_INVALID_PARAMETER;
  }

  // Fast call (bit 31) and SMC64 (bit 30) convention bits, as QHEE sets them.
  ZeroMem (Call, sizeof (Call));
  Call[0] = (UINT64)(SmcId | BIT30 | (FastCall ? BIT31 : 0));
  Call[1] = ParamId & 0x7FFFFFFF;

  if (ParamCount <= 4) {
    for (Index = 0; Index < ParamCount; Index++) {
      Call[2 + Index] = Parameters[Index];
    }
  } else {
    Call[2] = Parameters[0];
    Call[3] = Parameters[1];
    Call[4] = Parameters[2];
    QcCleanInvalidateRangeEL2 (Parameters, sizeof (UINT64) * SCM_MAX_NUM_PARAMETERS);
    Call[5] = (UINT64)(UINTN)&Parameters[3];
  }

  for (Busy = 0; ; Busy++) {
    CopyMem (Regs, Call, sizeof (Regs));
    QcSmcRaw (Regs);

    while (Regs[0] == (UINT64)SMC_INTERRUPTED) {
      Regs[0] = (UINT64)SMC_INTERRUPTED;
      CopyMem (&Regs[1], &Call[1], 5 * sizeof (UINT64));
      Regs[7] = 0;
      QcSmcRaw (Regs);
    }

    if (((INT32)(UINT32)Regs[0] != SMC_ERR_BUSY) || (Busy >= QC_SMC_BUSY_MAX_RETRIES)) {
      break;
    }

    MicroSecondDelay (QC_SMC_BUSY_DELAY_US);
  }

  Results[0] = Regs[1];
  Results[1] = Regs[2];
  Results[2] = Regs[3];
  Results[3] = 0; // TZ returns results in x1-x3 only

  if (Regs[0] != 0) {
    DEBUG ((DEBUG_ERROR, "QcScmSipSysCallEL2: SMC 0x%x returned 0x%lx\n", SmcId, Regs[0]));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
QcScmSipSysCallEL2 (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64  Results[SCM_MAX_NUM_RESULTS]
  )
{
  return QcScmSipSysCallEL2Common (SmcId, ParamId, Parameters, Results, TRUE);
}

EFI_STATUS
QcScmSipSysCallEL2Std (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64  Results[SCM_MAX_NUM_RESULTS]
  )
{
  return QcScmSipSysCallEL2Common (SmcId, ParamId, Parameters, Results, FALSE);
}
