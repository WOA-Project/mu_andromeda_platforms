/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/components/smmu/ACSmmu.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static AC_ERROR_CODE
ACSmmuAperturePolicyCommit (
  aperture  *p_aperture_group,
  uint32    uApertureVMCount
  );

static AC_ERROR_CODE
ACSmmuUnmapIfValidIORange (
  ACVirtualMachineId  eVM,
  uint64              uInputAddr,
  uint64              uSize
  );

static bool32
ACSmmuValidateVmsInMemoryList (
  ACMemoryInfoType    *pMemoryListHead,
  ACVirtualMachineId  *pSourceVmList,
  uint32              uNumSourceVm
  );

static ACSmmuCfgType
ACSmmuGetVmCfgType (
  ACVirtualMachineId  eVm
  );

static ACVirtualMachineId
ACSharedVMConversion (
  ACVirtualMachineId  eVM
  );

static AC_ERROR_CODE
ACSmmuGetOutPutAddress (
  ACVirtualMachineId  eVm,
  uint64              uInputAddr,
  uint64              uSize,
  uint64              *pOutputAddr
  );

static int
ACSmmuUnmapAndUpdateListExt (
  ACRulesInfo                    *pRuleInfo,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm
  );

static int
ACSmmuTZAssignExt (
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  uint64                         *pOutPutAddresses
  );

static int
ACSmmuMapAndUpdateListExt (
  ACRulesInfo                    *pRuleInfo,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  uint64                         *pOutPutAddresses,
  ACDestinationAttrType          *pDestinationAttrInfo
  );

static AC_ERROR_CODE
ACGetVMPermsFromList (
  ACMemoryInfoType  *MemoryList,
  ACMemoryVmInfo    *pVMInfo,
  ACStatusTypeId    eStatus,
  uint32            uVMInfoSize,
  uint32            *uEntryCount
  );

//
// Data
//
static int32             deviceIsNonSecure;
static ACMemoryInfoType  *pSharedMemoryTableHead;
static ACMemoryInfoType  *pHlosROMemoryTableHead;
static ACMemoryInfoType  *pSharedVMMemoryTableHead;
static ACMemoryInfoType  *pMasterSideMPUProtectedMemoryTableHead;
static ACMemoryInfoType  *pHlosUnmappedMemoryTableHead;

/* 0x85772180 HYP_RW */
static int32  deviceIsNonSecure = -1;

/* 0x858beda8 HYP_ZI */
static ACMemoryInfoType  *pSharedMemoryTableHead;

/* 0x858bedb0 HYP_ZI */
static ACMemoryInfoType  *pHlosROMemoryTableHead;

/* 0x858bedb8 HYP_ZI */
static ACMemoryInfoType  *pSharedVMMemoryTableHead;

/* 0x858bedc0 HYP_ZI */
static ACMemoryInfoType  *pMasterSideMPUProtectedMemoryTableHead;

/* 0x858bedc8 HYP_ZI */
static ACMemoryInfoType  *pHlosUnmappedMemoryTableHead;

//
// Data without debug information (types and values recovered from the image)
//

//
// Code
//

// Original: 0x85735220
bool32
IsACVMTypeSmmu (
  ACVirtualMachineId  vm
  )
{
  return ACTypeIs (vm, AC_SMMU) || ACTypeIs (vm, AC_SMMU_NO_INIT) || ACTypeIs (vm, AC_SMMU_NO_ATTACH) != 0;
}

// Original: 0x85735274
void *
ACSmmuGetSharedMemoryTable (
  void
  )
{
  return pSharedMemoryTableHead;
}

// Original: 0x85735280
AC_ERROR_CODE
ACSmmuUpdateDefaultAttr (
  ACMapAttributesType  *pAttr
  )
{
  AC_ERROR_CODE           result;
  ACMemoryAttributesType  uStatus;
  uint32                  pRetVal;

  if (pAttr->eShareability == AC_MEMORY_SHAREABLE_NONE) {
    result = ACIsDeviceMemoryRange (pAttr->uOutputAddr, pAttr->uSize, &pRetVal);
    if (result) {
      return result;
    }

    if (pRetVal > 1) {
      return AC_ERR_OVERLAPPING_MEMORY;
    }

    pAttr->eShareability = AC_MEMORY_SHAREABLE_NONE;
  }

  if (pAttr->eMemAttributes != AC_CACHE_OUTER_WB_INNER_WB) {
    return AC_SUCCESS;
  }

  result = ACIsDeviceMemoryRange (pAttr->uOutputAddr, pAttr->uSize, &pRetVal);
  if (result) {
    return result;
  }

  if (pRetVal == 1) {
    uStatus = AC_CACHE_OUTER_WB_INNER_WB;
    goto LABEL_13;
  }

  if (pRetVal) {
    return AC_ERR_OVERLAPPING_MEMORY;
  }

  uStatus = AC_CACHE_DEVICE_nGnRE;
LABEL_13:
  pAttr->eMemAttributes = uStatus;
  return AC_SUCCESS;
}

// Original: 0x8573534c
AC_ERROR_CODE
ACSmmuIsDeviceNonSecure (
  bool32  *ns
  )
{
  int32  rsp;
  int32  int322[6];

  rsp = deviceIsNonSecure;
  if (deviceIsNonSecure != -1) {
    goto LABEL_2;
  }

  if (!hyp_make_smc (0x2000310u, 0x80000000, 0x7FFFFFFFu, 1u, 1u, int322)) {
    rsp               = int322[0];
    deviceIsNonSecure = int322[0];
LABEL_2:
    *ns = rsp != 0;
    return AC_SUCCESS;
  }

  hyp_log (3u, "IsDeviceNonSecure failed\n");
  return AC_FAILURE;
}

// Original: 0x857353fc
int
ACSmmuStaticConfigAutoCustom (
  uint32    uSmmuDisable,
  aperture  *p_aperture_groups_auto,
  uint32    uStatic_aperture_size_auto
  )
{
  AC_ERROR_CODE       status;
  int64               value;
  ACVirtualMachineId  *p_eVM;
  ACVirtualMachineId  vmid;

  if (uSmmuDisable) {
    return 0;
  }

  status = ACSmmuAperturePolicyCommit (p_aperture_groups_auto, uStatic_aperture_size_auto);
  if (uStatic_aperture_size_auto) {
    value = 0;
    p_eVM = &p_aperture_groups_auto->eVM;
    do {
      vmid   = *p_eVM;
      p_eVM += 6;
      VMCommitMappings (vmid);
      ++value;
    } while (value != uStatic_aperture_size_auto);
  }

  return status;
}

// Original: 0x85735468
AC_ERROR_CODE
ACSmmuAperturePolicyCommit (
  aperture  *p_aperture_group,
  uint32    uApertureVMCount
  )
{
  int64                      value;
  uint64                     value2;
  const ACMapAttributesType  **i;
  uint64                     value3;
  int64                      s;
  uint64                     value4;
  ACVirtualMachineId         eVm;
  AC_ERROR_CODE              result;
  ACMapAttributesType        attr;

  if (!uApertureVMCount) {
    return AC_SUCCESS;
  }

  value  = 0;
  value2 = uApertureVMCount;
  for (i = &p_aperture_group->aperture; ; i += 3) {
    value3 = *((uint32 *)i - 2);
    if ((_DWORD)value3) {
      break;
    }

LABEL_10:
    if (++value >= value2) {
      return AC_SUCCESS;
    }
  }

  s      = (int64)*i;
  value4 = 0;
  eVm    = *((_DWORD *)i + 2);
  while (1) {
    if (ACTypeIs (eVm, AC_SMMU)) {
      memcpy ((int64)&attr, s, sizeof (attr));
      if (attr.uSize) {
        result = ACSmmuUpdateDefaultAttr (&attr);
        if (result) {
          return result;
        }

        if (VMMap_NoCommit (eVm, (const VMMapAttr_t *)&attr)) {
          return AC_ERR_VM_MAP_FAIL1;
        }
      }
    }

    ++value4;
    s += 40;
    if (value4 >= value3) {
      goto LABEL_10;
    }
  }
}

/**
  Map DDR into the HLOS stage-2 table (no commit).

  Every RAM partition, minus the static unmapRegions and the AOP regions, is
  mapped RWX write-back. The AOP regions are then mapped back RW uncached.

  Original: 0x8573555c
**/
int
ACSmmuMapDDRForHLOS (
  void
  )
{
  int                          result;
  uint32                       part;
  int32                        region;
  uint32                       idx;
  uint32                       aop_regions_count;
  hyp_memprot_ipa_info_t       *aop_regions;
  hyp_memprot_ipa_info_t       aop_region;
  uint32                       rampt_count;
  ACMapAttributesType          attr;
  ram_part_export_table_entry  rampt[33];

  __builtin_memset (rampt, 0, sizeof (rampt));
  rampt_count       = 0;
  aop_regions       = NULL;
  aop_regions_count = 0;
  aop_accesscontrol_get_regions (&aop_regions, &aop_regions_count);

  if (hypGetRamPartitionTable (rampt, ARRAY_SIZE (rampt), &rampt_count) || (rampt_count > ARRAY_SIZE (rampt))) {
    return 4;
  }

  for (part = 0; part < rampt_count; part++) {
    for (region = (int32)uUnmapRegionsCount - 1; region >= 0; region--) {
      if (hypExcludeRegionFromRamPartition (
            unmapRegions[region].uMemoryStart,
            (uint32)unmapRegions[region].uMemorySize,
            part,
            rampt,
            ARRAY_SIZE (rampt),
            &rampt_count
            ))
      {
        return 4;
      }
    }

    for (idx = 0; idx < aop_regions_count; idx++) {
      __builtin_memcpy (&aop_region, &aop_regions[idx], sizeof (aop_region));
      if (hypExcludeRegionFromRamPartition (
            aop_region.IPAaddr,
            (uint32)aop_region.IPAsize,
            part,
            rampt,
            ARRAY_SIZE (rampt),
            &rampt_count
            ))
      {
        return 4;
      }
    }

    if (rampt[part].length == 0) {
      continue;
    }

    attr.uSize          = rampt[part].length;
    attr.uInputAddr     = rampt[part].address;
    attr.uOutputAddr    = rampt[part].address;
    attr.uPermissions   = 7;
    attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
    attr.eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
    result              = ACSmmuUpdateDefaultAttr (&attr);
    if (result) {
      return result;
    }

    if (VMMap_NoCommit (AC_VM_HLOS, (const VMMapAttr_t *)&attr)) {
      return 5;
    }
  }

  for (idx = 0; idx < aop_regions_count; idx++) {
    __builtin_memcpy (&aop_region, &aop_regions[idx], sizeof (aop_region));
    attr.uSize          = aop_region.IPAsize;
    attr.uInputAddr     = aop_region.IPAaddr;
    attr.uOutputAddr    = aop_region.IPAaddr;
    attr.uPermissions   = 6;
    attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
    attr.eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
    result              = ACSmmuUpdateDefaultAttr (&attr);
    if (result) {
      return result;
    }

    if (VMMap_NoCommit (AC_VM_HLOS, (const VMMapAttr_t *)&attr)) {
      return 5;
    }
  }

  return 0;
}

/**
  Commit the pending mappings of every VM in the static aperture list.
**/
static void
ACSmmuCommitApertures (
  void    *aperture_groups,
  uint32  uStatic_aperture_size
  )
{
  uint32  i;

  for (i = 0; i < uStatic_aperture_size; i++) {
    VMCommitMappings (((aperture *)aperture_groups)[i].eVM);
  }
}

/**
  Create the stage-2 tables of every configured VM, commit the static
  apertures and HLOS DDR map, then enable (or, with SMMU disabled, bypass)
  translation for the SMMU VMs.

  Original: 0x85735868
**/
int
ACSmmuStaticConfigInit (
  uint32  uSmmuDisable,
  void    *aperture_groups,
  uint32  uStatic_aperture_size
  )
{
  uint32     i;
  int        status;
  ACVmidCfg  cfg;

  for (i = 0; i < uVmidCfgArrCount; i++) {
    memcpy (&cfg, &vmidCfgArr[i], sizeof (cfg));
    if (cfg.eVMType == AC_SMMU_NO_ATTACH) {
      //
      // Stock returns success here unless VMCreate reports E_NOT_SUPPORTED.
      //
      if (VMCreate (cfg.eVM, 0, &cfg.attr) != E_NOT_SUPPORTED) {
        return 0;
      }
    } else if (cfg.eVMType == AC_SMMU) {
      if (VMCreate (cfg.eVM, 0, &cfg.attr)) {
        status = 2;
        goto CommitApertures;
      }
    }
  }

  status = ACSmmuAperturePolicyCommit ((aperture *)aperture_groups, uStatic_aperture_size);
  if (status) {
    goto CommitApertures;
  }

  status = ACSmmuMapDDRForHLOS ();
  if (status) {
    goto CommitApertures;
  }

  ACSmmuCommitApertures (aperture_groups, uStatic_aperture_size);

  for (i = 0; i < uVmidCfgArrCount; i++) {
    memcpy (&cfg, &vmidCfgArr[i], sizeof (cfg));
    if (cfg.eVMType != AC_SMMU) {
      continue;
    }

    if (!uSmmuDisable) {
      if (VMSetTranslationStatus (cfg.eVM, 1u)) {
        status = 9;
        goto CommitApertures;
      }
    } else if (cfg.eVM == AC_VM_VIDEO_FW) {
      //
      // The video firmware VM keeps translation on even with SMMU disabled.
      //
      if (VMSetTranslationStatus (cfg.eVM, 1u)) {
        status = 11;
        goto CommitApertures;
      }
    } else if (VMSetTranslationStatus (cfg.eVM, 0)) {
      status = 10;
      goto CommitApertures;
    }
  }

  return 0;

CommitApertures:
  ACSmmuCommitApertures (aperture_groups, uStatic_aperture_size);
  return status;
}

