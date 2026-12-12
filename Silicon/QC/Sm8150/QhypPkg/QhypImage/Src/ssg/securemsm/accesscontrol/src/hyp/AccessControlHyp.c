/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlHyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static hyp_mutex_t  gAcMutex;
static hyp_mutex_t  gAcLogMutex;

/* 0x85771f00 HYP_RW */
static hyp_mutex_t  gAcMutex;

/* 0x85771f80 HYP_RW */
static hyp_mutex_t  gAcLogMutex;

/* 0x857770b8 HYP_RW */
ACLogHistory  ACLogHistoryInfo[16];

/* 0x85777478 HYP_RW */
uint64  uACHypMemAllocSize;

/* 0x85777480 HYP_RW */
uint64  uACHypMemFreeSize;

/* 0x858beda0 HYP_ZI */
uint32  ACLogHistoryInfoIdx;

//
// Code
//

// Original: 0x857337a0
void
ACHypMutexLock (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
}

// Original: 0x857337ac
void
ACHypMutexUnlock (
  void
  )
{
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
}

// Original: 0x857337b8
uint32
ACRWMutexUnlockCommon (
  void
  )
{
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return 0;
}

// Original: 0x857337d8
uint32
ACRWMutexLockCommon (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  return 0;
}

// Original: 0x857337f8
int
ACSubsysChannelCreation (
  uint32                    src_vm,
  struct ACTZSubsysChannel  *subsysptr,
  uint32                    ch_size,
  uint32                    *rsp_idx
  )
{
  uint32                         value;
  int                            ret;
  uint32                         dstVMCnt;
  int                            value2;
  int64                          value3;
  char                           *u_permissions;
  ACDestinationVmAndMemAttrType  *ac_destination_vm_and_mem_attr;
  ACVirtualMachineId             src_vmid;
  ACTZSubsysChannel              *actz_subsys_channel;
  uint64                         IPAsize;
  uint64                         IPAaddr;
  int                            map_attr;
  ACMapAddrType                  pMappings;
  ACVirtualMachineId             pSourceVmList;
  ACDestinationVmAndMemAttrType  pACDestinationVmAndMemAttrList[4];

  memset (pACDestinationVmAndMemAttrList, 0, sizeof (pACDestinationVmAndMemAttrList));
  value         = 0;
  pSourceVmList = src_vm;
  memset (&pMappings, 0, sizeof (pMappings));
  if (ch_size) {
    ret = 88;
    while (1) {
      dstVMCnt = subsysptr[(uint8)value].dstVMCnt;
      if (dstVMCnt > 4) {
        break;
      }

      if (dstVMCnt) {
        value2 = 0;
        do {
          value3                                         = (uint8)value2++;
          u_permissions                                  = (char *)&subsysptr[(uint8)value] + 4 * (uint32)value3;
          ac_destination_vm_and_mem_attr                 = &pACDestinationVmAndMemAttrList[value3];
          src_vmid                                       = *((_DWORD *)u_permissions + 4);
          LODWORD (u_permissions)                        = *((_DWORD *)u_permissions + 8);
          ac_destination_vm_and_mem_attr->eShareability  = AC_MEMORY_SHAREABLE_INNER;
          ac_destination_vm_and_mem_attr->eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
          ac_destination_vm_and_mem_attr->uCtxSize       = 0;
          ac_destination_vm_and_mem_attr->ctx            = 0;
          ac_destination_vm_and_mem_attr->eDestinationVm = src_vmid;
          ac_destination_vm_and_mem_attr->uPermissions   = (uint32)u_permissions;
        } while (dstVMCnt > (uint8)value2);
      }

      actz_subsys_channel   = &subsysptr[(uint8)value];
      IPAaddr               = actz_subsys_channel->IPAaddr;
      IPAsize               = actz_subsys_channel->IPAsize;
      pMappings.uInputAddr  = IPAaddr;
      pMappings.uOutputAddr = IPAaddr;
      pMappings.uSize       = IPAsize;
      map_attr              = ACMapMemoryRangeExt (pACDestinationVmAndMemAttrList, dstVMCnt, &pSourceVmList, 1u, &pMappings, 1u);
      if (map_attr) {
        ret = map_attr;
        break;
      }

      value = (uint8)(value + 1);
      if (value >= ch_size) {
        goto LABEL_9;
      }
    }
  } else {
LABEL_9:
    ret = 0;
  }

  *rsp_idx = value;
  return ret;
}

