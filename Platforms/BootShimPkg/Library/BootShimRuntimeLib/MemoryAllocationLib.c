/** @file
  MemoryAllocationLib for BootShim: a page-granular bump allocator over the
  scratch memory (PcdBootShimScratchBase/Size). Nothing is ever freed: the
  allocations only live until UEFI or the dual-boot kernel starts, and both
  treat that memory as free.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PcdLib.h>

#define SHIM_PAGE_SIZE  0x1000u

//
// Next free page; 0 until the first allocation (.bss is zeroed by BootShim).
//
STATIC UINTN  mNextFree;

STATIC
VOID *
AllocateBytes (
  IN UINTN  Size
  )
{
  UINTN  Base;
  UINTN  End;
  UINTN  Buffer;

  Base = (UINTN)FixedPcdGet64 (PcdBootShimScratchBase);
  End  = Base + (UINTN)FixedPcdGet64 (PcdBootShimScratchSize);

  if ((Base == 0) || (Size == 0)) {
    return NULL;
  }

  if (mNextFree == 0) {
    mNextFree = Base;
  }

  Size = (Size + SHIM_PAGE_SIZE - 1) & ~(UINTN)(SHIM_PAGE_SIZE - 1);
  if (Size > End - mNextFree) {
    return NULL;
  }

  Buffer     = mNextFree;
  mNextFree += Size;
  return (VOID *)Buffer;
}

VOID *
EFIAPI
AllocatePages (
  IN UINTN  Pages
  )
{
  return AllocateBytes (Pages * SHIM_PAGE_SIZE);
}

VOID *
EFIAPI
AllocateReservedPages (
  IN UINTN  Pages
  )
{
  return AllocatePages (Pages);
}

VOID
EFIAPI
FreePages (
  IN VOID   *Buffer,
  IN UINTN  Pages
  )
{
}

VOID *
EFIAPI
AllocatePool (
  IN UINTN  AllocationSize
  )
{
  return AllocateBytes (AllocationSize);
}

VOID *
EFIAPI
AllocateZeroPool (
  IN UINTN  AllocationSize
  )
{
  VOID  *Buffer;

  Buffer = AllocateBytes (AllocationSize);
  if (Buffer != NULL) {
    ZeroMem (Buffer, AllocationSize);
  }

  return Buffer;
}

VOID
EFIAPI
FreePool (
  IN VOID  *Buffer
  )
{
}
