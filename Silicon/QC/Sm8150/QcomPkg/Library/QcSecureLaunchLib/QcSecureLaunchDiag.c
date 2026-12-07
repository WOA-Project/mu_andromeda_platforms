/** @file

  Boot diagnostics. Dumps the EL2 and EL1 translation and trap state,
  and the UEFI memory map, at ReadyToBoot, and the same register
  state at ExitBootServices.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>
#include <Base.h>
#include <Guid/EventGroup.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "QcSecureLaunchInternal.h"

#define QC_SL_DIAG_READ_SYSREG(Name, Value)  __asm__ volatile ("mrs %0, " Name : "=r" (Value))

STATIC
VOID
QcSlLogEl2Regs (
  IN CONST CHAR8  *Tag
  )
{
  UINT64  Hcr;
  UINT64  Vtcr;
  UINT64  Vttbr;
  UINT64  SctlrEl2;
  UINT64  VbarEl2;
  UINT64  CnthctlEl2;
  UINT64  SpEl2;

  QC_SL_DIAG_READ_SYSREG ("hcr_el2", Hcr);
  QC_SL_DIAG_READ_SYSREG ("vtcr_el2", Vtcr);
  QC_SL_DIAG_READ_SYSREG ("vttbr_el2", Vttbr);
  QC_SL_DIAG_READ_SYSREG ("sctlr_el2", SctlrEl2);
  QC_SL_DIAG_READ_SYSREG ("vbar_el2", VbarEl2);
  QC_SL_DIAG_READ_SYSREG ("cnthctl_el2", CnthctlEl2);
  __asm__ volatile ("mov %0, sp" : "=r" (SpEl2));

  DEBUG ((
    DEBUG_ERROR,
    "QcSlDiag[%a] HCR_EL2=%lx VM=%d TGE=%d VTCR_EL2=%lx VTTBR_EL2=%lx SCTLR_EL2=%lx M=%d WXN=%d VBAR_EL2=%lx SP=%lx CNTHCTL_EL2=%lx\n",
    Tag,
    Hcr,
    (Hcr >> 0) & 1,
    (Hcr >> 27) & 1,
    Vtcr,
    Vttbr,
    SctlrEl2,
    SctlrEl2 & 1,
    (SctlrEl2 >> 19) & 1,
    VbarEl2,
    SpEl2,
    CnthctlEl2
    ));
}

STATIC
VOID
QcSlLogEl1Regs (
  IN CONST CHAR8  *Tag
  )
{
  UINT64  SctlrEl1;
  UINT64  TcrEl1;
  UINT64  Ttbr0El1;
  UINT64  Ttbr1El1;
  UINT64  VbarEl1;
  UINT64  MairEl1;

  QC_SL_DIAG_READ_SYSREG ("sctlr_el1", SctlrEl1);
  QC_SL_DIAG_READ_SYSREG ("tcr_el1", TcrEl1);
  QC_SL_DIAG_READ_SYSREG ("ttbr0_el1", Ttbr0El1);
  QC_SL_DIAG_READ_SYSREG ("ttbr1_el1", Ttbr1El1);
  QC_SL_DIAG_READ_SYSREG ("vbar_el1", VbarEl1);
  QC_SL_DIAG_READ_SYSREG ("mair_el1", MairEl1);

  DEBUG ((
    DEBUG_ERROR,
    "QcSlDiag[%a] SCTLR_EL1=%lx M=%d C=%d I=%d WXN=%d TCR_EL1=%lx TTBR0_EL1=%lx TTBR1_EL1=%lx VBAR_EL1=%lx MAIR_EL1=%lx\n",
    Tag,
    SctlrEl1,
    SctlrEl1 & 1,
    (SctlrEl1 >> 2) & 1,
    (SctlrEl1 >> 12) & 1,
    (SctlrEl1 >> 19) & 1,
    TcrEl1,
    Ttbr0El1,
    Ttbr1El1,
    VbarEl1,
    MairEl1
    ));
}

STATIC
VOID
QcSlLogRegs (
  IN CONST CHAR8  *Tag
  )
{
  QcSlLogEl2Regs (Tag);
  QcSlLogEl1Regs (Tag);
}

// Logs every descriptor and flags the ones that hold the EL2 vector table or
// the current stack. Conventional memory there can be reclaimed by the OS loader.
STATIC
VOID
QcSlDumpMemoryMapInternal (
  VOID
  )
{
  EFI_STATUS              Status;
  UINTN                   MapSize;
  UINTN                   MapKey;
  UINTN                   DescSize;
  UINT32                  DescVersion;
  EFI_MEMORY_DESCRIPTOR   *Map;
  EFI_MEMORY_DESCRIPTOR   *Desc;
  EFI_MEMORY_DESCRIPTOR   *End;
  UINT64                  VbarEl2;
  UINT64                  Sp;
  UINT64                  Start;
  UINT64                  Stop;
  BOOLEAN                 VbarInMap;
  BOOLEAN                 SpInMap;

  __asm__ volatile ("mrs %0, vbar_el2" : "=r" (VbarEl2));
  __asm__ volatile ("mov %0, sp" : "=r" (Sp));

  MapSize = 0;
  Status  = gBS->GetMemoryMap (&MapSize, NULL, &MapKey, &DescSize, &DescVersion);
  if (Status != EFI_BUFFER_TOO_SMALL) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: GetMemoryMap size query failed: %r\n", Status));
    return;
  }

  // Extra room for descriptors added by the allocation below.
  MapSize += 4 * DescSize;
  Map      = AllocatePool (MapSize);
  if (Map == NULL) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: could not allocate memory map buffer\n"));
    return;
  }

  Status = gBS->GetMemoryMap (&MapSize, Map, &MapKey, &DescSize, &DescVersion);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: GetMemoryMap failed: %r\n", Status));
    FreePool (Map);
    return;
  }

  VbarInMap = FALSE;
  SpInMap   = FALSE;
  End       = (EFI_MEMORY_DESCRIPTOR *)((UINT8 *)Map + MapSize);

  for (Desc = Map; Desc < End; Desc = (EFI_MEMORY_DESCRIPTOR *)((UINT8 *)Desc + DescSize)) {
    Start = Desc->PhysicalStart;
    Stop  = Start + (Desc->NumberOfPages << EFI_PAGE_SHIFT);

    DEBUG ((
      DEBUG_ERROR,
      "QcSlDiag: MAP type=%d start=%lx end=%lx attr=%lx\n",
      Desc->Type,
      Start,
      Stop,
      Desc->Attribute
      ));

    if ((VbarEl2 >= Start) && (VbarEl2 < Stop)) {
      VbarInMap = TRUE;
      DEBUG ((DEBUG_ERROR, "QcSlDiag: VBAR_EL2 %lx is in type %d region\n", VbarEl2, Desc->Type));
    }

    if ((Sp >= Start) && (Sp < Stop)) {
      SpInMap = TRUE;
      DEBUG ((DEBUG_ERROR, "QcSlDiag: SP %lx is in type %d region\n", Sp, Desc->Type));
    }
  }

  if (!VbarInMap) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: VBAR_EL2 %lx is not covered by the memory map\n", VbarEl2));
  }

  if (!SpInMap) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: SP %lx is not covered by the memory map\n", Sp));
  }

  FreePool (Map);
}

// Runs inside ExitBootServices. It must not allocate or call GetMemoryMap.
STATIC
VOID
EFIAPI
QcSlExitBootServicesDiag (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  QcSlLogRegs ("ExitBootServices");
}

VOID
QcSlRegisterDiagnostics (
  VOID
  )
{
  EFI_STATUS  Status;
  EFI_EVENT   ExitEvent;

  QcSlLogRegs ("ReadyToBoot");
  QcSlDumpMemoryMapInternal ();

  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  QcSlExitBootServicesDiag,
                  NULL,
                  &gEfiEventExitBootServicesGuid,
                  &ExitEvent
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSlDiag: could not register ExitBootServices notify: %r\n", Status));
  }
}
