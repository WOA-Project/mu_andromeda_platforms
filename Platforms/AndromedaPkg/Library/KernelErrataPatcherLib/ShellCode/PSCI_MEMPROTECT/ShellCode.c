/** @file

  Patches NTOSKRNL to not cause a SError when reading/writing ACTLR_EL1
  Patches NTOSKRNL to not cause a SError when reading/writing AMCNTENSET0_EL0
  Patches NTOSKRNL to not cause a bugcheck when attempting to use
  PSCI_MEMPROTECT Due to an issue in QHEE

  Shell Code to patch kernel mode components before NTOSKRNL

  Copyright (c) 2022-2023 DuoWoA authors

  SPDX-License-Identifier: MIT

**/

#include "../ShellCodeCommon.h"
#include "../FirstModuleOnly.h"

VOID DoSomething(VOID *OsLoaderBlock, VOID *KernelAddress)
{
  ((NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL)KernelAddress)(
      OsLoaderBlock, KernelAddress);
}

VOID OslArm64TransferToKernel(VOID *OsLoaderBlock, VOID *KernelAddress)
{
  PLOADER_PARAMETER_BLOCK loaderBlock = (PLOADER_PARAMETER_BLOCK)OsLoaderBlock;

  for (LIST_ENTRY *entry = (&loaderBlock->LoadOrderListHead)->ForwardLink;
       entry != (&loaderBlock->LoadOrderListHead); entry = entry->ForwardLink) {

    PKLDR_DATA_TABLE_ENTRY kernelModule =
        CONTAINING_RECORD(entry, KLDR_DATA_TABLE_ENTRY, InLoadOrderLinks);

    EFI_PHYSICAL_ADDRESS base = (EFI_PHYSICAL_ADDRESS)kernelModule->DllBase;
    UINTN                size = kernelModule->SizeOfImage;

    for (EFI_PHYSICAL_ADDRESS current = base; current < base + size;
         current += sizeof(UINT32)) {
      if (*(UINT64 *)current == 0xD2800003180002D5 &&
          *(UINT64 *)(current + ARM64_TOTAL_INSTRUCTION_LENGTH(2)) ==
              0xD2800001D2800002) { // ldr w21, #0x58 - movz x3, #0 - movz x2,
                                    // #0 - movz x1, #0
        *(UINT32 *)(current - ARM64_TOTAL_INSTRUCTION_LENGTH(8)) =
            0xD65F03C0; // ret
      }
      else if (
          *(UINT64 *)current == 0xD2800002D2800003 &&
          (*(UINT64 *)(current + ARM64_TOTAL_INSTRUCTION_LENGTH(2)) ==
               0x18000240D2800001 ||
           *(UINT64 *)(current + ARM64_TOTAL_INSTRUCTION_LENGTH(2)) ==
               0x180002C0D2800001)) { // movz x3, #0 - movz x2, #0 - movz x1, #0
                                      // - (ldr w0, #0x48 || ldr w0, #0x58)
        *(UINT32 *)(current - ARM64_TOTAL_INSTRUCTION_LENGTH(7)) =
            0xD65F03C0; // ret
      }
    }
    SHELLCODE_FIRST_MODULE_ONLY;
  }

  DoSomething(OsLoaderBlock, KernelAddress);
}