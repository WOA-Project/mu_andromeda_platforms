/** @file
  Runtime discovery of the Windows OS loader's hypervisor-launch decision.

  winload decides whether the Microsoft hypervisor takes EL2 from the
  hypervisorlaunchtype BCD element. During OslArchHypervisorSetup (after
  ExitBootServices, before the transfer to the kernel) it loads the hypervisor
  image and, on success, sets a one-byte "hypervisor loaded" flag in its own
  data; a second adjacent byte is set when the load starts. The transfer path
  then reads the loaded byte and only keeps EL2 for the hypervisor when it is
  non-zero. When it is zero, winload demotes to EL1 and nothing takes EL2 -
  that is exactly when QHEE must be restored.

  Rather than hardcode the per-build offset of that flag, this resolves its
  address at runtime by scanning the located winload image for the code idiom
  that reads and writes it. The anchor is structural, not a fixed offset:

    * the flag is READ by  "adrp Xn,#page ; ldrb Wt,[Xn,#off] ; cbz/cbnz Wt"
    * the flag pair is WRITTEN by "...strb Ws,[addr]" at both the flag byte and
      the byte immediately before it (the load-started / load-ok pair).

  A candidate read address is accepted only when both it and the byte before it
  are also written elsewhere in the image. The scan fails closed: if it does not
  find exactly one such flag, callers must not attempt the EL2 hand-back.

  Copyright (c) 2022-2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>

#include "QcQheeHandBackInternal.h"

// How far back from a memory access to look for the adrp/add that forms its
// base register. Covers the observed adrp(+add)->access spacing with margin.
#define HV_BASE_BACKSCAN  16

// Up to this many distinct read-gate candidates are tracked.
#define HV_MAX_CANDIDATES  16

STATIC
UINT32
ReadInstr (
  IN CONST QC_QHEE_HB_IMAGE   *Image,
  IN EFI_PHYSICAL_ADDRESS  Addr
  )
{
  UINT32  Instr;

  CopyMem (&Instr, (VOID *)(UINTN)Addr, sizeof (Instr));
  return Instr;
}

// adrp Xd, #imm  ->  Rd and the target page. Returns FALSE if not an adrp.
STATIC
BOOLEAN
DecodeAdrp (
  IN  UINT32                Instr,
  IN  EFI_PHYSICAL_ADDRESS  Pc,
  OUT UINT32                *Rd,
  OUT EFI_PHYSICAL_ADDRESS  *Page
  )
{
  INT64  Imm;

  if ((Instr & 0x9F000000u) != 0x90000000u) {
    return FALSE;
  }

  // immhi[23:5] (19 bits) : immlo[30:29] (2 bits), sign-extended, << 12.
  Imm  = (INT64)(((Instr >> 5) & 0x7FFFFu) << 2) | ((Instr >> 29) & 0x3u);
  Imm  = (Imm << 43) >> 43;              // sign-extend 21-bit value
  *Rd  = Instr & 0x1Fu;
  *Page = (Pc & ~0xFFFULL) + ((UINT64)Imm << 12);
  return TRUE;
}

// add Xd, Xn, #imm{, lsl #12}  (64-bit).  Returns FALSE if not an add-immediate.
STATIC
BOOLEAN
DecodeAddImm (
  IN  UINT32  Instr,
  OUT UINT32  *Rd,
  OUT UINT32  *Rn,
  OUT UINT64  *Imm
  )
{
  UINT64  Value;

  if ((Instr & 0xFF800000u) != 0x91000000u) {
    return FALSE;
  }

  Value = (Instr >> 10) & 0xFFFu;
  if (((Instr >> 22) & 1u) != 0) {
    Value <<= 12;
  }

  *Rd  = Instr & 0x1Fu;
  *Rn  = (Instr >> 5) & 0x1Fu;
  *Imm = Value;
  return TRUE;
}

// ldrb/strb Wt, [Xn, #off]  (unsigned 12-bit, scale 1).
STATIC
BOOLEAN
DecodeByteMem (
  IN  UINT32   Instr,
  OUT BOOLEAN  *IsStore,
  OUT UINT32   *Rt,
  OUT UINT32   *Rn,
  OUT UINT32   *Off
  )
{
  if ((Instr & 0xFFC00000u) == 0x39400000u) {
    *IsStore = FALSE;
  } else if ((Instr & 0xFFC00000u) == 0x39000000u) {
    *IsStore = TRUE;
  } else {
    return FALSE;
  }

  *Off = (Instr >> 10) & 0xFFFu;
  *Rn  = (Instr >> 5) & 0x1Fu;
  *Rt  = Instr & 0x1Fu;
  return TRUE;
}

// cbz/cbnz Wt, <label>  ->  Rt.  Returns FALSE otherwise.
STATIC
BOOLEAN
DecodeCbzW (
  IN  UINT32  Instr,
  OUT UINT32  *Rt
  )
{
  // 32-bit form (sf==0): cbz 0x34, cbnz 0x35.
  if ((Instr & 0xFF000000u) != 0x34000000u &&
      (Instr & 0xFF000000u) != 0x35000000u) {
    return FALSE;
  }

  *Rt = Instr & 0x1Fu;
  return TRUE;
}

// Resolve the absolute address a byte access "[Reg, #Off]" targets, by scanning
// backward for the adrp (and optional add) that formed Reg. Fails closed when
// Reg is written by anything else first.
STATIC
BOOLEAN
ResolveBaseAddress (
  IN  CONST QC_QHEE_HB_IMAGE   *Image,
  IN  EFI_PHYSICAL_ADDRESS  MemPc,
  IN  UINT32                Reg,
  IN  UINT32                Off,
  OUT EFI_PHYSICAL_ADDRESS  *Target
  )
{
  UINT64  Addend = Off;
  UINT32  Want   = Reg;
  UINTN   Step;

  for (Step = 1; Step <= HV_BASE_BACKSCAN; Step++) {
    EFI_PHYSICAL_ADDRESS  Pc = MemPc - Step * sizeof (UINT32);
    UINT32                Instr;
    UINT32                Rd;
    UINT32                Rn;
    UINT64                Imm;
    EFI_PHYSICAL_ADDRESS  Page;

    if (Pc < Image->CodeBase) {
      return FALSE;
    }

    Instr = ReadInstr (Image, Pc);

    if (DecodeAdrp (Instr, Pc, &Rd, &Page)) {
      if (Rd == Want) {
        *Target = Page + Addend;
        return TRUE;
      }

      continue;
    }

    if (DecodeAddImm (Instr, &Rd, &Rn, &Imm)) {
      if (Rd == Want) {
        Addend += Imm;
        Want    = Rn;      // keep looking for what formed Rn
      }

      continue;
    }

    // Any other instruction that writes Want (Rd field) invalidates the base.
    if ((Instr & 0x1Fu) == Want) {
      return FALSE;
    }
  }

  return FALSE;
}

EFI_STATUS
OslFindHypervisorLaunchFlag (
  IN  CONST QC_QHEE_HB_IMAGE   *Image,
  OUT EFI_PHYSICAL_ADDRESS  *FlagAddr
  )
{
  EFI_PHYSICAL_ADDRESS  Candidates[HV_MAX_CANDIDATES];
  BOOLEAN               WrittenFlag[HV_MAX_CANDIDATES];
  BOOLEAN               WrittenPrev[HV_MAX_CANDIDATES];
  UINTN                 CandidateCount = 0;
  EFI_PHYSICAL_ADDRESS  Pc;
  EFI_PHYSICAL_ADDRESS  Found = 0;
  UINTN                 FoundCount = 0;
  UINTN                 Index;

  if ((Image == NULL) || (FlagAddr == NULL) || (Image->CodeSize < 2 * sizeof (UINT32))) {
    return EFI_INVALID_PARAMETER;
  }

  // Pass 1: collect distinct "ldrb Wt,[Xn,#off] ; cbz/cbnz Wt" read gates whose
  // base resolves into the winload image.
  for (Pc = Image->CodeBase; Pc + 2 * sizeof (UINT32) <= Image->CodeBase + Image->CodeSize;
       Pc += sizeof (UINT32))
  {
    UINT32                Instr = ReadInstr (Image, Pc);
    UINT32                Next;
    BOOLEAN               IsStore;
    UINT32                Rt;
    UINT32                Rn;
    UINT32                Off;
    UINT32                CbRt;
    EFI_PHYSICAL_ADDRESS  Addr;

    if (!DecodeByteMem (Instr, &IsStore, &Rt, &Rn, &Off) || IsStore) {
      continue;
    }

    Next = ReadInstr (Image, Pc + sizeof (UINT32));
    if (!DecodeCbzW (Next, &CbRt) || (CbRt != Rt)) {
      continue;
    }

    if (!ResolveBaseAddress (Image, Pc, Rn, Off, &Addr)) {
      continue;
    }

    if ((Addr <= Image->Base) || (Addr >= Image->Base + Image->Size)) {
      continue;
    }

    for (Index = 0; Index < CandidateCount; Index++) {
      if (Candidates[Index] == Addr) {
        break;
      }
    }

    if ((Index == CandidateCount) && (CandidateCount < HV_MAX_CANDIDATES)) {
      Candidates[CandidateCount++] = Addr;
    }
  }

  if (CandidateCount == 0) {
    DEBUG ((DEBUG_WARN, "QcQheeHandBack: no hypervisor-launch read gate found\n"));
    return EFI_NOT_FOUND;
  }

  ZeroMem (WrittenFlag, sizeof (WrittenFlag));
  ZeroMem (WrittenPrev, sizeof (WrittenPrev));

  // Pass 2: single store scan. A candidate is the flag only when both it and
  // the byte before it are written somewhere (the load-started / load-ok pair).
  for (Pc = Image->CodeBase; Pc + sizeof (UINT32) <= Image->CodeBase + Image->CodeSize;
       Pc += sizeof (UINT32))
  {
    UINT32                Instr = ReadInstr (Image, Pc);
    BOOLEAN               IsStore;
    UINT32                Rt;
    UINT32                Rn;
    UINT32                Off;
    EFI_PHYSICAL_ADDRESS  Addr;

    if (!DecodeByteMem (Instr, &IsStore, &Rt, &Rn, &Off) || !IsStore) {
      continue;
    }

    if (!ResolveBaseAddress (Image, Pc, Rn, Off, &Addr)) {
      continue;
    }

    for (Index = 0; Index < CandidateCount; Index++) {
      if (Addr == Candidates[Index]) {
        WrittenFlag[Index] = TRUE;
      } else if (Addr == Candidates[Index] - 1) {
        WrittenPrev[Index] = TRUE;
      }
    }
  }

  // Require a unique candidate whose flag pair is both written.
  for (Index = 0; Index < CandidateCount; Index++) {
    if (WrittenFlag[Index] && WrittenPrev[Index]) {
      Found = Candidates[Index];
      FoundCount++;
    }
  }

  if (FoundCount != 1) {
    DEBUG ((
      DEBUG_WARN,
      "QcQheeHandBack: hypervisor-launch flag scan inconclusive (%u gate candidates, %u matched)\n",
      (UINT32)CandidateCount,
      (UINT32)FoundCount
      ));
    return EFI_NOT_FOUND;
  }

  *FlagAddr = Found;
  DEBUG ((
    DEBUG_INFO,
    "QcQheeHandBack: hypervisor-launch flag at %p (winload+%lx)\n",
    (VOID *)(UINTN)Found,
    (UINT64)(Found - Image->Base)
    ));
  return EFI_SUCCESS;
}
