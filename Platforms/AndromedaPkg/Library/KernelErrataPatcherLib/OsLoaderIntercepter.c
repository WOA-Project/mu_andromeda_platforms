/** @file
  Patch the Windows OS loader's transfer-to-kernel path.

  Copyright (c) 2021 Samuel Tulach
  Copyright (c) 2022-2023 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include "KernelErrataPatcherLib.h"
#include "ShellCode.h"

#include <Library/ArmLib.h>
#include <Library/QcQheeHandBackLib.h>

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
  EFI_PHYSICAL_ADDRESS  CodeEnd = Image->CodeBase + Image->CodeSize;
  QC_QHEE_HANDBACK_PLAN Plan;
  UINTN                 BridgeSize;
  UINTN                 TotalSize;

  QcQheeHandBackPlan(Image->Base, Image->Size, Image->HeaderSize,
                     Image->CodeBase, Image->CodeSize, &Plan);
  BridgeSize = Plan.Active ? Plan.BridgeWords * sizeof(UINT32) : 0;
  TotalSize  = sizeof(mTransferShellCode) + BridgeSize;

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

        if (Plan.Active) {
          UINT32 Bridge[QC_QHEE_HANDBACK_MAX_BRIDGE_WORDS];

          if (QcQheeHandBackBuildBridge(&Plan, Target, BridgeBase, Bridge,
                                        ARRAY_SIZE(Bridge)) == 0) {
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
                   (VOID *)(UINTN)Plan.Flag));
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
