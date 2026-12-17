/** @file
  Hands the UEFI ACPI tables to the hypervisor as an ACPI PIL image.


  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>

#include <IndustryStandard/Acpi.h>

#include <Guid/Acpi.h>
#include <Guid/EventGroup.h>

#include <Library/TimerLib.h>
#include <Library/ArmLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

//
// PIL SMCs as the hypervisor registers them (hyp_syscall_entry_pil_*).
//
#define PIL_SMC_INIT_IMAGE        0x02000201U
#define PIL_SMC_MEM_AREA          0x02000202U
#define PIL_SMC_AUTH_RESET        0x02000205U
#define PIL_SMC_UNLOCK_AREA       0x02000206U
#define PIL_SMC_IS_SUPPORTED      0x02000207U
#define PIL_PARAM_ID_INIT_IMAGE   0x82U // proc (value), metadata (buffer rw)
#define PIL_PARAM_ID_MEM_AREA     0x3U
#define PIL_PARAM_ID_ONE_VALUE    0x1U

#define TZ_PIL_AUTH_ACPI  22

//
// ACPI container (hypervisor ACPI_HEADER_INFO / ACPI_TABLE_INFO).
//
#define ACPI_CONTAINER_SIGNATURE  SIGNATURE_32 ('A', 'C', 'P', 'I')
#define ACPI_CONTAINER_MAX        64 // ACPI_MAX_TABLES in acpi.c

#pragma pack(1)
typedef struct {
  UINT32    Signature;
  UINT32    NumberOfTables;
} ACPI_PIL_HEADER_INFO;

typedef struct {
  UINT32    Offset;
  UINT32    FileSize;
  UINT32    MemSize;
} ACPI_PIL_TABLE_INFO;

typedef struct {
  UINT8     Ident[16];
  UINT16    Type;
  UINT16    Machine;
  UINT32    Version;
  UINT32    Entry;
  UINT32    PhOff;
  UINT32    ShOff;
  UINT32    Flags;
  UINT16    EhSize;
  UINT16    PhEntSize;
  UINT16    PhNum;
  UINT16    ShEntSize;
  UINT16    ShNum;
  UINT16    ShStrNdx;
} ELF32_EHDR;

typedef struct {
  UINT32    Type;
  UINT32    Offset;
  UINT32    VAddr;
  UINT32    PAddr;
  UINT32    FileSz;
  UINT32    MemSz;
  UINT32    Flags;
  UINT32    Align;
} ELF32_PHDR;

//
// MBN v6 hash segment header (no signature, no certificate chain).
//
typedef struct {
  UINT32    ImageId;
  UINT32    HeaderVersion;
  UINT32    ImageSrc;
  UINT32    ImageDestPtr;
  UINT32    ImageSize;
  UINT32    CodeSize;
  UINT32    SignaturePtr;
  UINT32    SignatureSize;
  UINT32    CertChainPtr;
  UINT32    CertChainSize;
  UINT32    MetadataSizeQti;
  UINT32    MetadataSize;
} MBN_V6_HEADER;
#pragma pack()

//
// Program header flags, as in the SC8180X ACPI.elf.
//
#define PHDR_FLAGS_ELF_HEADERS  0x07000000U // segment type 7: ELF/program headers
#define PHDR_FLAGS_HASH         0x02200000U // segment type 2: hash, read-only
#define PHDR_FLAGS_ACPI         0x08000007U // loadable RWX
#define ELF_FLAGS               0x05000002U
#define PT_NULL                 0
#define PT_LOAD                 1
#define EM_ARM                  40
#define ET_EXEC                 2

#define ACPI_PIL_NUM_PHDRS  3
#define ACPI_PIL_HEADERS_SIZE \
  (sizeof (ELF32_EHDR) + ACPI_PIL_NUM_PHDRS * sizeof (ELF32_PHDR))
#define ACPI_PIL_HASH_SIZE \
  (sizeof (MBN_V6_HEADER) + ACPI_PIL_NUM_PHDRS * SHA384_DIGEST_SIZE)

//
// The hypervisor's six XSDT tables (XSDT_TABLES_INFO in acpi.c): without
// any of them acpi_bring_up fails.
//
STATIC CONST UINT32  mRequiredTables[] = {
  EFI_ACPI_6_3_IO_REMAPPING_TABLE_SIGNATURE,
  EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_SIGNATURE,
  SIGNATURE_32 ('C', 'S', 'R', 'T'),
  EFI_ACPI_6_3_GENERIC_TIMER_DESCRIPTION_TABLE_SIGNATURE,
  EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_SIGNATURE,
  EFI_ACPI_6_3_PCI_EXPRESS_MEMORY_MAPPED_CONFIGURATION_SPACE_BASE_ADDRESS_DESCRIPTION_TABLE_SIGNATURE
};

typedef struct {
  CONST EFI_ACPI_DESCRIPTION_HEADER    *Tables[ACPI_CONTAINER_MAX];
  UINTN                                Count;
} ACPI_PIL_TABLE_LIST;

STATIC EFI_EVENT  mReadyToBootEvent;

/**
  Add Table to List unless it is NULL or already there.
**/
STATIC
VOID
AcpiPilAddTable (
  IN OUT ACPI_PIL_TABLE_LIST  *List,
  IN UINT64                   Address
  )
{
  CONST EFI_ACPI_DESCRIPTION_HEADER  *Table;
  UINTN                              Index;

  Table = (CONST EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Address;
  if (Table == NULL) {
    return;
  }

  for (Index = 0; Index < List->Count; Index++) {
    if (List->Tables[Index] == Table) {
      return;
    }
  }

  if (List->Count == ACPI_CONTAINER_MAX) {
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: more than %u tables, %4.4a dropped\n", ACPI_CONTAINER_MAX, &Table->Signature));
    return;
  }

  List->Tables[List->Count++] = Table;
}

/**
  Every table the OS sees: the XSDT entries, then the DSDT and FACS the FADT
  points to (the SC8180X image carries both too).
**/
STATIC
EFI_STATUS
AcpiPilCollectTables (
  OUT ACPI_PIL_TABLE_LIST  *List
  )
{
  EFI_STATUS                                    Status;
  EFI_ACPI_6_3_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *Xsdt;
  UINTN                                         Entries;
  UINTN                                         Index;
  UINT64                                        Entry;
  EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE     *Fadt;

  List->Count = 0;

  Status = EfiGetSystemConfigurationTable (&gEfiAcpi20TableGuid, (VOID **)&Rsdp);
  if (EFI_ERROR (Status) || (Rsdp == NULL) || (Rsdp->XsdtAddress == 0)) {
    return EFI_NOT_FOUND;
  }

  Xsdt    = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Rsdp->XsdtAddress;
  Entries = (Xsdt->Length - sizeof (EFI_ACPI_DESCRIPTION_HEADER)) / sizeof (UINT64);
  Fadt    = NULL;

  for (Index = 0; Index < Entries; Index++) {
    // XSDT entries are not 8-byte aligned.
    Entry = ReadUnaligned64 ((UINT64 *)((UINT8 *)(Xsdt + 1) + Index * sizeof (UINT64)));
    AcpiPilAddTable (List, Entry);
    if ((Entry != 0) &&
        (((EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Entry)->Signature == EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_SIGNATURE))
    {
      Fadt = (EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE *)(UINTN)Entry;
    }
  }

  if (Fadt != NULL) {
    AcpiPilAddTable (List, (Fadt->XDsdt != 0) ? Fadt->XDsdt : Fadt->Dsdt);
    AcpiPilAddTable (List, (Fadt->XFirmwareCtrl != 0) ? Fadt->XFirmwareCtrl : Fadt->FirmwareCtrl);
  }

  for (Index = 0; Index < ARRAY_SIZE (mRequiredTables); Index++) {
    UINTN  Table;

    for (Table = 0; Table < List->Count; Table++) {
      if (List->Tables[Table]->Signature == mRequiredTables[Index]) {
        break;
      }
    }

    if (Table == List->Count) {
      DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: no %4.4a table, the hypervisor will reject the image\n", &mRequiredTables[Index]));
    }
  }

  return (List->Count != 0) ? EFI_SUCCESS : EFI_NOT_FOUND;
}

/**
  Page(s) a table occupies in the container. One byte more than its length:
  the hypervisor rejects a table that ends exactly at the end of the segment.
**/
STATIC
UINT32
AcpiPilTableMemSize (
  IN CONST EFI_ACPI_DESCRIPTION_HEADER  *Table
  )
{
  return (UINT32)ALIGN_VALUE ((UINTN)Table->Length + 1, EFI_PAGE_SIZE);
}

/**
  Write the container (header, table list, page-aligned tables) to Image,
  which holds ImageSize bytes.
**/
STATIC
VOID
AcpiPilBuildContainer (
  IN CONST ACPI_PIL_TABLE_LIST  *List,
  OUT UINT8                     *Image,
  IN UINTN                      ImageSize
  )
{
  ACPI_PIL_HEADER_INFO  *Header;
  ACPI_PIL_TABLE_INFO   *Info;
  UINT32                Offset;
  UINTN                 Index;

  ZeroMem (Image, ImageSize);

  Header                 = (ACPI_PIL_HEADER_INFO *)Image;
  Header->Signature      = ACPI_CONTAINER_SIGNATURE;
  Header->NumberOfTables = (UINT32)List->Count;
  Info                   = (ACPI_PIL_TABLE_INFO *)(Header + 1);

  Offset = EFI_PAGE_SIZE;
  for (Index = 0; Index < List->Count; Index++) {
    Info[Index].Offset   = Offset;
    Info[Index].FileSize = List->Tables[Index]->Length;
    Info[Index].MemSize  = AcpiPilTableMemSize (List->Tables[Index]);
    CopyMem (Image + Offset, List->Tables[Index], List->Tables[Index]->Length);
    Offset += Info[Index].MemSize;
  }

  ASSERT (Offset == ImageSize);
}

/**
  Build the ELF and hash segment for a container loaded at ImageBase:
  Metadata receives what pil_init_image reads (ELF header, program headers,
  hash segment, back to back).
**/
STATIC
VOID
AcpiPilBuildMetadata (
  IN CONST UINT8  *Image,
  IN UINTN        ImageSize,
  IN UINT32       ImageBase,
  OUT UINT8       *Metadata
  )
{
  ELF32_EHDR     *Ehdr;
  ELF32_PHDR     *Phdr;
  MBN_V6_HEADER  *Hash;
  UINT8          *Digests;

  STATIC CONST UINT8  Ident[16] = { 0x7F, 'E', 'L', 'F', 1, 1, 1 };

  ZeroMem (Metadata, ACPI_PIL_HEADERS_SIZE + ACPI_PIL_HASH_SIZE);

  Ehdr = (ELF32_EHDR *)Metadata;
  CopyMem (Ehdr->Ident, Ident, sizeof (Ident));
  Ehdr->Type      = ET_EXEC;
  Ehdr->Machine   = EM_ARM;
  Ehdr->Version   = 1;
  Ehdr->Entry     = ImageBase; // must lie in the image (PIL_setMemArea)
  Ehdr->PhOff     = sizeof (ELF32_EHDR);
  Ehdr->Flags     = ELF_FLAGS;
  Ehdr->EhSize    = sizeof (ELF32_EHDR);
  Ehdr->PhEntSize = sizeof (ELF32_PHDR);
  Ehdr->PhNum     = ACPI_PIL_NUM_PHDRS;

  //
  // File offsets as if written out as ACPI.elf: headers at 0, hash segment
  // at 0x1000, the container on the next page.
  //
  Phdr = (ELF32_PHDR *)(Ehdr + 1);

  Phdr[0].Type   = PT_NULL;
  Phdr[0].FileSz = ACPI_PIL_HEADERS_SIZE;
  Phdr[0].Flags  = PHDR_FLAGS_ELF_HEADERS;

  Phdr[1].Type   = PT_NULL;
  Phdr[1].Offset = EFI_PAGE_SIZE;
  Phdr[1].VAddr  = ImageBase + (UINT32)ImageSize;
  Phdr[1].PAddr  = Phdr[1].VAddr;
  Phdr[1].FileSz = ACPI_PIL_HASH_SIZE;
  Phdr[1].MemSz  = EFI_PAGE_SIZE;
  Phdr[1].Flags  = PHDR_FLAGS_HASH;
  Phdr[1].Align  = EFI_PAGE_SIZE;

  Phdr[2].Type   = PT_LOAD;
  Phdr[2].Offset = 2 * EFI_PAGE_SIZE;
  Phdr[2].VAddr  = ImageBase;
  Phdr[2].PAddr  = ImageBase;
  Phdr[2].FileSz = (UINT32)ImageSize;
  Phdr[2].MemSz  = (UINT32)ImageSize;
  Phdr[2].Flags  = PHDR_FLAGS_ACPI;
  Phdr[2].Align  = EFI_PAGE_SIZE;

  //
  // The hypervisor does not check the hashes (self_auth); they are filled
  // in anyway so the image is well formed. Slot 1 (the hash segment) is zero.
  //
  Hash                = (MBN_V6_HEADER *)(Phdr + ACPI_PIL_NUM_PHDRS);
  Hash->HeaderVersion = 6;
  Hash->ImageSize     = ACPI_PIL_NUM_PHDRS * SHA384_DIGEST_SIZE;
  Hash->CodeSize      = Hash->ImageSize;
  Hash->SignaturePtr  = MAX_UINT32;
  Hash->CertChainPtr  = MAX_UINT32;

  Digests = (UINT8 *)(Hash + 1);
  if (!Sha384HashAll (Metadata, ACPI_PIL_HEADERS_SIZE, Digests) ||
      !Sha384HashAll (Image, ImageSize, Digests + 2 * SHA384_DIGEST_SIZE))
  {
    DEBUG ((DEBUG_WARN, "QcAcpiPilDxe: SHA-384 unavailable, hash segment left empty\n"));
    ZeroMem (Digests, ACPI_PIL_NUM_PHDRS * SHA384_DIGEST_SIZE);
  }
}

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

#define SCM_MAX_NUM_PARAMETERS 10
#define SCM_MAX_NUM_RESULTS 4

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

EFI_STATUS
QcScmSipSysCallEL2Common (
  IN  UINT32   SmcId,
  IN  UINT32   ParamId,
  IN  UINT64   Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64   Results[SCM_MAX_NUM_RESULTS]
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
  Call[0] = (UINT64)(SmcId | BIT30);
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
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

/**
  One PIL call. The hypervisor returns its result in x0 (0 on success).
**/
STATIC
EFI_STATUS
AcpiPilCall (
  IN UINT32  SmcId,
  IN UINT32  ParamId,
  IN UINT64  Param0,
  IN UINT64  Param1,
  IN UINT64  Param2
  )
{
  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64  Results[SCM_MAX_NUM_RESULTS];

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Parameters[0] = Param0;
  Parameters[1] = Param1;
  Parameters[2] = Param2;

  // A plain standard SMC, which the resident hypervisor traps.
  return QcScmSipSysCallEL2Common (SmcId, ParamId, Parameters, Results);
}

STATIC
VOID
EFIAPI
AcpiPilReadyToBoot (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  EFI_STATUS            Status;
  ACPI_PIL_TABLE_LIST   *List;
  UINTN                 ImageSize;
  UINTN                 Index;
  UINT8                 *Image;
  UINT8                 *Metadata;
  EFI_PHYSICAL_ADDRESS  Address;

  //
  // Once per boot: ReadyToBoot is signalled again for each boot option.
  //
  gBS->CloseEvent (Event);

  Image     = NULL;
  Metadata  = NULL;
  ImageSize = 0;
  List      = AllocateZeroPool (sizeof (*List));
  if (List == NULL) {
    return;
  }

  Status = AcpiPilCall (PIL_SMC_IS_SUPPORTED, PIL_PARAM_ID_ONE_VALUE, TZ_PIL_AUTH_ACPI, 0, 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "QcAcpiPilDxe: hypervisor has no ACPI PIL subsystem, skipping\n"));
    goto Done;
  }

  Status = AcpiPilCollectTables (List);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: no ACPI tables installed\n"));
    goto Done;
  }

  ImageSize = EFI_PAGE_SIZE;
  for (Index = 0; Index < List->Count; Index++) {
    ImageSize += AcpiPilTableMemSize (List->Tables[Index]);
  }

  //
  // Page-allocated: the hypervisor moves these pages out of the HLOS stage 2
  // tables while it works on them. Below 4 GB: the ELF is 32-bit.
  //
  Address = MAX_UINT32;
  Status  = gBS->AllocatePages (AllocateMaxAddress, EfiBootServicesData, EFI_SIZE_TO_PAGES (ImageSize), &Address);
  if (EFI_ERROR (Status)) {
    goto Done;
  }

  Image = (UINT8 *)(UINTN)Address;

  Metadata = AllocatePages (1);
  if (Metadata == NULL) {
    goto Done;
  }

  AcpiPilBuildContainer (List, Image, ImageSize);
  AcpiPilBuildMetadata (Image, ImageSize, (UINT32)Address, Metadata);

  //
  // The hypervisor maps both buffers non-cacheable (pil_map_memory: device
  // memory for the HYP VM), so they must be in DRAM before it reads them.
  //
  WriteBackDataCacheRange (Image, ImageSize);
  WriteBackDataCacheRange (Metadata, EFI_PAGE_SIZE);

  Status = AcpiPilCall (PIL_SMC_INIT_IMAGE, PIL_PARAM_ID_INIT_IMAGE, TZ_PIL_AUTH_ACPI, (UINTN)Metadata, 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: pil_init_image failed\n"));
    goto Done;
  }

  Status = AcpiPilCall (PIL_SMC_MEM_AREA, PIL_PARAM_ID_MEM_AREA, TZ_PIL_AUTH_ACPI, Address, ImageSize);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: pil_mem_area failed\n"));
    goto Unlock;
  }

  Status = AcpiPilCall (PIL_SMC_AUTH_RESET, PIL_PARAM_ID_ONE_VALUE, TZ_PIL_AUTH_ACPI, 0, 0);
  if (EFI_ERROR (Status)) {
    // A failed auth_reset already resets the subsystem in the hypervisor.
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: pil_auth_reset failed, hypervisor XSDT not built\n"));
    goto Done;
  }

  DEBUG ((
    DEBUG_INFO,
    "QcAcpiPilDxe: %u ACPI tables (0x%lx bytes at 0x%lx) handed to the hypervisor\n",
    List->Count,
    (UINT64)ImageSize,
    Address
    ));