// Original: 0x85735a78
bool32
ACSmmuIsMemoryRangeInVm (
  uint64              uAddress,
  uint32              uSize,
  ACVirtualMachineId  eVm
  )
{
  return 1;
}

// Original: 0x85735a80
int
ACSmmuMapIoRange (
  ACVirtualMachineId         eVm,
  const ACMapAttributesType  *pAttr,
  uint32                     uNumMappings
  )
{
  int                        result;
  int64                      value;
  uint64                     value2;
  const ACMapAttributesType  *i;
  AC_ERROR_CODE              eRetVal;
  int                        updated;
  int                        smc;
  int64                      uPermissions2;
  int64                      value3;
  ACMapAttributesType        attr;
  uint32                     pRetVal;

  result = 1;
  if ((eVm != AC_VM_ALL) && ((uint32)(eVm - 1) <= 0x2E) && pAttr && uNumMappings) {
    value  = 0;
    value2 = uNumMappings;
    for (i = pAttr; ; ++i) {
      eRetVal = ACIsDeviceMemoryRange (pAttr->uOutputAddr, pAttr->uSize, &pRetVal);
      if (pRetVal | eRetVal) {
        break;
      }

      memcpy ((int64)&attr, (int64)i, sizeof (attr));
      updated = ACSmmuUpdateDefaultAttr (&attr);
      if (updated) {
        return updated != 0;
      }

      if (IsACVMTypeSmmu (eVm)) {
        updated = VMMap (eVm, (const VMMapAttr_t *)&attr);
        if (updated) {
          return updated != 0;
        }
      } else if (ACTypeIs (eVm, AC_MASTER_XPU)) {
        do {
          value3        = 1;
          uPermissions2 = (uint32)attr.uPermissions;
          smc           = hyp_make_smc (
                            0x2000C19u,
                            5u,
                            0x7FFFFFFFu,
                            1u,
                            1u,
                            attr.uOutputAddr,
                            attr.uSize + attr.uOutputAddr,
                            (uint32)eVm,
                            uPermissions2,
                            value3
                            );
        } while (smc == -12);

        if (smc) {
          break;
        }
      }

      if (++value >= value2) {
        updated = 0;
        return updated != 0;
      }
    }

    updated = 1;
    return updated != 0;
  }

  return result;
}

/**
  Unmap IO ranges from one SMMU VM, or with AC_VM_ALL from every AC_SMMU VM
  that currently has the range mapped.

  Original: 0x85735bf8
**/
int
ACSmmuUnmapIoRange (
  ACVirtualMachineId           eVm,
  const ACUnmapAttributesType  *pUnmapAttributes,
  uint32                       uNumMappings
  )
{
  int            result;
  uint32         map;
  uint32         i;
  VMMapStatus_t  map_status;

  if (((uint32)(eVm - 1) > 0x2E) || !pUnmapAttributes || !uNumMappings) {
    return 1;
  }

  if ((eVm != AC_VM_ALL) && !IsACVMTypeSmmu (eVm)) {
    return 0;
  }

  for (map = 0; map < uNumMappings; map++) {
    if (eVm != AC_VM_ALL) {
      result = ACSmmuUnmapIfValidIORange (eVm, pUnmapAttributes[map].uInputAddr, pUnmapAttributes[map].uSize);
      if (result) {
        return result;
      }

      continue;
    }

    for (i = 0; i < uVmidCfgArrCount; i++) {
      if (vmidCfgArr[i].eVMType != AC_SMMU) {
        continue;
      }

      if (VMIsMapped (vmidCfgArr[i].eVM, pUnmapAttributes[map].uInputAddr, pUnmapAttributes[map].uSize, &map_status)) {
        hyp_log (3u, "VMIsMapped Failed");
        return 23;
      }

      if (map_status == VM_MAPPED) {
        result = ACSmmuUnmapIfValidIORange (vmidCfgArr[i].eVM, pUnmapAttributes[map].uInputAddr, pUnmapAttributes[map].uSize);
        if (result) {
          return result;
        }
      }
    }
  }

  return 0;
}

// Original: 0x85735d54
// Signature as compiled in hyp.elf: the unused uOutputAddr parameter was eliminated by the stock compiler.
AC_ERROR_CODE
ACSmmuUnmapIfValidIORange (
  ACVirtualMachineId  eVM,
  uint64              uInputAddr,
  uint64              uSize
  )
{
  ACSmmuCfgType  VmCfgType;
  int64          result;
  uint32         pRetVal;
  uint64         pOutputAddr;

  VmCfgType = ACSmmuGetVmCfgType (eVM);
  if ((uint32)VmCfgType > AC_SMMU_IPA_NOT_EQUALS_PA) {
    return 67;
  }

  if (VmCfgType == AC_SMMU_IPA_NOT_EQUALS_PA) {
    result = ACSmmuGetOutPutAddress (eVM, uInputAddr, uSize, &pOutputAddr);
    if ((_DWORD)result) {
      return result;
    }

    uInputAddr = pOutputAddr;
  } else {
    pOutputAddr = uInputAddr;
  }

  result = ACIsDeviceMemoryRange (uInputAddr, uSize, &pRetVal);
  if (!(_DWORD)result) {
    if (pRetVal) {
      return 66;
    } else {
      result = VMUnmap (eVM, uInputAddr, uSize);
      if ((_DWORD)result) {
        hyp_log (3u, "VMUnmap Failed");
        return 6;
      }
    }
  }

  return result;
}

// Original: 0x85735e34
AC_ERROR_CODE
ACSmmuCheckIfVMsOwnTheRegion (
  hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                         uNumVms,
  ACMapAddrType                  *attr,
  bool32                         bExternalFlag
  )
{
  uint32              value;
  ACVirtualMachineId  *dstVM2;
  uint32              dstVM;
  AC_ERROR_CODE       OutPutAddress;
  ACMemoryInfoType    *acCheckMemoryInMemoryList;
  ACMemoryInfoType    *acCheckMemoryInMemoryList2;
  ACMemoryInfoType    *pHLOSROMemoryList;
  ACMemoryInfoType    *pMasterMPUMemoryList;
  ACMemoryInfoType    *pSharedVMMemoryList;
  ACVirtualMachineId  evm;
  ACSmmuCfgType       VmCfgType;
  ACVirtualMachineId  acSharedVMConversion;
  uint64              *p_uOutputAddr;
  ACVirtualMachineId  eVm;
  uint64              uOutputAddress;
  uint32              value2;
  ACSharedVMType      *acSharedVMList;
  ACMemoryInfoType    *pHLOSUnmapMemoryList;
  ACMemoryInfoType    *pSharedMemoryList;
  uint64              uVmMask;
  int                 mapStatus;
  ACStatusTypeId      eStatus;
  uint64              pOutputAddr;
  uint32              pRetVal;
  ACVirtualMachineId  pSourceVmList[48];

  memset (pSourceVmList, 0, sizeof (pSourceVmList));
  if (!uNumVms) {
LABEL_8:
    OutPutAddress = ACIsDeviceMemoryRange (attr->uOutputAddr, attr->uSize, &pRetVal);
    if (OutPutAddress) {
      return OutPutAddress;
    }

    if (pRetVal != 1) {
      hyp_log (3u, "Device Memory used in ACMapMemoryRangeExt");
      return AC_ERR_IS_DEVICE_MEMORY;
    }

    acCheckMemoryInMemoryList = ACCheckMemoryInMemoryList (pHlosROMemoryTableHead, attr->uOutputAddr, attr->uSize, &eStatus);
    if (eStatus != AC_ABSENT) {
      pMasterMPUMemoryList = 0;
      pHLOSROMemoryList    = 0;
      goto LABEL_21;
    }

    acCheckMemoryInMemoryList2 = ACCheckMemoryInMemoryList (pSharedMemoryTableHead, attr->uOutputAddr, attr->uSize, &eStatus);
    pHLOSROMemoryList          = acCheckMemoryInMemoryList2;
    if (eStatus == AC_PARTIAL) {
      pMasterMPUMemoryList = 0;
      goto LABEL_21;
    }

    if (eStatus == AC_COMPLETE) {
      if (uNumVms == 1) {
        hyp_log (3u, "Memory is shared and only 1 VM passed as source %x", attr->uOutputAddr);
        pMasterMPUMemoryList = 0;
        pSharedVMMemoryList  = 0;
        OutPutAddress        = AC_ERR_SHARED_MEMORY_SINGLE_SOURCE;
        if (!acCheckMemoryInMemoryList) {
          goto LABEL_23;
        }

        goto LABEL_22;
      }

      if (ACSmmuValidateVmsInMemoryList (acCheckMemoryInMemoryList2, pSourceVmList, uNumVms)) {
        goto LABEL_33;
      }

      hyp_log (3u, "Memory is shared and not all VMs passed as source match the owner of the shared memory");
      pMasterMPUMemoryList = 0;
      pSharedVMMemoryList  = 0;
      OutPutAddress        = AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH;
      if (!acCheckMemoryInMemoryList) {
        goto LABEL_23;
      }

LABEL_22:
      ACFreeMemoryList (acCheckMemoryInMemoryList);
      goto LABEL_23;
    }

    if (uNumVms >= 2) {
      hyp_log (3u, "Memory is not shared and source VM is greater than 1");
      pMasterMPUMemoryList = 0;
      pSharedVMMemoryList  = 0;
      OutPutAddress        = AC_ERR_NOT_SHARED_MEMORY_MULTIPLE_SOURCE_GIVEN;
      if (!acCheckMemoryInMemoryList) {
        goto LABEL_23;
      }

      goto LABEL_22;
    }

    evm                  = pSourceVmList[0];
    VmCfgType            = ACSmmuGetVmCfgType (pSourceVmList[0]);
    acSharedVMConversion = ACSharedVMConversion (evm);
    p_uOutputAddr        = &attr->uOutputAddr;
    if (VmCfgType == AC_SMMU_IPA_NOT_EQUALS_PA) {
      p_uOutputAddr = &attr->uInputAddr;
    }

    eVm            = acSharedVMConversion;
    uOutputAddress = *p_uOutputAddr;
    if (uACSharedVMListMapSize) {
      value2         = 0;
      acSharedVMList = ACSharedVMList;
      while (acSharedVMList->eSharedVM != evm) {
        ++value2;
        ++acSharedVMList;
        if (uACSharedVMListMapSize <= value2) {
          goto LABEL_42;
        }
      }

      pHLOSUnmapMemoryList = ACCheckMemoryInMemoryList (pSharedVMMemoryTableHead, uOutputAddress, attr->uSize, &eStatus);
      pSharedMemoryList    = pHLOSUnmapMemoryList;
      if (eStatus) {
        if (eStatus == AC_ABSENT) {
          hyp_log (
            3u,
            "Memory is not owned by this SharedVM typer VM | Address - %x  Size - %x VM - %x",
            uOutputAddress,
            attr->uSize,
            pSourceVmList[0]
            );
          OutPutAddress = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
          if (pSharedMemoryList) {
            goto LABEL_81;
          }

          goto LABEL_82;
        }

        if (eStatus == AC_PARTIAL) {
          hyp_log (3u, "Memory is overlapping with SharedVM memory range partially");
          OutPutAddress = AC_ERR_OVERLAPPING_MEMORY;
          if (!pSharedMemoryList) {
            goto LABEL_82;
          }

LABEL_81:
          ACFreeMemoryList (pSharedMemoryList);
          goto LABEL_82;
        }
      } else if (!ACSmmuValidateVmsInMemoryList (pHLOSUnmapMemoryList, pSourceVmList, uNumVms)) {
        hyp_log (3u, "Memory is shared and not all VMs passed as source match the owner of the SharedVM memory");
        OutPutAddress = AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH;
        if (!pSharedMemoryList) {
          goto LABEL_82;
        }

        goto LABEL_81;
      }

      OutPutAddress = AC_SUCCESS;
      if (pSharedMemoryList) {
        goto LABEL_81;
      }

LABEL_82:
      pMasterMPUMemoryList = 0;
      pSharedVMMemoryList  = 0;
      if (!acCheckMemoryInMemoryList) {
        goto LABEL_23;
      }

      goto LABEL_22;
    }

LABEL_42:
    if (ACTypeIs (acSharedVMConversion, AC_MASTER_XPU)) {
      pMasterMPUMemoryList = ACCheckMemoryInMemoryList (pMasterSideMPUProtectedMemoryTableHead, uOutputAddress, attr->uSize, &eStatus);
      if (eStatus) {
        if (eStatus != AC_ABSENT) {
          if (eStatus == AC_PARTIAL) {
            hyp_log (3u, "Memory is overlapping with pMasterSideMPUProtectedMemoryTableHead memory range partially ");
LABEL_21:
            pSharedVMMemoryList = 0;
            OutPutAddress       = AC_ERR_OVERLAPPING_MEMORY;
            if (!acCheckMemoryInMemoryList) {
LABEL_23:
              if (pSharedVMMemoryList) {
                ACFreeMemoryList (pSharedVMMemoryList);
              }

              if (pHLOSROMemoryList) {
                ACFreeMemoryList (pHLOSROMemoryList);
              }

              if (pMasterMPUMemoryList) {
                ACFreeMemoryList (pMasterMPUMemoryList);
              }

              return OutPutAddress;
            }

            goto LABEL_22;
          }

LABEL_34:
          pSharedVMMemoryList = 0;
          OutPutAddress       = AC_SUCCESS;
          if (!acCheckMemoryInMemoryList) {
            goto LABEL_23;
          }

          goto LABEL_22;
        }
      } else {
        uVmMask = ACConvertVmlistToMask (pSourceVmList, uNumVms);
        if ((pMasterMPUMemoryList->uReadVmMask == uVmMask) && (pMasterMPUMemoryList->uWriteVmMask == uVmMask)) {
          goto LABEL_34;
        }
      }

      hyp_log (
        3u,
        "Memory is not owned by this Master side VMs | Address - %x  Size - %x VM - %x",
        uOutputAddress,
        attr->uSize,
        pSourceVmList[0]
        );
LABEL_66:
      pSharedVMMemoryList = 0;
      OutPutAddress       = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
      if (!acCheckMemoryInMemoryList) {
        goto LABEL_23;
      }

      goto LABEL_22;
    }

    if (pSourceVmList[0] == AC_VM_HLOS_UNMAPPED) {
      pSharedVMMemoryList = ACCheckMemoryInMemoryList (pHlosUnmappedMemoryTableHead, uOutputAddress, attr->uSize, &eStatus);
      if (eStatus == AC_ABSENT) {
        hyp_log (3u, "Memory is not owned by this source VM Address - \xE2\x80\x8B%x  Size - \xE2\x80\x8B%x VM - \xE2\x80\x8B%x", uOutputAddress, attr->uSize, (uint32)pSourceVmList[0]);
        pMasterMPUMemoryList = 0;
        OutPutAddress        = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
        if (!acCheckMemoryInMemoryList) {
          goto LABEL_23;
        }
      } else if (eStatus == AC_PARTIAL) {
        hyp_log (3u, "Memory is overlapping with pHlosUnmappedMemoryTableHead memory range partially ");
        pMasterMPUMemoryList = 0;
        OutPutAddress        = AC_ERR_OVERLAPPING_MEMORY;
        if (!acCheckMemoryInMemoryList) {
          goto LABEL_23;
        }
      } else {
        pMasterMPUMemoryList = 0;
        OutPutAddress        = AC_SUCCESS;
        if (!acCheckMemoryInMemoryList) {
          goto LABEL_23;
        }
      }

      goto LABEL_22;
    }

    if (ACTypeIs (pSourceVmList[0], AC_SMMU) || ACTypeIs (pSourceVmList[0], AC_SMMU_NO_INIT)) {
      pSharedMemoryList = ACCheckMemoryInMemoryList (pSharedVMMemoryTableHead, uOutputAddress, attr->uSize, &eStatus);
      if (pSharedMemoryList) {
        hyp_log (3u, "Memory is owned by SHAREDVM and not by SMMU type source VM ");
        OutPutAddress = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
        goto LABEL_81;
      }

      if (VMIsMapped (pSourceVmList[0], uOutputAddress, attr->uSize, (VMMapStatus_t *)&mapStatus)) {
        hyp_log (3u, "VMIsMapped Failed");
        pMasterMPUMemoryList = 0;
        pSharedVMMemoryList  = 0;
        OutPutAddress        = AC_ERR_VMISMAPPED_FAILED;
        if (!acCheckMemoryInMemoryList) {
          goto LABEL_23;
        }

        goto LABEL_22;
      }

      if (mapStatus != 1) {
        hyp_log (
          3u,
          "Memory is not owned by this source VM Address - %x  Size - %x VM - %x",
          uOutputAddress,
          attr->uSize,
          pSourceVmList[0]
          );
        pMasterMPUMemoryList = 0;
        goto LABEL_66;
      }

      if (VmCfgType == AC_SMMU_IPA_NOT_EQUALS_PA) {
        OutPutAddress = ACSmmuGetOutPutAddress (eVm, attr->uInputAddr, attr->uSize, &pOutputAddr);
        if (OutPutAddress) {
          goto LABEL_82;
        }

        if (attr->uOutputAddr != pOutputAddr) {
          pMasterMPUMemoryList = 0;
          pSharedVMMemoryList  = 0;
          OutPutAddress        = AC_ERR_OUTPUT_ADDRESS_MISMATCH;
          if (!acCheckMemoryInMemoryList) {
            goto LABEL_23;
          }

          goto LABEL_22;
        }
      }
    }

LABEL_33:
    pMasterMPUMemoryList = 0;
    goto LABEL_34;
  }

  value  = 0;
  dstVM2 = pSourceVmList;
  while (1) {
    dstVM   = pVMList->dstVM;
    *dstVM2 = (ACVirtualMachineId)pVMList->dstVM;
    if ((dstVM > 0x2F) || (dstVM == 23)) {
      break;
    }

    ++value;
    ++pVMList;
    ++dstVM2;
    if (value >= uNumVms) {
      goto LABEL_8;
    }
  }

  hyp_log (3u, "Incorrect Source VM");
  return AC_ERR_INCORRECT_VM;
}

