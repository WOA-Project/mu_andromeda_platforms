/** @file
  BootShim: the first code of our firmware, entered by the boot loader as an
  arm64 Linux Image (FD.SHIM, see BootShim.<soc>.fdf), at EL2 on SM8150 and
  at EL1 on SM8350.

  It copies the UEFI FD and the boot configuration out of FD.SHIM to their
  run-time addresses, then either:

  - without ENABLE_HYP (SM8350), enters the UEFI FD directly at the current
    EL; or
  - with ENABLE_HYP (SM8150), installs the Qhyp hypervisor in its carve-out
    and starts it at EL2. Qhyp initialises and drops to EL1 through an entry
    stub that enters the UEFI FD, so UEFI runs at EL1 under the hypervisor.
    If BootShim is not entered at EL2, the hypervisor is not installed and
    the UEFI FD is entered directly at the current EL.

  The UEFI FD is entered at its base with:

    x0 = boot configuration address
    x1 = boot configuration size in bytes

  This code runs in place, with the MMU and D-cache off: every access to
  memory is Device-nGnRnE, so nothing may be unaligned (-mstrict-align), and
  the copies below go through volatile pointers so the compiler does not turn
  them into library calls.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>

//
// Layout, from BootShim.<soc>.dsc.
//
#ifndef SHIM_LOADER_OFFSET
  #error "SHIM_LOADER_OFFSET must be defined by BootShim.<soc>.dsc"
#endif

#ifndef SHIM_FD_OFFSET
  #error "SHIM_FD_OFFSET must be defined by BootShim.<soc>.dsc"
#endif

#ifndef SHIM_CONFIG_OFFSET
  #error "SHIM_CONFIG_OFFSET must be defined by BootShim.<soc>.dsc"
#endif

#ifdef ENABLE_HYP
  #ifndef SHIM_HYP_OFFSET
    #error "SHIM_HYP_OFFSET must be defined by BootShim.<soc>.dsc when ENABLE_HYP is set"
  #endif
#endif

//
// The UEFI boot configuration is plain UTF-8 text of at most 0xFFFF bytes
// (ANDROMEDA_BOOT_CONFIG_MAX_SIZE). In FD.SHIM it is followed by the region
// padding, 0xFF (ErasePolarity = 1), which never occurs in UTF-8.
//
#define BOOT_CONFIG_MAX_SIZE  0xFFFF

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

//
// AArch64 encodings for the code written at run time.
//
#define A64_B(From, To)  (0x14000000u | ((UINT32)(((To) - (From)) >> 2) & 0x03FFFFFFu))
#define A64_LDR_X_LITERAL(Rt, Offset)  (0x58000000u | (((UINT32)(Offset) >> 2) << 5) | (Rt))
#define A64_BR(Rn)  (0xD61F0000u | ((Rn) << 5))

//
// Execution state passed to hyp_main for the next stage (hyp_set_hlos_in_aarch64).
//
#define HYP_EXEC_MODE_AARCH64  2

typedef VOID (*UEFI_ENTRY_POINT)(
  IN UINT64  BootConfigBuffer,
  IN UINT64  BootConfigSize
  );

typedef VOID (*HYP_ENTRY_POINT)(
  IN UINT64  El1EntryPoint,
  IN UINT64  El1ExecutionMode,
  IN UINT64  ConfigBitmask
  );

//
// Little-endian field readers. The PE headers sit at arbitrary offsets in
// Device memory, so read them a byte at a time.
//
STATIC
UINT32
Read16 (
  IN UINTN  Address
  )
{
  volatile CONST UINT8  *Byte = (volatile CONST UINT8 *)Address;

  return (UINT32)Byte[0] | ((UINT32)Byte[1] << 8);
}

STATIC
UINT32
Read32 (
  IN UINTN  Address
  )
{
  return Read16 (Address) | (Read16 (Address + 2) << 16);
}

STATIC
UINT64
Read64 (
  IN UINTN  Address
  )
{
  return (UINT64)Read32 (Address) | ((UINT64)Read32 (Address + 4) << 32);
}

STATIC
VOID
Write64 (
  IN UINTN   Address,
  IN UINT64  Value
  )
{
  if ((Address & 7) == 0) {
    *(volatile UINT64 *)Address = Value;
  } else {
    *(volatile UINT8 *)(Address + 0) = (UINT8)Value;
    *(volatile UINT8 *)(Address + 1) = (UINT8)(Value >> 8);
    *(volatile UINT8 *)(Address + 2) = (UINT8)(Value >> 16);
    *(volatile UINT8 *)(Address + 3) = (UINT8)(Value >> 24);
    *(volatile UINT8 *)(Address + 4) = (UINT8)(Value >> 32);
    *(volatile UINT8 *)(Address + 5) = (UINT8)(Value >> 40);
    *(volatile UINT8 *)(Address + 6) = (UINT8)(Value >> 48);
    *(volatile UINT8 *)(Address + 7) = (UINT8)(Value >> 56);
  }
}

/**
  Copy Length bytes, 8 at a time when both ends allow it.
**/
STATIC
VOID
CopyBytes (
  IN UINTN  Destination,
  IN UINTN  Source,
  IN UINTN  Length
  )
{
  if (((Destination | Source | Length) & 7) == 0) {
    for ( ; Length != 0; Length -= 8, Destination += 8, Source += 8) {
      *(volatile UINT64 *)Destination = *(volatile CONST UINT64 *)Source;
    }
  } else {
    for ( ; Length != 0; Length--, Destination++, Source++) {
      *(volatile UINT8 *)Destination = *(volatile CONST UINT8 *)Source;
    }
  }
}

