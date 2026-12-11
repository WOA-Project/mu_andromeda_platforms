/** @file
  GPU SMMU PRR setup. Enables the gpucc SMMU clock, programs the PRR base and
  sets ACTLR on each SMMU context bank.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/QcQheeRestoreLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchDalValues.h"
#include "QcSecureLaunchInternal.h"

// Mirrors SMMU_Program_GPU_PRR, the only step of hyp_image_soc_config: under
// SMMU_enable_clock / SMMU_disable_clock (gpucc_gpu_smmu_clk), it writes the PRR
// base register pair, reads the context bank count with SMMUHAL_GetSecureIDR1
// and sets ACTLR bit 5 on each bank (SMMUHAL_GetACTLR / SMMUHAL_SetACTLR). hyp
// fails the launch with 0xE when the clock does not come up; UEFI logs it and
// skips the PRR.
//
// The PRR and ACTLR writes are journaled with QC_QHEE_JF_GPU_SMMU_CLOCK, so a
// QHEE hand-back restores them with the clock on. QHEE writes the same values
// itself when it launches (in its own, swapped, PRR order).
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

  if (!QcQheeGpuSmmuClockEnable ()) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: GPU SMMU clock enable timed out, PRR skipped\n"));
    return;
  }

  // SC8180X order: hyp_gpu_prr_base_addr_phys_lo at the config register, then
  // _hi at +4. These are the GPU SMMU's GFX_PRR_CFG_LADDR (0x6008) and _UADDR
  // (0x600C), as Linux's arm-smmu-qcom names them. The SM8150 QHEE swaps the
  // two (_lo at +4, _hi at +0), which puts the PRR page at
  // 0x85F40000_00000000. Deviation from stock (stock: _lo at +4, then _hi at +0).
  QcQheeJournalMmioWrite32 (
    (UINTN)QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR,
    (UINT32)QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_LO,
    QC_QHEE_JF_GPU_SMMU_CLOCK
    );
  QcQheeJournalMmioWrite32 (
    (UINTN)QC_SL_DAL_HYP_GPU_PRR_CONFIG_REG_ADDR + 4,
    (UINT32)QC_SL_DAL_HYP_GPU_PRR_BASE_ADDR_PHYS_HI,
    QC_QHEE_JF_GPU_SMMU_CLOCK
    );

  Idr1           = MmioRead32 (QC_SL_SMMU_BASE_ADDR + QC_SL_SMMU_IDR1_OFFSET);
  NumCb          = Idr1 & QC_SL_SMMU_IDR1_NUMCB_MASK;
  PageSize       = ((Idr1 & QC_SL_SMMU_IDR1_PAGED) != 0) ? SIZE_64KB : SIZE_4KB;
  CbRegionOffset = PageSize * ((UINTN)2 << ((Idr1 >> QC_SL_SMMU_IDR1_NUMPAGE_SHIFT) & QC_SL_SMMU_IDR1_NUMPAGE_MASK));

  for (Index = 0; Index < NumCb; Index++) {
    ActlrAddr = QC_SL_SMMU_BASE_ADDR + ((UINTN)Index << QC_SL_SMMU_CB_INDEX_SHIFT) +
                CbRegionOffset + QC_SL_SMMU_CB_ACTLR_OFFSET;
    QcQheeJournalMmioWrite32 (ActlrAddr, MmioRead32 (ActlrAddr) | QC_SL_SMMU_CB_ACTLR_BIT, QC_QHEE_JF_GPU_SMMU_CLOCK);
  }

  QcQheeGpuSmmuClockDisable ();

  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: GPU PRR programmed, %d SMMU context banks\n", NumCb));
}
