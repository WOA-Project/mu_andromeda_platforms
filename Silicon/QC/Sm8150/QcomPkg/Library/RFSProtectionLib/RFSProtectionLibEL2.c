/** @file

  Stage-2 page permission editing for RFSProtectionLib. Runs only at EL2.

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include <Uefi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/QcScmSipLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "RFSProtectionLibEL2.h"

#define S2_OUT_ADDR_MASK     0x0000FFFFFFFFF000ULL
#define S2_DESC_INVALID      0x0ULL
#define S2_DESC_BLOCK        0x1ULL
// Level-3 page descriptors share this 0b11 encoding with table descriptors.
#define S2_DESC_TABLE        0x3ULL
#define S2_DESC_TYPE_MASK    0x3ULL
#define S2_AP_MASK           (3ULL << 6)
#define S2_AP_RW             (3ULL << 6)
#define S2_TABLE_ENTRIES     512
#define S2_TABLE_INDEX_MASK  0x1FFULL
#define S2_POOL_PAGES        64
#define HCR_EL2_VM           (1ULL << 0)
#define VTCR_TG0_MASK        (3ULL << 14)
#define VTCR_SL0_SHIFT       6
#define VTCR_SL0_MASK        (3ULL << VTCR_SL0_SHIFT)
#define VTCR_T0SZ_MASK      0x3FULL
#define RFS_PAGE_MASK       0xFFFULL

typedef struct {
  UINT64  Next;
  UINTN   Left;
} S2_TABLE_POOL;

STATIC
UINT64
ReadHcrEL2 (VOID)
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, hcr_el2" : "=r" (Value));
  return Value;
}

STATIC
UINT64
ReadVtcrEL2 (VOID)
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, vtcr_el2" : "=r" (Value));
  return Value;
}

STATIC
UINT64
ReadVttbrEL2 (VOID)
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, vttbr_el2" : "=r" (Value));
  return Value;
}

STATIC
VOID
S2CleanInvalidateRange (
  IN VOID   *Start,
  IN UINTN  Size
  )
{
  QcCleanInvalidateRangeEL2 (Start, Size);
}

STATIC
EFI_STATUS
S2PoolAllocTable (
  IN OUT S2_TABLE_POOL  *Pool,
  OUT UINT64            *Table
  )
{
  if (Pool->Left == 0) {
    return EFI_OUT_OF_RESOURCES;
  }

  *Table     = Pool->Next;
  Pool->Next += EFI_PAGE_SIZE;
  Pool->Left--;

  ZeroMem ((VOID *)(UINTN)*Table, EFI_PAGE_SIZE);
  return EFI_SUCCESS;
}

// Replaces a block descriptor at Level (1 or 2) with a table of equivalent
// finer-grained descriptors so a single page can be changed.
STATIC
EFI_STATUS
S2SplitBlock (
  IN OUT UINT64        *Entry,
  IN UINTN              Level,
  IN OUT S2_TABLE_POOL *Pool
  )
{
  EFI_STATUS  Status;
  UINT64      Table;
  UINT64     *Child;
  UINT64      BlockBase;
  UINT64      Attrs;
  UINT64      ChildType;
  UINTN       ChildShift;
  UINTN       I;

  Status = S2PoolAllocTable (Pool, &Table);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  BlockBase  = *Entry & S2_OUT_ADDR_MASK;
  Attrs      = *Entry & ~S2_OUT_ADDR_MASK & ~S2_DESC_TYPE_MASK;
  ChildShift = 12 + 9 * (3 - (Level + 1));
  ChildType  = (Level + 1 == 3) ? S2_DESC_TABLE : S2_DESC_BLOCK;
  Child      = (UINT64 *)(UINTN)Table;

  for (I = 0; I < S2_TABLE_ENTRIES; I++) {
    Child[I] = (BlockBase + ((UINT64)I << ChildShift)) | Attrs | ChildType;
  }

  S2CleanInvalidateRange (Child, EFI_PAGE_SIZE);

  *Entry = Table | S2_DESC_TABLE;
  S2CleanInvalidateRange (Entry, sizeof (*Entry));

  return EFI_SUCCESS;
}

// Walks the stage-2 tables from the root down to the level-3 page covering Ipa
// and sets its S2AP to read/write.
STATIC
EFI_STATUS
S2SetPageReadWrite (
  IN UINT64             Root,
  IN UINTN              StartLevel,
  IN UINT64             Ipa,
  IN OUT S2_TABLE_POOL *Pool
  )
{
  EFI_STATUS  Status;
  UINT64     *Table = (UINT64 *)(UINTN)Root;
  UINT64     *Entry;
  UINTN       Level;
  UINTN       Index;

  for (Level = StartLevel; Level <= 3; Level++) {
    Index = (UINTN)((Ipa >> (12 + 9 * (3 - Level))) & S2_TABLE_INDEX_MASK);
    Entry = &Table[Index];

    if ((*Entry & S2_DESC_TYPE_MASK) == S2_DESC_INVALID) {
      return EFI_NOT_FOUND;
    }

    if (Level == 3) {
      if ((*Entry & S2_DESC_TYPE_MASK) != S2_DESC_TABLE) {
        return EFI_NOT_FOUND;
      }

      *Entry = (*Entry & ~S2_AP_MASK) | S2_AP_RW;
      S2CleanInvalidateRange (Entry, sizeof (*Entry));
      return EFI_SUCCESS;
    }

    if ((*Entry & S2_DESC_TYPE_MASK) == S2_DESC_BLOCK) {
      if (Level == 0) {
        return EFI_UNSUPPORTED;
      }

      Status = S2SplitBlock (Entry, Level, Pool);
      if (EFI_ERROR (Status)) {
        return Status;
      }
    }

    Table = (UINT64 *)(UINTN)(*Entry & S2_OUT_ADDR_MASK);
  }

  return EFI_NOT_FOUND;
}

// Sets the stage-2 S2AP of every page in [efsBaseAddr, efsBaseAddr + efsBaseSize)
// to read/write in the tables VTTBR_EL2 points to. UEFI's own EL2 runs with
// stage 2 off, so this returns without changes there. It does not touch the
// resident QHEE's tables (pt_context): QHEE's hyp_assign keeps those, together
// with its memory lists, through ACSmmuMapMemoryRange.
EFI_STATUS
RFSSetStage2ReadWriteEL2 (
  IN UINT64  efsBaseAddr,
  IN UINT64  efsBaseSize
  )
{
  EFI_STATUS           Status;
  EFI_PHYSICAL_ADDRESS PoolBase;
  S2_TABLE_POOL        Pool;
  UINT64               Vtcr;
  UINT64               Root;
  UINT64               Ipa;
  UINT64               IpaBits;
  UINTN                StartLevel;

  if ((efsBaseSize == 0) ||
      ((efsBaseAddr & RFS_PAGE_MASK) != 0) ||
      ((efsBaseSize & RFS_PAGE_MASK) != 0) ||
      (efsBaseAddr + efsBaseSize < efsBaseAddr))
  {
    DEBUG ((DEBUG_ERROR, "RFSSetStage2ReadWriteEL2: invalid range 0x%lx size 0x%lx\n", efsBaseAddr, efsBaseSize));
    return EFI_INVALID_PARAMETER;
  }

  if ((ReadHcrEL2 () & HCR_EL2_VM) == 0) {
    // No stage-2 mapping to relax; the caller still issues the TZ assign.
    DEBUG ((DEBUG_WARN, "RFSSetStage2ReadWriteEL2:  stage-2 translation is disabled, skipping stage-2 update\n"));
    return EFI_SUCCESS;
  }

  Vtcr = ReadVtcrEL2 ();
  if ((Vtcr & VTCR_TG0_MASK) != 0) {
    DEBUG ((DEBUG_ERROR, "RFSSetStage2ReadWriteEL2:  only the 4KB stage-2 granule is supported\n"));
    return EFI_UNSUPPORTED;
  }

  switch ((Vtcr & VTCR_SL0_MASK) >> VTCR_SL0_SHIFT) {
    case 0:
      StartLevel = 2;
      break;
    case 1:
      StartLevel = 1;
      break;
    case 2:
      StartLevel = 0;
      break;
    default:
      return EFI_UNSUPPORTED;
  }

  IpaBits = 64 - (Vtcr & VTCR_T0SZ_MASK);
  if ((IpaBits < 64) && (efsBaseAddr + efsBaseSize > (1ULL << IpaBits))) {
    return EFI_INVALID_PARAMETER;
  }

  Root = ReadVttbrEL2 () & S2_OUT_ADDR_MASK;
  if (Root == 0) {
    return EFI_UNSUPPORTED;
  }

  Status = gBS->AllocatePages (AllocateAnyPages, EfiReservedMemoryType, S2_POOL_PAGES, &PoolBase);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  Pool.Next = (UINT64)PoolBase;
  Pool.Left = S2_POOL_PAGES;

  for (Ipa = efsBaseAddr; Ipa < efsBaseAddr + efsBaseSize; Ipa += EFI_PAGE_SIZE) {
    Status = S2SetPageReadWrite (Root, StartLevel, Ipa, &Pool);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "RFSSetStage2ReadWriteEL2: failed at IPA 0x%lx: %r\n", Ipa, Status));
      break;
    }

    __asm__ volatile ("dsb ishst\n  tlbi ipas2e1is, %0" :: "r" (Ipa >> 12) : "memory");
  }

  __asm__ volatile ("dsb ish\n  tlbi vmalle1is\n  dsb ish\n  isb" ::: "memory");

  // Tables are taken from the front of the pool, so the unused pages are the tail.
  if (Pool.Left != 0) {
    gBS->FreePages ((EFI_PHYSICAL_ADDRESS)Pool.Next, Pool.Left);
  }

  return Status;
}
