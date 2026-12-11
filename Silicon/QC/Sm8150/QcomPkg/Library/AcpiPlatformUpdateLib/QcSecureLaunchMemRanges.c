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
// image: map_DIAG_Regions_to_HLOS_S2, ACTZSecChannels (ACSubsysChannelCreation),
// ACIPADatabuffer (ACMapIPADataBuffersForModem) and aop_accesscontrol_init.
//
// Entries after the AOP range come from the Windows INFs and the in-repo memory
// map. Their masks are 0, so they write no RD records.
//
// Not included, because their sources are runtime values: hyp_unmap_apps_region_notif
// (base and size from its caller), hyp_notify_rtic_dtb_location (RTIC, skipped by
// request), hyp_share_el2_report_mem_hlos (caller arguments) and
// kp_protect_hlos_region (base from the hyp global "addr", size from the asset
// table entry at +0x20).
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
    QC_SL_HYP_AC_TZ_SEC_CHANNEL0_BASE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL0_SIZE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL0_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL0_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL0_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_TZ_SEC_CHANNEL1_BASE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL1_SIZE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL1_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL1_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL1_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_TZ_SEC_CHANNEL2_BASE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL2_SIZE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL2_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL2_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL2_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_TZ_SEC_CHANNEL3_BASE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL3_SIZE,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL3_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL3_MASK,
    QC_SL_HYP_AC_TZ_SEC_CHANNEL3_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_IPA_DATA_BUFFER0_BASE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER0_SIZE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER0_VM_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER0_READ_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER0_WRITE_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_IPA_DATA_BUFFER1_BASE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER1_SIZE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER1_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER1_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER1_MASK,
    TRUE
  },
  {
    QC_SL_HYP_AC_IPA_DATA_BUFFER2_BASE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER2_SIZE,
    QC_SL_HYP_AC_IPA_DATA_BUFFER2_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER2_MASK,
    QC_SL_HYP_AC_IPA_DATA_BUFFER2_MASK,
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
