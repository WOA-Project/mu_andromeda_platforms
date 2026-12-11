/** @file

  Platform side effects of QHEE's Secure Launch (hyp_image_manager, launch
  action), replayed on the ReadyToBoot event at EL2. QHEE does not run on this
  platform and TZ does not register the image-manager SMC, so winload starts
  the Microsoft hypervisor through hvloader directly. Only the steps that change
  hardware or TZ state outside QHEE are replayed. Each step of hyp_image_manager's
  launch path and where it is covered:

    hyp_manager_tzapp_send (HYP_IMG_LAUNCH)  not needed: image authentication only
    hyp_image_soc_config                     QcSlProgramGpuPrr (SMMU_Program_GPU_PRR)
    ImgParams + hyp_get_xsdt_table_info      not needed: consumed only by the image
                                             QHEE jumps to
    AddToAcpi_ACConfigNodes_CSRT             QcSlPatchCsrtRdBlob (AcpiPlatformUpdateLib)
    hyp_manager_add_region (hyp_mdp_db,      reserved in the UEFI memory map
      HYP image, g_hyp_pt_addr,              (AndromedaMemoryMapLib), with the
      hyp_uncached_ranges[0], hyp_mpss_efs)  SC8180X HypV devcfg ranges
                                             (QcSecureLaunchDalValues.h)
    hyp_get_available_regions,               not needed: they edit QHEE's own VM 3
      hyp_manager_unmap_skip_dma,            stage-2 tables
      VMCommitMappings (3)
    TZ_SMMU_TRANSFER_NS_FAULT_INT_ID         QcSlIssueLaunchTzCalls
    hyp_enable_shm_bridge                    QcSlEnableShmBridge
    hyp_cpu_boot_state check                 met: only the boot core runs at ReadyToBoot
    hyp_int_disable_all, hyp_execute_image   not needed: hvloader enters the hypervisor

  At construction, QcSlSecureMor replays the secure MOR block of QHEE's
  hyp_mm_cold_init (see QcSecureLaunchMor.c).

  QcSlPrepareDisplaySmmuForHandoff is not a QHEE step. It prepares the display
  streams that UEFI leaves running for the hypervisor's SMMU adoption.

  The RESERVE_MEM action (3) only records skip regions in QHEE's ImgParams and
  maps entries into QHEE's EL2 and VM 3 tables, so it has nothing to replay.

  Every change made here that QHEE would have seen or shadows goes into the
  QHEE restore journal (QcQheeRestoreLib), so EL2 can be handed back to QHEE:
  the GPU PRR / ACTLR and display SMMU writes, the TZ_SHM_BRIDGE_ENABLE flag
  (mirrored into QHEE), and TZ_SMMU_TRANSFER_NS_FAULT_INT_ID (irreversible if
  TZ ever accepts it).

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Uefi.h>
#include <Base.h>
#include <Guid/EventGroup.h>
#include <Library/ArmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/EFIScm.h>
#include <Library/QcScmSipLib.h>
#include <Library/QcQheeRestoreLib.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

STATIC EFI_EVENT  mReadyToBootEvent;

// hyp_enable_shm_bridge: issues TZ_SHM_BRIDGE_ENABLE only while QHEE's
// bSHMBridgeHypEnabled is 0, and sets it once TZ returns success. The journal
// writes the flag into the resident QHEE, so QHEE matches TZ if EL2 is handed
// back to it. In hyp_image_manager a failure here cancels the launch; UEFI
// cannot cancel the boot, so the failure is reported as an error.
STATIC
VOID
QcSlEnableShmBridge (
  VOID
  )
{
  EFI_STATUS  Status;
  UINT64      Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64      Results[SCM_MAX_NUM_RESULTS];

  if (QcQheeShmBridgeEnabled ()) {
    return;
  }

  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Status = QcScmSipCall (TZ_SHM_BRIDGE_ENABLE, TZ_SHM_BRIDGE_ENABLE_PARAM_ID, Parameters, Results);
  QcQheeJournalScmCall (TZ_SHM_BRIDGE_ENABLE, TZ_SHM_BRIDGE_ENABLE_PARAM_ID, Parameters, Results, Status);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "QcSecureLaunchLib: TZ_SHM_BRIDGE_ENABLE failed: %r (QHEE would cancel the launch)\n", Status));
    return;
  }

  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: TZ_SHM_BRIDGE_ENABLE done\n"));
}

// The TZ calls hyp_image_manager makes after the CSRT and memory setup and
// before hyp_execute_image, in the same order.
STATIC
VOID
QcSlIssueLaunchTzCalls (
  VOID
  )
{
 #if QC_SL_ISSUE_SMMU_TRANSFER_NS_FAULT_INT
  EFI_STATUS  Status;
  UINT64      Parameters[SCM_MAX_NUM_PARAMETERS];
  UINT64      Results[SCM_MAX_NUM_RESULTS];

  // hyp ignores the result; so does this.
  ZeroMem (Parameters, sizeof (Parameters));
  ZeroMem (Results, sizeof (Results));
  Status = QcScmSipCall (
             TZ_SMMU_TRANSFER_NS_FAULT_INT_ID,
             TZ_SMMU_TRANSFER_NS_FAULT_INT_PARAM_ID,
             Parameters,
             Results
             );
  DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: TZ_SMMU_TRANSFER_NS_FAULT_INT_ID: %r\n", Status));
  if (!EFI_ERROR (Status)) {
    // Moves the SMMU fault interrupts to NS EL2. Nothing moves them back, so
    // a QHEE hand-back can no longer be clean.
    QcQheeJournalIrreversible (
      TZ_SMMU_TRANSFER_NS_FAULT_INT_ID,
      TZ_SMMU_TRANSFER_NS_FAULT_INT_PARAM_ID,
      Parameters,
      Results[0]
      );
  }
 #endif

 #if QC_SL_ISSUE_SHM_BRIDGE_ENABLE
  QcSlEnableShmBridge ();
 #endif
}

// Runs at ReadyToBoot, after the platform has patched ACPI (including the CSRT
// RD blob) in BDS and before ExitBootServices. The order follows
// hyp_image_manager: hyp_image_soc_config first, the TZ calls last.
STATIC
VOID
EFIAPI
SecureLaunchReadyToBoot (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  gBS->CloseEvent (Event);

  QcSlProgramGpuPrr ();
  QcSlPrepareDisplaySmmuForHandoff ();
  QcSlIssueLaunchTzCalls ();
}

EFI_STATUS
EFIAPI
QcSecureLaunchLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  if (ArmReadCurrentEL () != AARCH64_EL2) {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: not running at EL2, skipping\n"));
    return EFI_SUCCESS;
  }

  // hyp_mm_cold_init's secure MOR block: may clear DDR and reset, as QHEE does.
  QcSlSecureMor ();

  return gBS->CreateEventEx (
                EVT_NOTIFY_SIGNAL,
                TPL_CALLBACK,
                SecureLaunchReadyToBoot,
                NULL,
                &gEfiEventReadyToBootGuid,
                &mReadyToBootEvent
                );
}
