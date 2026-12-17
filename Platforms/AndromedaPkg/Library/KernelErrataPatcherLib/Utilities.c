/** @file
  Bounded discovery of the Windows OS loader.

  Copyright (c) 2022-2023 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include "KernelErrataPatcherLib.h"

#define MEMORY_MAP_BUFFER_SIZE 0x40000
#define WINLOAD_SUBSYSTEM 16
#define MAX_PE_SECTIONS 96

STATIC UINT64 mMemoryMap[MEMORY_MAP_BUFFER_SIZE / sizeof(UINT64)];
STATIC UINTN  mMemoryMapSize;
STATIC UINTN  mDescriptorSize;

/**
  Check whether a page has an identity-mapped translation with the requested
  access at the current exception level.

  @param[in] Page         Page-aligned address to check.
  @param[in] WriteAccess  TRUE to check write access, FALSE to check read access.

  @retval TRUE   The EL1 or EL2 translation permits the requested access.
  @retval FALSE  The translation failed, is not identity-mapped, or the
                 current exception level is unsupported.
**/
BOOLEAN
PageHasIdentityAccess(EFI_PHYSICAL_ADDRESS Page, BOOLEAN WriteAccess)
{
  UINTN  CurrentEl = ArmReadCurrentEL();
  UINT64 SavedPar;
  UINT64 Par;

  if (CurrentEl != AARCH64_EL1 && CurrentEl != AARCH64_EL2) {
    DEBUG((DEBUG_ERROR, "KernelErrataPatcher: unsupported exception level %u\n",
           (UINT32)(CurrentEl >> 2)));
    return FALSE;
  }

  __asm__ volatile("mrs %0, par_el1" : "=r"(SavedPar) : : "memory");

  if (CurrentEl == AARCH64_EL1) {
    if (WriteAccess) {
      __asm__ volatile("at s1e1w, %0" : : "r"(Page) : "memory");
    }
    else {
      __asm__ volatile("at s1e1r, %0" : : "r"(Page) : "memory");
    }
  }
  else {
    if (WriteAccess) {
      __asm__ volatile("at s1e2w, %0" : : "r"(Page) : "memory");
    }
    else {
      __asm__ volatile("at s1e2r, %0" : : "r"(Page) : "memory");
    }
  }

  __asm__ volatile(
      "isb\n"
      "mrs %0, par_el1\n"
      "msr par_el1, %1\n"
      "isb\n"
      : "=&r"(Par)
      : "r"(SavedPar)
      : "memory");

  return (Par & 1) == 0 && (Par & 0x0000FFFFFFFFF000ULL) == Page;
}

/**
  Check whether a page belongs to loader or boot-services memory and has a
  readable, identity-mapped translation at the current exception level.

  @param[in] Page  Page-aligned address to check.

  @retval TRUE   The memory map and current EL translation permit the read.
  @retval FALSE  The page is not eligible or its translation failed.
**/
STATIC BOOLEAN
PageIsReadable(EFI_PHYSICAL_ADDRESS Page)
{
  for (UINTN Offset = 0; Offset < mMemoryMapSize; Offset += mDescriptorSize) {
    EFI_MEMORY_DESCRIPTOR *Descriptor =
        (EFI_MEMORY_DESCRIPTOR *)((UINT8 *)mMemoryMap + Offset);

    if (Descriptor->Type != EfiLoaderCode &&
        Descriptor->Type != EfiLoaderData &&
        Descriptor->Type != EfiBootServicesCode &&
        Descriptor->Type != EfiBootServicesData) {
      continue;
    }

    if (Page < Descriptor->PhysicalStart ||
        ((Page - Descriptor->PhysicalStart) >> EFI_PAGE_SHIFT) >=
            Descriptor->NumberOfPages) {
      continue;
    }

    // The existing patcher addresses winload by physical address.
    return PageHasIdentityAccess(Page, FALSE);
  }

  return FALSE;
}