Unlock:
  //
  // The hypervisor keeps its own XSDT copy (acpi.c XSDT_INFO); unlocking
  // clears its record of the memory area so the pages can be freed.
  //
  if (EFI_ERROR (AcpiPilCall (PIL_SMC_UNLOCK_AREA, PIL_PARAM_ID_ONE_VALUE, TZ_PIL_AUTH_ACPI, 0, 0))) {
    DEBUG ((DEBUG_ERROR, "QcAcpiPilDxe: pil_unlock_area failed, image pages kept\n"));
    Image    = NULL;
    Metadata = NULL;
  }

Done:
  if (Image != NULL) {
    gBS->FreePages ((EFI_PHYSICAL_ADDRESS)(UINTN)Image, EFI_SIZE_TO_PAGES (ImageSize));
  }

  if (Metadata != NULL) {
    FreePages (Metadata, 1);
  }

  FreePool (List);
}

EFI_STATUS
EFIAPI
QcAcpiPilDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  //
  // At EL2 there is no hypervisor: these SMCs would reach TZ, which does not
  // know this image.
  //
  if (ArmReadCurrentEL () == AARCH64_EL2) {
    return EFI_SUCCESS;
  }

  //
  // TPL_CALLBACK: runs after the TPL_NOTIFY ReadyToBoot handlers that still
  // change ACPI (BootGraphicsResourceTableDxe installs the BGRT there).
  //
  return gBS->CreateEventEx (
                EVT_NOTIFY_SIGNAL,
                TPL_CALLBACK,
                AcpiPilReadyToBoot,
                NULL,
                &gEfiEventReadyToBootGuid,
                &mReadyToBootEvent
                );
}
