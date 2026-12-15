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

  ZeroBytes (SHIM_HYP_CARVEOUT_BASE, SHIM_HYP_DEVCFG_OEM_BASE - SHIM_HYP_CARVEOUT_BASE);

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

  CleanDataCacheRange (SHIM_HYP_CARVEOUT_BASE, SHIM_HYP_DEVCFG_OEM_BASE - SHIM_HYP_CARVEOUT_BASE);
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

#define SHIM_SMEM_BASE            0x86000000ULL
#define SHIM_SMEM_SIZE            0x00200000ULL

#define RAM_PART_MAGIC1           0x9DA5E0A8u
#define RAM_PART_MAGIC2           0xAF9EC4E2u
#define RAM_PART_TABLE_SIZE       0x918        // sizeof (usable_ram_partition_table)
#define RAM_PART_NUM_PARTITIONS   0x10         // table: uint32 num_partitions
#define RAM_PART_ENTRY_BASE       0x18         // table: ram_part_entry[0]
#define RAM_PART_ENTRY_SIZE       0x48         // sizeof (ram_partition_entry)
#define RAM_PART_MAX_ENTRIES      32
#define RAM_PART_E_START_ADDRESS  0x10         // entry: uint64 start_address
#define RAM_PART_E_LENGTH         0x18         // entry: uint64 length
#define RAM_PART_E_CATEGORY       0x24         // entry: uint32 partition_category
#define RAM_PART_E_TYPE           0x2C         // entry: uint32 partition_type
#define RAM_PART_E_AVAIL_LENGTH   0x40         // entry: uint64 available_length
#define RAM_PARTITION_SDRAM       14u
#define RAM_PARTITION_SYS_MEMORY  1u

#define HYP_PT_TOP                0xC0000000ULL

STATIC
VOID
ResetHypSmemCarve (
  VOID
  )
{
  UINTN   Addr;
  UINTN   Table;
  UINTN   Entry;
  UINTN   NewEntry;
  UINT32  NumPart;
  UINT32  Index;
  INT32   NewIdx;
  INT32   PrevIdx;
  UINT64  Start;
  UINT64  Length;

  //
  // Find the partition table by its magic pair anywhere in SMEM (its offset is
  // assigned dynamically by the SMEM allocator, so scan rather than hardcode).
  //
  Table = 0;
  for (Addr = SHIM_SMEM_BASE; Addr + RAM_PART_TABLE_SIZE <= SHIM_SMEM_BASE + SHIM_SMEM_SIZE; Addr += 4) {
    if ((Read32 (Addr) == RAM_PART_MAGIC1) && (Read32 (Addr + 4) == RAM_PART_MAGIC2)) {
      Table = Addr;
      break;
    }
  }

  if (Table == 0) {
    return;   // no table found (SMEM not populated): nothing to undo
  }

  NumPart = Read32 (Table + RAM_PART_NUM_PARTITIONS);
  if ((NumPart == 0) || (NumPart > RAM_PART_MAX_ENTRIES)) {
    return;   // implausible count: leave the table untouched
  }

  //
  // Look for the carve signature: an appended SDRAM partition whose base is
  // exactly HYP_PT_TOP, plus the predecessor that now ends exactly at
  // HYP_PT_TOP (start + length). Both only exist after a crossing-partition
  // split; a pristine table has neither.
  //
  NewIdx  = -1;
  PrevIdx = -1;
  for (Index = 0; Index < NumPart; Index++) {
    Entry = Table + RAM_PART_ENTRY_BASE + (UINTN)Index * RAM_PART_ENTRY_SIZE;
    if ((Read32 (Entry + RAM_PART_E_CATEGORY) != RAM_PARTITION_SDRAM) ||
        (Read32 (Entry + RAM_PART_E_TYPE) != RAM_PARTITION_SYS_MEMORY))
    {
      continue;
    }

    Start  = Read64 (Entry + RAM_PART_E_START_ADDRESS);
    Length = Read64 (Entry + RAM_PART_E_LENGTH);
    if (Start == HYP_PT_TOP) {
      NewIdx = (INT32)Index;
    } else if ((Start < HYP_PT_TOP) && (Start + Length == HYP_PT_TOP)) {
      PrevIdx = (INT32)Index;
    }
  }

  if ((NewIdx < 0) || (PrevIdx < 0)) {
    return;   // no carve present: safe no-op
  }

  //
  // Grow the predecessor back over the carve partition and restore its
  // available_length (a crossing SDRAM partition is fully available in stock),
  // reconstructing the original single partition.
  //
  NewEntry = Table + RAM_PART_ENTRY_BASE + (UINTN)NewIdx * RAM_PART_ENTRY_SIZE;
  Entry    = Table + RAM_PART_ENTRY_BASE + (UINTN)PrevIdx * RAM_PART_ENTRY_SIZE;
  Length   = Read64 (Entry + RAM_PART_E_LENGTH) + Read64 (NewEntry + RAM_PART_E_LENGTH);
  Write64 (Entry + RAM_PART_E_LENGTH, Length);
  Write64 (Entry + RAM_PART_E_AVAIL_LENGTH, Length);

  //
  // Drop the carve entry: shift the tail down one slot (a no-op when it is the
  // last entry, which it is when freshly appended), clear the vacated slot, and
  // decrement the count.
  //
  for (Index = (UINT32)NewIdx; Index + 1 < NumPart; Index++) {
    CopyBytes (
      Table + RAM_PART_ENTRY_BASE + (UINTN)Index * RAM_PART_ENTRY_SIZE,
      Table + RAM_PART_ENTRY_BASE + (UINTN)(Index + 1) * RAM_PART_ENTRY_SIZE,
      RAM_PART_ENTRY_SIZE
      );
  }

  ZeroBytes (Table + RAM_PART_ENTRY_BASE + (UINTN)(NumPart - 1) * RAM_PART_ENTRY_SIZE, RAM_PART_ENTRY_SIZE);
  Write32 (Table + RAM_PART_NUM_PARTITIONS, NumPart - 1);

  CleanDataCacheRange (Table, RAM_PART_TABLE_SIZE);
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

  CleanInvalidateDataCacheAll ();

  if (!InstallHypervisor (ShimBase + SHIM_HYP_OFFSET)) {
    Halt ();
  }

  WriteEl1EntryStub (SHIM_CONFIG_TARGET_ADDR, BootConfigSize);
  SyncInstructionCache ();

  //
  // Undo any stage-2 PT-pool carve a previous Qhyp run left in the SMEM
  // partition table, so hypPTAddrStartInit always sees a pristine table.
  //
  ResetHypSmemCarve ();

  CleanInvalidateDataCacheAll ();

  //
  // hyp_main cold boot: x0 = EL1 entry point, x1 = EL1 execution state,
  // x2 = 0 (full initialisation). It does not return.
  //
  ((HYP_ENTRY_POINT)SHIM_HYP_ENTRY_ADDR)(SHIM_EL1_STUB_ADDR, HYP_EXEC_MODE_AARCH64, 0);
  Halt ();
}

#endif // ENABLE_HYP