/**
  Clean a range of the data cache to the point of coherency. The copies are
  done with the D-cache off, so this only matters if the boot loader left it
  on; it is harmless otherwise.
**/
STATIC
VOID
CleanDataCacheRange (
  IN UINTN  Address,
  IN UINTN  Length
  )
{
  UINT64  Ctr;
  UINTN   LineSize;
  UINTN   End;

  __asm__ __volatile__ ("mrs %0, ctr_el0" : "=r" (Ctr));
  LineSize = (UINTN)4 << ((Ctr >> 16) & 0xF);    // CTR_EL0.DminLine, in words
  End      = Address + Length;

  for (Address &= ~(LineSize - 1); Address < End; Address += LineSize) {
    __asm__ __volatile__ ("dc cvac, %0" : : "r" (Address) : "memory");
  }

  __asm__ __volatile__ ("dsb sy" : : : "memory");
}

/**
  Make the code written so far visible to instruction fetch.
**/
STATIC
VOID
SyncInstructionCache (
  VOID
  )
{
  __asm__ __volatile__ ("dsb sy" : : : "memory");
  __asm__ __volatile__ ("ic iallu" : : : "memory");
  __asm__ __volatile__ ("dsb sy" : : : "memory");
  __asm__ __volatile__ ("isb" : : : "memory");
}

STATIC
VOID
Halt (
  VOID
  )
{
  for ( ; ;) {
    __asm__ __volatile__ ("wfe");
  }
}

#ifdef ENABLE_HYP

/**
  Zero Length bytes, 8 at a time when the range allows it.
**/
STATIC
VOID
ZeroBytes (
  IN UINTN  Destination,
  IN UINTN  Length
  )
{
  if (((Destination | Length) & 7) == 0) {
    for ( ; Length != 0; Length -= 8, Destination += 8) {
      *(volatile UINT64 *)Destination = 0;
    }
  } else {
    for ( ; Length != 0; Length--, Destination++) {
      *(volatile UINT8 *)Destination = 0;
    }
  }
}

/**
  Return the current exception level (CurrentEL.EL, bits [3:2]).
**/
STATIC
UINTN
GetCurrentEl (
  VOID
  )
{
  UINT64  CurrentEl;

  __asm__ __volatile__ ("mrs %0, CurrentEL" : "=r" (CurrentEl));
  return (UINTN)((CurrentEl >> 2) & 0x3);
}

#endif

/**
  Locate the PE32+ AArch64 headers of an image.

  @param[in]  Image          Image address (file layout).
  @param[out] OptionalHeader Address of the optional header.
  @param[out] SectionTable   Address of the section table.
  @param[out] SectionCount   Number of sections.

  @return TRUE if Image is a PE32+ AArch64 image.
**/
STATIC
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
  Apply the DIR64 base relocations of an image.

  @param[in] Relocations  Address of the relocation directory data.
  @param[in] Size         Size of the relocation directory.
  @param[in] LoadedImage  Address the image is loaded at (memory layout).
  @param[in] Delta        Load address minus the linked ImageBase.

  @return FALSE on a malformed block or an unsupported relocation type.
**/
STATIC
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
STATIC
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

/**
  Size of the boot configuration text: up to the first NUL or 0xFF byte.
**/
STATIC
UINTN
GetBootConfigSize (
  IN UINTN  Config,
  IN UINTN  RegionSize
  )
{
  UINTN  Size;
  UINT8  Byte;

  if (RegionSize > BOOT_CONFIG_MAX_SIZE) {
    RegionSize = BOOT_CONFIG_MAX_SIZE;
  }

  for (Size = 0; Size < RegionSize; Size++) {
    Byte = *(volatile CONST UINT8 *)(Config + Size);
    if ((Byte == 0x00) || (Byte == 0xFF)) {
      break;
    }
  }

  return Size;
}