// Original: 0x85733948
int
ACMapMemoryRangeExt (
  ACDestinationVmAndMemAttrType  *pACDestinationVmAndMemAttrList,
  uint32                         uNumDestinationVmAndMemAttr,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  ACMapAddrType                  *pMappings,
  uint32                         uNumMappings
  )
{
  int                            acSmmuMapMemoryRange;
  hyp_memprot_dstVM_perm_info_t  *acAllocateMemory;
  int64                          value;
  uint64                         *p_ctx;
  uint64                         *ptr;
  int                            value2;
  int                            value3;
  uint64                         value4;
  int                            value5;
  int64                          value6;
  char                           *acAllocateMemory2;
  int64                          value7;
  uint64                         *p_uInputAddr;
  _BYTE                          *ptr2;
  uint64                         value8;
  _BYTE                          *ptr3;
  uint64                         value9;
  char                           bYTE3;
  char                           bYTE2;
  _BYTE                          *ptr4;
  _BYTE                          *ptr5;
  int64                          value10;
  _BYTE                          *ptr6;
  uint64                         *acAllocateMemory3;
  uint64                         *s;
  int64                          value11;
  uint64                         *p_uOutputAddr;
  uint64                         *ptr7;
  uint64                         value12;
  ACDestinationAttrType          *acAllocateMemory4;
  ACDestinationAttrType          *s2;
  int64                          value13;
  ACMemoryAttributesType         *p_eMemAttributes;
  ACMemoryAttributesType         *acMemoryAttributes;
  ACMemoryAttributesType         acMemoryAttributes2;
  int                            value14;
  ACDestinationAttrType          *pDestinationAttrInfo;
  uint64                         *ptr8;
  uint64                         n;
  uint64                         n2;
  hyp_memprot_ipa_info_t         *pIPAinfo;
  hyp_memprot_dstVM_perm_info_t  *s3;

  acSmmuMapMemoryRange = 64;
  if (pACDestinationVmAndMemAttrList) {
    if (pSourceVmList) {
      if (pMappings) {
        acSmmuMapMemoryRange = 1;
        if (uNumDestinationVmAndMemAttr) {
          if (uNumSourceVm && uNumMappings) {
            acAllocateMemory = (hyp_memprot_dstVM_perm_info_t *)ACAllocateMemory (24LL * uNumDestinationVmAndMemAttr);
            if (acAllocateMemory) {
              value = 0;
              s3    = acAllocateMemory;
              p_ctx = &acAllocateMemory->ctx;
              ptr   = &pACDestinationVmAndMemAttrList->ctx;
              do {
                value2 = *((_DWORD *)ptr - 4);
                value3 = *((_DWORD *)ptr - 3);
                value4 = *ptr;
                ++value;
                value5                 = *((_DWORD *)ptr + 2);
                ptr                   += 4;
                *((_DWORD *)p_ctx - 2) = value2;
                *((_DWORD *)p_ctx - 1) = value3;
                *p_ctx                 = value4;
                *((_DWORD *)p_ctx + 2) = value5;
                p_ctx                 += 3;
              } while (value != uNumDestinationVmAndMemAttr);

              value6            = uNumMappings;
              n                 = 16LL * uNumMappings;
              acAllocateMemory2 = (char *)ACAllocateMemory (n);
              n2                = 24LL * uNumDestinationVmAndMemAttr;
              pIPAinfo          = (hyp_memprot_ipa_info_t *)acAllocateMemory2;
              if (acAllocateMemory2) {
                value7       = 0;
                p_uInputAddr = &pMappings->uInputAddr;
                ptr2         = acAllocateMemory2 + 8;
                do {
                  value8 = *p_uInputAddr;
                  ptr3   = ptr2 + 16;
                  ++value7;
                  value9        = *p_uInputAddr >> 40;
                  bYTE3         = BYTE3 (*p_uInputAddr);
                  bYTE2         = BYTE2 (*p_uInputAddr);
                  *(ptr2 - 8)   = *p_uInputAddr;
                  ptr4          = ptr2 - 8;
                  *(ptr2 - 3)   = value9;
                  ptr4[3]       = bYTE3;
                  ptr4[2]       = bYTE2;
                  *(ptr2 - 7)   = BYTE1 (value8);
                  ptr4[4]       = BYTE4 (value8);
                  ptr5          = ptr2 - 4;
                  ptr5[2]       = BYTE6 (value8);
                  value10       = *(p_uInputAddr - 1);
                  p_uInputAddr += 3;
                  *ptr2         = value10;
                  ptr2[5]       = BYTE5 (value10);
                  ptr2[3]       = BYTE3 (value10);
                  ptr2[2]       = BYTE2 (value10);
                  ptr2[1]       = BYTE1 (value10);
                  ptr2[4]       = BYTE4 (value10);
                  ptr6          = ptr2 + 4;
                  ptr6[3]       = HIBYTE (value10);
                  ptr6[2]       = BYTE6 (value10);
                  ptr2          = ptr3;
                  ptr5[3]       = HIBYTE (value8);
                } while (value7 != uNumMappings);

                acAllocateMemory3 = (uint64 *)ACAllocateMemory (8LL * uNumMappings);
                s                 = acAllocateMemory3;
                if (acAllocateMemory3) {
                  value11       = 0;
                  p_uOutputAddr = &pMappings->uOutputAddr;
                  ptr7          = acAllocateMemory3;
                  do {
                    value12        = *p_uOutputAddr;
                    p_uOutputAddr += 3;
                    ++value11;
                    *ptr7++ = value12;
                  } while (value11 != uNumMappings);

                  acAllocateMemory4 = (ACDestinationAttrType *)ACAllocateMemory (8LL * uNumDestinationVmAndMemAttr);
                  s2                = acAllocateMemory4;
                  if (acAllocateMemory4) {
                    value13            = 0;
                    p_eMemAttributes   = &pACDestinationVmAndMemAttrList->eMemAttributes;
                    acMemoryAttributes = &acAllocateMemory4->eMemAttributes;
                    do {
                      value14             = *((_DWORD *)p_eMemAttributes - 1);
                      acMemoryAttributes2 = *p_eMemAttributes;
                      ++value13;
                      p_eMemAttributes                   += 8;
                      *((_DWORD *)acMemoryAttributes - 1) = value14;
                      *acMemoryAttributes                 = acMemoryAttributes2;
                      acMemoryAttributes                 += 2;
                    } while (value13 != uNumDestinationVmAndMemAttr);

                    hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
                    acSmmuMapMemoryRange = ACSmmuMapMemoryRange (
                                             s3,
                                             uNumDestinationVmAndMemAttr,
                                             (uint32 *)pSourceVmList,
                                             uNumSourceVm,
                                             pIPAinfo,
                                             uNumMappings,
                                             s,
                                             s2
                                             );
                    hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
                    pDestinationAttrInfo = s2;
                  } else {
                    pDestinationAttrInfo = 0;
                    acSmmuMapMemoryRange = 29;
                  }

                  ptr8 = s;
                } else {
                  s2                   = 0;
                  pDestinationAttrInfo = 0;
                  ptr8                 = 0;
                  acSmmuMapMemoryRange = 29;
                }
              } else {
                s2                   = 0;
                pDestinationAttrInfo = 0;
                s                    = 0;
                ptr8                 = 0;
                acSmmuMapMemoryRange = 29;
              }

              memset (s3, 0, n2);
              uACHypMemFreeSize += n2;
              hyp_free (s3);
              if (pIPAinfo) {
                memset (pIPAinfo, 0, n);
                uACHypMemFreeSize += n;
                hyp_free (pIPAinfo);
              }

              if (ptr8) {
                memset (s, 0, 8 * value6);
                uACHypMemFreeSize += 8 * value6;
                hyp_free (s);
              }

              if (pDestinationAttrInfo) {
                memset (s2, 0, 8LL * uNumDestinationVmAndMemAttr);
                uACHypMemFreeSize += 8LL * uNumDestinationVmAndMemAttr;
                hyp_free (s2);
              }
            } else {
              return 29;
            }
          }
        }
      }
    }
  }

  return acSmmuMapMemoryRange;
}

