/** @file

  EL2 SMC transport for the SCM SIP interface. Used only when running at EL2,
  where the TrustZone SCM protocol is not available and the SMC is issued directly.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include <Uefi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>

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

// Register layout follows QHEE's hyp_make_smc: parameters 0-2 go in x2-x4 and
// parameters 3.. are read by TZ from memory whose address is passed in x5.
// The parameter count is the low nibble of ParamId.
EFI_STATUS
QcScmSipSysCallEL2 (
  IN  UINT32  SmcId,
  IN  UINT32  ParamId,
  IN  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64  Results[SCM_MAX_NUM_RESULTS]
  )
{
  ARM_SMC_ARGS  Args;
  UINTN         ParamCount;

  ParamCount = ParamId & 0xF;
  if (ParamCount > SCM_MAX_NUM_PARAMETERS) {
    return EFI_INVALID_PARAMETER;
  }

  // Fast call (bit 31) and SMC64 (bit 30) convention bits, as QHEE sets them.
  // Bit 31 of ParamId is cleared in the value passed as Arg1.
  ZeroMem (&Args, sizeof (Args));
  Args.Arg0 = SmcId | (1UL << 31) | (1UL << 30);
  Args.Arg1 = ParamId & 0x7FFFFFFF;
  if (ParamCount > 0) {
    Args.Arg2 = Parameters[0];
  }

  if (ParamCount > 1) {
    Args.Arg3 = Parameters[1];
  }

  if (ParamCount > 2) {
    Args.Arg4 = Parameters[2];
  }

  // hyp passes x5 = 0 for a count of four, so the memory pointer is only set above four.
  if (ParamCount > 4) {
    QcCleanInvalidateRangeEL2 (Parameters, sizeof (UINT64) * SCM_MAX_NUM_PARAMETERS);
    Args.Arg5 = (UINTN)&Parameters[3];
  }

  ArmCallSmc (&Args);

  Results[0] = Args.Arg1;
  Results[1] = Args.Arg2;
  Results[2] = Args.Arg3;
  Results[3] = Args.Arg4;

  if (Args.Arg0 != 0) {
    DEBUG ((DEBUG_ERROR, "QcScmSipSysCallEL2: SMC 0x%x returned 0x%lx\n", SmcId, Args.Arg0));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}