// Original: 0x857363f4
bool32
ACSmmuValidateVmsInMemoryList (
  ACMemoryInfoType    *pMemoryListHead,
  ACVirtualMachineId  *pSourceVmList,
  uint32              uNumSourceVm
  )
{
  uint64  uVmMask;

  uVmMask = ACConvertVmlistToMask (pSourceVmList, uNumSourceVm);
  if (pMemoryListHead) {
    while (pMemoryListHead->uSharedVmMask == uVmMask) {
      pMemoryListHead = pMemoryListHead->pNext;
      if (!pMemoryListHead) {
        return 1;
      }
    }
  }

  return 0;
}

/**
  SMMU configuration type of a VM, or AC_SMMU_ERR when it is not configured.

  Original: 0x85736440
**/
ACSmmuCfgType
ACSmmuGetVmCfgType (
  ACVirtualMachineId  eVm
  )
{
  uint32  i;

  for (i = 0; i < uVmidCfgArrCount; i++) {
    if (vmidCfgArr[i].eVM == eVm) {
      return vmidCfgArr[i].eSmmuType;
    }
  }

  return AC_SMMU_ERR;
}

// Original: 0x857364a8
ACVirtualMachineId
ACSharedVMConversion (
  ACVirtualMachineId  eVM
  )
{
  int                 value;
  ACVirtualMachineId  *i;

  if (uACSharedVMListMapSize) {
    value = 0;
    for (i = &ACSharedVMList[0].eMappingVM; *((_DWORD *)i - 1) != eVM; i += 2) {
      if (uACSharedVMListMapSize <= ++value) {
        return eVM;
      }
    }

    return *i;
  }

  return eVM;
}

// Original: 0x857364ec
AC_ERROR_CODE
ACSmmuGetOutPutAddress (
  ACVirtualMachineId  eVm,
  uint64              uInputAddr,
  uint64              uSize,
  uint64              *pOutputAddr
  )
{
  VMMapStatus_t  Output_Addr;
  uint64         tableBuff[3]; // { ipa, pa, size (low 32 bits used) } - 0x18-byte stack buffer in stock

  Output_Addr = VM_Get_Output_Addr (eVm, uInputAddr, uSize, tableBuff);
  if ((Output_Addr == VM_MAPPED) || (Output_Addr == VM_MAPPED_NON_IDEM)) {
    if ((uint32)tableBuff[2] < uSize) {
      hyp_log (3u, "Mappings missing - output size less than the size provided");
      return AC_ERR_MAPPING_TYPE_NOT_SUPPORTED;
    }

    *pOutputAddr = tableBuff[1];
    return AC_SUCCESS;
  } else {
    if (Output_Addr == VM_TABLE_OUT_OF_MEM) {
      hyp_log (3u, "Not supported since mappings are not contigous");
      return AC_ERR_MAPPING_TYPE_NOT_SUPPORTED;
    }

    return AC_ERR_MAPPING_NOT_FOUND;
  }
}