// Original: 0x85733c78
int
ACSubsysSecureChannelInit (
  void
  )
{
  int     acSubsysChannelCreation;
  uint32  rsp_idx;

  rsp_idx                 = 0;
  acSubsysChannelCreation = ACSubsysChannelCreation (3u, ACTZSecChannels, ACTZSecChannelLength, &rsp_idx);
  if (acSubsysChannelCreation) {
    hyp_log (3u, "Failed to map TZ-subsys secure channel subsysID:%x ", (uint32)&ACTZSecChannels[rsp_idx] + 16);
  }

  return acSubsysChannelCreation;
}

// Original: 0x85733d0c
int
ACStaticConfigInit (
  void
  )
{
  uint32             dwVal;
  int                result;
  uint32             return_value;
  uint32             uStatic_aperture_size_auto;
  uint32             uStatic_aperture_size;
  void               *p_aperture_groups_auto;
  void               *aperture_groups;
  bool32             ns;
  DALSYSPropertyVar  pDALPropVar;
  DevCfgMemAddr      hPropAC[2];

  p_aperture_groups_auto     = 0;
  aperture_groups            = 0;
  uStatic_aperture_size_auto = 0;
  uStatic_aperture_size      = 0;
  if (ACSmmuIsDeviceNonSecure (&ns)) {
    dwVal = 0;
    ns    = 0;
  } else if (  !ns
            || DALSYS_GetDALPropertyHandleStrEx ("/ac/smmu", hPropAC, DEVCFG_PROP_INFO_OEM)
            && DALSYS_GetDALPropertyHandleStr ("/ac/smmu", hPropAC))
  {
    dwVal = 0;
  } else if (DALSYS_GetPropertyValue (hPropAC, "disable_smmu_ac", 0, &pDALPropVar)) {
    dwVal = 0;
  } else {
    dwVal = pDALPropVar.Val.dwVal;
  }

  AcSmmuTargetApertureUpdate (&aperture_groups, &uStatic_aperture_size);
  result = ACSmmuStaticConfigInit (dwVal, aperture_groups, uStatic_aperture_size);
  if (!result) {
    if (  DALSYS_GetDALPropertyHandleStrEx ("/ac/autosmmuconfig", hPropAC, DEVCFG_PROP_INFO_OEM)
       && DALSYS_GetDALPropertyHandleStr ("/ac/autosmmuconfig", hPropAC)
       || DALSYS_GetPropertyValue (hPropAC, "smmu_policy_custom_enable", 0, &pDALPropVar))
    {
      AcSmmuAutoTargetApertureUpdate (&p_aperture_groups_auto, &uStatic_aperture_size_auto);
    } else {
      return_value = pDALPropVar.Val.dwVal;
      AcSmmuAutoTargetApertureUpdate (&p_aperture_groups_auto, &uStatic_aperture_size_auto);
      if (return_value == 1) {
        result = ACSmmuStaticConfigAutoCustom (dwVal, (aperture *)p_aperture_groups_auto, uStatic_aperture_size_auto);
        if (result) {
          return result;
        }
      }
    }

    smem_init_partitions ();
    result = ACSubsysSecureChannelInit ();
    if (!result) {
      result = bam_ac_init ();
      if (!result) {
        result = aop_accesscontrol_init ();
        if (!result) {
          result = hyp_blsp_initaccess ();
          if (!result) {
            result = ACSmmuTargetSpecificApertureConfiguration ();
            if (!result) {
              hyp_mutex_init (&gAcMutex);
              return 0;
            }
          }
        }
      }
    }
  }

  return result;
}

