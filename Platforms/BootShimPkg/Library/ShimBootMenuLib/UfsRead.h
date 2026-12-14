/** @file
  Read-only UFS logical units.

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_UFS_READ_H_
#define SHIM_UFS_READ_H_

#include <Uefi.h>

typedef struct {
  UINT8   Lun;
  UINT32  BlockSize;
  UINT64  BlockCount;
} SHIM_UFS_LUN;

// ShimUfsPrepareInherited or ShimUfsReinitialize must have completed
// successfully first. The session owns the UFS DMA mapping until Close;
// it is not reentrant.
EFI_STATUS EFIAPI ShimUfsReadOpen (VOID);

// Set Count to the buffer capacity on entry and required/returned count on exit.
EFI_STATUS EFIAPI ShimUfsReadGetLuns (
  IN OUT UINTN *Count,
  OUT SHIM_UFS_LUN *Luns OPTIONAL
  );

EFI_STATUS EFIAPI ShimUfsReadBlocks (
  IN UINT8 Lun,
  IN UINT64 Lba,
  IN UINTN BlockCount,
  IN UINTN BufferSize,
  OUT VOID *Buffer
  );

// A close failure leaves DMA resources owned. Do not start UEFI on failure.
EFI_STATUS EFIAPI ShimUfsReadClose (VOID);

#endif