// Original: 0x8573659c
// Note: the stock compiler folded a conditional select, knowing that %uNumVms.4 is in (1..2F).
// Note: the stock compiler folded a conditional select, knowing that w23 is in (1..2F).
// Note: the stock compiler folded a conditional select, knowing that w23 is in (1..2F).
// Note: the stock compiler folded a conditional select, knowing that w0!=0.
int
ACSmmuMapMemoryRange (
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  uint32                         *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  uint64                         *pOutPutAddresses,
  ACDestinationAttrType          *pDestinationAttrInfo
  )
{
  uint32                         value;
  uint32                         *vmList;
  hyp_memprot_dstVM_perm_info_t  *pVMList2;
  void                           *ptr;
  AC_ERROR_CODE                  status;
  uint64                         size2;
  int64                          value2;
  ACVirtualMachineId             *acVirtualMachineId;
  uint64                         value3;
  uint32                         dstVM;
  uint32                         value4;
  uint8                          *p_IPAsize;
  ACVirtualMachineId             acSharedVMConversion;
  ACSmmuCfgType                  VmCfgType;
  ACVirtualMachineId             acSharedVMConversion2;
  ACSmmuCfgType                  eDestinationVmCfg;
  void                           *pNode;
  uint32                         value5;
  int64                          i;
  ACVirtualMachineId             vmid;
  int64                          value6;
  int64                          value7;
  ACVirtualMachineId             vmid2;
  ACRulesInfo                    *pRuleInfo;
  _BOOL4                         flag;
  hyp_memprot_dstVM_perm_info_t  *acAllocateMemory;
  int64                          value8;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo;
  uint32                         *ptr2;
  uint32                         dstVM2;
  uint64                         value9;
  hyp_memprot_ipa_info_t         *hypMemprotIpaInfo;
  uint64                         *ptr3;
  char                           bYTE1;
  hyp_memprot_ipa_info_t         *hypMemprotIpaInfo2;
  uint32                         value10;
  uint32                         value11;
  uint64                         value12;
  _BOOL4                         flag2;
  uint8                          *ptr4;
  int64                          value13;
  ACVirtualMachineId             *acVirtualMachineId2;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo2;
  ACVirtualMachineId             dstVM3;
  int64                          value14;
  ACMapAttributesType            *acMapAttributes;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo3;
  uint32                         dstVM4;
  uint32                         acIsVminVmList;
  uint32                         acIsVminVmList2;
  int64                          value15;
  uint8                          bYTE12;
  uint32                         value16;
  int                            value17;
  ACVirtualMachineId             eVm;
  ACSmmuCfgType                  eSourceVmCfg;
  AC_ERROR_CODE                  OutPutAddress;
  uint64_t                       uOutputAddr;
  uint64                         uSize;
  uint64                         value18;
  uint64                         value19;
  size_t                         len;
  uint64_t                       size;
  uint64_t                       lobyte;
  uint64_t                       uSize2;
  uint64_t                       outputAddr;
  uint32                         acIsMemoryCompletelyPartofList;
  uint32                         acIsMemoryCompletelyPartofList2;
  ACMemoryInfoType               **pSourceVMAndPermList;
  uint32                         acIsMemoryCompletelyPartofList3;
  uint32                         acIsMemoryCompletelyPartofList4;
  uint64                         *buffer2;
  uint64                         *allocBufferShmBridge;
  uint64                         size3;
  uint64                         *pBuffer;
  uint8                          *ptr5;
  int64                          value20;
  uint64                         *ptr6;
  _BYTE                          *ptr7;
  uint8                          *ptr8;
  uint8                          byteValue;
  uint8                          byteValue2;
  uint8                          byteValue3;
  uint8                          byteValue4;
  uint8                          byteValue5;
  _BYTE                          *ptr9;
  uint8                          byteValue6;
  uint16                         value21;
  uint8                          byteValue7;
  uint32                         value22;
  uint8                          byteValue8;
  uint16                         value23;
  uint8                          byteValue9;
  uint8                          byteValue10;
  uint8                          *ptr10;
  uint8                          byteValue11;
  uint8                          byteValue12;
  uint32                         value24;
  uint8                          byteValue13;
  uint64                         value25;
  uint8                          byteValue14;
  uint64                         value26;
  uint32                         value27;
  short                          value28;
  _BYTE                          *ptr11;
  uint64                         value29;
  _BYTE                          *ptr12;
  uint64                         value30;
  _BYTE                          *ptr13;
  _BYTE                          *ptr14;
  int64                          value31;
  uint64                         *p_ctx;
  uint64                         *ptr15;
  int                            value32;
  int                            value33;
  uint64                         value34;
  int                            value35;
  int64                          value36;
  uint64                         *ptr16;
  uint32                         *ptr17;
  int                            value37;
  int                            smc;
  uint64                         *buffer3;
  uint64                         size4;
  ACVirtualMachineId             acSharedVMConversion3;
  int                            value38;
  int64                          value39;
  ACMapAttributesType            *acMapAttributes2;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo4;
  uint32                         dstVM5;
  int64                          value40;
  int                            value41;
  uint32                         *ptr18;
  int                            value42;
  char                           byteValue15;
  int64                          value43;
  ACVirtualMachineId             *acVirtualMachineId3;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo5;
  ACVirtualMachineId             dstVM6;
  uint32                         *p_dstVMperm;
  ACMemoryAttributesType         *p_eMemAttributes;
  ACVirtualMachineId             acSharedVMConversion4;
  uint32                         value44;
  ACVirtualMachineId             vm;
  ACMemoryAttributesType         eMemAttributes2;
  hyp_memprot_ipa_info_t         *hypMemprotIpaInfo3;
  uint64                         *ptr19;
  uint64                         value45;
  uint8                          bYTE3;
  uint8                          bYTE2;
  uint16                         lobyte2;
  int                            value46;
  hyp_memprot_ipa_info_t         *hypMemprotIpaInfo4;
  IxErrnoType                    result;
  uint64                         value47;
  uint8                          *ptr20;
  uint64                         uInputAddr2;
  uint64                         addr;
  uint64                         uSize3;
  const ACMapAddrType            *attr2;
  ACMemoryInfoType               **pMemoryListHead;
  ACVirtualMachineId             eVm2;
  uint32                         value48;
  ACSharedVMType                 *acSharedVMList;
  uint32                         value49;
  char                           byteValue16;
  ACSmmuCfgType                  acSmmuCfg;
  int                            value50;
  uint64                         value51;
  int                            value52;
  int                            value53;
  _BOOL4                         uWriteVmMask;
  uint64                         uWriteVmMaska;
  uint64                         Mask;
  ACRulesInfo                    *acRulesInfo;
  int                            value54;
  uint64                         uSharedVmMask;
  ACSmmuCfgType                  buffer;
  hyp_memprot_ipa_info_t         *buffera;
  uint64                         *bufferc;
  bool                           bufferb;
  uint32                         uNumDestVM;
  hyp_memprot_dstVM_perm_info_t  *pVMList;
  uint64                         *ptr21;
  uint64                         value55;
  ACMapAddrType                  attr;
  _BYTE                          d[40];
  ACMapAddrType                  mem_info;
  _QWORD                         buffer4[3];
  bool32                         ns[2];
  uint64                         value56;
  uint64                         value57;
  VMMapStatus_t                  pMapStatus[2];
  uint64                         value58;
  uint64                         value59;
  VMMapAttr_t                    sizevar;
  ACVirtualMachineId             eVM[48];
  ACVirtualMachineId             eDestinationVmList[48];
  ACMapAttributesType            VMList[4];

  value    = uNumSourceVm;
  vmList   = pSourceVmList;
  pVMList2 = pDestinationVMList;
  if (4 * (uint64)uNumMappings < uNumMappings) {
    ptr    = 0;
    status = AC_ERR_NUM_MAPPING_OVERFLOW;
    goto LABEL_21;
  }

  if (uNumSourceVm > 0x2F) {
    ptr    = 0;
    status = AC_ERR_SRC_NUM_INVALID;
    goto LABEL_21;
  }

  ptr    = 0;
  status = AC_ERR_VALIDATION_FAIL1;
  if (pDestinationVMList && uNumDestinationVm) {
    if (uNumDestinationVm > 0x2F) {
      ptr    = 0;
      status = AC_ERR_DST_NUM_INVALID;
      goto LABEL_21;
    }

    size2              = 0;
    value2             = 0;
    acVirtualMachineId = eVM;
    value3             = -1;
    do {
      dstVM = pDestinationVMList[size2 / 0x18].dstVM;
      ++value2;
      ++value3;
      size2                += 24LL;
      *acVirtualMachineId++ = dstVM;
    } while (value2 != uNumDestinationVm);

    ptr    = 0;
    status = AC_ERR_VALIDATION_FAIL1;
    if (pSourceVmList) {
      if (uNumSourceVm && pMappings && uNumMappings) {
        value4    = 0;
        p_IPAsize = (uint8 *)&pMappings->IPAsize;
        status    = AC_ERR_SIZE_GREATER_THAN_32BITS;
        do {
          if ((uint16)(p_IPAsize[4] | (p_IPAsize[5] << 8))
              | ((uint16)(p_IPAsize[6] | (p_IPAsize[7] << 8)) << 16))
          {
            ptr = 0;
            goto LABEL_21;
          }

          ++value4;
          p_IPAsize += 16;
        } while (value4 < uNumMappings);

        value55               = uNumMappings;
        uNumDestVM            = uNumDestinationVm;
        acSharedVMConversion  = ACSharedVMConversion ((ACVirtualMachineId)*pSourceVmList);
        VmCfgType             = ACSmmuGetVmCfgType (acSharedVMConversion);
        acSharedVMConversion2 = ACSharedVMConversion (eVM[0]);
        eDestinationVmCfg     = ACSmmuGetVmCfgType (acSharedVMConversion2);
        if ((eDestinationVmCfg | (uint32)VmCfgType) > 1) {
          value             = uNumSourceVm;
          pNode             = 0;
          uNumDestinationVm = uNumDestVM;
          ptr               = 0;
          status            = AC_ERR_SMMU_CFG_TYPE_INVALID;
          goto LABEL_23;
        }

        value     = uNumSourceVm;
        pRuleInfo = ACHypAssignFindAndValidateRule (
                      vmList,
                      uNumSourceVm,
                      pVMList2,
                      uNumDestVM,
                      pOutPutAddresses == 0,
                      pMappings,
                      uNumMappings
                      );
        ptr = pRuleInfo;
        if (pRuleInfo) {
          buffer      = eDestinationVmCfg;
          acRulesInfo = pRuleInfo;
          flag        = !bSHMBridgeHypEnabled
                        || ACIsVminVmList (AC_VM_MSS_MSA, (ACVirtualMachineId *)vmList, uNumSourceVm)
                        || ACIsVminVmList (AC_VM_RPM, (ACVirtualMachineId *)vmList, uNumSourceVm)
                        || ACIsVminVmList (AC_VM_MSS_MSA, eVM, uNumDestVM)
                        || ACIsVminVmList (AC_VM_RPM, eVM, uNumDestVM);
          acAllocateMemory = (hyp_memprot_dstVM_perm_info_t *)ACAllocateMemory (24LL * uNumSourceVm);
          if (acAllocateMemory) {
            value8                  = 0;
            uWriteVmMask            = flag;
            hypMemprotDstVMPermInfo = acAllocateMemory;
            pVMList                 = acAllocateMemory;
            ptr21                   = pOutPutAddresses;
            ptr2                    = vmList;
            do {
              dstVM2 = *ptr2++;
              ++value8;
              hypMemprotDstVMPermInfo->dstVM = dstVM2;
              ++hypMemprotDstVMPermInfo;
            } while (value8 != uNumSourceVm);

            value9            = 0;
            hypMemprotIpaInfo = pMappings;
            ptr3              = ptr21;
            do {
              bYTE1                     = BYTE1 (hypMemprotIpaInfo->IPAsize);
              LODWORD (attr.uInputAddr) = LOBYTE (hypMemprotIpaInfo->IPAaddr)
                                          | (uint16)(BYTE1 (hypMemprotIpaInfo->IPAaddr) << 8)
                                          | ((uint16)(BYTE2 (hypMemprotIpaInfo->IPAaddr) | (BYTE3 (hypMemprotIpaInfo->IPAaddr) << 8)) << 16);
              HIDWORD (attr.uInputAddr) = HIDWORD (hypMemprotIpaInfo->IPAaddr);
              if (ptr21) {
                hypMemprotIpaInfo2 = (hyp_memprot_ipa_info_t *)ptr3;
              } else {
                hypMemprotIpaInfo2 = hypMemprotIpaInfo;
              }

              LOBYTE (attr.uSize)                  = hypMemprotIpaInfo->IPAsize;
              BYTE1 (attr.uSize)                   = bYTE1;
              *(_DWORD *)((char *)&attr.uSize + 2) = *(_DWORD *)((char *)&hypMemprotIpaInfo->IPAsize + 2);
              HIWORD (attr.uSize)                  = HIWORD (hypMemprotIpaInfo->IPAsize);
              LODWORD (attr.uOutputAddr)           = LOBYTE (hypMemprotIpaInfo2->IPAaddr)
                                                     | (uint16)(BYTE1 (hypMemprotIpaInfo2->IPAaddr) << 8)
                                                     | ((uint16)(BYTE2 (hypMemprotIpaInfo2->IPAaddr) | (BYTE3 (hypMemprotIpaInfo2->IPAaddr) << 8)) << 16);
              HIDWORD (attr.uOutputAddr) = HIDWORD (hypMemprotIpaInfo2->IPAaddr);
              status                     = ACSmmuCheckIfVMsOwnTheRegion (pVMList, uNumSourceVm, &attr, 0); // bExternalFlag is unused by the callee
              if (status) {
                goto LABEL_225;
              }

              ++value9;
              ++ptr3;
              ++hypMemprotIpaInfo;
            } while (value9 < value55);

            value   = uNumSourceVm;
            value10 = 0;
            ptr     = pVMList;
            do {
              value11 = pVMList2[value10].dstVM;
              if ((value11 > 0x2F) || (value11 == 23)) {
                hyp_log (3u, "Incorrect Dest VM", uNumDestVM, ptr21, value55, pMappings, (uint32)buffer);
                uNumDestinationVm = uNumDestVM;
                status            = AC_ERR_INCORRECT_VM;
                goto LABEL_21;
              }

              value12 = 0;
              flag2   = buffer == AC_SMMU_IPA_EQUALS_PA && ptr21 != 0 && value11 != 14;
              ptr4    = (uint8 *)pMappings;
              do {
                if (  flag2
                   && ((*ptr4
                        | (uint16)(ptr4[1] << 8)
                        | ((uint16)(ptr4[2] | (ptr4[3] << 8)) << 16)
                        | ((uint64)((uint16)(ptr4[4] | (ptr4[5] << 8))
                                    | ((uint16)(ptr4[6] | (ptr4[7] << 8)) << 16)) << 32)) != ptr21[value12]))
                {
                  hyp_log (3u, "Mismatch in i/o & o/p address", uNumDestVM, ptr21, value55, pMappings);
                  uNumDestinationVm = uNumDestVM;
                  status            = AC_ERR_IO_ADDRESS_MISMATCH;
                  goto LABEL_21;
                }

                ++value12;
                ptr4 += 16;
              } while (value12 < value55);

              ++value10;
            } while (value10 < uNumDestVM);

            value13                  = 0;
            acVirtualMachineId2      = eDestinationVmList;
            hypMemprotDstVMPermInfo2 = pVMList2;
            do {
              dstVM3 = hypMemprotDstVMPermInfo2->dstVM;
              ++hypMemprotDstVMPermInfo2;
              ++value13;
              *acVirtualMachineId2++ = dstVM3;
            } while (value13 != value2);

            if (bHlosRegionMappedinEl2) {
              value14                  = 0;
              acMapAttributes          = VMList;
              hypMemprotDstVMPermInfo3 = pVMList2;
              do {
                dstVM4 = hypMemprotDstVMPermInfo3->dstVM;
                ++hypMemprotDstVMPermInfo3;
                ++value14;
                LODWORD (acMapAttributes->uSize) = dstVM4;
                acMapAttributes                  = (ACMapAttributesType *)((char *)acMapAttributes + 4);
              } while (value14 != value2);

              acIsVminVmList  = ACIsVminVmList (AC_VM_HLOS, (ACVirtualMachineId *)vmList, uNumSourceVm);
              acIsVminVmList2 = ACIsVminVmList (AC_VM_HYP, (ACVirtualMachineId *)VMList, uNumDestVM);
              if (acIsVminVmList) {
                byteValue16 = 1;
                if (ACIsVminVmList (AC_VM_TZ, (ACVirtualMachineId *)VMList, uNumDestVM)) {
LABEL_82:
                  value49 = 0;
                  status  = AC_ERR_SMMU_CFG_TYPE_INVALID;
                  buffera = pMappings;
                  while (1) {
                    value15                     = 0;
                    value52                     = 0;
                    bYTE12                      = BYTE1 (buffera->IPAsize);
                    LODWORD (sizevar.inputAddr) = LOBYTE (buffera->IPAaddr)
                                                  | (uint16)(BYTE1 (buffera->IPAaddr) << 8)
                                                  | ((uint16)(BYTE2 (buffera->IPAaddr)
                                                              | (BYTE3 (buffera->IPAaddr) << 8)) << 16);
                    HIDWORD (sizevar.inputAddr) = HIDWORD (buffera->IPAaddr);
                    value16                     = uNumSourceVm;
                    value50                     = 0;
                    LODWORD (sizevar.size)      = LOBYTE (buffera->IPAsize)
                                                  | (uint16)(bYTE12 << 8)
                                                  | ((uint16)(BYTE2 (buffera->IPAsize) | (BYTE3 (buffera->IPAsize) << 8)) << 16);
                    HIDWORD (sizevar.size) = HIDWORD (buffera->IPAsize);
                    do {
                      value17      = value15;
                      eVm          = ACSharedVMConversion ((ACVirtualMachineId)vmList[value15]);
                      eSourceVmCfg = ACSmmuGetVmCfgType (eVm);
                      if ((uint32)eSourceVmCfg > AC_SMMU_IPA_NOT_EQUALS_PA) {
                        goto LABEL_138;
                      }

                      acSmmuCfg = eSourceVmCfg;
                      if (eSourceVmCfg) {
                        OutPutAddress = ACSmmuGetOutPutAddress (
                                          eVm,
                                          LOBYTE (buffera->IPAaddr)
                                          | (uint16)(BYTE1 (buffera->IPAaddr) << 8)
                                          | ((uint16)(BYTE2 (buffera->IPAaddr) | (BYTE3 (buffera->IPAaddr) << 8)) << 16)
                                          | ((uint64)((uint16)(BYTE4 (buffera->IPAaddr)
                                                               | (BYTE5 (buffera->IPAaddr) << 8))
                                                      | ((uint16)(BYTE6 (buffera->IPAaddr)
                                                                  | (HIBYTE (buffera->IPAaddr) << 8)) << 16)) << 32),
                                          LOBYTE (buffera->IPAsize)
                                          | (uint16)(BYTE1 (buffera->IPAsize) << 8)
                                          | ((uint16)(BYTE2 (buffera->IPAsize) | (BYTE3 (buffera->IPAsize) << 8)) << 16)
                                          | ((uint64)((uint16)(BYTE4 (buffera->IPAsize)
                                                               | (BYTE5 (buffera->IPAsize) << 8))
                                                      | ((uint16)(BYTE6 (buffera->IPAsize)
                                                                  | (HIBYTE (buffera->IPAsize) << 8)) << 16)) << 32),
                                          &sizevar.outputAddr
                                          );
                        if (OutPutAddress) {
                          status = OutPutAddress;
                          goto LABEL_139;
                        }
                      } else {
                        LODWORD (sizevar.outputAddr) = LOBYTE (buffera->IPAaddr)
                                                       | (uint16)(BYTE1 (buffera->IPAaddr) << 8)
                                                       | ((uint16)(BYTE2 (buffera->IPAaddr)
                                                                   | (BYTE3 (buffera->IPAaddr) << 8)) << 16);
                        HIDWORD (sizevar.outputAddr) = HIDWORD (buffera->IPAaddr);
                      }

                      if (  IsACVMTypeSmmu (eVm)
                         && (!ACIsVminVmList (eVm, eDestinationVmList, uNumDestVM) || (acRulesInfo->bClear == 1))
                         && VMUnmap_NoCommit_Forced (eVm, sizevar.outputAddr, sizevar.size))
                      {
                        status = AC_ERR_VM_UNMAP_FAIL2;
                        goto LABEL_139;
                      }

                      if ((value52 != 1) && acRulesInfo->bClear) {
                        memcpy ((int64)d, (int64)&sizevar, sizeof (d));
                        if (ACSmmuIsDeviceNonSecure (ns) || !ns[0] || !acRulesInfo->bClearOnlyOnSecureDevice) {
                          memcpy ((int64)VMList, (int64)d, 40);
                          VMList[0].eMemAttributes           = AC_CACHE_OUTER_WB_INNER_WB;
                          *(_QWORD *)&VMList[0].uPermissions = 6;
                          if (acSmmuCfg == AC_SMMU_IPA_NOT_EQUALS_PA) {
                            uOutputAddr          = VMList[0].uOutputAddr;
                            VMList[0].uInputAddr = VMList[0].uOutputAddr;
                          } else {
                            uOutputAddr = VMList[0].uInputAddr;
                          }

                          uSize = VMList[0].uSize;
                          if (  VMIsMapped (AC_VM_HYP, uOutputAddr, VMList[0].uSize, pMapStatus)
                             || (pMapStatus[0] > (uint32)VM_MAPPED))
                          {
LABEL_158:
                            status = AC_ERR_CLEAR_MEMORY_FAIL;
                            goto LABEL_139;
                          }

                          if (pMapStatus[0] == VM_UNMAPPED) {
                            if (VMMap_NoCommit_Forced (AC_VM_HYP, (const VMMapAttr_t *)VMList)) {
                              goto LABEL_158;
                            }

                            VMCommitMappings (AC_VM_HYP);
                            uSize = VMList[0].uSize;
                          }

                          value18 = VMList[0].uOutputAddr;
                          value19 = VMList[0].uOutputAddr + uSize;
                          if (((VMList[0].uOutputAddr + uSize) & 0xFFF) != 0) {
                            value19 = (VMList[0].uOutputAddr + uSize + 4096) & 0xFFFFFFFFFFFFF000LL;
                          }

                          len                    = value19 - (VMList[0].uOutputAddr & 0xFFFFFFFFFFFFF000LL);
                          VMList[0].uOutputAddr &= 0xFFFFFFFFFFFFF000LL;
                          VMList[0].uSize        = value19 - (value18 & 0xFFFFFFFFFFFFF000LL);
                          secure_memset_dword ((void *)VMList[0].uOutputAddr, 0, len);
                          cache_d_clean_and_inval_region (VMList[0].uOutputAddr, VMList[0].uSize);
                          if (pMapStatus[0] == VM_UNMAPPED) {
                            if (VMUnmap_NoCommit_Forced (AC_VM_HYP, VMList[0].uInputAddr, VMList[0].uSize)) {
                              goto LABEL_158;
                            }

                            VMCommitMappings (AC_VM_HYP);
                          }
                        }

                        value16 = uNumSourceVm;
                        value52 = 1;
                      }

                      if (((uint8)byteValue16 & (value50 != 1)) == 1) {
                        size   = sizevar.size;
                        lobyte = LOBYTE (buffera->IPAaddr)
                                 | (uint16)(BYTE1 (buffera->IPAaddr) << 8)
                                 | ((uint16)(BYTE2 (buffera->IPAaddr) | (BYTE3 (buffera->IPAaddr) << 8)) << 16)
                                 | ((uint64)((uint16)(BYTE4 (buffera->IPAaddr)
                                                      | (BYTE5 (buffera->IPAaddr) << 8))
                                             | ((uint16)(BYTE6 (buffera->IPAaddr)
                                                         | (HIBYTE (buffera->IPAaddr) << 8)) << 16)) << 32);
                        if (VMIsMapped (AC_VM_HYP, lobyte, sizevar.size, pMapStatus)) {
                          goto LABEL_140;
                        }

                        if (pMapStatus[0]) {
                          VMList[0].uSize                    = size;
                          VMList[0].uInputAddr               = lobyte;
                          VMList[0].uOutputAddr              = lobyte;
                          *(_QWORD *)&VMList[0].uPermissions = 0x300000006LL;
                          VMList[0].eMemAttributes           = AC_CACHE_DEVICE_nGnRE;
                          if (  VMMap_NoCommit_Forced (AC_VM_HYP, (const VMMapAttr_t *)VMList)
                             || (VMCommitMappings (AC_VM_HYP),
                                 cache_d_clean_and_inval_region (lobyte, size),
                                 VMUnmap_NoCommit_Forced (AC_VM_HYP, lobyte, size)))
                          {
LABEL_140:
                            status = AC_ERR_VM_UNMAP_FAIL3;
                            goto LABEL_139;
                          }

                          VMCommitMappings (AC_VM_HYP);
                        }

                        value16 = uNumSourceVm;
                        value50 = 1;
                      }

                      ++value15;
                    } while (value17 + 1 < value16);

                    uSize2                         = sizevar.size;
                    outputAddr                     = sizevar.outputAddr;
                    acIsMemoryCompletelyPartofList = ACIsMemoryCompletelyPartofList (pSharedMemoryTableHead, sizevar.outputAddr, sizevar.size);
                    if (!acIsMemoryCompletelyPartofList) {
                      break;
                    }

                    if (acIsMemoryCompletelyPartofList == 2) {
LABEL_226:
                      status = AC_ERR_OVERLAPPING_MEMORY;
                      goto LABEL_139;
                    }

                    acIsMemoryCompletelyPartofList2 = ACIsMemoryCompletelyPartofList (pHlosUnmappedMemoryTableHead, outputAddr, uSize2);
                    if (!acIsMemoryCompletelyPartofList2) {
                      if (!ACRemoveMemoryFromMemoryList (&pHlosUnmappedMemoryTableHead, outputAddr, uSize2)) {
                        goto LABEL_127;
                      }

                      goto LABEL_227;
                    }

                    if (acIsMemoryCompletelyPartofList2 == 2) {
                      goto LABEL_226;
                    }

LABEL_127:
                    acIsMemoryCompletelyPartofList3 = ACIsMemoryCompletelyPartofList (pMasterSideMPUProtectedMemoryTableHead, outputAddr, uSize2);
                    if (!acIsMemoryCompletelyPartofList3) {
                      if (!ACRemoveMemoryFromMemoryList (&pMasterSideMPUProtectedMemoryTableHead, outputAddr, uSize2)) {
                        goto LABEL_131;
                      }

                      goto LABEL_227;
                    }

                    if (acIsMemoryCompletelyPartofList3 == 2) {
                      goto LABEL_226;
                    }

LABEL_131:
                    acIsMemoryCompletelyPartofList4 = ACIsMemoryCompletelyPartofList (pSharedVMMemoryTableHead, outputAddr, uSize2);
                    if (!acIsMemoryCompletelyPartofList4) {
                      pSourceVMAndPermList = &pSharedVMMemoryTableHead;
                      goto LABEL_135;
                    }

                    if (acIsMemoryCompletelyPartofList4 == 2) {
                      goto LABEL_226;
                    }

LABEL_136:
                    ++value49;
                    ++buffera;
                    if (value49 >= uNumMappings) {
                      status = AC_SUCCESS;
LABEL_138:
                      if (status) {
LABEL_139:
                        hyp_log (3u, "ACSmmuUnmapAndUpdateListExt failed");
                        goto LABEL_225;
                      }

                      if (!uWriteVmMask) {
                        goto LABEL_166;
                      }

                      buffer2 = hyp_alloc_buffer_shm_bridge (size2);
                      if (buffer2) {
                        allocBufferShmBridge = hyp_alloc_buffer_shm_bridge (16 * value55);
                        if (allocBufferShmBridge) {
                          size3   = 4LL * uNumSourceVm;
                          pBuffer = hyp_alloc_buffer_shm_bridge (size3);
                          if (pBuffer) {
                            ptr5    = (uint8 *)pMappings;
                            value20 = 0;
                            ptr6    = ptr21;
                            ptr7    = allocBufferShmBridge + 1;
                            do {
                              ++value20;
                              if (ptr21) {
                                ptr8 = (uint8 *)ptr6;
                              } else {
                                ptr8 = ptr5;
                              }

                              ++ptr6;
                              byteValue   = ptr8[3];
                              byteValue2  = ptr8[2];
                              byteValue3  = ptr8[1];
                              byteValue4  = *ptr8;
                              byteValue5  = ptr8[5];
                              byteValue6  = ptr8[4];
                              ptr9        = ptr8 + 4;
                              value21     = byteValue6 | (byteValue5 << 8);
                              byteValue7  = ptr9[3];
                              value22     = byteValue4 | (uint16)(byteValue3 << 8) | ((uint16)(byteValue2 | (byteValue << 8)) << 16);
                              byteValue8  = ptr9[2];
                              value23     = ptr5[8] | (ptr5[9] << 8);
                              byteValue9  = ptr5[11];
                              byteValue10 = ptr5[10];
                              byteValue11 = ptr5[12];
                              ptr10       = ptr5 + 12;
                              byteValue12 = ptr5[13];
                              value24     = value21 | ((uint16)(byteValue8 | (byteValue7 << 8)) << 16);
                              ptr5       += 16;
                              byteValue13 = ptr10[3];
                              value25     = value22 | ((uint64)value24 << 32);
                              byteValue14 = ptr10[2];
                              value26     = value25 & 0xFFFFFFFFFFFFF000LL;
                              value27     = value23 | ((uint16)(byteValue10 | (byteValue9 << 8)) << 16);
                              value28     = (value25 & 0xFFFFF000) >> 16;
                              *(ptr7 - 8) = 0;
                              ptr11       = ptr7 - 8;
                              ptr11[3]    = (value25 & 0xFFFFF000) >> 24;
                              value29     = (value27
                                             | ((uint64)((uint16)(byteValue11 | (byteValue12 << 8))
                                                         | ((uint16)(byteValue14 | (byteValue13 << 8)) << 16)) << 32))
                                            + value25;
                              ptr11[2]    = value28;
                              ptr11[4]    = value24;
                              ptr12       = ptr7 - 4;
                              *(ptr7 - 3) = byteValue5;
                              if ((value29 & 0xFFF) != 0) {
                                value29 = (value29 + 4095) & 0xFFFFFFFFFFFFF000LL;
                              }

                              value30     = value29 - value26;
                              *(ptr7 - 7) = BYTE1 (value26);
                              ptr7[5]     = BYTE5 (value30);
                              *ptr7       = value30;
                              ptr7[3]     = BYTE3 (value30);
                              ptr7[2]     = BYTE2 (value30);
                              ptr7[1]     = BYTE1 (value30);
                              ptr13       = ptr7 + 16;
                              ptr7[4]     = BYTE4 (value30);
                              ptr14       = ptr7 + 4;
                              ptr14[3]    = HIBYTE (value30);
                              ptr14[2]    = BYTE6 (value30);
                              ptr7        = ptr13;
                              ptr12[3]    = byteValue7;
                              ptr12[2]    = byteValue8;
                            } while (value20 != value55);

                            value31 = 0;
                            p_ctx   = &pVMList2->ctx;
                            ptr15   = buffer2 + 1;
                            do {
                              value32 = *((_DWORD *)p_ctx - 2);
                              value33 = *((_DWORD *)p_ctx - 1);
                              value34 = *p_ctx;
                              ++value31;
                              value35                = *((_DWORD *)p_ctx + 2);
                              p_ctx                 += 3;
                              *((_DWORD *)ptr15 - 2) = value32;
                              *((_DWORD *)ptr15 - 1) = value33;
                              *ptr15                 = value34;
                              *((_DWORD *)ptr15 + 2) = value35;
                              ptr15                 += 3;
                            } while (value31 != value2);

                            value36 = 0;
                            ptr16   = pBuffer;
                            ptr17   = vmList;
                            do {
                              value37 = *ptr17++;
                              ++value36;
                              *(_DWORD *)ptr16 = value37;
                              ptr16            = (uint64 *)((char *)ptr16 + 4);
                            } while (value36 != uNumSourceVm);

                            bufferc = pBuffer;
                            smc     = hyp_make_smc (
                                        0x2000C16u,
                                        0x80001117,
                                        0x7FFFFFFFu,
                                        1u,
                                        1u,
                                        allocBufferShmBridge,
                                        16 * value55,
                                        pBuffer,
                                        size3,
                                        buffer2,
                                        size2,
                                        0,
                                        VMList
                                        );
                            status  = VMList[0].uSize;
                            value54 = smc;
                            hyp_free_buffer_shm_bridge (buffer2, size2);
                            hyp_free_buffer_shm_bridge (allocBufferShmBridge, 16 * value55);
                            hyp_free_buffer_shm_bridge (bufferc, size3);
                            if (value54) {
                              status = AC_ERR_TZ_ASSIGN_SMC_FAILED;
LABEL_164:
                              hyp_log (4u, "ACSmmuTZAssignExt failed %x", status);
                              goto LABEL_225;
                            }

                            if (status) {
                              goto LABEL_164;
                            }

LABEL_166:
                            acSharedVMConversion3 = ACSharedVMConversion ((ACVirtualMachineId)*vmList);
                            if ((uint32)ACSmmuGetVmCfgType (acSharedVMConversion3) > AC_SMMU_IPA_NOT_EQUALS_PA) {
                              value38 = 67;
                              goto LABEL_221;
                            }

                            if (!bHlosRegionMappedinEl2) {
                              goto LABEL_182;
                            }

                            value39                  = 0;
                            acMapAttributes2         = VMList;
                            hypMemprotDstVMPermInfo4 = pVMList2;
                            do {
                              dstVM5 = hypMemprotDstVMPermInfo4->dstVM;
                              ++hypMemprotDstVMPermInfo4;
                              ++value39;
                              LODWORD (acMapAttributes2->uSize) = dstVM5;
                              acMapAttributes2                  = (ACMapAttributesType *)((char *)acMapAttributes2 + 4);
                            } while (value39 != value2);

                            value40 = 0;
                            value41 = 0;
                            ptr18   = vmList;
                            do {
                              value42 = *ptr18++;
                              ++value40;
                              value41 |= ((uint32)(value42 - 8) < 0x23)
                                         & (uint32)(0x60020062FuLL >> ((uint8)value42 - 8));
                            } while (value40 != uNumSourceVm);

                            if (  ACIsVminVmList (AC_VM_HLOS, (ACVirtualMachineId *)VMList, uNumDestVM)
                               && (  ACIsVminVmList (AC_VM_TZ, (ACVirtualMachineId *)vmList, uNumSourceVm)
                                  || ACIsVminVmList (AC_VM_MSS_MSA, (ACVirtualMachineId *)vmList, uNumSourceVm)
                                  || ACIsVminVmList (AC_VM_TZ_UNMAPPED, (ACVirtualMachineId *)vmList, uNumSourceVm)
                                  || ACIsVminVmList (AC_VM_HLOS_UNMAPPED, (ACVirtualMachineId *)vmList, uNumSourceVm)
                                  || ACIsVminVmList (AC_VM_SPSS_SP, (ACVirtualMachineId *)vmList, uNumSourceVm)
                                  || (uNumDestVM == 1) && !value41))
                            {
                              byteValue15 = 0;
                            } else {
LABEL_182:
                              byteValue15 = 1;
                            }

                            value43                  = 0;
                            acVirtualMachineId3      = eDestinationVmList;
                            hypMemprotDstVMPermInfo5 = pVMList2;
                            do {
                              dstVM6 = hypMemprotDstVMPermInfo5->dstVM;
                              ++hypMemprotDstVMPermInfo5;
                              ++value43;
                              *acVirtualMachineId3++ = dstVM6;
                            } while (value43 != value2);

                            uSharedVmMask    = ACConvertVmlistToMask (eDestinationVmList, uNumDestVM);
                            Mask             = ACConvertVmlistToReadMask (pVMList2, uNumDestVM);
                            p_dstVMperm      = &pVMList2->dstVMperm;
                            uWriteVmMaska    = ACConvertVmlistToWriteMask (pVMList2, uNumDestVM);
                            p_eMemAttributes = &pDestinationAttrInfo->eMemAttributes;
                            value51          = -1;
                            value53          = 37;
                            do {
                              acSharedVMConversion4  = ACSharedVMConversion ((ACVirtualMachineId)*(p_dstVMperm - 1));
                              value44                = *p_dstVMperm;
                              vm                     = acSharedVMConversion4;
                              VMList[0].uPermissions = *p_dstVMperm;
                              if (pDestinationAttrInfo) {
                                eMemAttributes2         = *p_eMemAttributes;
                                VMList[0].eShareability = *(p_eMemAttributes - 1);
                              } else {
                                eMemAttributes2         = AC_CACHE_OUTER_WB_INNER_WB;
                                VMList[0].eShareability = AC_MEMORY_SHAREABLE_NONE;
                              }

                              hypMemprotIpaInfo3       = pMappings;
                              ptr19                    = ptr21;
                              VMList[0].eMemAttributes = eMemAttributes2;
                              value45                  = 0;
                              bufferb                  = acSharedVMConversion4 != AC_VM_HLOS || value44 != 4;
                              do {
                                bYTE3                     = BYTE3 (hypMemprotIpaInfo3->IPAaddr);
                                bYTE2                     = BYTE2 (hypMemprotIpaInfo3->IPAaddr);
                                lobyte2                   = LOBYTE (hypMemprotIpaInfo3->IPAaddr) | (BYTE1 (hypMemprotIpaInfo3->IPAaddr) << 8);
                                LODWORD (VMList[0].uSize) = LOBYTE (hypMemprotIpaInfo3->IPAsize)
                                                            | (uint16)(BYTE1 (hypMemprotIpaInfo3->IPAsize) << 8)
                                                            | ((uint16)(BYTE2 (hypMemprotIpaInfo3->IPAsize)
                                                                        | (BYTE3 (hypMemprotIpaInfo3->IPAsize) << 8)) << 16);
                                HIDWORD (VMList[0].uSize) = HIDWORD (hypMemprotIpaInfo3->IPAsize);
                                value46                   = lobyte2 | ((uint16)(bYTE2 | (bYTE3 << 8)) << 16);
                                if (ptr21) {
                                  hypMemprotIpaInfo4 = (hyp_memprot_ipa_info_t *)ptr19;
                                } else {
                                  hypMemprotIpaInfo4 = hypMemprotIpaInfo3;
                                }

                                LODWORD (VMList[0].uInputAddr)  = value46;
                                HIDWORD (VMList[0].uInputAddr)  = HIDWORD (hypMemprotIpaInfo3->IPAaddr);
                                LODWORD (VMList[0].uOutputAddr) = LOBYTE (hypMemprotIpaInfo4->IPAaddr)
                                                                  | (uint16)(BYTE1 (hypMemprotIpaInfo4->IPAaddr) << 8)
                                                                  | ((uint16)(BYTE2 (hypMemprotIpaInfo4->IPAaddr)
                                                                              | (BYTE3 (hypMemprotIpaInfo4->IPAaddr) << 8)) << 16);
                                HIDWORD (VMList[0].uOutputAddr) = HIDWORD (hypMemprotIpaInfo4->IPAaddr);
                                ACSmmuUpdateDefaultAttr (VMList);
                                if (IsACVMTypeSmmu (vm)) {
                                  if ((byteValue15 & 1) == 0) {
                                    sizevar.size       = VMList[0].uSize;
                                    sizevar.inputAddr  = VMList[0].uInputAddr;
                                    sizevar.outputAddr = VMList[0].uOutputAddr;
                                    sizevar.perm       = VM_PERM_RW;
                                    sizevar.shareAttr  = VM_SHARE_INNER;
                                    sizevar.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
                                    if (VMMap_NoCommit_Forced (AC_VM_HYP, &sizevar)) {
                                      goto LABEL_220;
                                    }

                                    VMCommitMappings (AC_VM_HYP);
                                  }

                                  result = VMMap_NoCommit_Forced (vm, (const VMMapAttr_t *)VMList);
                                  if (result) {
                                    hyp_log (3u, "VMMap_NoCommit failed %x", result);
LABEL_220:
                                    value38 = 7;
                                    goto LABEL_221;
                                  }
                                }

                                if (!bufferb && (bHypColdBootComplete == 0)) {
                                  *(_QWORD *)d      = VMList[0].uSize;
                                  *(_QWORD *)&d[8]  = VMList[0].uInputAddr;
                                  *(_QWORD *)&d[16] = VMList[0].uOutputAddr;
                                  if ((uint32)ACAddMemoryInMemoryList (
                                                &pHlosROMemoryTableHead,
                                                (const ACMapAddrType *)d,
                                                uSharedVmMask,
                                                Mask,
                                                uWriteVmMaska,
                                                AC_VM_NONE,
                                                0,
                                                0
                                                ))
                                  {
                                    goto LABEL_222;
                                  }
                                }

                                ++ptr19;
                                ++value45;
                                ++hypMemprotIpaInfo3;
                              } while (value45 < value55);

                              p_eMemAttributes += 2;
                              p_dstVMperm      += 6;
                              ++value51;
                            } while (value51 < value3);

                            value47 = 0;
                            ptr20   = (uint8 *)&pMappings->IPAsize;
                            while (2) {
                              uInputAddr2 = *(ptr20 - 8)
                                            | (uint16)(*(ptr20 - 7) << 8)
                                            | ((uint16)(*(ptr20 - 6) | (*(ptr20 - 5) << 8)) << 16)
                                            | ((uint64)((uint16)(*(ptr20 - 4) | (*(ptr20 - 3) << 8))
                                                        | ((uint16)(*(ptr20 - 2) | (*(ptr20 - 1) << 8)) << 16)) << 32);
                              addr = uInputAddr2;
                              if (ptr21) {
                                addr = ptr21[value47];
                              }

                              uSize3 = *ptr20
                                       | (uint16)(ptr20[1] << 8)
                                       | ((uint16)(ptr20[2] | (ptr20[3] << 8)) << 16)
                                       | ((uint64)((uint16)(ptr20[4] | (ptr20[5] << 8))
                                                   | ((uint16)(ptr20[6] | (ptr20[7] << 8)) << 16)) << 32);
                              if (uNumDestVM < 2) {
                                eVm2 = pVMList2->dstVM;
                                if (uACSharedVMListMapSize) {
                                  value48        = 0;
                                  acSharedVMList = ACSharedVMList;
                                  while (acSharedVMList->eSharedVM != eVm2) {
                                    ++value48;
                                    ++acSharedVMList;
                                    if (uACSharedVMListMapSize <= value48) {
                                      goto LABEL_211;
                                    }
                                  }

                                  ns[0] = *ptr20
                                          | (uint16)(ptr20[1] << 8)
                                          | ((uint16)(ptr20[2] | (ptr20[3] << 8)) << 16);
                                  ns[1]           = *((_DWORD *)ptr20 + 1);
                                  value56         = uInputAddr2;
                                  value57         = addr;
                                  attr2           = (const ACMapAddrType *)ns;
                                  pMemoryListHead = &pSharedVMMemoryTableHead;
                                  goto LABEL_216;
                                }

LABEL_211:
                                if (ACTypeIs (eVm2, AC_MASTER_XPU)) {
                                  buffer4[0]      = uSize3;
                                  buffer4[1]      = uInputAddr2;
                                  buffer4[2]      = addr;
                                  attr2           = (const ACMapAddrType *)buffer4;
                                  pMemoryListHead = &pMasterSideMPUProtectedMemoryTableHead;
                                  goto LABEL_216;
                                }

                                if (pVMList2->dstVM == 14) {
                                  mem_info.uSize       = uSize3;
                                  mem_info.uInputAddr  = uInputAddr2;
                                  mem_info.uOutputAddr = addr;
                                  attr2                = &mem_info;
                                  pMemoryListHead      = &pHlosUnmappedMemoryTableHead;
                                  goto LABEL_216;
                                }
                              } else {
                                attr2         = (const ACMapAddrType *)pMapStatus;
                                pMapStatus[0] = *ptr20
                                                | (uint16)(ptr20[1] << 8)
                                                | ((uint16)(ptr20[2] | (ptr20[3] << 8)) << 16);
                                pMapStatus[1]   = *((VMMapStatus_t *)ptr20 + 1);
                                value58         = uInputAddr2;
                                pMemoryListHead = &pSharedMemoryTableHead;
                                value59         = addr;
LABEL_216:
                                if ((uint32)ACAddMemoryInMemoryList (
                                              pMemoryListHead,
                                              attr2,
                                              uSharedVmMask,
                                              Mask,
                                              uWriteVmMaska,
                                              AC_VM_NONE,
                                              0,
                                              0
                                              ))
                                {
                                  value38 = 37;
LABEL_221:
                                  value53 = value38;
LABEL_222:
                                  if (value53) {
                                    hyp_log (4u, "ACSmmuMapAndUpdateListExt failed %x", value53);
                                    status = AC_FAILURE;
                                  } else {
                                    status = AC_SUCCESS;
                                  }

LABEL_225:
                                  value             = uNumSourceVm;
                                  uNumDestinationVm = uNumDestVM;
                                  ptr               = pVMList;
                                  goto LABEL_21;
                                }
                              }

                              ++value47;
                              ptr20  += 16;
                              value53 = 0;
                              if (value47 >= value55) {
                                goto LABEL_222;
                              }

                              continue;
                            }
                          }

                          hyp_free_buffer_shm_bridge (buffer2, size2);
                          buffer3 = allocBufferShmBridge;
                          size4   = 16 * value55;
                        } else {
                          buffer3 = buffer2;
                          size4   = size2;
                        }

                        hyp_free_buffer_shm_bridge (buffer3, size4);
                      }

                      status = AC_ERR_UNCACHED_ALLOC_FAILED;
                      goto LABEL_164;
                    }
                  }

                  pSourceVMAndPermList = &pSharedMemoryTableHead;
LABEL_135:
                  if (!ACRemoveMemoryFromMemoryList (pSourceVMAndPermList, outputAddr, uSize2)) {
                    goto LABEL_136;
                  }

LABEL_227:
                  status = AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
                  goto LABEL_139;
                }

                if (  ACIsVminVmList (AC_VM_MSS_MSA, (ACVirtualMachineId *)VMList, uNumDestVM)
                   || ACIsVminVmList (AC_VM_TZ_UNMAPPED, (ACVirtualMachineId *)VMList, uNumDestVM)
                   || ACIsVminVmList (AC_VM_HLOS_UNMAPPED, (ACVirtualMachineId *)VMList, uNumDestVM)
                   || ACIsVminVmList (AC_VM_SPSS_SP, (ACVirtualMachineId *)VMList, uNumDestVM)
                   || (uNumDestVM == 1) && (uNumSourceVm == 1) && acIsVminVmList2)
                {
                  byteValue16 = 1;
                  goto LABEL_82;
                }
              }
            }

            byteValue16 = 0;
            goto LABEL_82;
          }

          uNumDestinationVm = uNumDestVM;
          ptr               = 0;
          status            = AC_ERR_NULL_POINTER;
          pNode             = 0;
        } else {
          uNumDestinationVm = uNumDestVM;
          pNode             = 0;
          status            = AC_ERR_RULE_NOT_FOUND;
        }

LABEL_23:
        value5 = uNumDestinationVm;
        for (i = 0; i != value; ++i) {
          vmid = *vmList++;
          VMCommitMappings (vmid);
        }

        uNumDestinationVm = value5;
        goto LABEL_26;
      }
    }
  }

LABEL_21:
  pNode = ptr;
  if (vmList && value) {
    goto LABEL_23;
  }

LABEL_26:
  if (pVMList2 && uNumDestinationVm) {
    value6 = 0;
    value7 = uNumDestinationVm;
    do {
      vmid2 = pVMList2->dstVM;
      ++pVMList2;
      VMCommitMappings (vmid2);
      ++value6;
    } while (value6 != value7);
  }

  if (ptr) {
    ACFreeMemory (pNode, 24LL * value);
  }

  if (status) {
    hyp_log (3u, "Assign failed %d\n", status);
  }

  return status;
}

