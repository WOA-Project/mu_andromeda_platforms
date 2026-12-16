/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_img_mgr_impl.c (SC8180X hyp.elf, TZ.XF.5.7).

  Forwards secure-launch image authentication and launch requests to the
  qcom.tz.mssecapp TZ application.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define MSSECAPP_NAME      "qcom.tz.mssecapp"
#define MSSECAPP_NAME_LEN  16 /* sent without its terminator */

/* QSEE app-id lookup */
#define TZ_APP_LOOKUP_SMC_ID     0x32000103u
#define TZ_APP_LOOKUP_PARAM_ID   0x80000022u
#define TZ_APP_LOOKUP_RSP_APPID  0xEE01u

/* QSEE app send-data */
#define TZ_APP_SEND_SMC_ID    0x30000001u
#define TZ_APP_SEND_PARAM_ID  0x885u

/* mssecapp commands */
#define MSSECAPP_CMD_AUTHENTICATE  0x1001u
#define MSSECAPP_CMD_LAUNCH        0x1003u

/* Buffers exchanged with qcom.tz.mssecapp, and the allocator name the failure log gives. */
#if QHYP_SDM855
#define MSSECAPP_ALLOC(Size)      hyp_alloc_buffer_aligned_def (Size)
#define MSSECAPP_FREE(Buf, Size)  hyp_free_buffer_aligned ((Buf), (Size))
#define MSSECAPP_ALLOC_NAME  "hyp_alloc_buffer_aligned_def"
#else
#define MSSECAPP_ALLOC(Size)      hyp_alloc_buffer_shm_bridge (Size)
#define MSSECAPP_FREE(Buf, Size)  hyp_free_buffer_shm_bridge ((Buf), (Size))
#define MSSECAPP_ALLOC_NAME  "hyp_alloc_buffer_shm_bridge"
#endif

#define MSSECAPP_AUTH_RSP_SIZE    0x40u
#define MSSECAPP_LAUNCH_RSP_SIZE  0xFE0u
#define MSSECAPP_MAX_EL2_REGIONS  100u

//
// Data
//
/* 0x858a37a0 HYP_ZI */
static uint64_t  gMSSecAppID;

//
// Code
//