// Original: 0x85733eb0
AC_ERROR_CODE
ACCheckIfVMsOwnTheRegion (
  hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                         uNumVms,
  ACMapAddrType                  *attr,
  bool32                         bExternalFlag
  )
{
  AC_ERROR_CODE  status;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  status = ACSmmuCheckIfVMsOwnTheRegion (pVMList, uNumVms, attr, bExternalFlag);
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return status;
}

// Original: 0x85733f24
AC_ERROR_CODE
ACHlosMapMemoryRange (
  ACMapAddrType  *pMappings,
  uint32         uNumMappings,
  uint32         uPerm
  )
{
  AC_ERROR_CODE  status;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  status = ACSmmuHlosMapMemoryRange (pMappings, uNumMappings, uPerm);
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return status;
}

// Original: 0x85733f80
int
ACMapMemoryRange (
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  uint32                         *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_ipa_info_t         *pIPAinfo,
  uint32                         uNumMappings
  )
{
  uint64_t  Mask;
  uint64_t  uWriteVmMask;
  uint64    uReadVmMask;
  uint8     *p_IPAsize;
  int       acSmmuMapMemoryRange;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  Mask         = ACConvertVmlistToReadMask (pDestinationVMList, uNumDestinationVm);
  uWriteVmMask = ACConvertVmlistToWriteMask (pDestinationVMList, uNumDestinationVm);
  if (uNumMappings) {
    uReadVmMask          = 0;
    p_IPAsize            = (uint8 *)&pIPAinfo->IPAsize;
    acSmmuMapMemoryRange = 107;
    while (ACLockedRegionsPermissionsAllowed (
             *(p_IPAsize - 8)
             | (uint16)(*(p_IPAsize - 7) << 8)
             | ((uint16)(*(p_IPAsize - 6) | (*(p_IPAsize - 5) << 8)) << 16)
             | ((uint64)((uint16)(*(p_IPAsize - 4) | (*(p_IPAsize - 3) << 8))
                         | ((uint16)(*(p_IPAsize - 2) | (*(p_IPAsize - 1) << 8)) << 16)) << 32),
             *p_IPAsize
             | (uint16)(p_IPAsize[1] << 8)
             | ((uint16)(p_IPAsize[2] | (p_IPAsize[3] << 8)) << 16)
             | ((uint64)((uint16)(p_IPAsize[4] | (p_IPAsize[5] << 8))
                         | ((uint16)(p_IPAsize[6] | (p_IPAsize[7] << 8)) << 16)) << 32),
             Mask,
             uWriteVmMask
             ) == AC_SUCCESS)
    {
      ++uReadVmMask;
      p_IPAsize += 16;
      if (uReadVmMask >= uNumMappings) {
        goto LABEL_5;
      }
    }
  } else {
LABEL_5:
    acSmmuMapMemoryRange = ACSmmuMapMemoryRange (
                             pDestinationVMList,
                             uNumDestinationVm,
                             pSourceVmList,
                             uNumSourceVm,
                             pIPAinfo,
                             uNumMappings,
                             0,
                             0
                             );
  }

  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return acSmmuMapMemoryRange;
}

