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

STATIC EFI_EXIT_BOOT_SERVICES mOriginalEfiExitBootServices = NULL;

/**
  Intercept an ExitBootServices call and then invoke the original service.

  Patching errors do not prevent the original service from being called. The
  hook remains installed if the service fails and the caller retries.

  @param[in] ImageHandle           Handle passed to ExitBootServices.
  @param[in] MapKey                Memory map key passed to ExitBootServices.
  @param[in] fwpKernelSetupPhase1  Return address captured by the wrapper.

  @return  The status returned by the original ExitBootServices service.
**/
EFI_STATUS
EFIAPI
KernelErrataPatcherExitBootServices(
    IN EFI_HANDLE ImageHandle, IN UINTN MapKey,
    IN EFI_PHYSICAL_ADDRESS fwpKernelSetupPhase1)
{
  OslInterceptMain(fwpKernelSetupPhase1);

  // Keep the hook installed if ExitBootServices fails and the caller retries.
  return mOriginalEfiExitBootServices(ImageHandle, MapKey);
}

/**
  Install the ExitBootServices wrapper and update the boot-services CRC.
**/
VOID
InstallEFIBSIntercepter(VOID)
{
  mOriginalEfiExitBootServices = gBS->ExitBootServices;
  gBS->ExitBootServices        = ExitBootServicesWrapper;
  gBS->Hdr.CRC32               = 0;
  gBS->CalculateCrc32(gBS, sizeof(EFI_BOOT_SERVICES), &gBS->Hdr.CRC32);
}