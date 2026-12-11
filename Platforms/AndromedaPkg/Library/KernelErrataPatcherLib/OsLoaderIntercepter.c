/** @file
  Patch the Windows OS loader's transfer-to-kernel path.

  Copyright (c) 2021 Samuel Tulach
  Copyright (c) 2022-2023 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include "KernelErrataPatcherLib.h"
#include "ShellCode.h"

#include <Library/ArmLib.h>
#include <Library/QcQheeRestoreLib.h>

#if PLATFORM_HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA == 0 && \
    PLATFORM_HAS_AMCNTENSET0_EL0_UNIMPLEMENTED_ERRATA == 0 && \
    PLATFORM_HAS_GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_ERRATA == 0 && \
    PLATFORM_HAS_PSCI_MEMPROTECT_FAILING_ERRATA == 0
#error "No errata to patch"
#endif

#define ARM64_MOV_W20_ZERO      0x52800014 // mov w20, #0
#define ARM64_MOV_W21_ZERO      0x52800015 // mov w21, #0
#define ARM64_MOV_X2_ZERO       0xD2800002 // mov x2, #0
#define ARM64_MOV_X8_ZERO       0xD2800008 // mov x8, #0
#define ARM64_MRS_X8_ACTLR_EL1  0xD5381028 // mrs x8, actlr_el1

STATIC CONST UINT8 mTransferShellCode[] = {
#if PLATFORM_HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA == 1
    ACTLR_EL1_UNIMPLEMENTED_PATCH,
#endif
#if PLATFORM_HAS_AMCNTENSET0_EL0_UNIMPLEMENTED_ERRATA == 1
    AMCNTENSET0_EL0_UNIMPLEMENTED_PATCH,
#endif
#if PLATFORM_HAS_GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_ERRATA == 1
    GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_PATCH,
    GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_X8_VARIANT_PATCH,
#endif
#if PLATFORM_HAS_PSCI_MEMPROTECT_FAILING_ERRATA == 1
    PSCI_MEMPROTECT_FAILING_PATCH,
#endif
};

typedef struct {
  UINT32 Offset;
  UINT32 NextInstruction;
} TRANSFER_CANDIDATE;

STATIC CONST TRANSFER_CANDIDATE mCandidates[] =
{
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_NDA0,      ARM64_MOV_W20_ZERO },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_NDA0,      ARM64_MOV_W21_ZERO },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_RUBIDIUM,  ARM64_MOV_W21_ZERO },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_KRYPTON,   ARM64_MOV_W21_ZERO },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_BROMINE,   ARM64_MOV_W20_ZERO },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_SELENIUM,  ARM64_MOV_X2_ZERO  },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET_GERMANIUM, ARM64_MOV_X2_ZERO  },
    { NT_OS_LOADER_ARM64_TRANSFER_TO_KERNEL_FUNCTION_OFFSET,           ARM64_MOV_X2_ZERO  },
};

/**
  Pre-arm probe: confirm an address lives in memory that survives
  ExitBootServices (EfiRuntimeServicesCode/Data).

  This runs inside the ExitBootServices wrapper, while boot services are still
  up and the memory map is available. It does not - and cannot from here - prove
  that winload keeps the page mapped at its transfer point; it catches the
  distinct, guaranteed-fatal case where the "resident" resume code is not
  actually resident (e.g. the driver was not built as a runtime driver, or the
  library landed in a boot-services image), in which case the bridge's first
  access would fault after boot services are gone.

  @param[in] Addr  Address to classify.

  @retval TRUE   Addr is inside a runtime-services memory region.
  @retval FALSE  It is not, or the memory map could not be read.
**/
STATIC BOOLEAN
AddressIsResident(EFI_PHYSICAL_ADDRESS Addr)
{
  EFI_STATUS            Status;
  UINTN                 MapSize = 0;
  UINTN                 MapKey;
  UINTN                 DescSize = 0;
  UINT32                DescVer;
  EFI_MEMORY_DESCRIPTOR *Map = NULL;
  BOOLEAN               Resident = FALSE;

  Status = gBS->GetMemoryMap(&MapSize, NULL, &MapKey, &DescSize, &DescVer);
  if (Status != EFI_BUFFER_TOO_SMALL || DescSize < sizeof(EFI_MEMORY_DESCRIPTOR)) {
    return FALSE;
  }

  // Allow for the map growing due to this allocation.
  MapSize += 4 * DescSize;
  Map      = AllocatePool(MapSize);
  if (Map == NULL) {
    return FALSE;
  }

  Status = gBS->GetMemoryMap(&MapSize, Map, &MapKey, &DescSize, &DescVer);
  if (!EFI_ERROR(Status)) {
    for (UINT8 *P = (UINT8 *)Map; P < (UINT8 *)Map + MapSize; P += DescSize) {
      EFI_MEMORY_DESCRIPTOR *D     = (EFI_MEMORY_DESCRIPTOR *)P;
      EFI_PHYSICAL_ADDRESS   Start = D->PhysicalStart;
      EFI_PHYSICAL_ADDRESS   LimitEnd =
          Start + (EFI_PHYSICAL_ADDRESS)D->NumberOfPages * EFI_PAGE_SIZE;

      if (Addr >= Start && Addr < LimitEnd) {
        Resident = (D->Type == EfiRuntimeServicesCode ||
                    D->Type == EfiRuntimeServicesData);
        break;
      }
    }
  }

  FreePool(Map);
  return Resident;
}

