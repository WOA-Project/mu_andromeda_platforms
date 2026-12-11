/** @file
  Secure MOR (memory overwrite on a secure halt), replayed from the block in
  QHEE's hyp_mm_cold_init (sde3 0x85713BFC):

    if (hyp_secure_mor_enabled) {
      TZ_INFO_GET_SEC_HALT_STATUS_ID
      if the call fails, or it reports a secure halt (first result word == 1):
        secure_mor_zero (base, length) for each of the ddrpartcount ramptable entries
        PSCI SYSTEM_RESET
    }

  Nothing is read from the resident QHEE: the ramptable comes from the SMEM
  RAM partition table through the RAM partition protocol, and the DAL values
  come from QcSecureLaunchDalValues.h. QC_SL_DAL_HYP_SECURE_MOR_ENABLED is 1,
  as in the SC8180X Hyper-V devcfg (deviation from stock, which has 0, so the
  device's QHEE never runs this block); hyp_tz_reserved is the HypV
  0x86000000/0x5700000 (stock leaves it empty). The flag gates the whole block,
  the halt-status query included, as in SC8180X. That query is also what
  enables PSCI MEM_PROTECT in TZ (see QcSlSecureMor).

  The flow follows the SC8180X hyp.elf (TZ.XF.5.7) that runs with the HypV
  devcfg:
    - the region list is get_HLOS_ddrMap's (the RAM partitions minus the QHEE
      image, unmapRegions, the AOP cmd-db and the TZ secure channels, with the
      SC8180X tables) with hyp_tz_reserved then cut out
      (hypExcludeRegionFromRamPartition), at most 0x22 entries;
    - on a secure halt every entry is cleared, then the PMIC SDAM MOR flag is
      set (pm_app_mor_set_sdam_flag, QcSecureLaunchPmic.c) and PSCI
      SYSTEM_RESET follows;
    - on a normal boot, the region list goes to TZ with SMC 0x0200090B
      (TZ_SECURE_MOR_REGIONS_ID, param 0x13, standard SMC64 call), so TZ can
      clear it after a later secure halt.
  QHEE clears before any non-secure software exists. UEFI runs this from a
  BdsDxe library constructor, so the clear skips the hyp ranges (the QHEE image
  and its stage-2 table pool) and the UEFI ranges: every UEFI memory
  descriptor other than free memory, plus the reserved carve-outs UEFI uses
  (framebuffer, SMEM, AOP cmd-db, PIL_REGION, PStore). Other reserved
  carve-outs and memory without a UEFI descriptor are cleared.
  The SM8150 TZ (TZ.XF.5.2) has no handler for 0x0200090B, and the SDAM flag
  is not known to be read on SM8150. Both are kept for compatibility; their
  failures are logged and never stop the boot.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/IoLib.h>
#include <Library/AndromedaMemoryMapLib.h>

#include <Protocol/EFIRamPartition.h>
#include <Protocol/EFIScm.h>
#include <Library/QcScmSipLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchDalValues.h"
#include "QcSecureLaunchInternal.h"

/*// PSCI SYSTEM_RESET (ArmStdSmc.h ARM_SMC_ID_PSCI_SYSTEM_RESET). QHEE issues it
// through hyp_make_smc with the SMC64 and fast-call bits set (0xC4000009), and
// QcScmSipCall sets the same bits, so the same value reaches the monitor.
#ifndef ARM_SMC_ID_PSCI_SYSTEM_RESET
#define ARM_SMC_ID_PSCI_SYSTEM_RESET  0x84000009
#endif

typedef struct {
  UINT64    Base;
  UINT64    Length;
} QC_SL_MOR_RANGE;

// TZ_SECURE_MOR_REGIONS_ID (SC8180X hyp.elf: 0x02000608 + 0x303) and its
// parameter ID: 3 arguments, the first a read-only buffer.
#define QC_SL_TZ_SECURE_MOR_REGIONS_ID        0x0200090B
#define QC_SL_TZ_SECURE_MOR_REGIONS_PARAM_ID  0x13

// get_HLOS_ddrMap's buffer: at most 0x22 { base, length } entries (0x220 bytes).
#define QC_SL_MOR_REGIONS_MAX   0x22
#define QC_SL_MOR_REGIONS_SIZE  (QC_SL_MOR_REGIONS_MAX * sizeof (QC_SL_MOR_RANGE))

