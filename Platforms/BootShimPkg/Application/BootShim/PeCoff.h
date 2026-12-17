/** @file
  PE32+ (AArch64) image helpers for BootShim.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef BOOTSHIM_PE_COFF_H_
#define BOOTSHIM_PE_COFF_H_

#include <Base.h>

//
// PE/COFF (PE32+) fields used here.
//
#define PE_DOS_SIGNATURE            0x5A4D      // "MZ"
#define PE_DOS_LFANEW               0x3C
#define PE_NT_SIGNATURE             0x00004550  // "PE\0\0"
#define PE_MACHINE_AARCH64          0xAA64
#define PE_OPT_MAGIC_PE32PLUS       0x020B
#define PE_FILE_HEADER              4
#define PE_OPT_HEADER               24
#define PE_OPT_ENTRY_POINT          16
#define PE_OPT_IMAGE_BASE           24
#define PE_OPT_SECTION_ALIGNMENT    32
#define PE_OPT_FILE_ALIGNMENT       36
#define PE_OPT_SIZE_OF_IMAGE        56
#define PE_OPT_SIZE_OF_HEADERS      60
#define PE_OPT_NUM_RVA_AND_SIZES    108
#define PE_OPT_DATA_DIRECTORY       112
#define PE_DIRECTORY_BASERELOC      5
#define PE_SECTION_HEADER_SIZE      40
#define PE_SECTION_VIRTUAL_SIZE     8
#define PE_SECTION_VIRTUAL_ADDRESS  12
#define PE_SECTION_RAW_SIZE         16
#define PE_SECTION_RAW_POINTER      20
#define PE_REL_BASED_ABSOLUTE       0
#define PE_REL_BASED_DIR64          10

BOOLEAN
PeGetHeaders (
  IN  UINTN   Image,
  OUT UINTN   *OptionalHeader,
  OUT UINTN   *SectionTable,
  OUT UINT32  *SectionCount
  );

BOOLEAN
PeApplyRelocations (
  IN UINTN   Relocations,
  IN UINTN   Size,
  IN UINTN   LoadedImage,
  IN UINT64  Delta
  );

UINTN
PeFindSection (
  IN UINTN   SectionTable,
  IN UINT32  SectionCount,
  IN UINT32  Rva
  );

#endif // BOOTSHIM_PE_COFF_H_