// Original: 0x857379cc
AC_ERROR_CODE
ACSmmuHlosMapMemoryRange (
  ACMapAddrType  *pMappings,
  uint32         uNumMappings,
  uint32         uPerm
  )
{
  ACSmmuCfgType     VmCfgType;
  AC_ERROR_CODE     result;
  uint64            value;
  uint64            value2;
  ACMapAddrType     *acMapAddr;
  uint64            uInputAddr;
  ACMemoryInfoType  *pROMemoryList;
  uint64_t          *p_uOutputAddr;
  uint64_t          value3;
  int64             value4;
  uint64            *i;
  uint64_t          size2;
  uint64_t          inputAddr2;
  uint64_t          uOutputAddress;
  ACStatusTypeId    eStatus;
  uint32            pRetVal;
  VMMapAttr_t       pMapAttrvar;
  VMMapStatus_t     pMapStatus;
  uint64            pOutputAddr;

  VmCfgType = ACSmmuGetVmCfgType (AC_VM_HLOS);
  result    = AC_ERR_VALIDATION_FAIL1;
  if (pMappings && uNumMappings) {
    if ((uPerm & 0xFFFFFFFC) == 4) {
      if (HIDWORD (pMappings->uSize)) {
        return AC_ERR_SIZE_GREATER_THAN_32BITS;
      } else {
        value     = 0;
        value2    = uNumMappings;
        acMapAddr = pMappings;
        while (1) {
          uInputAddr = acMapAddr->uInputAddr;
          if (VmCfgType == AC_SMMU_IPA_NOT_EQUALS_PA) {
            result = ACSmmuGetOutPutAddress (AC_VM_HLOS, acMapAddr->uInputAddr, acMapAddr->uSize, &pOutputAddr);
            if (result) {
              return result;
            }

            uInputAddr = pOutputAddr;
          } else {
            pOutputAddr = acMapAddr->uInputAddr;
          }

          result = ACIsDeviceMemoryRange (uInputAddr, acMapAddr->uSize, &pRetVal);
          if (result) {
            break;
          }

          if (pRetVal != 1) {
            hyp_log (3u, "Device Memory used in ACMapMemoryRangeExt");
            return AC_ERR_IS_DEVICE_MEMORY;
          }

          pROMemoryList = ACCheckMemoryInMemoryList (pHlosROMemoryTableHead, uInputAddr, acMapAddr->uSize, &eStatus);
          if (eStatus != AC_ABSENT) {
            if (pROMemoryList) {
              ACFreeMemoryList (pROMemoryList);
            }

            return AC_ERR_CANNOT_CHANGE_HLOS_RO_MEMORY;
          }

          p_uOutputAddr = &acMapAddr->uOutputAddr;
          if (VmCfgType == AC_SMMU_IPA_NOT_EQUALS_PA) {
            p_uOutputAddr = &acMapAddr->uInputAddr;
          }

          value3 = *p_uOutputAddr;
          if (VMIsMapped (AC_VM_HLOS, *p_uOutputAddr, acMapAddr->uSize, &pMapStatus)) {
            hyp_log (3u, "VMIsMapped Failed");
            return AC_ERR_VMISMAPPED_FAILED;
          }

          if (pMapStatus != VM_MAPPED) {
            hyp_log (3u, "Memory is not owned byHLOS VM Address - %x  Size - %x ", value3, acMapAddr->uSize);
            return AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
          }

          ++value;
          ++acMapAddr;
          if (value >= value2) {
            value4 = 0;
            for (i = &pMappings->uInputAddr; ; i += 3) {
              pMapAttrvar.perm       = uPerm;
              pMapAttrvar.shareAttr  = VM_SHARE_NONE;
              size2                  = *(i - 1);
              inputAddr2             = *i;
              uOutputAddress         = i[1];
              pMapAttrvar.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
              pMapAttrvar.size       = size2;
              pMapAttrvar.inputAddr  = inputAddr2;
              pMapAttrvar.outputAddr = uOutputAddress;
              result                 = VMMap (AC_VM_HLOS, &pMapAttrvar);
              if (result) {
                break;
              }

              if (++value4 >= value2) {
                return result;
              }
            }

            return AC_ERR_VM_MAP_FAIL3;
          }
        }
      }
    } else {
      return AC_ERR_INCORRECT_PERM;
    }
  }

  return result;
}

