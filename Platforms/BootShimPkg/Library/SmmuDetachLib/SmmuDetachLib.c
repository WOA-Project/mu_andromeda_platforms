/** @file
  SmmuDetachLib: detach the streams of an ARM SMMUv2.

  Register accesses are BootShimMmio.h ones and delays use the generic
  timer directly: no IoLib or TimerLib in BootShim.

  Copyright (c) 2024-2025. Project Aloha Authors. All rights reserved.
  Copyright (c) 2022-2025. DuoWoA Authors.

  Portions of this code reference linux/drivers/iommu/arm/arm-smmu/arm-smmu.c

  SPDX-License-Identifier: MIT
**/

#include <BootShimMmio.h>
#include <Library/SmmuDetachLib.h>

#include "SmmuV2.h"

//
// Generic timer frequency to assume if CNTFRQ_EL0 was left at 0 (XO clock).
//
#define DEFAULT_TIMER_FREQUENCY  19200000u

/**
  Busy-wait for at least MicroSeconds, on the generic timer.
**/
STATIC
VOID
MicroSecondDelay (
  IN UINTN  MicroSeconds
  )
{
  UINT64  Frequency;
  UINT64  Start;
  UINT64  Now;
  UINT64  Ticks;

  __asm__ __volatile__ ("mrs %0, cntfrq_el0" : "=r" (Frequency));
  if (Frequency == 0) {
    Frequency = DEFAULT_TIMER_FREQUENCY;
  }

  Ticks = (Frequency * MicroSeconds + 999999) / 1000000;

  __asm__ __volatile__ ("isb; mrs %0, cntpct_el0" : "=r" (Start) : : "memory");
  do {
    __asm__ __volatile__ ("isb; mrs %0, cntpct_el0" : "=r" (Now) : : "memory");
  } while (Now - Start < Ticks);
}

//
// Register access by page.
//

STATIC
UINT32
Gr0Read (
  IN CONST SMMU_V2  *Smmu,
  IN UINTN          Offset
  )
{
  return ShimMmioRead32 (Smmu->Base + ((UINTN)SMMU_GR0 << Smmu->PageShift) + Offset);
}

STATIC
VOID
Gr0Write (
  IN CONST SMMU_V2  *Smmu,
  IN UINTN          Offset,
  IN UINT32         Value
  )
{
  ShimMmioWrite32 (Smmu->Base + ((UINTN)SMMU_GR0 << Smmu->PageShift) + Offset, Value);
}

STATIC
UINT32
Gr1Read (
  IN CONST SMMU_V2  *Smmu,
  IN UINTN          Offset
  )
{
  return ShimMmioRead32 (Smmu->Base + ((UINTN)SMMU_GR1 << Smmu->PageShift) + Offset);
}

STATIC
VOID
Gr1Write (
  IN CONST SMMU_V2  *Smmu,
  IN UINTN          Offset,
  IN UINT32         Value
  )
{
  ShimMmioWrite32 (Smmu->Base + ((UINTN)SMMU_GR1 << Smmu->PageShift) + Offset, Value);
}

STATIC
UINTN
CbAddress (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb,
  IN UINTN          Offset
  )
{
  return Smmu->Base + ((UINTN)(Smmu->NumPage + Cb) << Smmu->PageShift) + Offset;
}

STATIC
UINT32
CbRead (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb,
  IN UINTN          Offset
  )
{
  return ShimMmioRead32 (CbAddress (Smmu, Cb, Offset));
}

STATIC
VOID
CbWrite (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb,
  IN UINTN          Offset,
  IN UINT32         Value
  )
{
  ShimMmioWrite32 (CbAddress (Smmu, Cb, Offset), Value);
}

STATIC
VOID
CbWrite64 (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb,
  IN UINTN          Offset,
  IN UINT64         Value
  )
{
  CbWrite (Smmu, Cb, Offset, (UINT32)Value);
  CbWrite (Smmu, Cb, Offset + 4, (UINT32)(Value >> 32));
}