// Original: 0x857340f0
int
ACMarkMemoryAsSHMBridge (
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  ACMapAddrType                  *pMappings,
  uint64                         uHandle,
  ACVirtualMachineId             eCallerVmId
  )
{
  int  acSmmuAddToSharedMemoryTable;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  acSmmuAddToSharedMemoryTable = ACSmmuAddToSharedMemoryTable (pDestinationVMList, uNumDestinationVm, pMappings, uHandle, eCallerVmId);
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return acSmmuAddToSharedMemoryTable;
}

// Original: 0x85734164
int
ACHypDeleteSHMBridge (
  uint64              uHandle,
  ACVirtualMachineId  eCallerVmId
  )
{
  int  acSmmuRemoveVMOwnershipFromSharedMemoryTable;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  acSmmuRemoveVMOwnershipFromSharedMemoryTable = ACSmmuRemoveVMOwnershipFromSharedMemoryTable (uHandle, eCallerVmId, AC_VM_TZ);
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return acSmmuRemoveVMOwnershipFromSharedMemoryTable;
}

// Original: 0x857341bc
void *
ACAllocateMemory (
  uint64  uSize
  )
{
  if (HIDWORD (uSize)) {
    hyp_log (3u, "AC malloc parameter size more than 32 bits");
    return 0;
  } else {
    uACHypMemAllocSize += uSize;
    return hyp_malloc (uSize);
  }
}

// Original: 0x857341fc
void
ACFreeMemory (
  void    *pNode,
  uint64  uSize
  )
{
  memset (pNode, 0, uSize);
  uACHypMemFreeSize += uSize;
  hyp_free (pNode);
}

/**
  TRUE when every SID in the list is on the target SID whitelist. An empty
  list is always valid.

  The whitelist and its count are read as 32-bit values, as in stock.

  Original: 0x8573423c
**/
bool32
ACValidateSid (
  uint32  *pSIDList,
  uint32  uNumSIDs
  )
{
  uint32   sid_idx;
  uint32   wl_idx;
  boolean  found;

  if (uNumSIDs == 0) {
    return TRUE;
  }

  for (sid_idx = 0; sid_idx < uNumSIDs; sid_idx++) {
    found = FALSE;
    for (wl_idx = 0; wl_idx < uSidWhitelistCount; wl_idx++) {
      if (pSIDList[sid_idx] == sidWhitelist[wl_idx]) {
        found = TRUE;
        break;
      }
    }

    if (!found) {
      return FALSE;
    }
  }

  return TRUE;
}

