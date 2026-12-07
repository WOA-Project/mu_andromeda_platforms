/** @file
  Secure Launch ACPI setup. Republishes the firmware XSDT, with every table
  BDS has already patched, and repoints the RSDP at the copy.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Guid/Acpi.h>
#include <IndustryStandard/Acpi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

STATIC
EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER *
GetRsdp (
  VOID
  )
{
  EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_STATUS                                    Status;

  Status = EfiGetSystemConfigurationTable (&gEfiAcpi20TableGuid, (VOID **)&Rsdp);
  if (EFI_ERROR (Status) || (Rsdp == NULL) || (Rsdp->XsdtAddress == 0)) {
    return NULL;
  }

  return Rsdp;
}

UINT8
QcSlChecksum (
  IN CONST VOID  *Data,
  IN UINTN       Size
  )
{
  CONST UINT8  *Bytes = Data;
  UINT8        Sum    = 0;
  UINTN        Index;

  for (Index = 0; Index < Size; Index++) {
    Sum = (UINT8)(Sum + Bytes[Index]);
  }

  return Sum;
}

EFI_ACPI_DESCRIPTION_HEADER *
QcSlGetFirmwareXsdt (
  VOID
  )
{
  EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *Xsdt;

  Rsdp = GetRsdp ();
  if (Rsdp == NULL) {
    return NULL;
  }

  Xsdt = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Rsdp->XsdtAddress;
  if (Xsdt->Signature != EFI_ACPI_6_0_EXTENDED_SYSTEM_DESCRIPTION_TABLE_SIGNATURE) {
    return NULL;
  }

  return Xsdt;
}

EFI_ACPI_DESCRIPTION_HEADER *
QcSlFindXsdtTable (
  IN EFI_ACPI_DESCRIPTION_HEADER  *Xsdt,
  IN UINT32                       Signature
  )
{
  UINTN                        Count;
  UINTN                        Index;
  EFI_ACPI_DESCRIPTION_HEADER  *Table;
  UINT64                       *Entries;

  Count   = (Xsdt->Length - sizeof (EFI_ACPI_DESCRIPTION_HEADER)) / sizeof (UINT64);
  Entries = (UINT64 *)((UINT8 *)Xsdt + sizeof (EFI_ACPI_DESCRIPTION_HEADER));

  for (Index = 0; Index < Count; Index++) {
    Table = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Entries[Index];
    if ((Table != NULL) && (Table->Signature == Signature)) {
      return Table;
    }
  }

  return NULL;
}

// Copies every XSDT entry into a new XSDT and repoints the RSDP at it. The
// copy is made at ReadyToBoot, so it includes the tables BDS has patched.
EFI_STATUS
QcSlPublishXsdt (
  VOID
  )
{
  EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *SourceXsdt;
  EFI_ACPI_DESCRIPTION_HEADER                   *Xsdt;
  UINT64                                        *SourceEntries;
  UINT64                                        *Entries;
  UINTN                                         Count;
  UINTN                                         Pages;

  Rsdp       = GetRsdp ();
  SourceXsdt = QcSlGetFirmwareXsdt ();
  if ((Rsdp == NULL) || (SourceXsdt == NULL) || (SourceXsdt->Length < sizeof (EFI_ACPI_DESCRIPTION_HEADER))) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: no valid ACPI 2.0 RSDP or XSDT, skipping XSDT publish\n"));
    return EFI_NOT_FOUND;
  }

  Count = (SourceXsdt->Length - sizeof (EFI_ACPI_DESCRIPTION_HEADER)) / sizeof (UINT64);
  Pages = EFI_SIZE_TO_PAGES (sizeof (EFI_ACPI_DESCRIPTION_HEADER) + (Count * sizeof (UINT64)));
  Xsdt  = AllocateReservedPages (Pages);
  if (Xsdt == NULL) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: out of memory for XSDT\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  ZeroMem (Xsdt, EFI_PAGES_TO_SIZE (Pages));
  SourceEntries = (UINT64 *)((UINT8 *)SourceXsdt + sizeof (EFI_ACPI_DESCRIPTION_HEADER));
  Entries       = (UINT64 *)((UINT8 *)Xsdt + sizeof (EFI_ACPI_DESCRIPTION_HEADER));
  CopyMem (Entries, SourceEntries, Count * sizeof (UINT64));

  // Six-table filter used by hyp.elf's LAUNCH path (IORT, APIC, CSRT, GTDT, FACP, MCFG).
  // Kept for reference; enable together with the Length update below.
  //
  // UINTN  Kept = 0;
  // for (UINTN I = 0; I < Count; I++) {
  //   EFI_ACPI_DESCRIPTION_HEADER *Table = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)SourceEntries[I];
  //   UINT32 Sig = Table->Signature;
  //   if ((Sig == SIGNATURE_32 ('I', 'O', 'R', 'T')) || (Sig == SIGNATURE_32 ('A', 'P', 'I', 'C')) ||
  //       (Sig == SIGNATURE_32 ('C', 'S', 'R', 'T')) || (Sig == SIGNATURE_32 ('G', 'T', 'D', 'T')) ||
  //       (Sig == SIGNATURE_32 ('F', 'A', 'C', 'P')) || (Sig == SIGNATURE_32 ('M', 'C', 'F', 'G'))) {
  //     Entries[Kept++] = SourceEntries[I];
  //   }
  // }
  // Count = Kept;

  Xsdt->Signature       = EFI_ACPI_6_0_EXTENDED_SYSTEM_DESCRIPTION_TABLE_SIGNATURE;
  Xsdt->Revision        = 1;
  CopyMem (Xsdt->OemId, SourceXsdt->OemId, sizeof (Xsdt->OemId));
  CopyMem (&Xsdt->OemTableId, QC_SL_XSDT_OEM_TABLE_ID, sizeof (Xsdt->OemTableId));
  Xsdt->OemRevision     = SourceXsdt->OemRevision;
  Xsdt->CreatorId       = SourceXsdt->CreatorId;
  Xsdt->CreatorRevision = SourceXsdt->CreatorRevision;
  Xsdt->Length          = (UINT32)(sizeof (EFI_ACPI_DESCRIPTION_HEADER) + (Count * sizeof (UINT64)));
  Xsdt->Checksum        = 0;
  Xsdt->Checksum        = (UINT8)(0 - QcSlChecksum (Xsdt, Xsdt->Length));

  // The OS reads the XSDT through the RSDP, so the RSDP must point at the copy.
  // Whether hyp repoints the RSDP is not confirmed statically.
  Rsdp->XsdtAddress      = (UINT64)(UINTN)Xsdt;
  Rsdp->Checksum         = 0;
  Rsdp->Checksum         = (UINT8)(0 - QcSlChecksum (Rsdp, sizeof (EFI_ACPI_1_0_ROOT_SYSTEM_DESCRIPTION_POINTER)));
  Rsdp->Length           = sizeof (EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER);
  Rsdp->ExtendedChecksum = 0;
  Rsdp->ExtendedChecksum = (UINT8)(0 - QcSlChecksum (Rsdp, Rsdp->Length));

  WriteBackInvalidateDataCacheRange (Xsdt, Xsdt->Length);
  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: XSDT republished with %d tables\n", Count));
  return EFI_SUCCESS;
}