/**
  Resolve the resident QHEE hand-back bridge inputs for this boot.

  The bridge is only built when UEFI owns EL2 (otherwise QHEE is live and no
  hand-back is needed), the resident resume info has been published by
  QcQheeRestoreDxe, and winload's hypervisor-launch decision byte was located.
  Any of these missing means the errata-only transfer patch is applied, exactly
  as before this feature existed.

  @param[in]  Image  Validated winload image.
  @param[out] Info   Resident resume info (hook / context addresses).
  @param[out] Flag   Resolved decision-byte address.

  @retval TRUE   All inputs are available; build the bridge.
  @retval FALSE  Fall back to the errata-only transfer patch.
**/
STATIC BOOLEAN
QheeBridgeInputs(CONST WINLOAD_IMAGE *Image, QC_QHEE_RESUME_INFO **Info,
                 EFI_PHYSICAL_ADDRESS *Flag)
{
  QC_QHEE_RESUME_INFO *Resume = NULL;

  // Opt-in: the hand-back bridge calls resident firmware from winload's
  // transfer point. Off by default until validated on device.
  if (!FixedPcdGetBool(PcdEnableQheeHandBack)) {
    return FALSE;
  }

  if (ArmReadCurrentEL() != AARCH64_EL2) {
    return FALSE;
  }

  if (EFI_ERROR(EfiGetSystemConfigurationTable(&gQcQheeResumeInfoGuid,
                                               (VOID **)&Resume)) ||
      Resume == NULL || Resume->TransferHook == 0 || Resume->Ctx == 0) {
    DEBUG((DEBUG_WARN,
           "KernelErrataPatcher: QHEE resume info unavailable; errata-only patch\n"));
    return FALSE;
  }

  // Pre-arm probe: the hook and context must be in runtime memory, or the
  // bridge would fault after boot services are gone. Also require the hook to
  // begin with a non-zero (plausible) instruction word while it is still
  // mapped here.
  if (!AddressIsResident(Resume->TransferHook) ||
      !AddressIsResident(Resume->Ctx)) {
    DEBUG((DEBUG_ERROR,
           "KernelErrataPatcher: resume hook/ctx not in runtime memory "
           "(hook %p ctx %p); refusing to arm\n",
           (VOID *)(UINTN)Resume->TransferHook, (VOID *)(UINTN)Resume->Ctx));
    return FALSE;
  }

  if (*(volatile UINT32 *)(UINTN)Resume->TransferHook == 0) {
    DEBUG((DEBUG_ERROR,
           "KernelErrataPatcher: resume hook at %p reads as zero; refusing to arm\n",
           (VOID *)(UINTN)Resume->TransferHook));
    return FALSE;
  }

  if (EFI_ERROR(OslFindHypervisorLaunchFlag(Image, Flag))) {
    DEBUG((DEBUG_WARN,
           "KernelErrataPatcher: decision byte unresolved; errata-only patch\n"));
    return FALSE;
  }

  *Info = Resume;
  return TRUE;
}

