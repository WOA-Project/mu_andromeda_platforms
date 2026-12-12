/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_img_mgr_impl.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
hyp_manager_lookup_mssecapp_id (
  void
  );

//
// Data
//
static uint64_t  gMSSecAppID;

/* 0x858a37a0 HYP_ZI */
static uint64_t  gMSSecAppID;

//
// Code
//

// Original: 0x85719fb0
// Note: the stock compiler folded a conditional select, knowing that x20!=0.
int
hyp_manager_tzapp_send (
  SMC_PARAMETERS     *params,
  IMG_LAUNCH_ACTION  action,
  UINT64             *entryAddr
  )
{
  int                smc;
  uint64             *allocBufferShmBridge;
  uint64             *allocBufferShmBridge2;
  uint64             *buffer;
  uint64             *vaddr;
  uint64             *allocBufferShmBridge3;
  v_addr_t           vaddr2;
  UINT64             TzAppDataBase;
  UINT64             ImageBase;
  UINT64             ImageSize;
  int                *ptr;
  int                value;
  size_t             len;
  uint64             *allocBufferShmBridge4;
  UINT64             value2;
  UINT64             value3;
  UINT64             value4;
  UINT64             TzAppDataSize;
  int                value5;
  uint32             value6;
  const VMMapAttr_t  *pMapAttrVar;
  uint32             value7;
  bool               flag;

  if (gMSSecAppID) {
    smc = 0;
    goto LABEL_11;
  }

  allocBufferShmBridge  = hyp_alloc_buffer_shm_bridge (0x10u);
  allocBufferShmBridge2 = hyp_alloc_buffer_shm_bridge (0x18u);
  buffer                = allocBufferShmBridge2;
  if (allocBufferShmBridge && allocBufferShmBridge2) {
    memcpy ((int64)allocBufferShmBridge, (int64)"qcom.tz.mssecapp", 16);
    if (hyp_make_smc (0x32000103u, 0x80000022, 0, 1u, 0, allocBufferShmBridge, 16, buffer)) {
      hyp_log (3u, "hyp_manager_lookup_mssecapp_id: SMC Call to look up APP ID for qcom.tz.mssecapp Failed\n");
    } else {
      if (!*buffer && (buffer[1] == 60929)) {
        hyp_log (2u, "hyp_manager_lookup_mssecapp_id: qcom.tz.mssecapp APP ID:0x%lx\n", buffer[2]);
        smc         = 0;
        gMSSecAppID = buffer[2];
        goto LABEL_38;
      }

      hyp_log (3u, "hyp_manager_lookup_mssecapp_id: Failed to look up APP ID for qcom.tz.mssecapp\n");
    }

    smc = 1;
  } else {
    hyp_log (3u, "hyp_manager_tzapp_send: hyp_alloc_buffer_shm_bridge allocation failed");
    smc = 15;
    if (!allocBufferShmBridge) {
      if (!buffer) {
        goto LABEL_10;
      }

      goto LABEL_9;
    }
  }

LABEL_38:
  hyp_free_buffer_shm_bridge (allocBufferShmBridge, 0x10u);
  if (buffer) {
LABEL_9:
    hyp_free_buffer_shm_bridge (buffer, 0x18u);
  }

LABEL_10:
  if (smc) {
    return smc;
  }

LABEL_11:
  if (!gMSSecAppID) {
    return smc;
  }

  if (action != HYP_IMG_LAUNCH) {
    if (action != HYP_IMG_AUTHENTICATE) {
      return 0;
    }

    vaddr                 = hyp_alloc_buffer_shm_bridge (0x28u);
    allocBufferShmBridge3 = hyp_alloc_buffer_shm_bridge (0x40u);
    vaddr2                = (v_addr_t)allocBufferShmBridge3;
    if (vaddr && allocBufferShmBridge3) {
      hyp_log (3u, "hyp_manager_tzapp_send:  skAction: HYP_IMG_AUTHENTICATE");
      TzAppDataBase          = params->Authenticate.TzAppDataBase;
      ImageBase              = params->Authenticate.ImageBase;
      ImageSize              = params->Authenticate.ImageSize;
      ptr                    = (int *)(vaddr + 4);
      *(_DWORD *)vaddr       = 4097;
      value                  = *((_DWORD *)&params->Cancel + 10);
      len                    = 64;
      vaddr[1]               = ImageBase;
      *((_DWORD *)vaddr + 4) = ImageSize;
      vaddr[3]               = TzAppDataBase;
      goto LABEL_20;
    }

    hyp_log (3u, "hyp_manager_tzapp_send: hyp_alloc_buffer_shm_bridge allocation failed");
    len = 64;
LABEL_28:
    smc = 15;
    if (!vaddr) {
      goto LABEL_30;
    }

    goto LABEL_29;
  }

  vaddr                 = hyp_alloc_buffer_shm_bridge (0x28u);
  allocBufferShmBridge4 = hyp_alloc_buffer_shm_bridge (0xFE0u);
  vaddr2                = (v_addr_t)allocBufferShmBridge4;
  if (!vaddr || !allocBufferShmBridge4) {
    hyp_log (3u, "hyp_manager_tzapp_send: hyp_alloc_buffer_shm_bridge allocation failed");
    len = 4064;
    goto LABEL_28;
  }

  hyp_log (3u, "hyp_manager_tzapp_send:  skAction: HYP_IMG_LAUNCH");
  value2                 = params->Authenticate.ImageBase;
  value3                 = params->Authenticate.ImageSize;
  ptr                    = (int *)(vaddr2 + 16);
  *(_DWORD *)vaddr       = 4099;
  value                  = 100;
  value4                 = params->Authenticate.TzAppDataBase;
  TzAppDataSize          = params->Authenticate.TzAppDataSize;
  len                    = 4064;
  vaddr[1]               = value2;
  *((_DWORD *)vaddr + 4) = value3;
  vaddr[3]               = value4;
  *((_DWORD *)vaddr + 8) = TzAppDataSize;
LABEL_20:
  smc  = 0;
  *ptr = value;
  if (vaddr2) {
    cache_d_clean_and_inval_region ((v_addr_t)vaddr, 0x28u);
    cache_d_clean_and_inval_region (vaddr2, len);
    smc = hyp_make_smc (0x30000001u, 0x885u, 0, 1u, 0, gMSSecAppID, vaddr, 40, vaddr2, len);
    if (smc) {
      hyp_log (3u, "hyp_manager_tzapp_send: SMC Call to qcom.tz.mssecapp Failed 0x%x\n", smc);
    }

    value5 = *(_DWORD *)(vaddr2 + 4);
    if (value5) {
      hyp_log (3u, "hyp_manager_tzapp_send: SK Command to qcom.tz.mssecapp Failed 0x%x\n", value5);
      smc = *(_DWORD *)(vaddr2 + 4);
    } else if ((action == HYP_IMG_LAUNCH) && !smc) {
      hyp_log (3u, "hyp_manager_tzapp_send: Mapping 0x%x Memory regions\n", *(_DWORD *)(vaddr2 + 16));
      value6 = *(_DWORD *)(vaddr2 + 16);
      if (value6 <= 0x64) {
        if (value6) {
          pMapAttrVar = (const VMMapAttr_t *)(vaddr2 + 24);
          value7      = 1;
          do {
            smc = VMMap_NoCommit_Forced (AC_VM_HYP, pMapAttrVar);
            if (smc) {
              break;
            }

            flag = value6 > value7;
            ++pMapAttrVar;
            ++value7;
          } while (flag);
        } else {
          smc = 0;
        }

        VMCommitMappings (AC_VM_HYP);
      } else {
        smc = 23;
      }

      *entryAddr = *(_QWORD *)(vaddr2 + 8);
    }
  }

LABEL_29:
  hyp_free_buffer_shm_bridge (vaddr, 0x28u);
LABEL_30:
  if (vaddr2) {
    hyp_free_buffer_shm_bridge ((uint64 *)vaddr2, len);
  }

  return smc;
}
