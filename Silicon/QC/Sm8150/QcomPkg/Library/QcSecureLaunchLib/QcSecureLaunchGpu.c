/** @file
  GPU SMMU PRR setup. Enables the gpucc SMMU clock, programs the PRR base and
  sets ACTLR on each SMMU context bank.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchDalValues.h"
#include "QcSecureLaunchInternal.h"

// Enables the gpucc SMMU clock branch and powers its domain on, in the order
// SMMU_enable_clock passes the static clock descriptors to Clock_EnableClock in
// hyp: the branch (CBCR) is enabled first, then the power domain is brought up.
// HAL_clk_WaitForClockOn returns immediately when the branch is under hardware
// control (CBCR bit 1). Returns FALSE on timeout.
STATIC
BOOLEAN
GpuSmmuClockEnable (
  VOID
  )
{
  UINT32  Count;

  MmioOr32 ((UINTN)QC_SL_DAL_GPU_SMMU_CBCR_ADDR, QC_SL_DAL_GPU_SMMU_CBCR_ENABLE);
  MmioAnd32 ((UINTN)QC_SL_DAL_GPU_SMMU_PD_CTRL_ADDR, ~QC_SL_DAL_GPU_SMMU_PD_OFF);

  for (Count = 0; Count < QC_SL_DAL_GPU_SMMU_POLL_COUNT; Count++) {
    if ((MmioRead32 ((UINTN)QC_SL_DAL_GPU_SMMU_PD_CTRL_ADDR) & QC_SL_DAL_GPU_SMMU_PD_ON_STATUS) != 0) {
      break;
    }

    gBS->Stall (1);
  }

  if (Count == QC_SL_DAL_GPU_SMMU_POLL_COUNT) {
    return FALSE;
  }

  // HAL_clk_WaitForClockOn returns at once when the branch is hardware-controlled.
  if ((MmioRead32 ((UINTN)QC_SL_DAL_GPU_SMMU_CBCR_ADDR) & QC_SL_DAL_GPU_SMMU_CBCR_HW_CTL) != 0) {
    return TRUE;
  }

  for (Count = 0; Count < QC_SL_DAL_GPU_SMMU_CLK_POLL_COUNT; Count++) {
    if ((MmioRead32 ((UINTN)QC_SL_DAL_GPU_SMMU_CBCR_ADDR) & QC_SL_DAL_GPU_SMMU_CBCR_CLK_OFF) == 0) {
      return TRUE;
    }

    gBS->Stall (1);
  }

  return FALSE;
}

STATIC
VOID
GpuSmmuClockDisable (
  VOID
  )
{
  MmioAnd32 ((UINTN)QC_SL_DAL_GPU_SMMU_CBCR_ADDR, ~QC_SL_DAL_GPU_SMMU_CBCR_ENABLE);
  MmioOr32 ((UINTN)QC_SL_DAL_GPU_SMMU_PD_CTRL_ADDR, QC_SL_DAL_GPU_SMMU_PD_OFF);
}

// Programs the GPU PRR base register pair, then sets ACTLR bit 5 on every SMMU
// context bank. Mirrors SMMU_Program_GPU_PRR in hyp.elf, which wraps the whole
// sequence in a gpucc_gpu_smmu_clk enable/disable.
VOID
QcSlProgramGpuPrr (
  VOID
  )
{
  UINT32  Idr1;
  UINT32  NumCb;
  UINTN   PageSize;
  UINTN   CbRegionOffset;
  UINT32  Index;
  UINTN   ActlrAddr;

  if (!GpuSmmuClockEnable ()) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: GPU SMMU clock enable timed out, PRR skipped\n"));
    return;
  }

  // hyp_gpu_prr_base_addr_phys_lo at +4 first, then _hi at the config register.
  MmioWrite32 ((UINTN)QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR + 4, (UINT32)QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_LO);
  MmioWrite32 ((UINTN)QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR, (UINT32)QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_HI);

  Idr1           = MmioRead32 (QC_SL_SMMU_BASE_ADDR + QC_SL_SMMU_IDR1_OFFSET);
  NumCb          = Idr1 & QC_SL_SMMU_IDR1_NUMCB_MASK;
  PageSize       = ((Idr1 & QC_SL_SMMU_IDR1_PAGED) != 0) ? SIZE_64KB : SIZE_4KB;
  CbRegionOffset = PageSize * ((UINTN)2 << ((Idr1 >> QC_SL_SMMU_IDR1_NUMPAGE_SHIFT) & QC_SL_SMMU_IDR1_NUMPAGE_MASK));

  for (Index = 0; Index < NumCb; Index++) {
    ActlrAddr = QC_SL_SMMU_BASE_ADDR + ((UINTN)Index << QC_SL_SMMU_CB_INDEX_SHIFT) +
                CbRegionOffset + QC_SL_SMMU_CB_ACTLR_OFFSET;
    MmioWrite32 (ActlrAddr, MmioRead32 (ActlrAddr) | QC_SL_SMMU_CB_ACTLR_BIT);
  }

  GpuSmmuClockDisable ();

  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: GPU PRR programmed, %d SMMU context banks\n", NumCb));
}