/**
  Invalidate all non-secure, non-hyp TLB entries and wait (up to 1 s) for
  the invalidation to complete.
**/
STATIC
VOID
InvalidateTlbs (
  IN CONST SMMU_V2  *Smmu
  )
{
  UINTN  Timeout;

  Gr0Write (Smmu, SMMU_GR0_TLBIALLNSNH, 0);

  for (Timeout = 1000000; Timeout != 0; Timeout--) {
    if ((Gr0Read (Smmu, SMMU_GR0_STLBGSTATUS) & SMMU_STLBGSTATUS_GSACTIVE) == 0) {
      break;
    }

    MicroSecondDelay (1);
  }
}

/**
  Disable a context bank (waiting up to 10 ms for translation to stop) and
  clear its page tables, translation control and fault status.
**/
STATIC
VOID
DisableContextBank (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb
  )
{
  UINT32  Sctlr;
  UINT32  Fsr;
  UINTN   Timeout;

  Sctlr = CbRead (Smmu, Cb, SMMU_CB_SCTLR) & ~SMMU_CB_SCTLR_M;
  CbWrite (Smmu, Cb, SMMU_CB_SCTLR, Sctlr);

  for (Timeout = 1000; Timeout != 0; Timeout--) {
    if ((CbRead (Smmu, Cb, SMMU_CB_SCTLR) & SMMU_CB_SCTLR_M) == 0) {
      break;
    }

    MicroSecondDelay (10);
  }

  CbWrite64 (Smmu, Cb, SMMU_CB_TTBR0, 0);
  CbWrite64 (Smmu, Cb, SMMU_CB_TTBR1, 0);
  CbWrite (Smmu, Cb, SMMU_CB_TCR, 0);

  Fsr = CbRead (Smmu, Cb, SMMU_CB_FSR);
  if (Fsr != 0) {
    CbWrite (Smmu, Cb, SMMU_CB_FSR, Fsr);     // write 1 to clear
  }
}

/**
  Disable a context bank and mark it free (stage 1 translation, stage 2
  bypass, VMID 0xFF), unless its CBAR already describes a translating or
  free bank.
**/
STATIC
VOID
FreeContextBank (
  IN CONST SMMU_V2  *Smmu,
  IN UINT32         Cb
  )
{
  UINT32  Cbar;
  UINT32  Type;
  UINT32  Vmid;

  DisableContextBank (Smmu, Cb);

  Cbar = Gr1Read (Smmu, SMMU_GR1_CBAR (Cb));
  Type = (Cbar >> SMMU_CBAR_TYPE_SHIFT) & SMMU_CBAR_TYPE_MASK;
  Vmid = (Cbar >> SMMU_CBAR_VMID_SHIFT) & SMMU_CBAR_VMID_MASK;

  if ((Type != SMMU_CBAR_TYPE_S2_TRANS) &&
      (Type != SMMU_CBAR_TYPE_S1_TRANS_S2_FAULT) &&
      ((Type != SMMU_CBAR_TYPE_S1_TRANS_S2_BYPASS) || (Vmid != SMMU_CBAR_VMID_FREE)))
  {
    Gr1Write (
      Smmu,
      SMMU_GR1_CBAR (Cb),
      (SMMU_CBAR_TYPE_S1_TRANS_S2_BYPASS << SMMU_CBAR_TYPE_SHIFT) |
      (SMMU_CBAR_VMID_FREE << SMMU_CBAR_VMID_SHIFT)
      );
  }
}

/**
  TRUE if the stream mapping (ID, Mask) matches one of the stream IDs to keep.
**/
STATIC
BOOLEAN
IsStreamKept (
  IN UINT32        Id,
  IN UINT32        Mask,
  IN CONST UINT16  *StreamIdsToKeep,
  IN UINTN         StreamIdsToKeepCount
  )
{
  UINTN        Index;
  CONST UINT8  *Bytes;
  UINT32       StreamId;

  //
  // Read byte-wise: the IDs usually come from a VOID* PCD, a UINT8 array
  // that may not be 16-bit aligned, and unaligned accesses fault with the
  // MMU off.
  //
  Bytes = (CONST UINT8 *)StreamIdsToKeep;

  for (Index = 0; Index < StreamIdsToKeepCount; Index++) {
    StreamId = (UINT32)Bytes[2 * Index] | ((UINT32)Bytes[2 * Index + 1] << 8);
    if ((StreamId & ~Mask) == (Id & ~Mask)) {
      return TRUE;
    }
  }

  return FALSE;
}