// Exclusion entries beyond the memory map's descriptor count: the hyp ranges and
// the descriptors the allocations made after the count was read may add.
#define QC_SL_MOR_EXCLUSION_SLACK  32

// QHEE image region (the HYP carve-out). secure_mor_zero never clears it.
#define QC_SL_HYP_IMAGE_BASE  0x85700000ULL
#define QC_SL_HYP_IMAGE_SIZE  0x00600000ULL

// The regions SC8180X get_HLOS_ddrMap cuts out of every RAM partition, in its
// order, before hyp_tz_reserved is cut. The values are the SC8180X hyp.elf's
// (TZ.XF.5.7, ACStaticConfig.c / aop_config.c for chipset 1000):
//   1. the QHEE image (QC_SL_HYP_IMAGE_BASE / _SIZE);
//   2. unmapRegions, last entry first;
//   3. the stage-2 table pool (g_hyp_pt_addr + g_hyp_pt_offset), which lies
//      outside every partition (see GetRamPartitions), so it is not listed;
//   4. aop_ipa_info_list (AOP cmd-db), as aop_accesscontrol_tgt_init leaves it
//      (GetAopRegion);
//   5. ACTZSecChannels entries that no SMMU-type VM may read and write
//      (IsTzSecChannelExcluded).
// Deviation from stock: the SM8150 QHEE has no get_HLOS_ddrMap. Its tables
// differ (unmapRegions 0x87500000/0x400000, 0x86300000/0x1200000,
// 0x86200000/0xC0000, 0x862C3000/0x19000, 0x862DD000/0x23000; a fourth
// channel 0x862DC000/0x1000 for VMs { 0x15, 0x2A }).
STATIC CONST QC_SL_MOR_RANGE  mHlosUnmapRegions[] = {
  { 0x87500000, 0x00500000 },
  { 0x86300000, 0x01200000 },
  { 0x86200000, 0x000C0000 },
  { 0x862C3000, 0x0003D000 },
};

// aop_ipa_info_list and the region aop_accesscontrol_tgt_init puts in its place
// when the cmd-db address in AOP message RAM differs from it.
#define QC_SL_AOP_CMD_DB_ADDR_REG   0x0C3F000CULL
#define QC_SL_AOP_IPA_DEFAULT_BASE  0x85F20000ULL
#define QC_SL_AOP_IPA_DEFAULT_SIZE  0x00020000ULL
#define QC_SL_AOP_IPA_FIXED_BASE    0x861DF000ULL
#define QC_SL_AOP_IPA_FIXED_SIZE    0x00020000ULL

// ACTZSecChannels: { base, length, VMs, permissions, VM count }.
typedef struct {
  UINT64    Base;
  UINT64    Length;
  UINT32    Vm[4];
  UINT32    Perm[4];
  UINT32    VmCount;
} QC_SL_AC_SEC_CHANNEL;

STATIC CONST QC_SL_AC_SEC_CHANNEL  mAcTzSecChannels[] = {
  { 0x862C0000, 0x1000, { 0x15, 0x0F }, { 6, 6 }, 2 },
  { 0x862C1000, 0x1000, { 0x15, 0x16 }, { 6, 6 }, 2 },
  { 0x862C2000, 0x1000, { 0x15, 0x18 }, { 6, 6 }, 2 },
};

// vmidCfgArr types of the VMs the channels name (SC8180X, same as SM8150).
typedef struct {
  UINT32    Vm;
  UINT32    Type;
} QC_SL_AC_VM_TYPE;

STATIC CONST QC_SL_AC_VM_TYPE  mAcVmTypes[] = {
  { 0x0F, 1 },
  { 0x15, 5 },
  { 0x16, 0 },
  { 0x18, 0 },
};

#define QC_SL_AC_PERM_RW  6

// IsACVMTypeSmmu: ACTypeIs (Vm, 0), (Vm, 3) or (Vm, 4). A VM missing from
// vmidCfgArr matches no type.
STATIC
BOOLEAN
IsAcVmTypeSmmu (
  IN UINT32  Vm
  )
{
  UINTN  Index;

  for (Index = 0; Index < ARRAY_SIZE (mAcVmTypes); Index++) {
    if (mAcVmTypes[Index].Vm == Vm) {
      return (BOOLEAN)((mAcVmTypes[Index].Type == 0) || (mAcVmTypes[Index].Type == 3) || (mAcVmTypes[Index].Type == 4));
    }
  }

  return FALSE;
}