// Original: 0x85737be4
int
ACSmmuAddToSharedMemoryTable (
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  ACMapAddrType                  *pMappings,
  uint64                         uHandle,
  ACVirtualMachineId             eCallerVmId
  )
{
  int                            result;
  uint64                         uSize;
  uint64                         uInputAddr;
  uint64                         uOutputAddr;
  int64                          value;
  ACVirtualMachineId             *acVirtualMachineId;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo;
  uint32                         dstVM;
  uint64                         Mask;
  uint64                         uWriteVmMask;
  uint64                         uSharedVmMask;
  uint32                         acIsMemoryCompletelyPartofList;
  ACMemoryInfoType               **pMemoryListHead;
  uint32                         acIsMemoryCompletelyPartofList2;
  uint32                         acIsMemoryCompletelyPartofList3;
  ACMapAddrType                  memory_info;
  ACVirtualMachineId             pSourceVmList[48];

  if (uNumDestinationVm - 1 > 0x2E) {
    return 81;
  }

  result = 64;
  if (pDestinationVMList && pMappings) {
    uSize                   = pMappings->uSize;
    uInputAddr              = pMappings->uInputAddr;
    uOutputAddr             = pMappings->uOutputAddr;
    value                   = 0;
    acVirtualMachineId      = pSourceVmList;
    hypMemprotDstVMPermInfo = pDestinationVMList;
    do {
      dstVM = hypMemprotDstVMPermInfo->dstVM;
      ++hypMemprotDstVMPermInfo;
      ++value;
      *acVirtualMachineId++ = dstVM;
    } while (value != uNumDestinationVm);

    Mask                           = ACConvertVmlistToReadMask (pDestinationVMList, uNumDestinationVm);
    uWriteVmMask                   = ACConvertVmlistToWriteMask (pDestinationVMList, uNumDestinationVm);
    uSharedVmMask                  = ACConvertVmlistToMask (pSourceVmList, uNumDestinationVm);
    acIsMemoryCompletelyPartofList = ACIsMemoryCompletelyPartofList (pSharedMemoryTableHead, uOutputAddr, uSize);
    if (acIsMemoryCompletelyPartofList != 2) {
      if (!acIsMemoryCompletelyPartofList) {
        pMemoryListHead = &pSharedMemoryTableHead;
        goto LABEL_10;
      }

      acIsMemoryCompletelyPartofList2 = ACIsMemoryCompletelyPartofList (pMasterSideMPUProtectedMemoryTableHead, uOutputAddr, uSize);
      if (acIsMemoryCompletelyPartofList2 != 2) {
        if (!acIsMemoryCompletelyPartofList2 && ACRemoveMemoryFromMemoryList (&pMasterSideMPUProtectedMemoryTableHead, uOutputAddr, uSize)) {
          return 20;
        }

        acIsMemoryCompletelyPartofList3 = ACIsMemoryCompletelyPartofList (pSharedVMMemoryTableHead, uOutputAddr, uSize);
        if (acIsMemoryCompletelyPartofList3 != 2) {
          if (acIsMemoryCompletelyPartofList3) {
            goto LABEL_20;
          }

          pMemoryListHead = &pSharedVMMemoryTableHead;
LABEL_10:
          if (!ACRemoveMemoryFromMemoryList (pMemoryListHead, uOutputAddr, uSize)) {
LABEL_20:
            memory_info.uSize       = uSize;
            memory_info.uInputAddr  = uInputAddr;
            memory_info.uOutputAddr = uOutputAddr;
            if ((uint32)ACAddMemoryInMemoryList (
                          &pSharedMemoryTableHead,
                          &memory_info,
                          uSharedVmMask,
                          Mask,
                          uWriteVmMask,
                          eCallerVmId,
                          0,
                          uHandle
                          ))
            {
              return 37;
            } else {
              return 0;
            }
          }

          return 20;
        }
      }
    }

    return 74;
  }

  return result;
}