/**
  Detach all streams from an ARM SMMUv2, except the ones to keep.

  @param[in] SmmuBase              SMMU register base.
  @param[in] StreamIdsToKeep       Stream IDs to keep (may be NULL if
                                   StreamIdsToKeepCount is 0).
  @param[in] StreamIdsToKeepCount  Number of entries in StreamIdsToKeep.
**/
VOID
EFIAPI
SmmuDetach (
  IN UINTN         SmmuBase,
  IN CONST UINT16  *StreamIdsToKeep,
  IN UINTN         StreamIdsToKeepCount
  )
{
  SMMU_V2  Smmu;
  UINT32   Id1;
  UINT32   NumSmrg;
  UINT32   Index;
  UINT32   Smr;
  UINT32   S2cr;
  UINT32   Cb;
  UINT32   KeptCbs[SMMU_MAX_KEPT_CONTEXT_BANKS];
  UINT32   NumKeptCbs;
  UINT32   Kept;
  BOOLEAN  IsKept;

  Smmu.Base            = SmmuBase;
  Smmu.PageShift       = 12;
  Smmu.NumPage         = 0;
  Smmu.NumContextBanks = 0;

  Id1                  = Gr0Read (&Smmu, SMMU_GR0_ID1);
  Smmu.PageShift       = ((Id1 & SMMU_ID1_PAGESIZE) != 0) ? 16 : 12;
  Smmu.NumPage         = 1u << (((Id1 >> SMMU_ID1_NUMPAGENDXB_SHIFT) & SMMU_ID1_NUMPAGENDXB_MASK) + 1);
  Smmu.NumContextBanks = Id1 & SMMU_ID1_NUMCB_MASK;

  //
  // Stream mappings: fault and invalidate every valid one not kept, and
  // remember the context banks the kept ones use.
  //
  NumKeptCbs = 0;
  NumSmrg    = Gr0Read (&Smmu, SMMU_GR0_ID0) & SMMU_ID0_NUMSMRG_MASK;

  for (Index = 0; Index < NumSmrg; Index++) {
    Smr = Gr0Read (&Smmu, SMMU_GR0_SMR (Index));
    if ((Smr & SMMU_SMR_VALID) == 0) {
      continue;
    }

    S2cr = Gr0Read (&Smmu, SMMU_GR0_S2CR (Index));
    Cb   = (S2cr >> SMMU_S2CR_CBNDX_SHIFT) & SMMU_S2CR_CBNDX_MASK;

    if (IsStreamKept (
          (Smr >> SMMU_SMR_ID_SHIFT) & SMMU_SMR_ID_MASK,
          (Smr >> SMMU_SMR_MASK_SHIFT) & SMMU_SMR_ID_MASK,
          StreamIdsToKeep,
          StreamIdsToKeepCount
          ))
    {
      for (Kept = 0; (Kept < NumKeptCbs) && (KeptCbs[Kept] != Cb); Kept++) {
      }

      if ((Kept == NumKeptCbs) && (NumKeptCbs < SMMU_MAX_KEPT_CONTEXT_BANKS)) {
        KeptCbs[NumKeptCbs++] = Cb;
      }

      continue;
    }

    Gr0Write (
      &Smmu,
      SMMU_GR0_S2CR (Index),
      (SMMU_S2CR_TYPE_FAULT << SMMU_S2CR_TYPE_SHIFT) | (Cb << SMMU_S2CR_CBNDX_SHIFT)
      );
    Gr0Write (&Smmu, SMMU_GR0_SMR (Index), Smr & ~SMMU_SMR_VALID);
  }

  InvalidateTlbs (&Smmu);

  //
  // Context banks: free every one not used by a kept stream.
  //
  for (Cb = 0; Cb < Smmu.NumContextBanks; Cb++) {
    IsKept = FALSE;
    for (Kept = 0; Kept < NumKeptCbs; Kept++) {
      if (KeptCbs[Kept] == Cb) {
        IsKept = TRUE;
        break;
      }
    }

    if (!IsKept) {
      FreeContextBank (&Smmu, Cb);
    }
  }
}
