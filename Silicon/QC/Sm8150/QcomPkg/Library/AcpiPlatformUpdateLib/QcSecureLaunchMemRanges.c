/** @file
  Runtime memory-list ranges reported to the Secure Launch RD blob and the
  reserve step.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>

#include "QcSecureLaunchDalValues.h"
#include "QcSecureLaunchInternal.h"

// Constant ranges passed to hyp's ACMapMemoryRangeExt, with VM and rw masks from
// the caller's A-lists (see QcSecureLaunchDalValues.h). They are static in hyp's
// image: the DIAG site (0x857121a0), the ACSubsys tables (0x857355b8, 0x85739f74)
// and the AOP static range (0x8573ac08).
//
// Entries after the AOP range come from the Windows INFs and the in-repo memory
// map. Their masks are 0, so they write no RD records.
//
// Not included, because their sources are runtime values: 0x85716418 (base/size
// from caller registers), 0x8573b3c0, 0x8573b5fc, 0x8573b83c (RTIC, skipped by
// request), 0x8573bb0c (caller args x0/x1) and 0x8573d2a8 (kp_protect_hlos_region:
// base from hyp global 0x85783028, size from the asset table entry at +0x20).
STATIC QC_SL_MEM_RANGE  mMemRanges[] = {
  {
    QC_SL_HYP_DIAG_REGION_BASE,
    QC_SL_HYP_DIAG_REGION_SIZE,
    QC_SL_HYP_DIAG_VM_MASK,
    QC_SL_HYP_DIAG_READ_MASK,
    QC_SL_HYP_DIAG_WRITE_MASK,
    TRUE
  },
  {
    QC_SL_HYP_ACSUBSYS_S0_BASE,
    QC_SL_HYP_ACSUBSYS_S0_SIZE,
    QC_SL_HYP_ACSUBSYS_S0_MASK,
    QC_SL_HYP_ACSUBSYS_S0_MASK,
    QC_SL_HYP_ACSUBSYS_S0_MASK,
    TRUE
  },
  {
    QC_SL_HYP_ACSUBSYS_S1_BASE,
    QC_SL_HYP_ACSUBSYS_S1_SIZE,
    QC_SL_HYP_ACSUBSYS_S1_MASK,
    QC_SL_HYP_ACSUBSYS_S1_MASK,
    QC_SL_HYP_ACSUBSYS_S1_MASK,
    TRUE
  },
  {
    QC_SL_HYP_ACSUBSYS_S2_BASE,
    QC_SL_HYP_ACSUBSYS_S2_SIZE,
    QC_SL_HYP_ACSUBSYS_S2_MASK,
    QC_SL_HYP_ACSUBSYS_S2_MASK,
    QC_SL_HYP_ACSUBSYS_S2_MASK,
    TRUE
  },
  {
    QC_SL_HYP_ACSUBSYS_S3_BASE,
    QC_SL_HYP_ACSUBSYS_S3_SIZE,
    QC_SL_HYP_ACSUBSYS_S3_MASK,
    QC_SL_HYP_ACSUBSYS_S3_MASK,
    QC_SL_HYP_ACSUBSYS_S3_MASK,
    TRUE
  },
  {
    QC_SL_HYP_IPA_R0_BASE,
    QC_SL_HYP_IPA_R0_SIZE,
    QC_SL_HYP_IPA_R0_VM_MASK,
    QC_SL_HYP_IPA_R0_READ_MASK,
    QC_SL_HYP_IPA_R0_WRITE_MASK,
    TRUE
  },
  {
    QC_SL_HYP_IPA_R1_BASE,
    QC_SL_HYP_IPA_R1_SIZE,
    QC_SL_HYP_IPA_R1_MASK,
    QC_SL_HYP_IPA_R1_MASK,
    QC_SL_HYP_IPA_R1_MASK,
    TRUE
  },
  {
    QC_SL_HYP_IPA_R2_BASE,
    QC_SL_HYP_IPA_R2_SIZE,
    QC_SL_HYP_IPA_R2_MASK,
    QC_SL_HYP_IPA_R2_MASK,
    QC_SL_HYP_IPA_R2_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AOP_BASE,
    QC_SL_HYP_AOP_SIZE,
    QC_SL_HYP_AOP_VM_MASK,
    QC_SL_HYP_AOP_READ_MASK,
    QC_SL_HYP_AOP_WRITE_MASK,
    TRUE
  },
  {
    QC_SL_PIL_VIDEO_BASE,
    QC_SL_PIL_VIDEO_SIZE,
    QC_SL_PIL_VIDEO_VM_MASK,
    QC_SL_PIL_VIDEO_READ_MASK,
    QC_SL_PIL_VIDEO_WRITE_MASK,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_ADSP_BASE,
    QC_SL_PIL_INPUT_ADSP_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_CDSP_BASE,
    QC_SL_PIL_INPUT_CDSP_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_IPA_BASE,
    QC_SL_PIL_INPUT_IPA_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_SLPI_BASE,
    QC_SL_PIL_INPUT_SLPI_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_SPSS_BASE,
    QC_SL_PIL_INPUT_SPSS_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_WCNSS_BASE,
    QC_SL_PIL_INPUT_WCNSS_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_PIL_INPUT_MODEM_BASE,
    QC_SL_PIL_INPUT_MODEM_SIZE,
    0,
    0,
    0,
    TRUE
  },
  {
    QC_SL_SMEM_PART_BASE,
    QC_SL_SMEM_PART_SIZE,
    0,
    0,
    0,
    TRUE
  }
};

EFI_STATUS
QcSlGetRuntimeMemoryRanges (
  OUT QC_SL_MEM_RANGE  **Ranges,
  OUT UINTN            *Count
  )
{
  *Ranges = mMemRanges;
  *Count  = ARRAY_SIZE (mMemRanges);
  return EFI_SUCCESS;
}