/**
  Maps the EL2 regions returned by mssecapp and commits the mappings.

  Inlined into hyp_manager_tzapp_send in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
int
hyp_manager_update_perm (
  VMMapAttr_t  *pMapAttrVar,
  uint32       count
  )
{
  int  status = E_SUCCESS;

  if (count > MSSECAPP_MAX_EL2_REGIONS) {
    return E_DATA_TOO_LARGE;
  }

  {
    int  i;

    for (i = 0; i < count; i++) {
      status = VMMap_NoCommit_Forced (AC_VM_HYP, &pMapAttrVar[i]);
      if (status != E_SUCCESS) {
        break;
      }
    }
  }

  VMCommitMappings (AC_VM_HYP);

  return status;
}

/**
  Looks up the app id of qcom.tz.mssecapp and caches it in gMSSecAppID.

  Inlined into hyp_manager_tzapp_send in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
int
hyp_manager_lookup_mssecapp_id (
  void
  )
{
  int            status = E_SUCCESS;
  void           *app_name;
  hyp_smc_rsp_t  *rsp;

  app_name = MSSECAPP_ALLOC (MSSECAPP_NAME_LEN);
  rsp      = (hyp_smc_rsp_t *)MSSECAPP_ALLOC (sizeof (hyp_smc_rsp_t));

  if ((app_name != NULL) && (rsp != NULL)) {
    memcpy (app_name, MSSECAPP_NAME, MSSECAPP_NAME_LEN);

    status = hyp_make_smc (TZ_APP_LOOKUP_SMC_ID, TZ_APP_LOOKUP_PARAM_ID, 0, 1, 0, app_name, MSSECAPP_NAME_LEN, rsp);
    if (status != E_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_lookup_mssecapp_id: SMC Call to look up APP ID for qcom.tz.mssecapp Failed\n");
      status = E_FAILURE;
    }
  } else {
    //
    // As in stock, the message names hyp_manager_tzapp_send.
    //
    hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: " MSSECAPP_ALLOC_NAME " allocation failed");
    status = E_NO_MEMORY;
  }

  if (status == E_SUCCESS) {
    if ((rsp->data[0] != 0) || (rsp->data[1] != TZ_APP_LOOKUP_RSP_APPID)) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_lookup_mssecapp_id: Failed to look up APP ID for qcom.tz.mssecapp\n");
      status = E_FAILURE;
    } else {
      hyp_log (HYP_LOG_HIGH, "hyp_manager_lookup_mssecapp_id: qcom.tz.mssecapp APP ID:0x%lx\n", rsp->data[2]);
      gMSSecAppID = rsp->data[2];
    }
  }

  if (app_name != NULL) {
    MSSECAPP_FREE (app_name, MSSECAPP_NAME_LEN);
  }

  if (rsp != NULL) {
    MSSECAPP_FREE ((uint64 *)rsp, sizeof (hyp_smc_rsp_t));
  }

  return status;
}

/**
  Sends an authenticate or launch command to qcom.tz.mssecapp. On a
  successful launch, maps the returned EL2 regions and returns the image entry
  point in entryAddr.

  Original: 0x85719fb0
**/
int
hyp_manager_tzapp_send (
  SMC_PARAMETERS     *params,
  IMG_LAUNCH_ACTION  action,
  UINT64             *entryAddr
  )
{
  uint64_t             rsp_size     = 0;
  uint64_t             req_size     = 0;
  uint32_t             status       = E_SUCCESS;
  mssecapp_auth_req_t  *imgauth_req = NULL;
  mssecapp_auth_rsp_t  *imgauth_rsp = NULL;

 #if QHYP_SDM855
  // Hack for SDM855 lacking MSSECAPP
  /*bool32         bIsNonSecureDevice;
  AC_ERROR_CODE  nsStatus;*/
 #endif

  if (gMSSecAppID == 0) {
    status = hyp_manager_lookup_mssecapp_id ();
  }

  if ((status != E_SUCCESS) || (gMSSecAppID == 0)) {
    goto exit;
  }

  switch (action) {
    case HYP_IMG_AUTHENTICATE:
      req_size    = sizeof (mssecapp_auth_req_t);
      imgauth_req = (mssecapp_auth_req_t *)MSSECAPP_ALLOC (req_size);
      rsp_size    = MSSECAPP_AUTH_RSP_SIZE;
      imgauth_rsp = (mssecapp_auth_rsp_t *)MSSECAPP_ALLOC (rsp_size);
      if ((imgauth_req != NULL) && (imgauth_rsp != NULL)) {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send:  skAction: HYP_IMG_AUTHENTICATE");
        imgauth_req->commandId = MSSECAPP_CMD_AUTHENTICATE;
        imgauth_req->imagePtr  = params->Authenticate.ImageBase;
        imgauth_req->imageSize = (uint32)params->Authenticate.ImageSize;
        imgauth_req->dataPtr   = params->Authenticate.TzAppDataBase;
        imgauth_req->dataSize  = (uint32)params->Authenticate.TzAppDataSize;
      } else {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: " MSSECAPP_ALLOC_NAME " allocation failed");
        status = E_NO_MEMORY;
      }

      break;

    case HYP_IMG_LAUNCH:
      req_size    = sizeof (mssecapp_auth_req_t);
      imgauth_req = (mssecapp_auth_req_t *)MSSECAPP_ALLOC (req_size);
      rsp_size    = MSSECAPP_LAUNCH_RSP_SIZE;
      imgauth_rsp = (mssecapp_auth_rsp_t *)MSSECAPP_ALLOC (rsp_size);
      if ((imgauth_req != NULL) && (imgauth_rsp != NULL)) {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send:  skAction: HYP_IMG_LAUNCH");
        imgauth_req->commandId = MSSECAPP_CMD_LAUNCH;
        imgauth_req->imagePtr  = params->Launch.ImageBase;
        imgauth_req->imageSize = (uint32)params->Launch.ImageSize;
        imgauth_req->dataPtr   = params->Launch.ImgDataBase;
        imgauth_req->dataSize  = (uint32)params->Launch.ImgDataSize;
        imgauth_rsp->tableSize = MSSECAPP_MAX_EL2_REGIONS;
      } else {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: " MSSECAPP_ALLOC_NAME " allocation failed");
        status = E_NO_MEMORY;
      }

      break;

    default:
      break;
  }

  if ((imgauth_req != NULL) && (imgauth_rsp != NULL)) {
    cache_d_clean_and_inval_region ((v_addr_t)imgauth_req, req_size);
    cache_d_clean_and_inval_region ((v_addr_t)imgauth_rsp, rsp_size);

    status = hyp_make_smc (
               TZ_APP_SEND_SMC_ID,
               TZ_APP_SEND_PARAM_ID,
               0,
               1,
               0,
               gMSSecAppID,
               imgauth_req,
               req_size,
               imgauth_rsp,
               rsp_size
               );
    if (status != E_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: SMC Call to qcom.tz.mssecapp Failed 0x%x\n", status);
    }

    if (imgauth_rsp->status != 0) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: SK Command to qcom.tz.mssecapp Failed 0x%x\n", imgauth_rsp->status);
      status = imgauth_rsp->status;
    } else if ((action == HYP_IMG_LAUNCH) && (status == E_SUCCESS)) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: Mapping 0x%x Memory regions\n", imgauth_rsp->tableSize);
      status     = hyp_manager_update_perm (&imgauth_rsp->pEL2MappingTable, imgauth_rsp->tableSize);
      *entryAddr = imgauth_rsp->imgLaunchAddr;
    }
  }

exit:
  //
  // A failure is turned into success when the secure state query fails.
  // Stock makes this call without setting up its argument register; a local
  // stands in for it here.
  //

  // Hack for SDM855 lacking MSSECAPP
  //nsStatus = ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice);
  if ((status != E_SUCCESS)/* && (nsStatus != AC_SUCCESS)*/) {
    if (action == HYP_IMG_LAUNCH) {
      *entryAddr = params->Launch.ImageEntry;
    }

    status = E_SUCCESS;
  }

  if (imgauth_req != NULL) {
    MSSECAPP_FREE ((uint64 *)imgauth_req, req_size);
  }

  if (imgauth_rsp != NULL) {
    MSSECAPP_FREE ((uint64 *)imgauth_rsp, rsp_size);
  }

  return status;
}
