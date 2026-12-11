/** @file
  Register constants used by the QHEE restore undo pass.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_QHEE_RESTORE_INTERNAL_H_
#define QC_QHEE_RESTORE_INTERNAL_H_

// ARM SMMUv2 global TLB maintenance, in GR0.
#define QC_QHEE_SMMU_TLBIALLNSNH_OFFSET    0x68
#define QC_QHEE_SMMU_STLBGSYNC_OFFSET      0x70
#define QC_QHEE_SMMU_STLBGSTATUS_OFFSET    0x74
#define QC_QHEE_SMMU_STLBGSTATUS_GSACTIVE  BIT0
#define QC_QHEE_SMMU_TLB_SYNC_POLL_COUNT   1000

// gpucc_gpu_smmu_clk branch (CBCR) and its power domain GPUSMMUPowerDomain, from
// the static clock descriptors SMMU_enable_clock (1) passes to Clock_EnableClock.
// CBCR bit 0 enables the branch, bit 1 is hardware control and bit 31 is the
// clock-off status. Power-domain bit 0 set means off, and bit 31 means on.
#define QC_QHEE_GPU_SMMU_CBCR_ADDR         0x02C92000
#define QC_QHEE_GPU_SMMU_CBCR_ENABLE       0x00000001U
#define QC_QHEE_GPU_SMMU_CBCR_HW_CTL       0x00000002U
#define QC_QHEE_GPU_SMMU_CBCR_CLK_OFF      0x80000000U
#define QC_QHEE_GPU_SMMU_PD_CTRL_ADDR      0x02C92004
#define QC_QHEE_GPU_SMMU_PD_OFF            0x00000001U
#define QC_QHEE_GPU_SMMU_PD_ON_STATUS      0x80000000U
#define QC_QHEE_GPU_SMMU_POLL_COUNT        10000
#define QC_QHEE_GPU_SMMU_CLK_POLL_COUNT    100

#endif
