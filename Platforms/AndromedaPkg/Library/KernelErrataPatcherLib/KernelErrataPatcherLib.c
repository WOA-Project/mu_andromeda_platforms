/** @file

  Patches NTOSKRNL to not cause a SError when reading/writing ACTLR_EL1
  Patches NTOSKRNL to not cause a SError when reading/writing AMCNTENSET0_EL0
  Patches NTOSKRNL to not cause a bugcheck when attempting to use
  PSCI_MEMPROTECT Due to an issue in QHEE

  Based on https://github.com/SamuelTulach/rainbow

  Copyright (c) 2021 Samuel Tulach
  Copyright (c) 2022-2023 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#include "KernelErrataPatcherLib.h"

EFI_EVENT mReadyToBootEvent;

/**
  Install the boot-services interceptor when ReadyToBoot is signaled.

  @param[in] Event    Event that was signaled.
  @param[in] Context  Event callback context.
**/
VOID EFIAPI ReadyToBootHandler(IN EFI_EVENT Event, IN VOID *Context)
{
  PERF_CALLBACK_BEGIN(&gEfiEventReadyToBootGuid);
  
  InstallEFIBSIntercepter();
  gBS->CloseEvent(mReadyToBootEvent);

  PERF_CALLBACK_END(&gEfiEventReadyToBootGuid);
}

/**
  Initialize the patcher and register its ReadyToBoot callback when running
  at EL1.

  @param[in] ImageHandle  Image handle supplied to the library constructor.
  @param[in] SystemTable  UEFI system table.

  @retval EFI_SUCCESS  Initialization returned successfully.
  @return              The memory-attribute initialization status.
**/
EFI_STATUS
EFIAPI
KernelErrataPatcherLibConstructor(
    IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;

  /*if (ArmReadCurrentEL () != AARCH64_EL1) {
    DEBUG ((DEBUG_INFO, "Not at EL1 (EL%d), skipping\n", ArmReadCurrentEL ()));
    return EFI_SUCCESS;
  }*/

  Status = gBS->CreateEventEx(
      EVT_NOTIFY_SIGNAL, TPL_CALLBACK, ReadyToBootHandler, NULL,
      &gEfiEventReadyToBootGuid, &mReadyToBootEvent);
  if (EFI_ERROR(Status)) {
    DEBUG(
        (DEBUG_ERROR,
         "KernelErrataPatcherLibConstructor: Failed to create event %r\n",
         Status));
    ASSERT(FALSE);
  }

  return InitMemoryAttributeProtocol();
}