// Original: 0x857342b0
int
ACMapSidToVM (
  SMMU_Instance_e_type  uSmmuInstance,
  uint32                *pSIDList,
  uint32                uNumSIDs,
  ACVirtualMachineId    uDestinationVm
  )
{
  int  ret;
  int  ret2;

  hyp_mutex_lock ((uint32 *)&gAcMutex.lock);
  if (ACValidateSid (pSIDList, uNumSIDs)) {
    if (uDestinationVm != AC_VM_TZ) {
      if (!SMMU_SetDynamicSID2VMID (uSmmuInstance, pSIDList, uNumSIDs, uDestinationVm)) {
        ret2 = 0;
        goto LABEL_10;
      }

      goto LABEL_8;
    }

    ret  = SMMU_SetDynamicSID2VMID (uSmmuInstance, pSIDList, uNumSIDs, AC_VM_UNMAPPED);
    ret2 = 0;
    if (ret && (ret != 41)) {
LABEL_8:
      ret2 = 49;
    }
  } else {
    ret2 = 50;
  }

LABEL_10:
  hyp_mutex_unlock ((uint32 *)&gAcMutex.lock);
  return ret2;
}

// Original: 0x85734368
void
ACFatalError (
  AC_ERROR_CODE  eError
  )
{
  hyp_log (4u, "Hyp Fatal from AC %x", eError);
}

// Original: 0x85734380
void
ACGetLogIndex (
  void
  )
{
  uint32  value;

  hyp_mutex_lock ((uint32 *)&gAcLogMutex.lock);
  if (ACLogHistoryInfoIdx + 1 <= 0xF) {
    value = ACLogHistoryInfoIdx + 1;
  } else {
    value = 0;
  }

  ACLogHistoryInfoIdx = value;
  memset (&ACLogHistoryInfo[value], 0, sizeof (ACLogHistory));
  hyp_mutex_unlock ((uint32 *)&gAcLogMutex.lock);
}

// Original: 0x857343e0
void
ACLogTimeStamp (
  ACSmmuTimeStampLocaiton  eType
  )
{
  switch (eType) {
    case AC_HYP_ASSIGN_ENTRY:
      ACGetLogIndex ();
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_entry = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_HYP_ASSIGN_BEFORE_MAP_AND_COPY_AND_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAc_hyp_assign_before_map_and_copy_and_unmap = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_HYP_ASSIGN_AFTER_MAP_AND_COPY_AND_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAc_hyp_assign_after_map_and_copy_and_unmap = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_HYP_ASSIGN_BEFOREAC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_beforeAC = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_AFTER_VALIDATIONS:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_validations = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_BEFORE_TZ_ASSIGN:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_TZ_assign = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_AFTER_TZ_ASSIGN:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_TZ_assign = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_BEFORE_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_unmap = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_AFTER_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_unmap = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_BEFORE_MAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_map = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_AFTER_MAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_map = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_HYP_ASSIGN_AFTERAC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_afterAC = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_HYP_ASSIGN_EXIT:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_exit = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_BEFORE_SMC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_smc = (*(volatile uint32 *)0x17C23000ULL);
      break;
    case AC_AC_AFTER_SMC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_smc = (*(volatile uint32 *)0x17C23000ULL);
      break;
    default:
      return;
  }
}

