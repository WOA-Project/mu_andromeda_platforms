/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUTranslation.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x858aad1c HYP_ZI */
SMMU_MMUContext_t  aSMMU_MMUContext[48];

/* 0x858b0e9c HYP_ZI */
uint32  g_SMMU_GPU_Power_Down;

//
// Code
//

// Original: 0x85728920
SMMUResult_t
SMMU_ConfigCBTranslation (
  ACVirtualMachineId    vmid,
  SMMUDeviceId_t        smmuDeviceID,
  uint32                ctxBankNumber,
  boolean               enable,
  boolean               bClkPwrDomainOn,
  const LPAE_PT_attr_t  *pt_attr
  )
{
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  char                     *str;
  uint32                   value;
  uint32                   baseVirtAddr;
  uint32                   *ptr;
  SMMUResult_t             result;
  SMMUResult_t             rc;
  uint32_t                 output_bit_size;
  int                      value2;
  uint32_t                 value3;
  uint32                   value4;
  uint32_t                 outputBitSize;
  int                      value5;
  uint32_t                 raw2;
  uint32                   raw3;
  int                      secure;
  uint32                   value6;
  uint32                   value7;
  int                      value8;
  uint64_t                 ttbr0Val;
  uint32                   value9;
  uint32                   raw4;
  int                      value10;
  SMMU_HAL_CBn_TCR2_t      tcr2;
  SMMU_HAL_CBn_SCTLR_t     sctlr;
  SMMU_HAL_CBn_ACTLR_t     actlr;
  SMMU_HAL_CBn_TTBCR_t     ttbcr;

  DeviceConfigEntry      = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  pSMMUDeviceConfigEntry = DeviceConfigEntry;
  str                    = (char *)DeviceConfigEntry + 144 * ctxBankNumber;
  value                  = *((_DWORD *)str + 67);
  if (value > 1) {
    return SMMU_ERR_INVALID_PARAM;
  }

  baseVirtAddr = DeviceConfigEntry->baseVirtAddr;
  ptr          = (uint32 *)(str + 268);
  if (bClkPwrDomainOn == 1) {
    if (value == 1) {
      SMMUHAL_InvalidateCBTLBAll (baseVirtAddr, ctxBankNumber);
    } else {
      SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, vmid);
    }

    SMMU_memory_barrier ();
    value = *ptr;
  }

  if (value != 1) {
    goto LABEL_48;
  }

  rc     = SMMUHAL_SetMAIR0 (baseVirtAddr, ctxBankNumber, 0xBB440400);
  result = SMMUHAL_SetMAIR1 (baseVirtAddr, ctxBankNumber, 0xEEDDFFAA) | rc;
  if (result == SMMU_ERR_OK) {
    tcr2.raw = 0;
    result   = SMMUHAL_GetTCR2 (baseVirtAddr, ctxBankNumber, &tcr2);
    if (result == SMMU_ERR_OK) {
      output_bit_size = pt_attr->output_bit_size;
      value2          = output_bit_size == 48 ? 5 : output_bit_size == 36;
      tcr2.raw        = value2 | tcr2.raw & 0xFFFC7F98 | 0x38000;
      result          = (uint32)SMMUHAL_SetTCR2 (baseVirtAddr, ctxBankNumber, tcr2);
      if (result == SMMU_ERR_OK) {
LABEL_48:
        ttbcr.raw = 0;
        result    = SMMUHAL_GetTTBCR (baseVirtAddr, ctxBankNumber, &ttbcr);
        if (result == SMMU_ERR_OK) {
          if (*ptr == 1) {
            value3 = 0x800000;
            value4 = ttbcr.raw & 0xFF00007F;
          } else {
            outputBitSize = pt_attr->output_bit_size;
            value5        = (outputBitSize == 36) << 16;
            if (outputBitSize == 48) {
              value5 = 327680;
            }

            raw2      = ((pt_attr->granule_size & 3) << 14) | value5 | ttbcr.raw & 0xFFF800FF | 0xC00;
            value4    = raw2 & 0xFFFDCC3F;
            value3    = (pt_attr->start_level & 3) << 6;
            ttbcr.raw = raw2;
          }

          ttbcr.raw = -pt_attr->input_bit_size & 0x3F | value4 & 0xFFFDCC40 | value3;
          result    = (uint32)SMMUHAL_SetTTBCR (baseVirtAddr, ctxBankNumber, ttbcr);
          if (result == SMMU_ERR_OK) {
            if (  *ptr
               || (ttbr0Val = PT_VA2PA ((uint64_t)pt_attr->pt_base),
                   ((result = SMMUHAL_SetTTBR0 (baseVirtAddr, ctxBankNumber, ttbr0Val)) == SMMU_ERR_OK)))
            {
              SMMU_memory_barrier ();
              result = (uint32)SMMUHAL_SetFSRRestore (baseVirtAddr, ctxBankNumber, (SMMU_HAL_CBn_FSR_t) { .raw = 0 });
              if (result == SMMU_ERR_OK) {
                actlr.raw = 0;
                result    = SMMUHAL_GetACTLR (baseVirtAddr, ctxBankNumber, &actlr);
                if (result == SMMU_ERR_OK) {
                  actlr.raw &= 0x8FFFFCFF;
                  result     = (uint32)SMMUHAL_SetACTLR (baseVirtAddr, ctxBankNumber, actlr);
                  if (result == SMMU_ERR_OK) {
                    sctlr.raw = 0;
                    result    = SMMUHAL_GetSCTLR (baseVirtAddr, ctxBankNumber, &sctlr);
                    if (result == SMMU_ERR_OK) {
                      if (*ptr == 1) {
                        if (enable) {
                          raw3 = sctlr.raw | 1;
                        } else {
                          raw3 = sctlr.raw & 0xF02F3FFE | 0xC00000;
                        }

                        secure    = pSMMUDeviceConfigEntry->ctxBankConfigEntry[ctxBankNumber].secure;
                        sctlr.raw = raw3;
                        if (secure) {
                          value6 = raw3 & 0xCFF0E80F | 0x20000000;
                        } else {
                          value6 = raw3 | 0x30000000;
                        }

                        value7 = value6 & 0xFFF0E80F;
                        value8 = 327904;
                      } else {
                        if (enable) {
                          value9 = sctlr.raw | 1;
                        } else {
                          value9     = sctlr.raw & 0xF03FFFFE | 0xC00000;
                          sctlr.raw &= 0xF0FFFFFE;
                        }

                        raw4 = value9 & 0xFFD01FFF | 0xF0000;
                        if (vmid == AC_VM_VIDEO_FW) {
                          value10 = 256;
                        } else {
                          value10 = 128;
                        }

                        sctlr.raw = raw4;
                        value7    = raw4 & 0xFFDF1E0F | value10;
                        value8    = 96;
                      }

                      sctlr.raw = value7 & 0xFFFFFF97 | value8;
                      result    = (uint32)SMMUHAL_SetSCTLR (baseVirtAddr, ctxBankNumber, sctlr);
                      if (result == SMMU_ERR_OK) {
                        SMMU_memory_barrier ();
                        return SMMU_ERR_OK;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  return result;
}

// Original: 0x85728ccc
void
SMMU_TLBInvalidateByAddrCallback (
  uint64_t  ipaAddr,
  void      *mmu_ctxt
  )
{
  int                      value;
  uint32                   value2;
  uint32                   cb;
  SMMUDeviceId_t           devId;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  boolean                  bClkPwrDomainOn[4];

  value              = *(_DWORD *)mmu_ctxt;
  bClkPwrDomainOn[0] = 0;
  if (value) {
    value2 = 0;
    do {
      if (!hyp_enable_dvm) {
        cb                = *((_DWORD *)mmu_ctxt + value2 + 2);
        devId             = HIWORD (cb);
        DeviceConfigEntry = SMMU_GetDeviceConfigEntry ((SMMUDeviceId_t)HIWORD (cb));
        if ((HIWORD (cb) != 1) || !g_SMMU_GPU_Power_Down) {
          if (SMMU_IsClockPowerDomainOn (devId, bClkPwrDomainOn)) {
            hyp_log (4u, "SMMU_TLBInvalidateByAddrCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", devId);
          }

          if (bClkPwrDomainOn[0]) {
            if (SMMU_enable_clock (devId)) {
              break;
            }

            SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBIPA, devId, (uint16)cb, 0);
            SMMUHAL_InvalidateCBTLBIPAS2 (DeviceConfigEntry->baseVirtAddr, (uint16)cb, ipaAddr);
            SMMU_memory_barrier ();
            SMMU_mutex_unlock (SMMU_MUTEX_TYPE_TLBIPA, devId, (uint16)cb, 0);
            if (SMMU_disable_clock (devId)) {
              break;
            }
          }
        }
      }

      ++value2;
    } while (value2 < *(_DWORD *)mmu_ctxt);
  }
}

// Original: 0x85728e18
void
SMMU_PostUpdateCallback (
  void  *mmu_ctxt
  )
{
  int              value;
  uint32           value2;
  uint64           uvmid;
  SMMUDeviceId_t   dev_id;
  SMMUAddr_t       baseVirtAddr;
  SMMU_mutex_type  e_type;
  SMMUDeviceId_t   devId;
  uint32           uvmid2;
  boolean          bClkPwrDomainOn[4];

  value              = *(_DWORD *)mmu_ctxt;
  bClkPwrDomainOn[0] = 0;
  if (value) {
    value2 = 0;
    uvmid  = ((_BYTE *)mmu_ctxt - (_BYTE *)aSMMU_MMUContext) / 0x208uLL;
    do {
      dev_id = HIWORD (*((_DWORD *)mmu_ctxt + value2 + 2));
      if ((dev_id != SMMU_MMSS_OXILI) || (g_SMMU_GPU_Power_Down == 0)) {
        baseVirtAddr = SMMU_GetDeviceConfigEntry (dev_id)->baseVirtAddr;
        if (SMMU_IsClockPowerDomainOn (dev_id, bClkPwrDomainOn)) {
          hyp_log (4u, "SMMU_PostUpdateCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", dev_id);
        }

        if (bClkPwrDomainOn[0]) {
          if (SMMU_enable_clock (dev_id)) {
            break;
          }

          if ((*(volatile _DWORD *)0x1FC8000ULL) >> 8 == 3145729) {
            SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, dev_id, 0, 0);
            SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (baseVirtAddr);
            SMMU_memory_barrier ();
            e_type = SMMU_MUTEX_TYPE_HWIO;
            devId  = dev_id;
            uvmid2 = 0;
          } else {
            SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBVMID, dev_id, 0, uvmid);
            SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, uvmid);
            SMMU_memory_barrier ();
            e_type = SMMU_MUTEX_TYPE_TLBVMID;
            devId  = dev_id;
            uvmid2 = uvmid;
          }

          SMMU_mutex_unlock (e_type, devId, 0, uvmid2);
          if (SMMU_disable_clock (dev_id)) {
            break;
          }
        }
      }

      ++value2;
    } while (value2 < *(_DWORD *)mmu_ctxt);
  }
}

// Original: 0x85728fc4
void
SMMU_PostUpdateCallbackEco (
  ACVirtualMachineId  vmid
  )
{
  SMMU_MMUContext_t   *smmuMMUContext;
  SMMU_MMUContext_t   *smmuMMUContext2;
  uint32              devId;
  SMMUDeviceId_t      devID;
  SMMUAddr_t          baseVirtAddr;
  SMMU_mutex_type     eType;
  SMMUDeviceId_t      eDev;
  ACVirtualMachineId  uvmid;
  boolean             bClkPwrDomainOn[4];

  smmuMMUContext     = &aSMMU_MMUContext[vmid];
  bClkPwrDomainOn[0] = 0;
  if (smmuMMUContext->uNumCtxt) {
    smmuMMUContext2 = &aSMMU_MMUContext[vmid];
    devId           = 0;
    do {
      devID = HIWORD (smmuMMUContext2->aCtxtList[devId]);
      if (devID && ((devID != SMMU_MMSS_OXILI) || (g_SMMU_GPU_Power_Down == 0))) {
        baseVirtAddr = SMMU_GetDeviceConfigEntry (devID)->baseVirtAddr;
        if (SMMU_IsClockPowerDomainOn (devID, bClkPwrDomainOn)) {
          hyp_log (4u, "SMMU_PostUpdateCallback: SMMU_IsClockPowerDomainOn() failed for devid=%x!!", devID);
        }

        if (bClkPwrDomainOn[0]) {
          if (SMMU_enable_clock (devID)) {
            break;
          }

          if ((*(volatile _DWORD *)0x1FC8000ULL) >> 8 == 3145729) {
            SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devID, 0, 0);
            SMMUHAL_GlobalInvalidateNonSecureNonHypTLBAll (baseVirtAddr);
            SMMU_memory_barrier ();
            eType = SMMU_MUTEX_TYPE_HWIO;
            eDev  = devID;
            uvmid = AC_VM_NONE;
          } else {
            SMMU_mutex_lock (SMMU_MUTEX_TYPE_TLBVMID, devID, 0, vmid);
            SMMUHAL_GlobalInvalidateNonSecureTLBVMID (baseVirtAddr, vmid);
            SMMU_memory_barrier ();
            eType = SMMU_MUTEX_TYPE_TLBVMID;
            eDev  = devID;
            uvmid = vmid;
          }

          SMMU_mutex_unlock (eType, eDev, 0, uvmid);
          if (SMMU_disable_clock (devID)) {
            break;
          }
        }
      }

      ++devId;
    } while (devId < smmuMMUContext->uNumCtxt);
  }
}

// Original: 0x8572917c
smmu_master_sid_info_t *
smmu_get_master_sid_info (
  master_id_t  masterId
  )
{
  int                     i;
  smmu_master_sid_info_t  *ret;

  for (i = 0; ; ++i) {
    ret = &smmu_master_sid_info[i];
    if (ret->masterId == masterId) {
      break;
    }

    if (ret->masterId == SMMU_MASTER_INVALID) {
      return 0;
    }
  }

  return ret;
}

// Original: 0x857291ac
uint32_t
SMMU_Reconfigure (
  SMMUDeviceId_t    devid,
  master_id_t       *masterId,
  uint32_t          num_master_ids,
  uint32_t          *ctxBankNumber,
  const smmu_cfg_t  *cfg
  )
{
  uint32                    value;
  smmu_dev_cb_info_t        *p_cb_info;
  uint32_t                  cb_idx;
  uint32_t                  ret;
  SMMUCtxBankConfigEntry_t  *CBConfigEntry;
  SMMUCtxBankConfigEntry_t  *UnusedS1CBConfigEntry;
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;
  uint32_t                  vmid;
  uint8                     pa_size;
  uint32_t                  uS2NestedCBIndex2;
  uint64                    value2;
  int                       value3;
  int                       value4;
  int                       value5;
  smmu_master_sid_info_t    *p_sid_info;
  SMMUCtxBankConfigEntry_t  *p_s1_entry;
  uint32_t                  uMaskedSID;
  uint32                    value6;
  uint32                    *uMaskedSIDs;
  int64                     uNumCfgSIDs;
  uint32_t                  sid_idx;
  void                      *ptPA2VA;
  uint32_t                  va_size;
  uint32_t                  paSize;
  uint32_t                  start_level;
  GranuleSize               granule_size;
  uint32                    ctxBankNumber2;
  int                       IsClockPowerDomainOn;
  SMMUResult_t              status;
  LPAE_PT_attr_t            pt_attr;
  boolean                   bClkPwrDomainOn[4];

  if (smmu_dev_cb_info[devid].cb_info[0].cb_idx == 128) {
    goto LABEL_8;
  }

  value     = 1;
  p_cb_info = &smmu_dev_cb_info[devid];
  while (p_cb_info->cb_info[0].available != CB_AVAIL) {
    p_cb_info = (smmu_dev_cb_info_t *)((char *)&smmu_dev_cb_info[devid] + 8 * value++);
    if (p_cb_info->cb_info[0].cb_idx == 128) {
      goto LABEL_8;
    }
  }

  p_cb_info->cb_info[0].available = 0;
  if (!p_cb_info || (cb_idx = p_cb_info->cb_info[0].cb_idx, *ctxBankNumber = cb_idx, (cb_idx == 128))) {
LABEL_8:
    ret = 3;
    hyp_log (3u, "SMMU reconf. failed: Oh, noes, CB resource exhaustion!");
    return ret;
  }

  CBConfigEntry = SMMU_GetCBConfigEntry (devid, cb_idx);
  if (!CBConfigEntry) {
    hyp_log (3u, "SMMU reconf. failed: Ooops, internal error.");
    return 1;
  }

  UnusedS1CBConfigEntry   = SMMU_findUnusedS1CBConfigEntry (devid);
  pSMMUCtxBankConfigEntry = UnusedS1CBConfigEntry;
  if (!UnusedS1CBConfigEntry) {
    hyp_log (3u, "SMMU reconf. failed: No available S1 CB.");
    return 1;
  }

  vmid                                    = cfg->vmid;
  pa_size                                 = cfg->pa_size;
  uS2NestedCBIndex2                       = p_cb_info->cb_info[0].cb_idx;
  CBConfigEntry->clientVMID               = vmid;
  CBConfigEntry->uIPABitWidth             = pa_size;
  UnusedS1CBConfigEntry->clientVMID       = vmid;
  UnusedS1CBConfigEntry->Valid            = 1;
  UnusedS1CBConfigEntry->eCBType          = SMMU_CB_S1_CTX_S2_NESTED;
  UnusedS1CBConfigEntry->uS2NestedCBIndex = uS2NestedCBIndex2;
  UnusedS1CBConfigEntry->uIPABitWidth     = pa_size;
  if (num_master_ids) {
    value2 = 0;
    while (1) {
      value4 = *masterId++;
      value3 = value4;
      value5 = 0;
      while (1) {
        p_sid_info = &smmu_master_sid_info[value5];
        if (p_sid_info->masterId == value3) {
          break;
        }

        ++value5;
        if (p_sid_info->masterId == SMMU_MASTER_INVALID) {
          p_sid_info = 0;
          break;
        }
      }

      p_s1_entry = SMMU_GetCBConfigEntry (p_sid_info->devid, p_sid_info->current_owner_cb_idx);
      if (!p_s1_entry) {
        break;
      }

      uMaskedSID = p_sid_info->uMaskedSID;
      if (!p_s1_entry->uNumCfgSIDs) {
LABEL_32:
        hyp_log (3u, "SMMU reconf. failed: SID not found: 0x%x", uMaskedSID);
        return 1;
      }

      value6      = 0;
      uMaskedSIDs = p_s1_entry->uMaskedSIDs;
      while (*uMaskedSIDs != uMaskedSID) {
        ++value6;
        ++uMaskedSIDs;
        if (value6 >= p_s1_entry->uNumCfgSIDs) {
          goto LABEL_32;
        }
      }

      uNumCfgSIDs = pSMMUCtxBankConfigEntry->uNumCfgSIDs;
      ++value2;
      *uMaskedSIDs                                      = uMaskedSID & 0x7FFFFFFF;
      sid_idx                                           = p_sid_info->uMaskedSID;
      pSMMUCtxBankConfigEntry->uNumCfgSIDs              = uNumCfgSIDs + 1;
      pSMMUCtxBankConfigEntry->uMaskedSIDs[uNumCfgSIDs] = sid_idx;
      if (value2 >= num_master_ids) {
        goto LABEL_25;
      }
    }

    hyp_log (3u, "SMMU reconf. failed: Could not find CB.");
    return 1;
  }

LABEL_25:
  ptPA2VA                 = (void *)PT_PA2VA (cfg->pt_base_addr);
  va_size                 = cfg->va_size;
  paSize                  = cfg->pa_size;
  start_level             = cfg->start_level;
  pt_attr.pt_base         = ptPA2VA;
  pt_attr.input_bit_size  = va_size;
  granule_size            = cfg->granule_size;
  pt_attr.output_bit_size = paSize;
  ctxBankNumber2          = *ctxBankNumber;
  bClkPwrDomainOn[0]      = 0;
  pt_attr.start_level     = start_level;
  pt_attr.granule_size    = granule_size;
  IsClockPowerDomainOn    = SMMU_enable_clock (devid);
  if (!IsClockPowerDomainOn) {
    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, devid, 0, 0);
    SMMU_memory_barrier ();
    IsClockPowerDomainOn = SMMU_ContextBankInit (devid, CBConfigEntry, 1, ctxBankNumber2);
    SMMU_memory_barrier ();
    if (!IsClockPowerDomainOn) {
      IsClockPowerDomainOn = SMMU_IsClockPowerDomainOn (devid, bClkPwrDomainOn);
      if (IsClockPowerDomainOn) {
        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devid, 0, 0);
        SMMU_disable_clock (devid);
      } else {
        status = SMMU_ConfigCBTranslation (AC_VM_HLOS, devid, ctxBankNumber2, 1u, bClkPwrDomainOn[0], &pt_attr);
        SMMU_memory_barrier ();
        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, devid, 0, 0);
        IsClockPowerDomainOn = SMMU_disable_clock (devid);
        if (status || !IsClockPowerDomainOn) {
          IsClockPowerDomainOn = status;
          if (status == SMMU_ERR_OK) {
            return 0;
          }
        }
      }
    }
  }

  ret = 3;
  hyp_log (3u, "SMMU reconf. failed: Error from SMMU driver: 0x%x", IsClockPowerDomainOn);
  return ret;
}
