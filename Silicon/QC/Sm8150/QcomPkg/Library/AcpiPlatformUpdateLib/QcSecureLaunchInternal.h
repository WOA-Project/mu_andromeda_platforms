/** @file
  Interfaces shared between the Secure Launch setup source files.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_INTERNAL_H_
#define QC_SECURE_LAUNCH_INTERNAL_H_

#include <Uefi.h>
#include <Base.h>
#include <IndustryStandard/Acpi.h>

// Runtime memory-list range, one per node of hyp's pSharedMemoryTableHead list. Node fields:
// base (+0x10), size (+0x08), VM mask (+0x18), read mask (+0x20), write mask (+0x28),
// valid when +0x34 is nonzero. Masks are bit-per-VMID.
typedef struct {
  UINT64   Base;
  UINT64   Size;
  UINT64   VmMask;
  UINT64   ReadMask;
  UINT64   WriteMask;
  BOOLEAN  Valid;
} QC_SL_MEM_RANGE;

VOID
QcSlPatchCsrtRdBlob (
  VOID
  );

EFI_STATUS
QcSlGetRuntimeMemoryRanges (
  OUT QC_SL_MEM_RANGE  **Ranges,
  OUT UINTN            *Count
  );

// One coalesced stage-2 leaf, as hyp's walker hands it to Acpi_AddACNode.
typedef struct {
  UINT64  Ipa;
  UINT64  Pa;
  UINT64  Size;
  UINT16  Attr;
  UINT8   Xn;
} QC_SL_S2_LEAF;

typedef
VOID
(*QC_SL_S2_EMIT)(
  IN VOID                 *Context,
  IN CONST QC_SL_S2_LEAF  *Leaf
  );

// Returns EFI_NOT_FOUND when hyp has no stage-2 tables for VmId, and
// EFI_UNSUPPORTED when hyp's state is not the expected QHEE build.
EFI_STATUS
QcSlWalkHypVmStage2 (
  IN UINT8          VmId,
  IN QC_SL_S2_EMIT  Emit,
  IN VOID           *Context
  );

#endif