/**
  Move an IO device's register regions (and external SIDs) from a set of
  source VMs to a set of destination VMs, each with its own permissions.

  The regions are unmapped from the SMMU stage 2 of every source VM, the
  device's external SIDs are moved to the first destination VM, and the
  regions are then mapped into each destination VM. AC_VM_UNMAPPED entries
  are skipped.

  @param[in] sDeviceName       Device name in the AC device table.
  @param[in] pSourceVmList     Source VMs.
  @param[in] uNumSource        Number of source VMs (1..47).
  @param[in] pDestVMlist       Destination VMs and permissions.
  @param[in] uNumDestinations  Number of destination VMs (1..47). Devices
                               with external SIDs take one destination only.

  @return An AC_ERROR_CODE.

  Original: 0x85734638
**/
int
ACIODeviceAssignMultipleDest (
  const char                     *sDeviceName,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSource,
  hyp_memprot_dstVM_perm_info_t  *pDestVMlist,
  uint32                         uNumDestinations
  )
{
  //
  // Stock reserves room for 10 regions per device (pMapAttr[10],
  // pUnmapAttr[10]); the SDM1000 device table uses at most 4.
  //
  #define AC_IO_DEVICE_MAX_MAPPINGS  10

  ACMapAttributesType    pMapAttr[AC_IO_DEVICE_MAX_MAPPINGS];
  ACUnmapAttributesType  pUnmapAttr[AC_IO_DEVICE_MAX_MAPPINGS];
  ACDeviceInfo           *pDeviceInfo;
  int                    eRetVal;
  uint32                 uNumMappings;
  uint32                 uNumExternalSids;
  ACVirtualMachineId     eSourceVm;
  ACVirtualMachineId     eDestVm;
  uint32                 i;
  uint32                 j;

  pDeviceInfo = NULL;

  if ((pSourceVmList == NULL) || (pDestVMlist == NULL)) {
    return AC_ERR_NULL_POINTER;
  }

  if (sDeviceName == NULL) {
    return AC_ERR_INCORRECT_DEVICE;
  }

  if ((uNumSource - 1 > AC_VM_AUDIO_MDF - 1) || (uNumDestinations - 1 > AC_VM_AUDIO_MDF - 1)) {
    return AC_ERR_DST_NUM_INVALID;
  }

  for (i = 0; i < uNumSource; i++) {
    if (pSourceVmList[i] > AC_VM_AUDIO_MDF) {
      return AC_ERR_INCORRECT_VM;
    }
  }

  for (i = 0; i < uNumDestinations; i++) {
    if (pDestVMlist[i].dstVM > AC_VM_AUDIO_MDF) {
      return AC_ERR_INCORRECT_VM;
    }
  }

  if (ACGetDeviceInfo (sDeviceName, &pDeviceInfo)) {
    return AC_ERR_DEVICE_NOT_FOUND;
  }

  uNumMappings     = pDeviceInfo->uNumMappings;
  uNumExternalSids = pDeviceInfo->uNumExternalSids;

  //
  // External SIDs can only belong to one VM.
  //
  if ((uNumDestinations >= 2) && (uNumExternalSids != 0)) {
    return AC_ERR_USECASE_NOT_SUPPORTED;
  }

  //
  // Stock does not check uNumMappings against the array size. The device
  // table is static target data, and no SDM1000 device has more than 4
  // regions (see ACStaticConfig.c).
  //
  _Static_assert (AC_IO_DEVICE_MAX_MAPPINGS >= 4, "largest SDM1000 device");

  //
  // Build the unmap and map lists once. Permissions are filled in per
  // destination below.
  //
  for (j = 0; j < uNumMappings; j++) {
    pUnmapAttr[j].uSize      = pDeviceInfo->pMappings[j].uMemorySize;
    pUnmapAttr[j].uInputAddr = pDeviceInfo->pMappings[j].uMemoryStart;

    pMapAttr[j].uSize          = pDeviceInfo->pMappings[j].uMemorySize;
    pMapAttr[j].uInputAddr     = pDeviceInfo->pMappings[j].uMemoryStart;
    pMapAttr[j].uOutputAddr    = pDeviceInfo->pMappings[j].uMemoryStart;
    pMapAttr[j].eShareability  = AC_MEMORY_SHAREABLE_NONE;
    pMapAttr[j].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  }

  //
  // Take the device away from its current owners.
  //
  if (uNumExternalSids != 0) {
    eRetVal = ACMapSidToVM (pDeviceInfo->eSmmuInstance, pDeviceInfo->pExternalSidList, uNumExternalSids, AC_VM_UNMAPPED);
    if (eRetVal != AC_SUCCESS) {
      return eRetVal;
    }
  }

  for (i = 0; i < uNumSource; i++) {
    eSourceVm = pSourceVmList[i];
    if ((uNumMappings != 0) && (eSourceVm != AC_VM_UNMAPPED)) {
      eRetVal = ACSmmuUnmapIoRange (eSourceVm, pUnmapAttr, uNumMappings);
      if (eRetVal != AC_SUCCESS) {
        return eRetVal;
      }
    }
  }

  //
  // Give it to the new owners.
  //
  if ((uNumExternalSids != 0) && (pDestVMlist[0].dstVM != AC_VM_UNMAPPED)) {
    eRetVal = ACMapSidToVM (
                pDeviceInfo->eSmmuInstance,
                pDeviceInfo->pExternalSidList,
                uNumExternalSids,
                (ACVirtualMachineId)pDestVMlist[0].dstVM
                );
    if (eRetVal != AC_SUCCESS) {
      return eRetVal;
    }
  }

  if (uNumMappings == 0) {
    return AC_SUCCESS;
  }

  eRetVal = AC_SUCCESS;
  for (i = 0; i < uNumDestinations; i++) {
    for (j = 0; j < uNumMappings; j++) {
      pMapAttr[j].uPermissions = pDestVMlist[i].dstVMperm;
    }

    eDestVm = (ACVirtualMachineId)pDestVMlist[i].dstVM;
    if (eDestVm != AC_VM_UNMAPPED) {
      eRetVal = ACSmmuMapIoRange (eDestVm, pMapAttr, uNumMappings);
      if (eRetVal != AC_SUCCESS) {
        break;
      }
    }
  }

  return eRetVal;

  #undef AC_IO_DEVICE_MAX_MAPPINGS
}

