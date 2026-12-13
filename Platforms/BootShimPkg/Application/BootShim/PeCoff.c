/** @file
  PE32+ (AArch64) image helpers: headers, sections, base relocations.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "BootShim.h"
#include "PeCoff.h"

/**
  Locate the PE32+ AArch64 headers of an image.

  @param[in]  Image          Image address (file layout).
  @param[out] OptionalHeader Address of the optional header.
  @param[out] SectionTable   Address of the section table.
  @param[out] SectionCount   Number of sections.

  @return TRUE if Image is a PE32+ AArch64 image.
**/
BOOLEAN
PeGetHeaders (
  IN  UINTN   Image,
  OUT UINTN   *OptionalHeader,
  OUT UINTN   *SectionTable,
  OUT UINT32  *SectionCount
  )
{
  UINTN  Nt;

  if (Read16 (Image) != PE_DOS_SIGNATURE) {
    return FALSE;
  }

  Nt = Image + Read32 (Image + PE_DOS_LFANEW);
  if ((Read32 (Nt) != PE_NT_SIGNATURE) ||
      (Read16 (Nt + PE_FILE_HEADER) != PE_MACHINE_AARCH64) ||
      (Read16 (Nt + PE_OPT_HEADER) != PE_OPT_MAGIC_PE32PLUS))
  {
    return FALSE;
  }

  *OptionalHeader = Nt + PE_OPT_HEADER;
  *SectionCount   = Read16 (Nt + PE_FILE_HEADER + 2);
  *SectionTable   = *OptionalHeader + Read16 (Nt + PE_FILE_HEADER + 16);
  return TRUE;
}

/**
  Find the section that holds an RVA.

  @return The section header address, or 0.
**/
UINTN
PeFindSection (
  IN UINTN   SectionTable,
  IN UINT32  SectionCount,
  IN UINT32  Rva
  )
{
  UINT32  Index;
  UINTN   Section;
  UINT32  Start;
  UINT32  Size;

  for (Index = 0; Index < SectionCount; Index++) {
    Section = SectionTable + Index * PE_SECTION_HEADER_SIZE;
    Start   = Read32 (Section + PE_SECTION_VIRTUAL_ADDRESS);
    Size    = Read32 (Section + PE_SECTION_VIRTUAL_SIZE);
    if ((Rva >= Start) && (Rva - Start < Size)) {
      return Section;
    }
  }

  return 0;
}

/**
  Apply the DIR64 base relocations of an image.

  @param[in] Relocations  Address of the relocation directory data.
  @param[in] Size         Size of the relocation directory.
  @param[in] LoadedImage  Address the image is loaded at (memory layout).
  @param[in] Delta        Load address minus the linked ImageBase.

  @return FALSE on a malformed block or an unsupported relocation type.
**/
BOOLEAN
PeApplyRelocations (
  IN UINTN   Relocations,
  IN UINTN   Size,
  IN UINTN   LoadedImage,
  IN UINT64  Delta
  )
{
  UINTN   End;
  UINT32  PageRva;
  UINT32  BlockSize;
  UINTN   Entry;
  UINT32  Fixup;
  UINTN   Target;

  for (End = Relocations + Size; Relocations < End; Relocations += BlockSize) {
    PageRva   = Read32 (Relocations);
    BlockSize = Read32 (Relocations + 4);
    if ((BlockSize < 8) || (BlockSize > End - Relocations)) {
      return FALSE;
    }

    for (Entry = Relocations + 8; Entry < Relocations + BlockSize; Entry += 2) {
      Fixup  = Read16 (Entry);
      Target = LoadedImage + PageRva + (Fixup & 0xFFF);
      switch (Fixup >> 12) {
        case PE_REL_BASED_ABSOLUTE:
          break;
        case PE_REL_BASED_DIR64:
          Write64 (Target, Read64 (Target) + Delta);
          break;
        default:
          return FALSE;
      }
    }
  }

  return TRUE;
}

/**
  Apply this image's own base relocations, if it has any, for the address
  the boot loader put it at. The code is PC-relative, so this only matters
  for pointers stored in data. It runs before anything reads such data.

  @param[in] Image  Run-time address of this image (memory layout).
**/
VOID
SelfRelocate (
  IN UINTN  Image
  )
{
  UINTN   Opt;
  UINTN   Sections;
  UINT32  Count;
  UINT32  RelocRva;
  UINT32  RelocSize;

  if (!PeGetHeaders (Image, &Opt, &Sections, &Count) ||
      (Read32 (Opt + PE_OPT_SECTION_ALIGNMENT) != Read32 (Opt + PE_OPT_FILE_ALIGNMENT)))
  {
    //
    // Not runnable in place: the build must link with equal alignments.
    //
    Halt ();
  }

  if (Read32 (Opt + PE_OPT_NUM_RVA_AND_SIZES) <= PE_DIRECTORY_BASERELOC) {
    return;
  }

  RelocRva  = Read32 (Opt + PE_OPT_DATA_DIRECTORY + 8 * PE_DIRECTORY_BASERELOC);
  RelocSize = Read32 (Opt + PE_OPT_DATA_DIRECTORY + 8 * PE_DIRECTORY_BASERELOC + 4);
  if (RelocSize == 0) {
    return;
  }

  if (!PeApplyRelocations (Image + RelocRva, RelocSize, Image, Image - Read64 (Opt + PE_OPT_IMAGE_BASE))) {
    Halt ();
  }
}