// Original: 0x85737dc4
int
ACSmmuRemoveVMOwnershipFromSharedMemoryTable (
  uint64              uHandle,
  ACVirtualMachineId  eCallerVmId,
  ACVirtualMachineId  uVMToBeRemoved
  )
{
  int               result;
  ACMemoryInfoType  *pMemoryList;
  int64             value;
  uint64            uMemoryStart;
  uint64            uSize;
  int               value2;
  int               value3;
  int               value4;
  uint64            uSharedVmMask;
  uint64            uReadVmMask;
  uint64            uWriteVmMask;
  ACMemoryInfoType  **pMemoryListHead;
  uint64            uSharedVmMask2;
  uint64            uReadVmMask2;
  uint64            uWriteVmMask2;
  ACMapAddrType     *p_attr;
  uint64            uReadVmMask3;
  uint64            uWriteVmMask3;
  int64             value5;
  int               value6;
  uint32            value7;
  ACSharedVMType    *acSharedVMList;
  int64             value8;
  int               value9;
  uint32            value10;
  ACSharedVMType    *acSharedVMList2;
  int64             value11;
  int               value12;
  uint32            value13;
  ACSharedVMType    *acSharedVMList3;
  uint64            uReadVmMask4;
  uint64            uVmMask;
  _QWORD            buffer[3];
  ACMapAddrType     attr;

  result = 89;
  if (uHandle) {
    pMemoryList = pSharedMemoryTableHead;
    if (pSharedMemoryTableHead) {
      result = 89;
      while (pMemoryList->uHandle != uHandle) {
        pMemoryList = pMemoryList->pNext;
        if (!pMemoryList) {
          return result;
        }
      }

      if (pMemoryList->eCallerVmId != eCallerVmId) {
        return 89;
      }

      value = ~(1LL << uVMToBeRemoved);
      if (ACCalculateNumBitsSet (pMemoryList->uSharedVmMask & value) != 1) {
        result                      = 0;
        uReadVmMask3                = pMemoryList->uReadVmMask & value;
        uWriteVmMask3               = pMemoryList->uWriteVmMask & value;
        pMemoryList->uSharedVmMask &= value;
        pMemoryList->uReadVmMask    = uReadVmMask3;
        pMemoryList->uWriteVmMask   = uWriteVmMask3;
        return result;
      }

      uMemoryStart = pMemoryList->uMemoryStart;
      uSize        = pMemoryList->uSize;
      value2       = 0;
      while (!(pMemoryList->uSharedVmMask & value & (1LL << value2++))) {
      }

      if (ACTypeIs ((ACVirtualMachineId)(value2 - 1), AC_MASTER_XPU)) {
        goto LABEL_18;
      }

      value3 = 0;
      while (!(pMemoryList->uReadVmMask & value & (1LL << value3++))) {
      }

      if (ACTypeIs ((ACVirtualMachineId)(value3 - 1), AC_MASTER_XPU)) {
        goto LABEL_18;
      }

      value4 = 0;
      while (!(pMemoryList->uWriteVmMask & value & (1LL << value4++))) {
      }

      if (ACTypeIs ((ACVirtualMachineId)(value4 - 1), AC_MASTER_XPU)) {
LABEL_18:
        uSharedVmMask    = pMemoryList->uSharedVmMask;
        uReadVmMask      = pMemoryList->uReadVmMask;
        uWriteVmMask     = pMemoryList->uWriteVmMask;
        attr.uSize       = uSize;
        attr.uInputAddr  = uMemoryStart;
        pMemoryListHead  = &pMasterSideMPUProtectedMemoryTableHead;
        uSharedVmMask2   = uSharedVmMask & value;
        attr.uOutputAddr = uMemoryStart;
        uReadVmMask2     = uReadVmMask & value;
        uWriteVmMask2    = uWriteVmMask & value;
        p_attr           = &attr;
      } else {
        value5         = 0;
        uSharedVmMask2 = pMemoryList->uSharedVmMask & value;
        do {
          value6 = value5;
        } while (!(uSharedVmMask2 & (1LL << value5++)));

        if (uACSharedVMListMapSize) {
          value7         = 0;
          acSharedVMList = ACSharedVMList;
          while (acSharedVMList->eSharedVM != value6) {
            ++value7;
            ++acSharedVMList;
            if (uACSharedVMListMapSize <= value7) {
              goto LABEL_29;
            }
          }
        } else {
LABEL_29:
          value8 = 0;
          do {
            value9 = value8;
          } while (!(pMemoryList->uReadVmMask & value & (1LL << value8++)));

          if (uACSharedVMListMapSize) {
            value10         = 0;
            acSharedVMList2 = ACSharedVMList;
            while (acSharedVMList2->eSharedVM != value9) {
              ++value10;
              ++acSharedVMList2;
              if (uACSharedVMListMapSize <= value10) {
                goto LABEL_35;
              }
            }
          } else {
LABEL_35:
            value11 = 0;
            do {
              value12 = value11;
            } while (!(pMemoryList->uWriteVmMask & value & (1LL << value11++)));

            if (!uACSharedVMListMapSize) {
LABEL_41:
              result = ACRemoveMemoryFromMemoryList (&pSharedMemoryTableHead, pMemoryList->uMemoryStart, pMemoryList->uSize);
              if (result) {
                return 20;
              }

              return result;
            }

            value13         = 0;
            acSharedVMList3 = ACSharedVMList;
            while (acSharedVMList3->eSharedVM != value12) {
              ++value13;
              ++acSharedVMList3;
              if (uACSharedVMListMapSize <= value13) {
                goto LABEL_41;
              }
            }
          }
        }

        uReadVmMask4    = pMemoryList->uReadVmMask;
        uVmMask         = pMemoryList->uWriteVmMask;
        pMemoryListHead = &pSharedVMMemoryTableHead;
        buffer[0]       = uSize;
        buffer[1]       = uMemoryStart;
        p_attr          = (ACMapAddrType *)buffer;
        buffer[2]       = uMemoryStart;
        uReadVmMask2    = uReadVmMask4 & value;
        uWriteVmMask2   = uVmMask & value;
      }

      if ((uint32)ACAddMemoryInMemoryList (pMemoryListHead, p_attr, uSharedVmMask2, uReadVmMask2, uWriteVmMask2, AC_VM_NONE, 0, 0)) {
        return 89;
      }

      goto LABEL_41;
    }
  }

  return result;
}

