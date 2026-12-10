/** @file
  Temporarily make the pages being patched writable.

  Copyright (c) 2022-2023 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include "KernelErrataPatcherLib.h"

#define MAX_PATCH_PAGES 32

STATIC EFI_MEMORY_ATTRIBUTE_PROTOCOL *mMemoryAttributeProtocol;

/**
  Write a patch after temporarily clearing read-only protection on its pages.

  The instruction and data caches are maintained after the write. The function
  attempts to restore any read-only attributes it cleared. A restore error can
  be returned after the patch has been written.

  @param[in] Address  Destination address.
  @param[in] Data     Bytes to write.
  @param[in] Size     Number of bytes to write.

  @retval EFI_SUCCESS           The patch was written and protection restored.
  @retval EFI_INVALID_PARAMETER Size is zero or the destination range overflows.
  @retval EFI_BAD_BUFFER_SIZE   The patch spans too many pages.
  @retval EFI_ACCESS_DENIED     A destination page is not writable.
  @return                       A memory-attribute protocol error.
**/
EFI_STATUS
EFIAPI
PatchWinloadMemory(EFI_PHYSICAL_ADDRESS Address, CONST VOID *Data, UINTN Size)
{
  EFI_PHYSICAL_ADDRESS FirstPage;
  UINTN                PageCount;
  UINTN                Prepared = 0;
  BOOLEAN              Changed[MAX_PATCH_PAGES] = {FALSE};
  EFI_STATUS           Status = EFI_SUCCESS;
  EFI_STATUS           RestoreStatus;

  if (Size == 0 || Address > MAX_UINT64 - (Size - 1)) {
    return EFI_INVALID_PARAMETER;
  }

  FirstPage = Address & ~(EFI_PAGE_SIZE - 1ULL);
  PageCount = (UINTN)(((Address + Size - 1) - FirstPage) / EFI_PAGE_SIZE) + 1;

  if (PageCount > MAX_PATCH_PAGES) {
    return EFI_BAD_BUFFER_SIZE;
  }

  for (UINTN Index = 0; Index < PageCount; Index++) {
    EFI_PHYSICAL_ADDRESS Page = FirstPage + Index * EFI_PAGE_SIZE;
    UINT64               Attributes = 0;

    if (mMemoryAttributeProtocol != NULL) {
      Status = mMemoryAttributeProtocol->GetMemoryAttributes(
          mMemoryAttributeProtocol, Page, EFI_PAGE_SIZE, &Attributes);

      if (EFI_ERROR(Status)) {
        break;
      }

      if ((Attributes & EFI_MEMORY_RO) != 0) {
        Status = mMemoryAttributeProtocol->ClearMemoryAttributes(
            mMemoryAttributeProtocol, Page, EFI_PAGE_SIZE, EFI_MEMORY_RO);

        if (EFI_ERROR(Status)) {
          break;
        }
        Changed[Index] = TRUE;
      }
    }

    Prepared++;

    if (!PageHasIdentityAccess(Page, TRUE)) {
      Status = EFI_ACCESS_DENIED;
      break;
    }
  }

  if (!EFI_ERROR(Status)) {
    CopyMem((VOID *)(UINTN)Address, Data, Size);
    WriteBackDataCacheRange((VOID *)(UINTN)Address, Size);
    InvalidateInstructionCacheRange((VOID *)(UINTN)Address, Size);
  }

  while (Prepared > 0) {
    Prepared--;

    if (Changed[Prepared]) {
      RestoreStatus = mMemoryAttributeProtocol->SetMemoryAttributes(
          mMemoryAttributeProtocol, FirstPage + Prepared * EFI_PAGE_SIZE,
          EFI_PAGE_SIZE, EFI_MEMORY_RO);

      if (EFI_ERROR(RestoreStatus)) {
        DEBUG((DEBUG_ERROR, "KernelErrataPatcher: failed to restore page %p: %r\n",
               (VOID *)(UINTN)(FirstPage + Prepared * EFI_PAGE_SIZE),
               RestoreStatus));
        if (!EFI_ERROR(Status)) {
          Status = RestoreStatus;
        }

      }
    }
  }
  return Status;
}

/**
  Locate the memory attribute protocol used to change page protection.

  If the protocol is unavailable, patching relies on the existing page
  permissions instead.

  @retval EFI_SUCCESS  Initialization completed.
**/
EFI_STATUS
EFIAPI
InitMemoryAttributeProtocol(VOID)
{
  EFI_STATUS Status;

  Status = gBS->LocateProtocol(
      &gEfiMemoryAttributeProtocolGuid, NULL,
      (VOID **)&mMemoryAttributeProtocol);

  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_WARN, "KernelErrataPatcher: memory attribute protocol unavailable: %r\n",
           Status));
    mMemoryAttributeProtocol = NULL;
  }

  return EFI_SUCCESS;
}