// get_HLOS_ddrMap cuts a channel unless one of its VMs is SMMU-type with RW
// permission. With the table above only the first channel is cut.
STATIC
BOOLEAN
IsTzSecChannelExcluded (
  IN CONST QC_SL_AC_SEC_CHANNEL  *Channel
  )
{
  UINT32  Index;

  for (Index = 0; (Index < Channel->VmCount) && (Index < ARRAY_SIZE (Channel->Vm)); Index++) {
    if (IsAcVmTypeSmmu (Channel->Vm[Index]) && (Channel->Perm[Index] == QC_SL_AC_PERM_RW)) {
      return FALSE;
    }
  }

  return TRUE;
}

// aop_accesscontrol_tgt_init: keeps the default entry when the 64-bit base
// equals the 32-bit cmd-db address in AOP message RAM, else replaces it.
STATIC
VOID
GetAopRegion (
  OUT QC_SL_MOR_RANGE  *Region
  )
{
  UINT32  CmdDbAddr;

  CmdDbAddr = MmioRead32 ((UINTN)QC_SL_AOP_CMD_DB_ADDR_REG);
  if ((UINT64)CmdDbAddr == QC_SL_AOP_IPA_DEFAULT_BASE) {
    Region->Base   = QC_SL_AOP_IPA_DEFAULT_BASE;
    Region->Length = QC_SL_AOP_IPA_DEFAULT_SIZE;
  } else {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: secure MOR: AOP cmd-db at 0x%x, AOP region 0x%lx\n", CmdDbAddr, QC_SL_AOP_IPA_FIXED_BASE));
    Region->Base   = QC_SL_AOP_IPA_FIXED_BASE;
    Region->Length = QC_SL_AOP_IPA_FIXED_SIZE;
  }
}

// Platform memory map entries that are hyp ranges: the QHEE image and its
// stage-2 table pool. "PT Pool" has no HOB, so the UEFI memory map lacks it.
STATIC CONST CHAR8 *CONST  mMorHypRegionNames[] = {
  "HYP",
  "PT Pool",
};

// Reserved platform memory map entries that UEFI uses: the GOP framebuffer,
// SMEM, the subsystem images PILDxe loads before BDS, the UEFI log and the AOP
// cmd-db UEFI's RPMh code reads. The other reserved carve-outs (MPSS_EFS,
// GPU PRR, TGCM, QTEE, TZApps) are not UEFI ranges and are cleared where the
// region list covers them.
STATIC CONST CHAR8 *CONST  mMorUefiCarveoutNames[] = {
  "Display Reserved",
  "SMEM",
  "AOP CMD DB",
  "PIL_REGION",
  "PStore",
};

// The ranges a secure-halt clear skips. First everything SC8180X never clears:
// its own image and stage-2 table pool, the get_HLOS_ddrMap cuts and
// hyp_tz_reserved. Then the UEFI ranges: UEFI is the EL2 software here, so its
// memory gets the protection QHEE gives its own image.
STATIC QC_SL_MOR_RANGE  *mMorExclusions;
STATIC UINTN            mMorExclusionCount;
STATIC UINTN            mMorExclusionCapacity;
STATIC UINT64           mMorClearedBytes;

STATIC
BOOLEAN
NameInList (
  IN CONST CHAR8         *Name,
  IN CONST CHAR8 *CONST  *List,
  IN UINTN               Count
  )
{
  UINTN  Index;

  for (Index = 0; Index < Count; Index++) {
    if (AsciiStrCmp (Name, List[Index]) == 0) {
      return TRUE;
    }
  }

  return FALSE;
}

STATIC
VOID
AddMorExclusion (
  IN UINT64  Base,
  IN UINT64  Length
  )
{
  if (Length == 0) {
    return;
  }

  if (mMorExclusionCount >= mMorExclusionCapacity) {
    // Never clear what could not be recorded: the caller checks this.
    mMorExclusionCount = MAX_UINTN;
    return;
  }

  mMorExclusions[mMorExclusionCount].Base   = Base;
  mMorExclusions[mMorExclusionCount].Length = Length;
  mMorExclusionCount++;
}