/**
  Check every page covering a nonempty address range.

  @param[in] Address  Start of the range.
  @param[in] Size     Size of the range in bytes.

  @retval TRUE   Every page passes PageIsReadable().
  @retval FALSE  The range is empty, overflows, or contains an ineligible page.
**/
STATIC BOOLEAN
ReadableRange(EFI_PHYSICAL_ADDRESS Address, UINTN Size)
{
  EFI_PHYSICAL_ADDRESS Page;
  EFI_PHYSICAL_ADDRESS Last;

  if (Size == 0 || Address > MAX_UINT64 - (Size - 1)) {
    return FALSE;
  }

  Page = Address & ~(EFI_PAGE_SIZE - 1ULL);
  Last = (Address + Size - 1) & ~(EFI_PAGE_SIZE - 1ULL);
  for (;;) {
    if (!PageIsReadable(Page)) {
      return FALSE;
    }

    if (Page == Last) {
      return TRUE;
    }

    Page += EFI_PAGE_SIZE;
  }
}

/**
  Check whether an offset and length fit within an image.

  @param[in] Offset     Offset from the start of the image.
  @param[in] Length     Length of the range in bytes.
  @param[in] ImageSize  Size of the image in bytes.

  @retval TRUE   The range fits within the image.
  @retval FALSE  The range extends beyond the image.
**/
STATIC BOOLEAN
InImage(UINTN Offset, UINTN Length, UINTN ImageSize)
{
  return Offset <= ImageSize && Length <= ImageSize - Offset;
}