// Original: 0x857348a8
int
ACIODeviceAssign (
  const char          *sDeviceName,
  ACVirtualMachineId  uSourceVm,
  ACVirtualMachineId  uDestinationVm
  )
{
  hyp_memprot_dstVM_perm_info_t  pDestVMlist;
  ACVirtualMachineId             uSourceVma;

  uSourceVma            = uSourceVm;
  pDestVMlist.dstVM     = uDestinationVm;
  pDestVMlist.dstVMperm = 6;
  pDestVMlist.ctx       = 0;
  pDestVMlist.ctxsize   = 0;
  return ACIODeviceAssignMultipleDest (sDeviceName, &uSourceVma, 1u, &pDestVMlist, 1u);
}

// Original: 0x85734910
int
ACResetSharedChannel (
  ACVirtualMachineId  uChannelVm
  )
{
  uint64                value;
  ACTZSubsysSecChannel  *actzSecChannels;
  uint32                dstVMCnt;
  uint32                value2;
  uint32                *dstVM;
  uint64_t              IPAsize;
  int                   result;
  VMMapAttr_t           vm_map_attr;

  *(_QWORD *) &vm_map_attr.perm = 0x300000006LL;
  vm_map_attr.cacheAttr         = VM_CACHE_OUTER_WT_INNER_WT;
  if (ACTZSecChannelLength) {
    value           = 0;
    actzSecChannels = ACTZSecChannels;
    while (1) {
      dstVMCnt = actzSecChannels->dstVMCnt;
      if (dstVMCnt) {
        break;
      }

LABEL_7:
      ++value;
      ++actzSecChannels;
      if (value >= ACTZSecChannelLength) {
        goto LABEL_8;
      }
    }

    value2 = 0;
    dstVM  = actzSecChannels->dstVM;
    while (*dstVM != uChannelVm) {
      ++value2;
      ++dstVM;
      if (value2 >= dstVMCnt) {
        goto LABEL_7;
      }
    }

    IPAsize                = actzSecChannels->IPAsize;
    vm_map_attr.inputAddr  = actzSecChannels->IPAaddr;
    vm_map_attr.outputAddr = vm_map_attr.inputAddr;
    vm_map_attr.size       = IPAsize;
    if (VMMap (AC_VM_HYP, &vm_map_attr)) {
      hyp_log (3u, "%s Channel VMMap Failed.", "ACResetSharedChannel");
    } else {
      memset (actzSecChannels->IPAaddr, 0, actzSecChannels->IPAsize);
      result = VMUnmap (AC_VM_HYP, actzSecChannels->IPAaddr, actzSecChannels->IPAsize);
      if (!result) {
        return result;
      }

      hyp_log (3u, "%s Channel VMUnmap Failed.", "ACResetSharedChannel");
    }
  } else {
LABEL_8:
    hyp_log (3u, "%s Channel not found.", "ACResetSharedChannel");
  }

  return 1;
}
