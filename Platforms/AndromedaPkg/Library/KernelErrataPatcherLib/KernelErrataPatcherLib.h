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
#ifndef _KERNEL_ERRATA_PATCHER_H_
#define _KERNEL_ERRATA_PATCHER_H_

#include <PiDxe.h>

#include <Library/UefiLib.h>
#include <Uefi.h>

#include <Library/ArmLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PcdLib.h>
#include <Library/PerformanceLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/CacheMaintenanceLib.h>

#include <IndustryStandard/PeImage.h>
#include <Protocol/MemoryAttribute.h>

#define SILENT 1

#if SILENT == 0

#define FirmwarePrint(x, ...)                                                  \
  AsciiPrint(x, __VA_ARGS__);                                                  \
  DEBUG((EFI_D_ERROR, x, __VA_ARGS__));
#else
#define FirmwarePrint(x, ...)
#endif

#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET 0x400
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_GERMANIUM 0x480
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_SELENIUM 0x850
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_BROMINE 0x8D0
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_KRYPTON 0xC60
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_RUBIDIUM 0xDD0
#define NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_NDA0 0xE80

#define ARM64_INSTRUCTION_LENGTH 4
#define ARM64_TOTAL_INSTRUCTION_LENGTH(x) (ARM64_INSTRUCTION_LENGTH * x)
// BL with a signed, instruction-scaled 26-bit PC-relative displacement.
#define ARM64_BRANCH_LOCATION_INSTRUCTION(CurrentOffset, TargetOffset)         \
  (0x94000000u |                                                               \
   ((UINT32)(((TargetOffset) - (CurrentOffset)) / ARM64_INSTRUCTION_LENGTH) &  \
    0x03FFFFFFu))

#define SCAN_MAX 0x300000
#define WINLOAD_MAX_IMAGE_SIZE 0x4000000

typedef struct {
  EFI_PHYSICAL_ADDRESS Base;
  UINTN                Size;
  UINTN                HeaderSize;
  EFI_PHYSICAL_ADDRESS CodeBase;
  UINTN                CodeSize;
} WINLOAD_IMAGE;

EFI_STATUS
EFIAPI
KernelErrataPatcherExitBootServices(
    IN EFI_HANDLE ImageHandle, IN UINTN MapKey,
    IN EFI_PHYSICAL_ADDRESS fwpKernelSetupPhase1);

EFI_STATUS
EFIAPI
ExitBootServicesWrapper(IN EFI_HANDLE ImageHandle, IN UINTN MapKey);

EFI_STATUS LocateWinloadImage(EFI_PHYSICAL_ADDRESS Caller, WINLOAD_IMAGE *Image);
BOOLEAN ValidateWinloadImage(EFI_PHYSICAL_ADDRESS Base, UINTN AvailableSize,
                            EFI_PHYSICAL_ADDRESS Caller, WINLOAD_IMAGE *Image);

BOOLEAN PageHasIdentityAccess(EFI_PHYSICAL_ADDRESS Page, BOOLEAN WriteAccess);

EFI_STATUS
EFIAPI
PatchWinloadMemory(EFI_PHYSICAL_ADDRESS Address, CONST VOID *Data, UINTN Size);

EFI_STATUS
EFIAPI
InitMemoryAttributeProtocol(VOID);

VOID
InstallEFIBSIntercepter(VOID);

EFI_STATUS
OslInterceptMain(IN EFI_PHYSICAL_ADDRESS fwpKernelSetupPhase1);

//
// Resolve, at runtime, the address of winload's "hypervisor image loaded"
// decision byte. The byte is non-zero iff the Microsoft hypervisor will keep
// EL2; when it is zero winload drops to EL1 and QHEE must be restored. The
// address is found by scanning the located winload image, not by a hardcoded
// per-build offset. Returns EFI_NOT_FOUND (and writes nothing) when the scan is
// not confident, so callers can fail safe.
//
EFI_STATUS
OslFindHypervisorLaunchFlag(
    IN CONST WINLOAD_IMAGE *Image, OUT EFI_PHYSICAL_ADDRESS *FlagAddr);

//
// Injected QHEE hand-back bridge. Number of 32-bit instructions it occupies,
// and the builder that emits it. The bridge saves winload's register state,
// calls the resident transfer hook and (if the hypervisor launches) restores
// and branches to the transfer routine; otherwise the hook resumes QHEE.
//
#define QHEE_BRIDGE_WORDS  66

UINTN
EFIAPI
OslBuildQheeBridge(
    OUT UINT32 *Out, IN UINTN MaxWords, IN UINT64 CtxAddr, IN UINT64 HookAddr,
    IN UINT64 TargetAddr, IN UINT64 FlagAddr, IN UINT64 BridgeAddr);

#endif /* _KERNEL_ERRATA_PATCHER_H_ */