// True when a reserved UEFI memory descriptor lies inside a reserved platform
// carve-out that is neither a hyp range nor used by UEFI. Reserved memory that
// DXE drivers allocated sits outside those carve-outs, so it stays excluded.
STATIC
BOOLEAN
IsClearableReserved (
  IN CONST ARM_MEMORY_REGION_DESCRIPTOR_EX  *Platform,
  IN UINT64                                 Base,
  IN UINT64                                 End
  )
{
  for ( ; Platform->Length != 0; Platform++) {
    if ((Platform->MemoryType != EfiReservedMemoryType) ||
        (Base < Platform->Address) || (End > Platform->Address + Platform->Length))
    {
      continue;
    }

    return (BOOLEAN)(!NameInList (Platform->Name, mMorHypRegionNames, ARRAY_SIZE (mMorHypRegionNames)) &&
                     !NameInList (Platform->Name, mMorUefiCarveoutNames, ARRAY_SIZE (mMorUefiCarveoutNames)));
  }

  return FALSE;
}

// Records the exclusions from the platform memory map and the UEFI memory map.
// UEFI ranges are every UEFI memory descriptor except free memory, memory-mapped
// I/O and reserved descriptors inside a clearable carve-out. Returns FALSE when
// the exclusion buffer overflowed.
STATIC
BOOLEAN
BuildMorExclusions (
  IN EFI_MEMORY_DESCRIPTOR  *Map,
  IN UINTN                  MapSize,
  IN UINTN                  DescriptorSize
  )
{
  CONST ARM_MEMORY_REGION_DESCRIPTOR_EX  *Platform;
  CONST ARM_MEMORY_REGION_DESCRIPTOR_EX  *Entry;
  EFI_MEMORY_DESCRIPTOR                  *Desc;
  UINT64                                 Base;
  UINT64                                 End;
  UINTN                                  Index;
  QC_SL_MOR_RANGE                        Aop;

  mMorExclusionCount = 0;
  Platform           = GetPlatformMemoryMap ();
  for (Entry = Platform; Entry->Length != 0; Entry++) {
    if (NameInList (Entry->Name, mMorHypRegionNames, ARRAY_SIZE (mMorHypRegionNames))) {
      AddMorExclusion (Entry->Address, Entry->Length);
    }
  }

  // Everything SC8180X keeps out of its clear, recorded explicitly so it stays
  // excluded even where the region list does not already cut it (the
  // partition fallback): the QHEE image, the get_HLOS_ddrMap cuts and
  // hyp_tz_reserved.
  AddMorExclusion (QC_SL_HYP_IMAGE_BASE, QC_SL_HYP_IMAGE_SIZE);
  for (Index = 0; Index < ARRAY_SIZE (mHlosUnmapRegions); Index++) {
    AddMorExclusion (mHlosUnmapRegions[Index].Base, mHlosUnmapRegions[Index].Length);
  }

  GetAopRegion (&Aop);
  AddMorExclusion (Aop.Base, Aop.Length);
  for (Index = 0; Index < ARRAY_SIZE (mAcTzSecChannels); Index++) {
    if (IsTzSecChannelExcluded (&mAcTzSecChannels[Index])) {
      AddMorExclusion (mAcTzSecChannels[Index].Base, mAcTzSecChannels[Index].Length);
    }
  }

  AddMorExclusion (QC_SL_DAL_HYP_TZ_RESERVED_START, QC_SL_DAL_HYP_TZ_RESERVED_LEN);

  for (Desc = Map;
       (UINT8 *)Desc < (UINT8 *)Map + MapSize;
       Desc = NEXT_MEMORY_DESCRIPTOR (Desc, DescriptorSize))
  {
    Base = Desc->PhysicalStart;
    End  = Base + EFI_PAGES_TO_SIZE (Desc->NumberOfPages);
    switch (Desc->Type) {
      case EfiConventionalMemory:
      case EfiMemoryMappedIO:
      case EfiMemoryMappedIOPortSpace:
        break;
      case EfiReservedMemoryType:
        if (!IsClearableReserved (Platform, Base, End)) {
          AddMorExclusion (Base, End - Base);
        }

        break;
      default:
        AddMorExclusion (Base, End - Base);
        break;
    }
  }

  return (BOOLEAN)(mMorExclusionCount != MAX_UINTN);
}