#ifdef ENABLE_HYP

STATIC
VOID
Write32 (
  IN UINTN   Address,
  IN UINT32  Value
  )
{
  *(volatile UINT32 *)Address = Value;
}

/**
  Find the section that holds an RVA.

  @return The section header address, or 0.
**/
STATIC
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
  Install the Qhyp image (QhypImage.dll, a PE32+ image linked at 0) in the
  hypervisor carve-out, the same way QhypPkg/Tools/mkhypelf.py lays out the
  stock-shaped hyp.elf:

    SHIM_HYP_ENTRY_ADDR   "b <entry point>", the stock entry address that
                          TZ also warm-boots CPUs into
    SHIM_HYP_IMAGE_BASE   the PE image (headers and sections) relocated for
                          this address; .reloc itself is not copied
    ...                   zero up to SHIM_HYP_RUNTIME_END (stacks, DIAG log,
                          page allocator)

  The carve-out above SHIM_HYP_RUNTIME_END is left alone: it holds the OEM
  devcfg segment the boot loader placed at 0x85CFD000, which Qhyp reads.

  @param[in] Image  Address of QhypImage.dll in FD.SHIM.

  @return FALSE if the image is not valid or does not fit.
**/
STATIC
BOOLEAN
InstallHypervisor (
  IN UINTN  Image
  )
{
  UINTN   Opt;
  UINTN   Sections;
  UINT32  Count;
  UINT32  Index;
  UINTN   Section;
  UINT32  VirtualAddress;
  UINT32  VirtualSize;
  UINT32  RawSize;
  UINT32  EntryRva;
  UINT32  RelocRva;
  UINT32  RelocSize;
  UINTN   RelocSection;
  UINT32  HeadersSize;

  if (!PeGetHeaders (Image, &Opt, &Sections, &Count)) {
    return FALSE;
  }

  EntryRva    = Read32 (Opt + PE_OPT_ENTRY_POINT);
  HeadersSize = Read32 (Opt + PE_OPT_SIZE_OF_HEADERS);
  RelocRva    = 0;
  RelocSize   = 0;
  if (Read32 (Opt + PE_OPT_NUM_RVA_AND_SIZES) > PE_DIRECTORY_BASERELOC) {
    RelocRva  = Read32 (Opt + PE_OPT_DATA_DIRECTORY + 8 * PE_DIRECTORY_BASERELOC);
    RelocSize = Read32 (Opt + PE_OPT_DATA_DIRECTORY + 8 * PE_DIRECTORY_BASERELOC + 4);
  }

  RelocSection = (RelocSize != 0) ? PeFindSection (Sections, Count, RelocRva) : 0;
  if ((RelocSize != 0) && (RelocSection == 0)) {
    return FALSE;
  }

  //
  // Everything but .reloc must fit below the per-CPU stacks.
  //
  if (HeadersSize > SHIM_HYP_IMAGE_LIMIT - SHIM_HYP_IMAGE_BASE) {
    return FALSE;
  }

  for (Index = 0; Index < Count; Index++) {
    Section        = Sections + Index * PE_SECTION_HEADER_SIZE;
    VirtualAddress = Read32 (Section + PE_SECTION_VIRTUAL_ADDRESS);
    VirtualSize    = Read32 (Section + PE_SECTION_VIRTUAL_SIZE);
    if ((Section != RelocSection) &&
        ((UINT64)VirtualAddress + VirtualSize > SHIM_HYP_IMAGE_LIMIT - SHIM_HYP_IMAGE_BASE))
    {
      return FALSE;
    }
  }

  ZeroBytes (SHIM_HYP_ENTRY_ADDR, SHIM_HYP_RUNTIME_END - SHIM_HYP_ENTRY_ADDR);

  //
  // The headers stay in memory: Qhyp reads them to find its first writable
  // section (QhypGetRwBase).
  //
  CopyBytes (SHIM_HYP_IMAGE_BASE, Image, HeadersSize);

  for (Index = 0; Index < Count; Index++) {
    Section = Sections + Index * PE_SECTION_HEADER_SIZE;
    if (Section == RelocSection) {
      continue;
    }

    VirtualAddress = Read32 (Section + PE_SECTION_VIRTUAL_ADDRESS);
    VirtualSize    = Read32 (Section + PE_SECTION_VIRTUAL_SIZE);
    RawSize        = Read32 (Section + PE_SECTION_RAW_SIZE);
    CopyBytes (
      SHIM_HYP_IMAGE_BASE + VirtualAddress,
      Image + Read32 (Section + PE_SECTION_RAW_POINTER),
      (RawSize < VirtualSize) ? RawSize : VirtualSize
      );
  }

  //
  // Relocate from the .reloc data still in FD.SHIM.
  //
  if (RelocSize != 0) {
    if (!PeApplyRelocations (
           Image + Read32 (RelocSection + PE_SECTION_RAW_POINTER) + (RelocRva - Read32 (RelocSection + PE_SECTION_VIRTUAL_ADDRESS)),
           RelocSize,
           SHIM_HYP_IMAGE_BASE,
           SHIM_HYP_IMAGE_BASE - Read64 (Opt + PE_OPT_IMAGE_BASE)
           ))
    {
      return FALSE;
    }
  }

  Write32 (SHIM_HYP_ENTRY_ADDR, A64_B (SHIM_HYP_ENTRY_ADDR, SHIM_HYP_IMAGE_BASE + EntryRva));

  CleanDataCacheRange (SHIM_HYP_ENTRY_ADDR, SHIM_HYP_RUNTIME_END - SHIM_HYP_ENTRY_ADDR);
  return TRUE;
}