/**
  Find a transfer call in the validated executable section and redirect it
  through the shellcode placed before the original transfer routine.

  When the QHEE hand-back inputs are available, the injected block is the errata
  shellcode followed by the hand-back bridge: the errata shellcode's own
  relative exit lands on the bridge (it is immediately after the errata block),
  and the bridge either returns to winload's transfer routine (hypervisor
  launching) or hands EL2 back to QHEE. Otherwise only the errata shellcode is
  injected, matching the original behaviour.

  A call already redirected to the same payload is left unchanged.

  @param[in] Image  Validated winload image and executable-section bounds.

  @retval EFI_SUCCESS    The call was patched or was already patched.
  @retval EFI_NOT_FOUND  No supported transfer call was found.
  @return                An error from writing or reprotecting the patch.
**/
STATIC EFI_STATUS
PatchTransfer(CONST WINLOAD_IMAGE *Image)
{
  EFI_PHYSICAL_ADDRESS CodeEnd = Image->CodeBase + Image->CodeSize;
  QC_QHEE_RESUME_INFO *Info    = NULL;
  EFI_PHYSICAL_ADDRESS Flag    = 0;
  BOOLEAN              Bridged  = QheeBridgeInputs(Image, &Info, &Flag);
  UINTN                BridgeSize = Bridged ? QHEE_BRIDGE_WORDS * sizeof(UINT32) : 0;
  UINTN                TotalSize  = sizeof(mTransferShellCode) + BridgeSize;

  for (UINTN Index = 0; Index < ARRAY_SIZE(mCandidates); Index++) {
    UINTN                Offset = 0xC00 + mCandidates[Index].Offset;
    EFI_PHYSICAL_ADDRESS Target;
    EFI_PHYSICAL_ADDRESS Payload;      // errata base; bl is redirected here
    EFI_PHYSICAL_ADDRESS BridgeBase;   // = Target - BridgeSize
    EFI_PHYSICAL_ADDRESS End;

    if (Offset >= Image->Size) {
      continue;
    }

    Target = Image->Base + Offset;

    if (Target < Image->CodeBase || Target >= CodeEnd ||
        (Target & 3) != 0 || (TotalSize & 3) != 0 ||
        Target - Image->Base < Image->HeaderSize + TotalSize) {
      continue;
    }

    Payload    = Target - TotalSize;
    BridgeBase = Target - BridgeSize;
    End        = CodeEnd - Target > SCAN_MAX ? Target + SCAN_MAX : CodeEnd;

    for (EFI_PHYSICAL_ADDRESS Current = Target;
         Current <= End && End - Current >= 2 * sizeof(UINT32);
         Current += sizeof(UINT32)) {
      UINT32 Instruction;
      UINT32 Next;
      UINT32 OriginalBranch =
          ARM64_BRANCH_LOCATION_INSTRUCTION(Current, Target);
      UINT32 NewBranch      = ARM64_BRANCH_LOCATION_INSTRUCTION(Current, Payload);

      CopyMem(&Instruction, (VOID *)(UINTN)Current, sizeof(Instruction));
      CopyMem(&Next, (VOID *)(UINTN)(Current + sizeof(UINT32)), sizeof(Next));

      if (Next != mCandidates[Index].NextInstruction) {
        continue;
      }

      // Already redirected to our errata block on an ExitBootServices retry.
      if (Instruction == NewBranch &&
          CompareMem((VOID *)(UINTN)Payload, mTransferShellCode,
                     sizeof(mTransferShellCode)) == 0) {
        return EFI_SUCCESS;
      }

      if (Instruction == OriginalBranch) {
        EFI_STATUS Status = PatchWinloadMemory(Payload, mTransferShellCode,
                                               sizeof(mTransferShellCode));

        if (EFI_ERROR(Status)) {
          return Status;
        }

        if (Bridged) {
          UINT32 Bridge[QHEE_BRIDGE_WORDS];

          if (OslBuildQheeBridge(Bridge, ARRAY_SIZE(Bridge), Info->Ctx,
                                 Info->TransferHook, (UINT64)Target,
                                 (UINT64)Flag, (UINT64)BridgeBase) == 0) {
            DEBUG((DEBUG_ERROR, "KernelErrataPatcher: bridge build failed\n"));
          } else {
            Status = PatchWinloadMemory(BridgeBase, Bridge, BridgeSize);
            if (EFI_ERROR(Status)) {
              return Status;
            }

            DEBUG((DEBUG_WARN,
                   "KernelErrataPatcher: QHEE hand-back bridge armed at %p "
                   "(target %p, decision byte %p)\n",
                   (VOID *)(UINTN)BridgeBase, (VOID *)(UINTN)Target,
                   (VOID *)(UINTN)Flag));
          }
        }

        return PatchWinloadMemory(Current, &NewBranch, sizeof(NewBranch));
      }
    }
  }

  return EFI_NOT_FOUND;
}