// secure_mor_zero: clears the range except the exclusions it overlaps. Each
// step clears up to the lowest overlapping exclusion and resumes past it. QHEE
// maps each piece into its own EL2 tables (VMMap, VM 4) before clearing; UEFI's
// EL2 map already covers DDR. The zeroes are written back to DDR, as the reset
// that follows does not keep dirty lines.
STATIC
VOID
SecureMorZero (
  IN UINT64  Base,
  IN UINT64  Length
  )
{
  UINT64  End;
  UINT64  ExStart;
  UINT64  ExEnd;
  UINT64  NextStart;
  UINT64  NextEnd;
  UINTN   Index;

  End = Base + Length;
  while (Base < End) {
    NextStart = End;
    NextEnd   = End;
    for (Index = 0; Index < mMorExclusionCount; Index++) {
      ExStart = mMorExclusions[Index].Base;
      ExEnd   = ExStart + mMorExclusions[Index].Length;
      if ((ExStart < End) && (ExEnd > Base) && (ExStart < NextStart)) {
        NextStart = ExStart;
        NextEnd   = ExEnd;
      }
    }

    if (NextStart > Base) {
      ZeroMem ((VOID *)(UINTN)Base, (UINTN)(NextStart - Base));
      WriteBackDataCacheRange ((VOID *)(UINTN)Base, (UINTN)(NextStart - Base));
      mMorClearedBytes += NextStart - Base;
    }

    if (NextEnd <= Base) {
      break;
    }

    Base = NextEnd;
  }
}

// Returns the UEFI memory map in a pool buffer, or NULL.
STATIC
EFI_MEMORY_DESCRIPTOR *
GetUefiMemoryMap (
  OUT UINTN  *MapSize,
  OUT UINTN  *DescriptorSize
  )
{
  EFI_STATUS             Status;
  EFI_MEMORY_DESCRIPTOR  *Map;
  UINTN                  MapKey;
  UINT32                 DescriptorVersion;

  Map      = NULL;
  *MapSize = 0;
  Status   = gBS->GetMemoryMap (MapSize, NULL, &MapKey, DescriptorSize, &DescriptorVersion);
  while (Status == EFI_BUFFER_TOO_SMALL) {
    if (Map != NULL) {
      FreePool (Map);
    }

    // Room for the descriptors the allocation itself may add.
    *MapSize += 4 * (*DescriptorSize);
    Map       = AllocatePool (*MapSize);
    if (Map == NULL) {
      return NULL;
    }

    Status = gBS->GetMemoryMap (MapSize, Map, &MapKey, DescriptorSize, &DescriptorVersion);
  }

  if (EFI_ERROR (Status)) {
    if (Map != NULL) {
      FreePool (Map);
    }

    return NULL;
  }

  return Map;
}

// hyp_mm_cold_init's ramptable, read from the SMEM RAM partition table that
// QHEE's hypPTAddrStartInit builds it from: { start, available_length } of
// every SDRAM system-memory partition, which is what GetRamPartitions returns.
// QHEE carves its stage-2 table pool (g_hyp_pt_addr) out of one partition and
// writes the shrunk length back to SMEM at cold boot, before UEFI runs, so the
// pool lies outside every entry returned here and needs no exclusion. Returns
// a pool buffer, or NULL.
STATIC
RamPartitionEntry *
GetRamPartitions (
  OUT UINT32  *Count
  )
{
  EFI_STATUS                 Status;
  EFI_RAMPARTITION_PROTOCOL  *RamPartition;
  RamPartitionEntry          *Partitions;

  *Count = 0;
  Status = gBS->LocateProtocol (&gEfiRamPartitionProtocolGuid, NULL, (VOID **)&RamPartition);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: RAM partition protocol unavailable (%r)\n", Status));
    return NULL;
  }

  Status = RamPartition->GetRamPartitions (RamPartition, NULL, Count);
  if ((Status != EFI_BUFFER_TOO_SMALL) || (*Count == 0)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: RAM partition count unavailable (%r)\n", Status));
    *Count = 0;
    return NULL;
  }

  Partitions = AllocatePool ((UINTN)*Count * sizeof (RamPartitionEntry));
  if (Partitions == NULL) {
    *Count = 0;
    return NULL;
  }

  Status = RamPartition->GetRamPartitions (RamPartition, Partitions, Count);
  if (EFI_ERROR (Status) || (*Count == 0)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: RAM partition read failed (%r)\n", Status));
    FreePool (Partitions);
    *Count = 0;
    return NULL;
  }

  return Partitions;
}