/**
  Write the EL1 entry stub that Qhyp returns to. Qhyp drops to EL1 with x0
  set to the PSCI context ID and x1-x30 cleared, so the stub reloads the
  UEFI FD arguments and branches to it:

    ldr  x0, BootConfig
    ldr  x1, BootConfigSize
    ldr  x2, FdBase
    br   x2
**/
STATIC
VOID
WriteEl1EntryStub (
  IN UINT64  BootConfig,
  IN UINT64  BootConfigSize
  )
{
  Write32 (SHIM_EL1_STUB_ADDR + 0x00, A64_LDR_X_LITERAL (0, 0x10));
  Write32 (SHIM_EL1_STUB_ADDR + 0x04, A64_LDR_X_LITERAL (1, 0x14));
  Write32 (SHIM_EL1_STUB_ADDR + 0x08, A64_LDR_X_LITERAL (2, 0x18));
  Write32 (SHIM_EL1_STUB_ADDR + 0x0C, A64_BR (2));
  Write64 (SHIM_EL1_STUB_ADDR + 0x10, BootConfig);
  Write64 (SHIM_EL1_STUB_ADDR + 0x18, BootConfigSize);
  Write64 (SHIM_EL1_STUB_ADDR + 0x20, SHIM_FD_TARGET_ADDR);

  CleanDataCacheRange (SHIM_EL1_STUB_ADDR, 0x28);
}

#endif

/**
  BootShim C entry point, called from Start.S at EL2 or EL1.

  @param[in] ShimBase  Run-time address of FD.SHIM.
  @param[in] Fdt       FDT from the boot loader (unused).
**/
VOID
BootShimMain (
  IN UINTN  ShimBase,
  IN VOID   *Fdt
  )
{
  UINTN  BootConfigSize;

  SelfRelocate (ShimBase + SHIM_LOADER_OFFSET);

  CopyBytes (SHIM_FD_TARGET_ADDR, ShimBase + SHIM_FD_OFFSET, SHIM_FD_SIZE);
  CleanDataCacheRange (SHIM_FD_TARGET_ADDR, SHIM_FD_SIZE);

  BootConfigSize = GetBootConfigSize (ShimBase + SHIM_CONFIG_OFFSET, SHIM_CONFIG_SIZE);
  CopyBytes (SHIM_CONFIG_TARGET_ADDR, ShimBase + SHIM_CONFIG_OFFSET, BootConfigSize);
  CleanDataCacheRange (SHIM_CONFIG_TARGET_ADDR, BootConfigSize);

 #ifdef ENABLE_HYP
  //
  // Qhyp can only be installed from EL2. If the boot loader entered us at
  // EL1 (EL2 already owned by someone else), leave the hypervisor carve-out
  // untouched and enter the UEFI FD directly at the current EL instead.
  //
  if (GetCurrentEl () == 2) {
    if (!InstallHypervisor (ShimBase + SHIM_HYP_OFFSET)) {
      Halt ();
    }

    WriteEl1EntryStub (SHIM_CONFIG_TARGET_ADDR, BootConfigSize);
    SyncInstructionCache ();

    //
    // hyp_main cold boot: x0 = EL1 entry point, x1 = EL1 execution state,
    // x2 = 0 (full initialisation). It does not return.
    //
    ((HYP_ENTRY_POINT)SHIM_HYP_ENTRY_ADDR)(SHIM_EL1_STUB_ADDR, HYP_EXEC_MODE_AARCH64, 0);
    Halt ();
  }

 #endif

  SyncInstructionCache ();
  ((UEFI_ENTRY_POINT)SHIM_FD_TARGET_ADDR)(SHIM_CONFIG_TARGET_ADDR, BootConfigSize);

  Halt ();
}
