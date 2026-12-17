/** @file
  This BootGraphicsProviderLib is intended to abstract the source of the
  BMP files from the caller

  This instance uses defined PCDs and RAW FFS files

  Copyright (C) Microsoft Corporation. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>

#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/TimerLib.h>

#include <Pi/PiFirmwareFile.h>

#include <Library/BootGraphicsProviderLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesLib.h>
#include <Library/PcdLib.h>

#include <Library/BgraRgbaConvert.h>
#include <Library/BmpSupportLib.h>
#include <Library/lodepng.h>

#define PIL_SMC_IS_SUPPORTED      0x02000207U
#define PIL_PARAM_ID_ONE_VALUE    0x1U
#define TZ_PIL_AUTH_ACPI  22

#define S2_CACHE_LINE_SIZE 64

VOID
QcCleanInvalidateRangeEL2 (
  IN VOID   *Start,
  IN UINTN  Size
  )
{
  UINTN  Addr = (UINTN)Start;
  UINTN  End  = Addr + Size;

  for ( ; Addr < End; Addr += S2_CACHE_LINE_SIZE) {
    __asm__ volatile ("dc civac, %0" :: "r" (Addr) : "memory");
  }

  __asm__ volatile ("dsb sy" ::: "memory");
}

// SMC interface return codes from tz_syscall_pub.h that the transport handles itself.
#ifndef SMC_INTERRUPTED
#define SMC_INTERRUPTED  1
#endif
#ifndef SMC_ERR_BUSY
#define SMC_ERR_BUSY     (-12)
#endif

#define QC_SMC_BUSY_MAX_RETRIES  20
#define QC_SMC_BUSY_DELAY_US     30000

#define SCM_MAX_NUM_PARAMETERS 10
#define SCM_MAX_NUM_RESULTS 4

STATIC
VOID
QcSmcRaw (
  IN OUT UINT64  Regs[8]
  )
{
  register UINT64  X0 __asm__ ("x0") = Regs[0];
  register UINT64  X1 __asm__ ("x1") = Regs[1];
  register UINT64  X2 __asm__ ("x2") = Regs[2];
  register UINT64  X3 __asm__ ("x3") = Regs[3];
  register UINT64  X4 __asm__ ("x4") = Regs[4];
  register UINT64  X5 __asm__ ("x5") = Regs[5];
  register UINT64  X6 __asm__ ("x6") = Regs[6];
  register UINT64  X7 __asm__ ("x7") = Regs[7];

  __asm__ volatile (
    "smc #0"
    : "+r" (X0), "+r" (X1), "+r" (X2), "+r" (X3),
      "+r" (X4), "+r" (X5), "+r" (X6), "+r" (X7)
    :
    : "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "memory"
    );

  Regs[0] = X0;
  Regs[1] = X1;
  Regs[2] = X2;
  Regs[3] = X3;
  Regs[4] = X4;
  Regs[5] = X5;
  Regs[6] = X6;
  Regs[7] = X7;
}

STATIC
EFI_STATUS
QcScmSipSysCallEL2Common (
  IN  UINT32   SmcId,
  IN  UINT32   ParamId,
  IN  UINT64   Parameters[SCM_MAX_NUM_PARAMETERS],
  OUT UINT64   Results[SCM_MAX_NUM_RESULTS]
  )
{
  UINT64  Call[8];
  UINT64  Regs[8];
  UINTN   ParamCount;
  UINTN   Index;
  UINTN   Busy;

  ParamCount = ParamId & 0xF;
  if (ParamCount > SCM_MAX_NUM_PARAMETERS) {
    return EFI_INVALID_PARAMETER;
  }

  // Fast call (bit 31) and SMC64 (bit 30) convention bits, as QHEE sets them.
  ZeroMem (Call, sizeof (Call));
  Call[0] = (UINT64)(SmcId | BIT30);
  Call[1] = ParamId & 0x7FFFFFFF;

  if (ParamCount <= 4) {
    for (Index = 0; Index < ParamCount; Index++) {
      Call[2 + Index] = Parameters[Index];
    }
  } else {
    Call[2] = Parameters[0];
    Call[3] = Parameters[1];
    Call[4] = Parameters[2];
    QcCleanInvalidateRangeEL2 (Parameters, sizeof (UINT64) * SCM_MAX_NUM_PARAMETERS);
    Call[5] = (UINT64)(UINTN)&Parameters[3];
  }

  for (Busy = 0; ; Busy++) {
    CopyMem (Regs, Call, sizeof (Regs));
    QcSmcRaw (Regs);

    while (Regs[0] == (UINT64)SMC_INTERRUPTED) {
      Regs[0] = (UINT64)SMC_INTERRUPTED;
      CopyMem (&Regs[1], &Call[1], 5 * sizeof (UINT64));
      Regs[7] = 0;
      QcSmcRaw (Regs);
    }

    if (((INT32)(UINT32)Regs[0] != SMC_ERR_BUSY) || (Busy >= QC_SMC_BUSY_MAX_RETRIES)) {
      break;
    }

    MicroSecondDelay (QC_SMC_BUSY_DELAY_US);
  }

  Results[0] = Regs[1];
  Results[1] = Regs[2];
  Results[2] = Regs[3];
  Results[3] = 0; // TZ returns results in x1-x3 only

  if (Regs[0] != 0) {
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

BOOLEAN
IsRunningUnderSnowhee()
{
  UINT64  Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64  Results[SCM_MAX_NUM_RESULTS];

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Parameters[0] = TZ_PIL_AUTH_ACPI;
  Parameters[1] = 0;
  Parameters[2] = 0;

  // A plain standard SMC, which the resident hypervisor traps.
  return !EFI_ERROR (QcScmSipSysCallEL2Common (PIL_SMC_IS_SUPPORTED, PIL_PARAM_ID_ONE_VALUE, Parameters, Results));
}

/**
  Get the requested boot graphic

**/
EFI_STATUS
EFIAPI
GetBootGraphic(
    BOOT_GRAPHIC Graphic, OUT UINTN *ImageSize, OUT UINT8 **ImageData)
{
  EFI_GUID      *g = NULL;
  unsigned char *DecodedData;
  unsigned int   Width;
  unsigned int   Height;
  UINT32         DecoderError;
  BOOLEAN        IsPng  = FALSE;
  EFI_STATUS     Status = EFI_SUCCESS;

  switch (Graphic) {
  case BG_SYSTEM_LOGO:
    if (IsRunningUnderSnowhee()) {
      g = PcdGetPtr(PcdLogo2File);
    } else {
      g = PcdGetPtr(PcdLogoFile);
    }
    IsPng = TRUE;
    break;
  case BG_CRITICAL_OVER_TEMP:
    g = PcdGetPtr(PcdThermalFile);
    break;
  case BG_CRITICAL_LOW_BATTERY:
    g = PcdGetPtr(PcdLowBatteryFile);
    break;
  default:
    DEBUG((DEBUG_ERROR, "Unsupported Boot Graphic Type 0x%X\n", Graphic));
    return EFI_UNSUPPORTED;
  }

  //
  // Get the specified image from FV.
  //
  Status =
      GetSectionFromAnyFv(g, EFI_SECTION_RAW, 0, (VOID **)ImageData, ImageSize);

  if (!EFI_ERROR(Status) && IsPng) {
    // Decode PNG
    DecoderError = lodepng_decode32(
        &DecodedData, &Width, &Height, (unsigned char *)*ImageData,
        (size_t)*ImageSize);

    if (!DecoderError) {
      ConvertBetweenBGRAandRGBA(DecodedData, Width, Height);

      //
      // Convert GOP Blt buffer to BMP image.  Pass in ImageBuffer set to NULL
      // so the BMP image is allocated by TranslateGopBltToBmp().
      //
      *ImageData = NULL;
      *ImageSize = 0;

      Status = TranslateGopBltToBmp(
          (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)DecodedData, (UINT32)Height,
          (UINT32)Width, (VOID **)ImageData, (UINT32 *)ImageSize);
    }
    else {
      return EFI_UNSUPPORTED;
    }
  }

  return Status;
}

UINT32
EFIAPI
GetBackgroundColor() { return PcdGet32(PcdPostBackgroundColor); }
