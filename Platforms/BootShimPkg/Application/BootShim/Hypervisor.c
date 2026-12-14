/** @file
  BootShim: install and start the Qhyp hypervisor (ENABLE_HYP).

  Qhyp is installed in its carve-out and started at EL2. It initialises and
  drops to EL1 through an entry stub that enters the UEFI FD, so UEFI runs at
  EL1 under the hypervisor. Qhyp can only be started from EL2: entered at
  EL1, BootShim leaves the carve-out untouched and UEFI runs without it.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "BootShim.h"
#include "PeCoff.h"

#ifdef ENABLE_HYP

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

typedef VOID (*HYP_ENTRY_POINT)(
  IN UINT64  El1EntryPoint,
  IN UINT64  El1ExecutionMode,
  IN UINT64  ConfigBitmask
  );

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

/**
  Install Qhyp and start it at EL2; it enters the UEFI FD (loaded by
  LoadUefi) at EL1. Returns, with nothing changed, if not running at EL2.

  @param[in] ShimBase        Run-time address of FD.SHIM.
  @param[in] BootConfigSize  Size of the boot configuration in bytes.
**/
VOID
StartHypervisor (
  IN UINTN  ShimBase,
  IN UINTN  BootConfigSize
  )
{
  if (GetCurrentEl () != 2) {
    return;
  }

  /*if (!InstallHypervisor (ShimBase + SHIM_HYP_OFFSET)) {
    Halt ();
  }*/

  WriteEl1EntryStub (SHIM_CONFIG_TARGET_ADDR, BootConfigSize);
  SyncInstructionCache ();

  //
  // hyp_main cold boot: x0 = EL1 entry point, x1 = EL1 execution state,
  // x2 = 0 (full initialisation). It does not return.
  //
  //((HYP_ENTRY_POINT)SHIM_HYP_ENTRY_ADDR)(SHIM_EL1_STUB_ADDR, HYP_EXEC_MODE_AARCH64, 0);
  //Halt ();
}

#endif // ENABLE_HYP