/**
  Validate a loaded ARM64 PE image and identify its caller's executable section.

  The export name is used to identify winload; it does not authenticate the
  image. The caller must ensure that the supplied image range is readable.

  @param[in]  Base           Address of the loaded image.
  @param[in]  AvailableSize  Number of readable bytes starting at Base.
  @param[in]  Caller         ExitBootServices return address to locate.
  @param[out] Image          Image and executable-section bounds on success.

  @retval TRUE   The image is identified as winload and contains Caller.
  @retval FALSE  The image, its metadata, or the caller location is invalid.
**/
BOOLEAN
ValidateWinloadImage(EFI_PHYSICAL_ADDRESS Base, UINTN AvailableSize,
                     EFI_PHYSICAL_ADDRESS Caller, WINLOAD_IMAGE *Image)
{
  EFI_IMAGE_DOS_HEADER        Dos;
  EFI_IMAGE_NT_HEADERS64      Nt;
  EFI_IMAGE_EXPORT_DIRECTORY  Export;
  EFI_IMAGE_DATA_DIRECTORY   *ExportDirectory;
  EFI_IMAGE_SECTION_HEADER    Section;
  UINTN                       SectionOffset;
  UINTN                       ExportRva;
  UINTN                       NameRva;
  BOOLEAN                     Found = FALSE;
  STATIC CONST CHAR8          Name[] = "winload.sys";

  if (AvailableSize < sizeof(Dos) || Base > MAX_UINT64 - AvailableSize) {
    return FALSE;
  }

  CopyMem(&Dos, (VOID *)(UINTN)Base, sizeof(Dos));

  if (Dos.e_magic != EFI_IMAGE_DOS_SIGNATURE ||
      Dos.e_lfanew < sizeof(Dos) || Dos.e_lfanew > EFI_PAGE_SIZE ||
      !InImage(Dos.e_lfanew, sizeof(Nt), AvailableSize)) {
    return FALSE;
  }

  CopyMem(&Nt, (VOID *)(UINTN)(Base + Dos.e_lfanew), sizeof(Nt));

  if (Nt.Signature != EFI_IMAGE_NT_SIGNATURE ||
      Nt.FileHeader.Machine != EFI_IMAGE_MACHINE_AARCH64 ||
      Nt.FileHeader.NumberOfSections == 0 ||
      Nt.FileHeader.NumberOfSections > MAX_PE_SECTIONS ||
      Nt.FileHeader.SizeOfOptionalHeader < sizeof(Nt.OptionalHeader) ||
      Nt.OptionalHeader.Magic != EFI_IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
      Nt.OptionalHeader.Subsystem != WINLOAD_SUBSYSTEM ||
      Nt.OptionalHeader.NumberOfRvaAndSizes < 1 ||
      Nt.OptionalHeader.SizeOfImage == 0 ||
      Nt.OptionalHeader.SizeOfImage > WINLOAD_MAX_IMAGE_SIZE ||
      Nt.OptionalHeader.SizeOfImage > AvailableSize ||
      Nt.OptionalHeader.SizeOfHeaders < Dos.e_lfanew + sizeof(Nt) ||
      Nt.OptionalHeader.SizeOfHeaders > Nt.OptionalHeader.SizeOfImage ||
      Base > MAX_UINT64 - Nt.OptionalHeader.SizeOfImage ||
      Caller < Base || Caller - Base >= Nt.OptionalHeader.SizeOfImage) {
    return FALSE;
  }

  SectionOffset = Dos.e_lfanew + sizeof(Nt.Signature) +
                  sizeof(Nt.FileHeader) + Nt.FileHeader.SizeOfOptionalHeader;
  if (!InImage(SectionOffset,
               Nt.FileHeader.NumberOfSections * sizeof(Section),
               Nt.OptionalHeader.SizeOfHeaders)) {
    return FALSE;
  }

  ExportDirectory =
      &Nt.OptionalHeader.DataDirectory[EFI_IMAGE_DIRECTORY_ENTRY_EXPORT];
  ExportRva = ExportDirectory->VirtualAddress;

  if (ExportDirectory->Size < sizeof(Export) ||
      !InImage(ExportRva, ExportDirectory->Size, Nt.OptionalHeader.SizeOfImage)) {
    return FALSE;
  }

  CopyMem(&Export, (VOID *)(UINTN)(Base + ExportRva), sizeof(Export));
  NameRva = Export.Name;

  if (!InImage(NameRva, sizeof(Name), Nt.OptionalHeader.SizeOfImage)) {
    return FALSE;
  }

  // The export name identifies the loader but does not authenticate it.
  for (UINTN Index = 0; Index < sizeof(Name); Index++) {
    CHAR8 Ch = *(CHAR8 *)(UINTN)(Base + NameRva + Index);

    if (Ch >= 'A' && Ch <= 'Z') {
      Ch += 'a' - 'A';
    }

    if (Ch != Name[Index]) {
      return FALSE;
    }
  }

  for (UINTN Index = 0; Index < Nt.FileHeader.NumberOfSections; Index++) {
    CopyMem(&Section, (VOID *)(UINTN)(Base + SectionOffset +
                                     Index * sizeof(Section)),
            sizeof(Section));

    if (!InImage(Section.VirtualAddress, Section.Misc.VirtualSize,
                 Nt.OptionalHeader.SizeOfImage) ||
        (Section.Misc.VirtualSize != 0 &&
         Section.VirtualAddress < Nt.OptionalHeader.SizeOfHeaders)) {
      return FALSE;
    }
    if ((Section.Characteristics & EFI_IMAGE_SCN_MEM_EXECUTE) != 0 &&
        Caller >= Base + Section.VirtualAddress &&
        Caller - (Base + Section.VirtualAddress) < Section.Misc.VirtualSize) {
      if (Found) {
        return FALSE;
      }

      Image->Base       = Base;
      Image->Size       = Nt.OptionalHeader.SizeOfImage;
      Image->HeaderSize = Nt.OptionalHeader.SizeOfHeaders;
      Image->CodeBase   = Base + Section.VirtualAddress;
      Image->CodeSize   = Section.Misc.VirtualSize;
      Found             = TRUE;
    }
  }

  return Found;
}