// SC8180X hypExcludeRegionFromRamPartition: removes [Start, Start + Length) from
// Regions[Index], with its exact cases:
//   region inside the entry: the entry keeps the part below the region and the
//     part above is appended (if there is room);
//   region over the entry's end: the entry is cut at Start;
//   region over the entry's start: the entry starts at the region's end;
//   entry inside the region: left unchanged.
// When the upper part has no room, the entry stays cut and EFI_BUFFER_TOO_SMALL
// is returned (hyp: 0x11).
STATIC
EFI_STATUS
ExcludeRegionFromRamPartition (
  IN     UINT64           Start,
  IN     UINT64           Length,
  IN     UINT32           Index,
  IN OUT QC_SL_MOR_RANGE  *Regions,
  IN OUT UINT32           *Count
  )
{
  UINT64  Base;
  UINT64  End;
  UINT64  RegionEnd;

  Base      = Regions[Index].Base;
  End       = Base + Regions[Index].Length;
  RegionEnd = Start + Length;

  if ((Base <= Start) && (End >= RegionEnd)) {
    Regions[Index].Length = Start - Base;
    if (*Count >= QC_SL_MOR_REGIONS_MAX) {
      DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: region list full\n"));
      return EFI_BUFFER_TOO_SMALL;
    }

    Regions[*Count].Base   = RegionEnd;
    Regions[*Count].Length = End - RegionEnd;
    (*Count)++;
    return EFI_SUCCESS;
  }

  if ((End < RegionEnd) && (Base <= Start) && (End > Start)) {
    Regions[Index].Length = Start - Base;
    return EFI_SUCCESS;
  }

  if ((Base > Start) && (RegionEnd > Base) && (End >= RegionEnd)) {
    Regions[Index].Base   = RegionEnd;
    Regions[Index].Length = End - RegionEnd;
  }

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
ExcludeRegionList (
  IN     CONST QC_SL_MOR_RANGE  *List,
  IN     UINTN                  ListCount,
  IN     BOOLEAN                Reverse,
  IN     UINT32                 Index,
  IN OUT QC_SL_MOR_RANGE        *Regions,
  IN OUT UINT32                 *Count
  )
{
  EFI_STATUS  Status;
  UINTN       Item;
  UINTN       Entry;

  for (Item = 0; Item < ListCount; Item++) {
    Entry  = Reverse ? (ListCount - 1 - Item) : Item;
    Status = ExcludeRegionFromRamPartition (List[Entry].Base, List[Entry].Length, Index, Regions, Count);
    if (EFI_ERROR (Status)) {
      return Status;
    }
  }

  return EFI_SUCCESS;
}

// SC8180X get_HLOS_ddrMap: the RAM partitions, each with the regions described
// above mHlosUnmapRegions cut out, in that order. The loop bound is re-read on
// every pass, so pieces appended by a split are processed too. The first
// failure stops the cutting, as in hyp; the list built so far is kept.
STATIC
EFI_STATUS
GetHlosDdrMap (
  IN     CONST RamPartitionEntry  *Partitions,
  IN     UINT32                   PartCount,
  OUT    QC_SL_MOR_RANGE          *Regions,
  OUT    UINT32                   *Count
  )
{
  EFI_STATUS       Status;
  UINT32           Index;
  UINTN            Channel;
  QC_SL_MOR_RANGE  Aop;

  // aop_accesscontrol_get_regions runs aop_accesscontrol_tgt_init first.
  GetAopRegion (&Aop);

  *Count = 0;
  for (Index = 0; (Index < PartCount) && (*Count < QC_SL_MOR_REGIONS_MAX); Index++) {
    Regions[*Count].Base   = Partitions[Index].Base;
    Regions[*Count].Length = Partitions[Index].AvailableLength;
    (*Count)++;
  }

  for (Index = 0; Index < *Count; Index++) {
    Status = ExcludeRegionFromRamPartition (QC_SL_HYP_IMAGE_BASE, QC_SL_HYP_IMAGE_SIZE, Index, Regions, Count);
    if (!EFI_ERROR (Status)) {
      Status = ExcludeRegionList (mHlosUnmapRegions, ARRAY_SIZE (mHlosUnmapRegions), TRUE, Index, Regions, Count);
    }

    if (!EFI_ERROR (Status)) {
      Status = ExcludeRegionFromRamPartition (Aop.Base, Aop.Length, Index, Regions, Count);
    }

    for (Channel = 0; !EFI_ERROR (Status) && (Channel < ARRAY_SIZE (mAcTzSecChannels)); Channel++) {
      if (IsTzSecChannelExcluded (&mAcTzSecChannels[Channel])) {
        Status = ExcludeRegionFromRamPartition (
                   mAcTzSecChannels[Channel].Base,
                   mAcTzSecChannels[Channel].Length,
                   Index,
                   Regions,
                   Count
                   );
      }
    }

    if (EFI_ERROR (Status)) {
      return Status;
    }
  }

  return EFI_SUCCESS;
}

// SC8180X: on a boot without a secure halt, the region list goes to TZ with
// TZ_SECURE_MOR_REGIONS_ID, as a standard (not fast) SMC64 call:
// hyp_make_smc (0x0200090B, 0x80000013, -, smc64 1, fast 0, list, size, 0).
// The SM8150 TZ has no handler for it; the call is kept for compatibility and
// its failure is only logged.
STATIC
VOID
QcSlSendSecureMorRegions (
  IN QC_SL_MOR_RANGE  *Regions,
  IN UINT32           RegionCount
  )
{
  EFI_STATUS  Status;
  UINT64      Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64      Results[SCM_MAX_NUM_RESULTS];

  if ((Regions == NULL) || (RegionCount == 0)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: no region list for TZ\n"));
    return;
  }

  WriteBackInvalidateDataCacheRange (Regions, (UINTN)RegionCount * sizeof (QC_SL_MOR_RANGE));

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Parameters[0] = (UINT64)(UINTN)Regions;
  Parameters[1] = (UINT64)RegionCount * sizeof (QC_SL_MOR_RANGE);
  Parameters[2] = 0;
  Status = QcScmSipSysCallEL2Std (
             QC_SL_TZ_SECURE_MOR_REGIONS_ID,
             QC_SL_TZ_SECURE_MOR_REGIONS_PARAM_ID,
             Parameters,
             Results
             );
  DEBUG ((
    (EFI_ERROR (Status) || (Results[0] != 0)) ? DEBUG_WARN : DEBUG_INFO,
    "QcSecureLaunchLib: secure MOR: TZ_SECURE_MOR_REGIONS (%d regions): %r, result 0x%lx\n",
    RegionCount,
    Status,
    Results[0]
    ));
}*/

VOID
QcSlSecureMor (
  VOID
  )
{
  EFI_STATUS             Status;
  UINT64                 Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64                 Results[SCM_MAX_NUM_RESULTS];
  /*EFI_MEMORY_DESCRIPTOR  *Map;
  UINTN                  MapSize;
  UINTN                  DescriptorSize;
  RamPartitionEntry      *Partitions;
  UINT32                 PartCount;
  UINT32                 Index;
  BOOLEAN                Halted;
  QC_SL_MOR_RANGE        *Regions;
  UINT32                 RegionCount;
  UINTN                  MapKey;
  UINT32                 DescriptorVersion;*/

  // hyp_secure_mor_enabled gates the whole block, the halt-status query
  // included, as in SC8180X hyp_mm_cold_init. That query matters beyond secure
  // MOR: TZ's handler (tzbsp_get_sec_halt_status) sets qhee_sec_mor_enabled, and
  // psci_mem_protect returns NOT_SUPPORTED until that flag is set. PSCI_FEATURES
  // still advertises MEM_PROTECT, so the Microsoft hypervisor calls it and
  // bugchecks (0x22, 0x8003, 0x84000013, -1) on the failure. With
  // QC_SL_DAL_HYP_SECURE_MOR_ENABLED = 1 (the HypV devcfg) it runs on every
  // boot; set to 0 (stock), MEM_PROTECT fails again, which is why NTOSKRNL
  // carries the PSCI_MEMPROTECT erratum patch for the stock QHEE.
  if (QC_SL_DAL_HYP_SECURE_MOR_ENABLED != 1) {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: secure MOR disabled (hyp_secure_mor_enabled = %d)\n", QC_SL_DAL_HYP_SECURE_MOR_ENABLED));
    return;
  }

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Status = QcScmSipCall (TZ_INFO_GET_SEC_HALT_STATUS_ID, TZ_INFO_GET_SEC_HALT_STATUS_ID_PARAM_ID, Parameters, Results);
  if (EFI_ERROR (Status)) {
    // QHEE clears memory when the query fails.
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: ERROR : Failed to get sec halt status (%r)\n", Status));
    //Halted = TRUE;
  } /*else {
    Halted = (BOOLEAN)((UINT32)Results[0] == 1);
  }

  // The region list (SC8180X: get_HLOS_ddrMap, then hyp_tz_reserved cut out of
  // every partition). Built on every boot: a normal boot hands it to TZ.
  // SC8180X takes the buffer from hyp_alloc_buffer_shm_bridge, which hands out
  // SHM-bridge heap memory only once hypSharedMemoryBridgeInit has run. That
  // runs right after hyp_mm_cold_init, so at this point it falls back to
  // hyp_alloc_buffer_aligned: plain, aligned memory, as allocated here.
  Regions     = AllocatePages (EFI_SIZE_TO_PAGES (QC_SL_MOR_REGIONS_SIZE));
  RegionCount = 0;
  Partitions  = GetRamPartitions (&PartCount);
  if ((Partitions == NULL) || ((Partitions[0].Base | Partitions[0].AvailableLength) == 0)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: ERROR : device configuration not compatible with sec mor\n"));
  }

  if ((Regions != NULL) && (Partitions != NULL)) {
    ZeroMem (Regions, QC_SL_MOR_REGIONS_SIZE);
    Status = GetHlosDdrMap (Partitions, PartCount, Regions, &RegionCount);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: ERROR : secure MOR: HLOS DDR map incomplete (%r)\n", Status));
    }

    // As in SC8180X, the bound is re-read on every pass (split pieces are
    // processed too) and a failure is logged without stopping the loop.
    for (Index = 0; Index < RegionCount; Index++) {
      ExcludeRegionFromRamPartition (
        QC_SL_DAL_HYP_TZ_RESERVED_START,
        QC_SL_DAL_HYP_TZ_RESERVED_LEN,
        Index,
        Regions,
        &RegionCount
        );
    }
  }

  if (!Halted) {
    QcSlSendSecureMorRegions (Regions, RegionCount);
    if (Partitions != NULL) {
      FreePool (Partitions);
    }

    if (Regions != NULL) {
      FreePages (Regions, EFI_SIZE_TO_PAGES (QC_SL_MOR_REGIONS_SIZE));
    }

    return;
  }

  DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: clearing DDR, then resetting\n"));

  // Every region-list entry is cleared except the hyp and UEFI ranges
  // (BuildMorExclusions). The exclusion buffer is allocated before the memory
  // map is read, so the map covers it, the region list and the map buffer.
  Map                   = NULL;
  mMorExclusionCapacity = 0;
  MapSize               = 0;
  DescriptorSize        = 0;
  if ((gBS->GetMemoryMap (&MapSize, NULL, &MapKey, &DescriptorSize, &DescriptorVersion) == EFI_BUFFER_TOO_SMALL) &&
      (DescriptorSize != 0))
  {
    mMorExclusionCapacity = (MapSize / DescriptorSize) + QC_SL_MOR_EXCLUSION_SLACK;
    mMorExclusions        = AllocatePool (mMorExclusionCapacity * sizeof (QC_SL_MOR_RANGE));
    if (mMorExclusions != NULL) {
      Map = GetUefiMemoryMap (&MapSize, &DescriptorSize);
    }
  }

  if ((Map == NULL) || !BuildMorExclusions (Map, MapSize, DescriptorSize)) {
    // Without every UEFI range known, nothing is cleared.
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: secure MOR: UEFI ranges unknown, nothing cleared\n"));
  } else if (Regions != NULL) {
    for (Index = 0; Index < RegionCount; Index++) {
      SecureMorZero (Regions[Index].Base, Regions[Index].Length);
    }
  } else if (Partitions != NULL) {
    // No region list buffer: clear the partitions directly (hyp_tz_reserved is
    // still skipped through the exclusions).
    for (Index = 0; Index < PartCount; Index++) {
      SecureMorZero (Partitions[Index].Base, Partitions[Index].AvailableLength);
    }
  }

  DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: cleared 0x%lx bytes\n", mMorClearedBytes));

  // SC8180X: pm_app_mor_set_sdam_flag (1) before the reset.
  QcSlMorSetSdamFlag ();

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  QcScmSipCall (ARM_SMC_ID_PSCI_SYSTEM_RESET, 0, Parameters, Results);

  // PSCI SYSTEM_RESET does not return. Fall back to the reset service.
  gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
  CpuDeadLoop ();*/
}