#if PLATFORM_HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA == 1
/**
  Replace the first ACTLR_EL1 read found after the caller in winload's
  executable section. A previously patched instruction is not patched again
  when ExitBootServices is retried.

  @param[in] Image   Validated winload image and executable-section bounds.
  @param[in] Caller  ExitBootServices return address where the scan begins.

  @retval EFI_SUCCESS  The instruction was patched, was already patched, or
                       no matching instruction was found.
  @return              An error from writing or reprotecting the instruction.
**/
STATIC EFI_STATUS
PatchWinloadActlr(CONST WINLOAD_IMAGE *Image, EFI_PHYSICAL_ADDRESS Caller)
{
  STATIC CONST UINT32 Replacement = ARM64_MOV_X8_ZERO;
  STATIC EFI_PHYSICAL_ADDRESS PatchedBase;
  STATIC EFI_PHYSICAL_ADDRESS PatchedCaller;
  STATIC EFI_PHYSICAL_ADDRESS PatchedInstruction;

  UINTN Remaining = Image->CodeSize - (UINTN)(Caller - Image->CodeBase);
  UINTN ScanSize  = Remaining < SCAN_MAX ? Remaining : SCAN_MAX;

  // ExitBootServices may be retried after the first instruction was patched.
  if (PatchedBase == Image->Base && PatchedCaller == Caller &&
      PatchedInstruction >= Caller &&
      PatchedInstruction - Caller <= ScanSize &&
      ScanSize - (PatchedInstruction - Caller) >= sizeof(UINT32)) {
    UINT32 Instruction;

    CopyMem(&Instruction, (VOID *)(UINTN)PatchedInstruction, sizeof(Instruction));
    if (Instruction == Replacement) {
      return EFI_SUCCESS;
    }
  }

  for (UINTN Offset = 0; Offset + sizeof(UINT32) <= ScanSize;
       Offset += sizeof(UINT32)) {
    UINT32 Instruction;

    CopyMem(&Instruction, (VOID *)(UINTN)(Caller + Offset), sizeof(Instruction));
    if (Instruction != ARM64_MRS_X8_ACTLR_EL1) {
      continue;
    }

    EFI_STATUS Status =
        PatchWinloadMemory(Caller + Offset, &Replacement, sizeof(Replacement));

    // A protection-restore failure can be reported after the write succeeded.
    CopyMem(&Instruction, (VOID *)(UINTN)(Caller + Offset), sizeof(Instruction));
    if (Instruction == Replacement) {
      PatchedBase        = Image->Base;
      PatchedCaller      = Caller;
      PatchedInstruction = Caller + Offset;
    }

    return Status;
  }

  return EFI_SUCCESS;
}
#endif

/**
  Identify the ExitBootServices caller and apply the applicable winload and
  transfer-to-kernel patches.

  The winload ACTLR patch and the transfer patch are attempted independently.
  If both fail, the ACTLR patch error takes precedence.

  @param[in] Caller  Return address of the ExitBootServices call.

  @retval EFI_SUCCESS  The transfer patch is present and the ACTLR scan, if
                       enabled, completed without an error.
  @return              An image-discovery or patching error.
**/
EFI_STATUS
OslInterceptMain(IN EFI_PHYSICAL_ADDRESS Caller)
{
  WINLOAD_IMAGE Image;
  EFI_STATUS ActlrStatus = EFI_SUCCESS;
  EFI_STATUS Status      = LocateWinloadImage(Caller, &Image);

  DEBUG((DEBUG_ERROR, "KernelErrataPatcher: OslInterceptMain hook called\n"));

  if (EFI_ERROR(Status)) {
    DEBUG(((Status == EFI_NOT_FOUND ? DEBUG_INFO : DEBUG_ERROR),
           "KernelErrataPatcher: caller %p is not a validated winload: %r\n",
           (VOID *)(UINTN)Caller, Status));
    return Status;
  }

  DEBUG((DEBUG_ERROR, "KernelErrataPatcher: OslInterceptMain hook validated winload\n"));

#if PLATFORM_HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA == 1
  ActlrStatus = PatchWinloadActlr(&Image, Caller);
  if (EFI_ERROR(ActlrStatus)) {
    DEBUG((DEBUG_ERROR, "KernelErrataPatcher: ACTLR patch failed: %r\n",
           ActlrStatus));
  }
#endif

  Status = PatchTransfer(&Image);
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "KernelErrataPatcher: transfer patch failed: %r\n", Status));
  }

  return EFI_ERROR(ActlrStatus) ? ActlrStatus : Status;
}