/**
  Check a candidate image after verifying its pages are readable.

  @param[in]  Base    Candidate image base.
  @param[in]  Caller  ExitBootServices return address to locate.
  @param[out] Image   Image and executable-section bounds on success.

  @retval TRUE   The candidate is identified as winload and contains Caller.
  @retval FALSE  The candidate cannot be read or does not pass validation.
**/
STATIC BOOLEAN
IsWinload(EFI_PHYSICAL_ADDRESS Base, EFI_PHYSICAL_ADDRESS Caller,
          WINLOAD_IMAGE *Image)
{
  EFI_IMAGE_DOS_HEADER   Dos;
  EFI_IMAGE_NT_HEADERS64 Nt;

  if (!ReadableRange(Base, sizeof(Dos))) {
    return FALSE;
  }

  CopyMem(&Dos, (VOID *)(UINTN)Base, sizeof(Dos));

  if (Dos.e_magic != EFI_IMAGE_DOS_SIGNATURE ||
      Dos.e_lfanew < sizeof(Dos) || Dos.e_lfanew > EFI_PAGE_SIZE ||
      Base > MAX_UINT64 - Dos.e_lfanew ||
      !ReadableRange(Base + Dos.e_lfanew, sizeof(Nt))) {
    return FALSE;
  }

  CopyMem(&Nt, (VOID *)(UINTN)(Base + Dos.e_lfanew), sizeof(Nt));

  if (Nt.OptionalHeader.SizeOfImage == 0 ||
      Nt.OptionalHeader.SizeOfImage > WINLOAD_MAX_IMAGE_SIZE ||
      !ReadableRange(Base, Nt.OptionalHeader.SizeOfImage)) {
    return FALSE;
  }

  return ValidateWinloadImage(Base, Nt.OptionalHeader.SizeOfImage, Caller, Image);
}

/**
  Locate the winload image containing an ExitBootServices caller.

  The search uses a fixed memory-map buffer and scans backward by page, bounded
  by WINLOAD_MAX_IMAGE_SIZE. No memory is allocated for the search.

  @param[in]  Caller  ExitBootServices return address to locate.
  @param[out] Image   Image and executable-section bounds on success.

  @retval EFI_SUCCESS           A matching image was found.
  @retval EFI_NOT_FOUND         No matching image was found within the limit.
  @retval EFI_INVALID_PARAMETER Caller is not instruction-aligned.
  @retval EFI_COMPROMISED_DATA  The returned memory map is malformed.
  @return                       A GetMemoryMap() error, including a buffer that
                                is too small for the current memory map.
**/
EFI_STATUS
LocateWinloadImage(EFI_PHYSICAL_ADDRESS Caller, WINLOAD_IMAGE *Image)
{
  EFI_STATUS           Status;
  UINTN                MapKey;
  UINT32               Version;
  EFI_PHYSICAL_ADDRESS Page;

  if ((Caller & (sizeof(UINT32) - 1)) != 0) {
    return EFI_INVALID_PARAMETER;
  }

  mMemoryMapSize = sizeof(mMemoryMap);
  Status        = gBS->GetMemoryMap(
      &mMemoryMapSize, (EFI_MEMORY_DESCRIPTOR *)mMemoryMap, &MapKey,
      &mDescriptorSize, &Version);

  if (EFI_ERROR(Status)) {
    return Status;
  }

  if (mMemoryMapSize > sizeof(mMemoryMap) ||
      Version != EFI_MEMORY_DESCRIPTOR_VERSION ||
      mDescriptorSize < sizeof(EFI_MEMORY_DESCRIPTOR) ||
      mMemoryMapSize % mDescriptorSize != 0) {
    return EFI_COMPROMISED_DATA;
  }

  Page = Caller & ~(EFI_PAGE_SIZE - 1ULL);
  for (UINTN Offset = 0; Offset < WINLOAD_MAX_IMAGE_SIZE;
       Offset += EFI_PAGE_SIZE) {
    if (PageIsReadable(Page) && IsWinload(Page, Caller, Image)) {
      return EFI_SUCCESS;
    }

    if (Page < EFI_PAGE_SIZE) {
      break;
    }

    Page -= EFI_PAGE_SIZE;
  }

  return EFI_NOT_FOUND;
}