// Original: 0x857380a4
uint32
ACHypGetMemoryPerm (
  uint64          uStart,
  uint64          uSize,
  ACMemoryVmInfo  *pVMInfo,
  uint32          uVMInfoSize
  )
{
  AC_ERROR_CODE     status;
  ACMemoryInfoType  *pSharedMemoryList;
  ACMemoryInfoType  *pMemoryListHead;
  ACMemoryInfoType  *pHLOSROMemoryList;
  ACMemoryInfoType  *pMasterMPUMemoryList;
  ACMemoryInfoType  *pSharedVMMemoryList;
  ACMemoryInfoType  *pHLOSUnmapMemoryList;
  uint32            uEntryCount;
  uint32            pRetVal;
  ACStatusTypeId    eStatus;

  uEntryCount = 0;
  if (!pVMInfo) {
    return 53;
  }

  status = ACIsDeviceMemoryRange (uStart, uSize, &pRetVal);
  if (status == AC_SUCCESS) {
    if (pRetVal != 1) {
      hyp_log (3u, "Device Memory used in ACMapMemoryRangeExt");
      return 22;
    }

    pSharedMemoryList = ACCheckMemoryInMemoryList (pHlosROMemoryTableHead, uStart, uSize, &eStatus);
    pMemoryListHead   = pSharedMemoryList;
    if (eStatus != AC_ABSENT) {
      pMasterMPUMemoryList = 0;
      pHLOSUnmapMemoryList = 0;
      pHLOSROMemoryList    = 0;
      status               = AC_ERR_OVERLAPPING_MEMORY;
      if (!pSharedMemoryList) {
        goto LABEL_11;
      }

      goto LABEL_10;
    }

    pHLOSROMemoryList    = ACCheckMemoryInMemoryList (pSharedMemoryTableHead, uStart, uSize, &eStatus);
    status               = ACGetVMPermsFromList (pHLOSROMemoryList, pVMInfo, eStatus, uVMInfoSize, &uEntryCount);
    pMasterMPUMemoryList = 0;
    if (status || (eStatus != AC_ABSENT)) {
      pHLOSUnmapMemoryList = 0;
      if (!pMemoryListHead) {
        goto LABEL_11;
      }

      goto LABEL_10;
    }

    pSharedVMMemoryList = ACCheckMemoryInMemoryList (pSharedVMMemoryTableHead, uStart, uSize, &eStatus);
    status              = ACGetVMPermsFromList (pSharedVMMemoryList, pVMInfo, eStatus, uVMInfoSize, &uEntryCount);
    if (status) {
      pHLOSUnmapMemoryList = 0;
      pMasterMPUMemoryList = 0;
      if (!pSharedVMMemoryList) {
        goto LABEL_9;
      }

LABEL_32:
      ACFreeMemoryList (pSharedVMMemoryList);
      if (!pMemoryListHead) {
        goto LABEL_11;
      }

      goto LABEL_10;
    }

    pMasterMPUMemoryList = ACCheckMemoryInMemoryList (pMasterSideMPUProtectedMemoryTableHead, uStart, uSize, &eStatus);
    status               = ACGetVMPermsFromList (pMasterMPUMemoryList, pVMInfo, eStatus, uVMInfoSize, &uEntryCount);
    if (status) {
      pHLOSUnmapMemoryList = 0;
      if (pSharedVMMemoryList) {
        goto LABEL_32;
      }
    } else {
      pHLOSUnmapMemoryList = ACCheckMemoryInMemoryList (pHlosUnmappedMemoryTableHead, uStart, uSize, &eStatus);
      if ((eStatus == AC_ABSENT) && uEntryCount) {
        status = AC_SUCCESS;
        if (pSharedVMMemoryList) {
          goto LABEL_32;
        }
      } else {
        status = AC_FAILURE;
        if (pSharedVMMemoryList) {
          goto LABEL_32;
        }
      }
    }

LABEL_9:
    if (!pMemoryListHead) {
LABEL_11:
      if (pHLOSUnmapMemoryList) {
        ACFreeMemoryList (pHLOSUnmapMemoryList);
      }

      if (pHLOSROMemoryList) {
        ACFreeMemoryList (pHLOSROMemoryList);
      }

      if (pMasterMPUMemoryList) {
        ACFreeMemoryList (pMasterMPUMemoryList);
      }

      return status;
    }

LABEL_10:
    ACFreeMemoryList (pMemoryListHead);
    goto LABEL_11;
  }

  return status;
}

// Original: 0x85738308
AC_ERROR_CODE
ACGetVMPermsFromList (
  ACMemoryInfoType  *MemoryList,
  ACMemoryVmInfo    *pVMInfo,
  ACStatusTypeId    eStatus,
  uint32            uVMInfoSize,
  uint32            *uEntryCount
  )
{
  uint64          value;
  ACMemoryVmInfo  *pMemoryList;
  uint64          *p_uReadVmMask;
  uint64          uSize;
  uint64          uReadVmMask;
  uint64          uWriteVmMask;
  uint64          value2;

  if (eStatus == AC_PARTIAL) {
    return AC_ERR_OVERLAPPING_MEMORY;
  }

  if (eStatus) {
    return AC_SUCCESS;
  }

  value = *uEntryCount;
  if (MemoryList && ((uint32)value < uVMInfoSize)) {
    pMemoryList   = &pVMInfo[value++];
    p_uReadVmMask = &pMemoryList->uReadVmMask;
    do {
      uSize                          = MemoryList->uSize;
      uReadVmMask                    = MemoryList->uReadVmMask;
      uWriteVmMask                   = MemoryList->uWriteVmMask;
      value2                         = value++;
      *(p_uReadVmMask - 2)           = MemoryList->uMemoryStart;
      *((_DWORD *)p_uReadVmMask - 2) = uSize;
      *p_uReadVmMask                 = uReadVmMask;
      p_uReadVmMask[1]               = uWriteVmMask;
      if (value2 >= uVMInfoSize) {
        break;
      }

      MemoryList     = MemoryList->pNext;
      p_uReadVmMask += 5;
    } while (MemoryList);

    LODWORD (value) = value - 1;
  }

  *uEntryCount = value;
  if ((uint32)value < uVMInfoSize) {
    return AC_SUCCESS;
  }

  return AC_ERR_STRUCT_SIZE_LESS_THAN_EXPECTED;
}
