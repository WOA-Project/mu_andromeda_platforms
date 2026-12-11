/** @file
  Secure MOR (memory overwrite on a secure halt), replayed from the block in
  QHEE's hyp_mm_cold_init (sde3 0x85713BFC):

    if (hyp_secure_mor_enabled) {
      TZ_INFO_GET_SEC_HALT_STATUS_ID
      if the call fails, or it reports a secure halt (first result word == 1):
        secure_mor_zero (base, length) for each of the ddrpartcount ramptable entries
        PSCI SYSTEM_RESET
    }

  secure_mor_zero leaves three ranges untouched: the QHEE image, its stage-2
  table pool (g_hyp_pt_addr) and hyp_tz_reserved. QHEE runs this before any
  non-secure software exists. UEFI runs it from its constructor, so it also has
  to leave its own working memory alone: it clears only memory the UEFI memory
  map reports free (EfiConventionalMemory). Memory UEFI already allocated was
  written by this boot's firmware, so the previous boot's contents are cleared
  either way. The reset follows, as in QHEE, so nothing has to be mirrored into
  QHEE for this path.

  This file is self-contained: the handful of QHEE sde3 state addresses it reads
  are defined locally below. When the QHEE restore journal is added, those move
  into Library/QcQheeState.h (QcQheeStateValid / QHEE_*), shared with the rest of
  the QHEE state UEFI reads.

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

#include <Protocol/EFIScm.h>
#include <Library/QcScmSipLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

// --- QHEE sde3 (TZ.XF.5.2-577283) state this file reads. Kept local so secure
// --- MOR is self-contained; the QHEE restore journal later moves these into
// --- Library/QcQheeState.h. Names follow the symbolized hyp.elf.
#define QHEE_SIGNATURE_ADDR               0x8574BDD9ULL
#define QHEE_SIGNATURE                    "PopulatePageTableEntriesIntoAcpiForVM() VMId=0x%x"
#define QHEE_HYP_IMAGE_BASE               0x85700000ULL
#define QHEE_HYP_IMAGE_SIZE               0x00600000ULL
#define QHEE_G_HYP_PT_ADDR_ADDR           0x85775CC0ULL
#define QHEE_G_HYP_PT_SPACE_SIZE_ADDR     0x85775CC8ULL
#define QHEE_HYP_SECURE_MOR_ENABLED_ADDR  0x858A582CULL
#define QHEE_HYP_TZ_RESERVED_START_ADDR   0x858A5994ULL
#define QHEE_HYP_TZ_RESERVED_LEN_ADDR     0x858A5998ULL
#define QHEE_DDRPARTCOUNT_ADDR            0x858A59F8ULL
#define QHEE_RAMPTABLE_ADDR               0x858A5A00ULL
#define QHEE_RAMPTABLE_MAX_ENTRIES        (0x210 / 16)

#define QHEE_READ32(Addr)  (*(volatile UINT32 *)(UINTN)(Addr))
#define QHEE_READ64(Addr)  (*(volatile UINT64 *)(UINTN)(Addr))

// PSCI SYSTEM_RESET (ArmStdSmc.h ARM_SMC_ID_PSCI_SYSTEM_RESET). QHEE issues it
// through hyp_make_smc with the SMC64 and fast-call bits set (0xC4000009), and
// QcScmSipCall sets the same bits, so the same value reaches the monitor.
#ifndef ARM_SMC_ID_PSCI_SYSTEM_RESET
#define ARM_SMC_ID_PSCI_SYSTEM_RESET  0x84000009
#endif

typedef struct {
  UINT64    Base;
  UINT64    Length;
} QC_SL_MOR_RANGE;

// secure_mor_zero's exclusions: QHEE image, g_hyp_pt_addr, hyp_tz_reserved.
STATIC QC_SL_MOR_RANGE  mMorExclusions[3];
STATIC UINT64           mMorClearedBytes;

// TRUE when the resident QHEE is the sde3 build the addresses above belong to.
// The HYP region is always in the EL2 memory map, so the read is safe.
STATIC
BOOLEAN
MorQheeStateValid (
  VOID
  )
{
  STATIC CONST CHAR8  Signature[] = QHEE_SIGNATURE;

  return (BOOLEAN)(CompareMem ((VOID *)(UINTN)QHEE_SIGNATURE_ADDR, Signature, sizeof (Signature)) == 0);
}

// secure_mor_zero: splits the range around each exclusion it overlaps and
// clears the rest. QHEE maps each piece into its own EL2 tables (VMMap, VM 4)
// before clearing; UEFI's EL2 map already covers DDR. The zeroes are written
// back to DDR, as the reset that follows does not keep dirty lines.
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
  UINTN   Index;

  if (Length == 0) {
    return;
  }

  End = Base + Length;

  for (Index = 0; Index < ARRAY_SIZE (mMorExclusions); Index++) {
    if (mMorExclusions[Index].Length == 0) {
      continue;
    }

    ExStart = mMorExclusions[Index].Base;
    ExEnd   = ExStart + mMorExclusions[Index].Length;
    if ((Base < ExEnd) && (End > ExStart)) {
      if (ExStart > Base) {
        SecureMorZero (Base, ExStart - Base);
      }

      if (End > ExEnd) {
        SecureMorZero (ExEnd, End - ExEnd);
      }

      return;
    }
  }

  ZeroMem ((VOID *)(UINTN)Base, (UINTN)Length);
  WriteBackDataCacheRange ((VOID *)(UINTN)Base, (UINTN)Length);
  mMorClearedBytes += Length;
}

// Clears the free memory inside one ramptable entry.
STATIC
VOID
SecureMorZeroPartition (
  IN UINT64                 Base,
  IN UINT64                 Length,
  IN EFI_MEMORY_DESCRIPTOR  *Map,
  IN UINTN                  MapSize,
  IN UINTN                  DescriptorSize
  )
{
  EFI_MEMORY_DESCRIPTOR  *Desc;
  UINT64                 End;
  UINT64                 DescEnd;
  UINT64                 Start;
  UINT64                 Stop;

  End = Base + Length;

  for (Desc = Map;
       (UINT8 *)Desc < (UINT8 *)Map + MapSize;
       Desc = NEXT_MEMORY_DESCRIPTOR (Desc, DescriptorSize))
  {
    if (Desc->Type != EfiConventionalMemory) {
      continue;
    }

    DescEnd = Desc->PhysicalStart + EFI_PAGES_TO_SIZE (Desc->NumberOfPages);
    Start   = MAX (Base, Desc->PhysicalStart);
    Stop    = MIN (End, DescEnd);
    if (Start < Stop) {
      SecureMorZero (Start, Stop - Start);
    }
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

VOID
QcSlSecureMor (
  VOID
  )
{
  EFI_STATUS             Status;
  UINT64                 Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64                 Results[SCM_MAX_NUM_RESULTS];
  EFI_MEMORY_DESCRIPTOR  *Map;
  UINTN                  MapSize;
  UINTN                  DescriptorSize;
  UINT32                 PartCount;
  UINT32                 Index;
  UINT64                 Base;
  UINT64                 Length;

  if (!MorQheeStateValid ()) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: QHEE build not recognised, secure MOR state unknown\n"));
    return;
  }

  if (QHEE_READ32 (QHEE_HYP_SECURE_MOR_ENABLED_ADDR) == 0) {
    return;
  }

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Status = QcScmSipCall (TZ_INFO_GET_SEC_HALT_STATUS_ID, TZ_INFO_GET_SEC_HALT_STATUS_ID_PARAM_ID, Parameters, Results);
  if (EFI_ERROR (Status)) {
    // QHEE clears memory when the query fails.
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: ERROR : Failed to get sec halt status (%r)\n", Status));
  } else if ((UINT32)Results[0] != 1) {
    return;
  }

  DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: clearing DDR, then resetting\n"));

  mMorExclusions[0].Base   = QHEE_HYP_IMAGE_BASE;
  mMorExclusions[0].Length = QHEE_HYP_IMAGE_SIZE;
  mMorExclusions[1].Base   = QHEE_READ64 (QHEE_G_HYP_PT_ADDR_ADDR);
  mMorExclusions[1].Length = QHEE_READ64 (QHEE_G_HYP_PT_SPACE_SIZE_ADDR);
  mMorExclusions[2].Base   = QHEE_READ32 (QHEE_HYP_TZ_RESERVED_START_ADDR);
  mMorExclusions[2].Length = QHEE_READ32 (QHEE_HYP_TZ_RESERVED_LEN_ADDR);

  PartCount = QHEE_READ32 (QHEE_DDRPARTCOUNT_ADDR);
  if (PartCount > QHEE_RAMPTABLE_MAX_ENTRIES) {
    PartCount = QHEE_RAMPTABLE_MAX_ENTRIES;
  }

  if ((QHEE_READ64 (QHEE_RAMPTABLE_ADDR) | QHEE_READ64 (QHEE_RAMPTABLE_ADDR + 8)) == 0) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: ERROR : device configuration not compatible with sec mor\n"));
  }

  Map = GetUefiMemoryMap (&MapSize, &DescriptorSize);
  if (Map == NULL) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: secure MOR: no memory map, nothing cleared\n"));
  } else {
    for (Index = 0; Index < PartCount; Index++) {
      Base   = QHEE_READ64 (QHEE_RAMPTABLE_ADDR + (UINT64)Index * 16);
      Length = QHEE_READ64 (QHEE_RAMPTABLE_ADDR + (UINT64)Index * 16 + 8);
      SecureMorZeroPartition (Base, Length, Map, MapSize, DescriptorSize);
    }
  }

  DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: secure MOR: cleared 0x%lx bytes\n", mMorClearedBytes));

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  QcScmSipCall (ARM_SMC_ID_PSCI_SYSTEM_RESET, 0, Parameters, Results);

  // PSCI SYSTEM_RESET does not return. Fall back to the reset service.
  gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
  CpuDeadLoop ();
}
