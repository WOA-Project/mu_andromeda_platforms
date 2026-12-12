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
  Create the stage-2 tables of every configured VM, commit the static
  apertures and HLOS DDR map, then enable (or, with SMMU disabled, bypass)
  translation for the SMMU VMs.

  On any failure after the VMs exist, the pending mappings of every aperture
  VM are committed before returning the error, as in stock. A VMCreate result
  other than E_NOT_SUPPORTED for an AC_SMMU_NO_ATTACH VM ends the whole init
  with success, also as in stock.

  Original: 0x85735868
**/
int
ACSmmuStaticConfigInit (
  uint32  uSmmuDisable,
  void    *aperture_groups,
  uint32  uStatic_aperture_size
  )
{
  uint32           uTotalVMs;
  uint32           i;
  AC_ERROR_CODE    eRetVal;
  IxErrnoType      result;
  ACVmidCfg        vmidCfg;
  ACApertureGroup  *p_aperture_groups;

  p_aperture_groups = (ACApertureGroup *)aperture_groups;
  uTotalVMs         = uVmidCfgArrCount;

  for (i = 0; i < uTotalVMs; i++) {
    memcpy (&vmidCfg, &vmidCfgArr[i], sizeof (vmidCfg));
    if (vmidCfg.eVMType == AC_SMMU_NO_ATTACH) {
      result = VMCreate (vmidCfg.eVM, 0, &vmidCfg.attr);
      if (result != E_NOT_SUPPORTED) {
        return 0;
      }
    } else if (vmidCfg.eVMType == AC_SMMU) {
      result = VMCreate (vmidCfg.eVM, 0, &vmidCfg.attr);
      if (result != E_SUCCESS) {
        eRetVal = 2;
        goto Exit;
      }
    }
  }

  eRetVal = ACSmmuAperturePolicyCommit (p_aperture_groups, uStatic_aperture_size);
  if (eRetVal) {
    goto Exit;
  }

  eRetVal = ACSmmuMapDDRForHLOS ();
  if (eRetVal) {
    goto Exit;
  }

  for (i = 0; i < uStatic_aperture_size; i++) {
    VMCommitMappings (p_aperture_groups[i].eVM);
  }

  for (i = 0; i < uTotalVMs; i++) {
    memcpy (&vmidCfg, &vmidCfgArr[i], sizeof (vmidCfg));
    if (vmidCfg.eVMType != AC_SMMU) {
      continue;
    }

    if (!uSmmuDisable) {
      if (VMSetTranslationStatus (vmidCfg.eVM, 1u)) {
        eRetVal = 9;
        goto Exit;
      }
    } else if (vmidCfg.eVM == AC_VM_VIDEO_FW) {
      //
      // The video firmware VM keeps translation on even with SMMU disabled.
      //
      if (VMSetTranslationStatus (vmidCfg.eVM, 1u)) {
        eRetVal = 11;
        goto Exit;
      }
    } else if (VMSetTranslationStatus (vmidCfg.eVM, 0)) {
      eRetVal = 10;
      goto Exit;
    }
  }

  return 0;

Exit:
  for (i = 0; i < uStatic_aperture_size; i++) {
    VMCommitMappings (p_aperture_groups[i].eVM);
  }

  return eRetVal;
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

/**
  Tell whether a VM is one of the shared VMs of ACSharedVMList.

  Inlined into ACSmmuCheckIfVMsOwnTheRegion, ACSmmuMapMemoryRange and
  ACSmmuRemoveVMOwnershipFromSharedMemoryTable in stock (no symbol).

  @param[in] eVM  VM to look up.

  @return TRUE if eVM is a shared VM.
**/
static inline __attribute__ ((always_inline)) _Bool
ACIsSharedVM (
  ACVirtualMachineId  eVM
  )
{
  int  i;

  for (i = 0; i < uACSharedVMListMapSize; i++) {
    if (ACSharedVMList[i].eSharedVM == eVM) {
      return TRUE;
    }
  }

  return FALSE;
}

/**
  Return the lowest VM id set in a VM mask. The mask must not be empty.

  Inlined into ACSmmuRemoveVMOwnershipFromSharedMemoryTable in stock (no symbol).

  @param[in] uVmMask  Mask of (1 << VM id) bits.

  @return The VM of the lowest set bit.
**/
static inline __attribute__ ((always_inline)) ACVirtualMachineId
ACSmmuGetVmidFromMaskForSingleVM (
  uint64  uVmMask
  )
{
  int  i = 0;

  while ((uVmMask & (1ULL << i)) == 0) {
    i++;
  }

  return (ACVirtualMachineId)i;
}

/**
  Check that the source VMs of a memory-protection request really own the
  region: it must not be device memory or HLOS read-only memory, a shared
  region must list exactly the given VMs, and a single source VM must own the
  region in the table (or stage 2) that matches its type.

  @param[in] pVMList        Source VM list.
  @param[in] uNumVms        Entries in pVMList.
  @param[in] attr           Region (input/output address and size).
  @param[in] bExternalFlag  Unused.

  @return AC_SUCCESS or an AC_ERR_* code.

  Original: 0x85735e34
**/
AC_ERROR_CODE
ACSmmuCheckIfVMsOwnTheRegion (
  hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                         uNumVms,
  ACMapAddrType                  *attr,
  bool32                         bExternalFlag
  )
{
  ACVirtualMachineId  eVMList[AC_VM_LAST] = { 0 };
  AC_ERROR_CODE       eRetVal             = AC_SUCCESS;
  uint32              i;
  uint32              uStatus;
  ACStatusTypeId      eStatus;
  ACMemoryInfoType    *pHLOSROMemoryList = NULL;
  ACMemoryInfoType    *pSharedMemoryList = NULL;
  ACSmmuCfgType       eVmCfg;
  ACVirtualMachineId  eSrcVMTemp;
  uint64              uIsMappedAddress;
  ACMemoryInfoType    *pMasterMPUMemoryList = NULL;
  ACMemoryInfoType    *pSharedVMMemoryList  = NULL;
  ACMemoryInfoType    *pHLOSUnmapMemoryList = NULL;
  uint64              uVmMask;
  VMMapStatus_t       mapStatus;
  uint64              uOutputAddress;

  for (i = 0; i < uNumVms; i++) {
    eVMList[i] = (ACVirtualMachineId)pVMList[i].dstVM;
    if ((eVMList[i] >= AC_VM_LAST) || (eVMList[i] == AC_VM_ALL)) {
      hyp_log (3u, "Incorrect Source VM");
      return AC_ERR_INCORRECT_VM;
    }
  }

  eRetVal = ACIsDeviceMemoryRange (attr->uOutputAddr, attr->uSize, &uStatus);
  if (eRetVal != AC_SUCCESS) {
    return eRetVal;
  }

  // uStatus stays 1 when the range does not hit device memory.
  if (uStatus != 1) {
    hyp_log (3u, "Device Memory used in ACMapMemoryRangeExt");
    return AC_ERR_IS_DEVICE_MEMORY;
  }

  pHLOSROMemoryList = ACCheckMemoryInMemoryList (pHlosROMemoryTableHead, attr->uOutputAddr, attr->uSize, &eStatus);
  if (eStatus != AC_ABSENT) {
    eRetVal = AC_ERR_OVERLAPPING_MEMORY;
    goto Exit;
  }

  //
  // Shared (SHM bridge) memory: the sources must be exactly the sharing VMs.
  //
  pSharedMemoryList = ACCheckMemoryInMemoryList (pSharedMemoryTableHead, attr->uOutputAddr, attr->uSize, &eStatus);
  if (eStatus == AC_PARTIAL) {
    eRetVal = AC_ERR_OVERLAPPING_MEMORY;
    goto Exit;
  }

  if (eStatus == AC_COMPLETE) {
    if (uNumVms == 1) {
      hyp_log (3u, "Memory is shared and only 1 VM passed as source %x", attr->uOutputAddr);
      eRetVal = AC_ERR_SHARED_MEMORY_SINGLE_SOURCE;
    } else if (!ACSmmuValidateVmsInMemoryList (pSharedMemoryList, eVMList, uNumVms)) {
      hyp_log (3u, "Memory is shared and not all VMs passed as source match the owner of the shared memory");
      eRetVal = AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH;
    }

    goto Exit;
  }

  if (uNumVms > 1) {
    hyp_log (3u, "Memory is not shared and source VM is greater than 1");
    eRetVal = AC_ERR_NOT_SHARED_MEMORY_MULTIPLE_SOURCE_GIVEN;
    goto Exit;
  }

  //
  // Single source VM: look the region up where that kind of VM keeps it.
  //
  eVmCfg           = ACSmmuGetVmCfgType (eVMList[0]);
  eSrcVMTemp       = ACSharedVMConversion (eVMList[0]);
  uIsMappedAddress = (eVmCfg == AC_SMMU_IPA_NOT_EQUALS_PA) ? attr->uInputAddr : attr->uOutputAddr;

  if (ACIsSharedVM (eVMList[0])) {
    pSharedVMMemoryList = ACCheckMemoryInMemoryList (pSharedVMMemoryTableHead, uIsMappedAddress, attr->uSize, &eStatus);
    if (eStatus == AC_COMPLETE) {
      if (!ACSmmuValidateVmsInMemoryList (pSharedVMMemoryList, eVMList, uNumVms)) {
        hyp_log (3u, "Memory is shared and not all VMs passed as source match the owner of the SharedVM memory");
        eRetVal = AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH;
      }
    } else if (eStatus == AC_ABSENT) {
      hyp_log (
        3u,
        "Memory is not owned by this SharedVM typer VM | Address - %x  Size - %x VM - %x",
        uIsMappedAddress,
        attr->uSize,
        eVMList[0]
        );
      eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
    } else if (eStatus == AC_PARTIAL) {
      hyp_log (3u, "Memory is overlapping with SharedVM memory range partially");
      eRetVal = AC_ERR_OVERLAPPING_MEMORY;
    }
  } else if (ACTypeIs (eSrcVMTemp, AC_MASTER_XPU)) {
    pMasterMPUMemoryList = ACCheckMemoryInMemoryList (pMasterSideMPUProtectedMemoryTableHead, uIsMappedAddress, attr->uSize, &eStatus);
    if (eStatus == AC_PARTIAL) {
      hyp_log (3u, "Memory is overlapping with pMasterSideMPUProtectedMemoryTableHead memory range partially ");
      eRetVal = AC_ERR_OVERLAPPING_MEMORY;
    } else if (eStatus == AC_COMPLETE) {
      uVmMask = ACConvertVmlistToMask (eVMList, uNumVms);
      if ((pMasterMPUMemoryList->uReadVmMask != uVmMask) || (pMasterMPUMemoryList->uWriteVmMask != uVmMask)) {
        hyp_log (
          3u,
          "Memory is not owned by this Master side VMs | Address - %x  Size - %x VM - %x",
          uIsMappedAddress,
          attr->uSize,
          eVMList[0]
          );
        eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
      }
    } else if (eStatus == AC_ABSENT) {
      hyp_log (
        3u,
        "Memory is not owned by this Master side VMs | Address - %x  Size - %x VM - %x",
        uIsMappedAddress,
        attr->uSize,
        eVMList[0]
        );
      eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
    }
  } else if (eVMList[0] == AC_VM_HLOS_UNMAPPED) {
    pHLOSUnmapMemoryList = ACCheckMemoryInMemoryList (pHlosUnmappedMemoryTableHead, uIsMappedAddress, attr->uSize, &eStatus);
    if (eStatus == AC_ABSENT) {
      // The stock format string carries zero-width spaces (U+200B) before each %x.
      hyp_log (3u, "Memory is not owned by this source VM Address - \xE2\x80\x8B%x  Size - \xE2\x80\x8B%x VM - \xE2\x80\x8B%x", uIsMappedAddress, attr->uSize, eVMList[0]);
      eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
    } else if (eStatus == AC_PARTIAL) {
      hyp_log (3u, "Memory is overlapping with pHlosUnmappedMemoryTableHead memory range partially ");
      eRetVal = AC_ERR_OVERLAPPING_MEMORY;
    }
  } else if (ACTypeIs (eVMList[0], AC_SMMU) || ACTypeIs (eVMList[0], AC_SMMU_NO_INIT)) {
    pSharedVMMemoryList = ACCheckMemoryInMemoryList (pSharedVMMemoryTableHead, uIsMappedAddress, attr->uSize, &eStatus);
    if (pSharedVMMemoryList != NULL) {
      hyp_log (3u, "Memory is owned by SHAREDVM and not by SMMU type source VM ");
      eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
      goto Exit;
    }

    if (VMIsMapped (eVMList[0], uIsMappedAddress, attr->uSize, &mapStatus) != E_SUCCESS) {
      hyp_log (3u, "VMIsMapped Failed");
      eRetVal = AC_ERR_VMISMAPPED_FAILED;
      goto Exit;
    }

    if (mapStatus != VM_MAPPED) {
      hyp_log (
        3u,
        "Memory is not owned by this source VM Address - %x  Size - %x VM - %x",
        uIsMappedAddress,
        attr->uSize,
        eVMList[0]
        );
      eRetVal = AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM;
      goto Exit;
    }

    if (eVmCfg == AC_SMMU_IPA_NOT_EQUALS_PA) {
      eRetVal = ACSmmuGetOutPutAddress (eSrcVMTemp, attr->uInputAddr, attr->uSize, &uOutputAddress);
      if (eRetVal != AC_SUCCESS) {
        goto Exit;
      }

      if (attr->uOutputAddr != uOutputAddress) {
        eRetVal = AC_ERR_OUTPUT_ADDRESS_MISMATCH;
        goto Exit;
      }
    }
  }

Exit:
  if (pSharedVMMemoryList != NULL) {
    ACFreeMemoryList (pSharedVMMemoryList);
  }

  if (pHLOSROMemoryList != NULL) {
    ACFreeMemoryList (pHLOSROMemoryList);
  }

  if (pHLOSUnmapMemoryList != NULL) {
    ACFreeMemoryList (pHLOSUnmapMemoryList);
  }

  if (pSharedMemoryList != NULL) {
    ACFreeMemoryList (pSharedMemoryList);
  }

  if (pMasterMPUMemoryList != NULL) {
    ACFreeMemoryList (pMasterMPUMemoryList);
  }

  return eRetVal;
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
  Return the index of a VM in vmidCfgArr.

  Inlined into ACSmmuGetVmCfgType in stock (no symbol).

  @param[in] eVm  VM to look up.

  @return Index in vmidCfgArr, or -1 when the VM is not configured.
**/
static inline __attribute__ ((always_inline)) int32
ACSmmuGetCfgArrIndex (
  ACVirtualMachineId  eVm
  )
{
  int32  i;

  for (i = 0; i < uVmidCfgArrCount; i++) {
    if (vmidCfgArr[i].eVM == eVm) {
      return i;
    }
  }

  return -1;
}

/**
  Return the SMMU configuration type of a VM.

  @param[in] eVm  VM to look up.

  @return SMMU configuration type of a VM, or AC_SMMU_ERR when it is not configured.

  Original: 0x85736440
**/
ACSmmuCfgType
ACSmmuGetVmCfgType (
  ACVirtualMachineId  eVm
  )
{
  int32  nIndex;

  nIndex = ACSmmuGetCfgArrIndex (eVm);
  if (nIndex < 0) {
    return AC_SMMU_ERR;
  }

  return vmidCfgArr[nIndex].eSmmuType;
}

/**
  Map a shared VM to the VM whose stage 2 backs it (ACSharedVMList); other
  VMs map to themselves.

  Original: 0x857364a8
**/
ACVirtualMachineId
ACSharedVMConversion (
  ACVirtualMachineId  eVM
  )
{
  int  i;

  for (i = 0; i < uACSharedVMListMapSize; i++) {
    if (ACSharedVMList[i].eSharedVM == eVM) {
      return ACSharedVMList[i].eMappingVM;
    }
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

//
// TZ memory-assign SMC (hyp_assign_phys forwarded to TZ).
//
#define TZ_MEM_PROT_ASSIGN_ID        0x02000C16u
#define TZ_MEM_PROT_ASSIGN_PARAM_ID  0x80001117u

#define AC_PAGE_MASK  0xFFFULL      // 4 KB granule

/**
  Allocate an uncached (SHM bridge) buffer shared with TZ.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuTZAssignExt) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint64 *
ACSmmuAllocateMemory_UnCached (
  uint64  uSize
  )
{
  return hyp_alloc_buffer_shm_bridge (uSize);
}

/**
  Free a buffer from ACSmmuAllocateMemory_UnCached.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuTZAssignExt) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
ACSmmuFreeMemory_Aligned (
  uint64  *pBuffer,
  uint64  uSize
  )
{
  hyp_free_buffer_shm_bridge (pBuffer, uSize);
}

/**
  Zero a region through a temporary hypervisor mapping, page-aligning it and
  cleaning it out of the data cache.

  Inlined into ACSmmuMapMemoryRange (through ACClearMemory) in stock (no symbol).

  @param[in] attr          Region; uOutputAddr is the physical address.
  @param[in] eSourceVmCfg  SMMU configuration of the source VM.
  @param[in] eVm           Source VM (unused).

  @return AC_SUCCESS or AC_ERR_CLEAR_MEMORY_FAIL.
**/
static inline __attribute__ ((always_inline)) int
ACSmmuClearMemory (
  ACMapAttributesType  attr,
  ACSmmuCfgType        eSourceVmCfg,
  ACVirtualMachineId   eVm
  )
{
  VMMapStatus_t  mapStatus;
  uint32         result;
  uint64         uEndAddress;

  attr.uPermissions   = VM_PERM_RW;
  attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
  attr.eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  if (eSourceVmCfg == AC_SMMU_IPA_NOT_EQUALS_PA) {
    // The hypervisor stage 1 is flat: map at the physical address.
    attr.uInputAddr = attr.uOutputAddr;
  }

  result = VMIsMapped (AC_VM_HYP, attr.uInputAddr, attr.uSize, &mapStatus);
  if ((result != E_SUCCESS) || (mapStatus > VM_MAPPED)) {
    return AC_ERR_CLEAR_MEMORY_FAIL;
  }

  if (mapStatus == VM_UNMAPPED) {
    result = VMMap_NoCommit_Forced (AC_VM_HYP, (const VMMapAttr_t *)&attr);
    if (result != E_SUCCESS) {
      return AC_ERR_CLEAR_MEMORY_FAIL;
    }

    VMCommitMappings (AC_VM_HYP);
  }

  // Stock rounds an unaligned end up with + 0x1000 (not + 0xFFF) before masking.
  uEndAddress = attr.uOutputAddr + attr.uSize;
  if ((uEndAddress & AC_PAGE_MASK) != 0) {
    uEndAddress = (uEndAddress + 0x1000) & ~AC_PAGE_MASK;
  }

  attr.uOutputAddr &= ~AC_PAGE_MASK;
  attr.uSize        = uEndAddress - attr.uOutputAddr;
  secure_memset_dword ((void *)attr.uOutputAddr, 0, attr.uSize);
  cache_d_clean_and_inval_region (attr.uOutputAddr, attr.uSize);

  if (mapStatus == VM_UNMAPPED) {
    result = VMUnmap_NoCommit_Forced (AC_VM_HYP, attr.uInputAddr, attr.uSize);
    if (result != E_SUCCESS) {
      return AC_ERR_CLEAR_MEMORY_FAIL;
    }

    VMCommitMappings (AC_VM_HYP);
  }

  return AC_SUCCESS;
}

/**
  Clear a region handed over by its source VM, as requested by the matching
  rule: always on a secure device, and on a non-secure device only when the
  rule does not restrict clearing to secure devices.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuUnmapAndUpdateListExt) in stock (no symbol).

  @return AC_SUCCESS or AC_ERR_CLEAR_MEMORY_FAIL.
**/
static inline __attribute__ ((always_inline)) int
ACClearMemory (
  ACRulesInfo          *pRuleInfo,
  ACVirtualMachineId   eVm,
  ACMapAttributesType  attr,
  ACSmmuCfgType        eSourceVmCfg
  )
{
  bool32         bIsNonSecureDevice;
  AC_ERROR_CODE  eRetVal;

  eRetVal = ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice);
  if ((eRetVal != AC_SUCCESS) || !bIsNonSecureDevice || !pRuleInfo->bClearOnlyOnSecureDevice) {
    int  result;

    result = ACSmmuClearMemory (attr, eSourceVmCfg, eVm);
    if (result != AC_SUCCESS) {
      return result;
    }
  }

  return AC_SUCCESS;
}

/**
  Remove a region from the hypervisor stage 1 even if it is mapped there,
  cleaning it out of the cache through a temporary device mapping first.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuUnmapAndUpdateListExt) in stock (no symbol).

  @return E_SUCCESS or the failing VM* error.
**/
static inline __attribute__ ((always_inline)) IxErrnoType
ACUnmapFromHypForicbly (
  uint64  addr,
  uint64  size
  )
{
  VMMapStatus_t        mapStatus;
  IxErrnoType          result;
  ACMapAttributesType  hypattr;

  result = VMIsMapped (AC_VM_HYP, addr, size, &mapStatus);
  if (result != E_SUCCESS) {
    return result;
  }

  if (mapStatus != VM_UNMAPPED) {
    hypattr.uSize          = size;
    hypattr.uInputAddr     = addr;
    hypattr.uOutputAddr    = addr;
    hypattr.uPermissions   = VM_PERM_RW;
    hypattr.eShareability  = AC_MEMORY_SHAREABLE_INNER;
    hypattr.eMemAttributes = AC_CACHE_DEVICE_nGnRE;
    result                 = VMMap_NoCommit_Forced (AC_VM_HYP, (const VMMapAttr_t *)&hypattr);
    if (result != E_SUCCESS) {
      return result;
    }

    VMCommitMappings (AC_VM_HYP);
    cache_d_clean_and_inval_region (addr, size);
    result = VMUnmap_NoCommit_Forced (AC_VM_HYP, addr, size);
    if (result != E_SUCCESS) {
      return result;
    }

    VMCommitMappings (AC_VM_HYP);
  }

  return E_SUCCESS;
}

/**
  Tell whether a region given back by HLOS must also leave the hypervisor
  stage 1 (HLOS mapped in EL2): when it goes to TZ, the modem, TZ/HLOS
  unmapped, SPSS, or solely to the hypervisor.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuUnmapAndUpdateListExt) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) bool32
ACSmmuCheckForUnmapFromEL2 (
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm
  )
{
  ACVirtualMachineId  eDestinationVmList[AC_VM_LAST];
  bool32              bHlosInSourceList;
  bool32              bHypInDestList;
  uint32              i;

  for (i = 0; i < uNumDestinationVm; i++) {
    eDestinationVmList[i] = (ACVirtualMachineId)pDestinationVMList[i].dstVM;
  }

  bHlosInSourceList = ACIsVminVmList (AC_VM_HLOS, pSourceVmList, uNumSourceVm);
  bHypInDestList    = ACIsVminVmList (AC_VM_HYP, eDestinationVmList, uNumDestinationVm);
  if (  bHlosInSourceList
     && (  ACIsVminVmList (AC_VM_TZ, eDestinationVmList, uNumDestinationVm)
        || ACIsVminVmList (AC_VM_MSS_MSA, eDestinationVmList, uNumDestinationVm)
        || ACIsVminVmList (AC_VM_TZ_UNMAPPED, eDestinationVmList, uNumDestinationVm)
        || ACIsVminVmList (AC_VM_HLOS_UNMAPPED, eDestinationVmList, uNumDestinationVm)
        || ACIsVminVmList (AC_VM_SPSS_SP, eDestinationVmList, uNumDestinationVm)
        || ((uNumDestinationVm == 1) && (uNumSourceVm == 1) && bHypInDestList)))
  {
    return TRUE;
  }

  return FALSE;
}

/**
  First half of an assign: unmap every region from the source VM stage 2s,
  clear it when the rule asks for it, drop it from the hypervisor stage 1 when
  needed, and remove it from the bookkeeping tables.

  Inlined into ACSmmuMapMemoryRange in stock (no symbol).

  @return AC_SUCCESS or an AC_ERR_* code.
**/
static inline __attribute__ ((always_inline)) int
ACSmmuUnmapAndUpdateListExt (
  ACRulesInfo                    *pRuleInfo,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm
  )
{
  ACVirtualMachineId   eDestinationVmList[AC_VM_LAST];
  IxErrnoType          result;
  AC_ERROR_CODE        eRetVal;
  int                  j;
  int                  i;
  bool32               bUnmapFromHypDone;
  bool32               bMemClearDone;
  ACVirtualMachineId   eSrcVMTemp;
  ACSmmuCfgType        eSourceVmCfg;
  ACStatusTypeId       eStatus;
  ACMapAttributesType  attr;
  bool32               bUnmapFromHyp = FALSE;

  for (i = 0; i < uNumDestinationVm; i++) {
    eDestinationVmList[i] = (ACVirtualMachineId)pDestinationVMList[i].dstVM;
  }

  if (bHlosRegionMappedinEl2) {
    bUnmapFromHyp = ACSmmuCheckForUnmapFromEL2 (pSourceVmList, uNumSourceVm, pDestinationVMList, uNumDestinationVm);
  }

  for (i = 0; i < uNumMappings; i++) {
    bUnmapFromHypDone = FALSE;
    bMemClearDone     = FALSE;
    attr.uInputAddr   = pMappings[i].IPAaddr;
    attr.uSize        = pMappings[i].IPAsize;

    for (j = 0; j < uNumSourceVm; j++) {
      eSrcVMTemp   = ACSharedVMConversion (pSourceVmList[j]);
      eSourceVmCfg = ACSmmuGetVmCfgType (eSrcVMTemp);
      if (eSourceVmCfg > AC_SMMU_IPA_NOT_EQUALS_PA) {
        return AC_ERR_SMMU_CFG_TYPE_INVALID;
      }

      if (eSourceVmCfg == AC_SMMU_IPA_NOT_EQUALS_PA) {
        eRetVal = ACSmmuGetOutPutAddress (eSrcVMTemp, pMappings[i].IPAaddr, pMappings[i].IPAsize, &attr.uOutputAddr);
        if (eRetVal != AC_SUCCESS) {
          return eRetVal;
        }
      } else {
        attr.uOutputAddr = pMappings[i].IPAaddr;
      }

      //
      // Unmap from the source unless it keeps the region (it is also a
      // destination) and the rule does not ask for a clear.
      //
      if (IsACVMTypeSmmu (eSrcVMTemp)) {
        if (!ACIsVminVmList (eSrcVMTemp, eDestinationVmList, uNumDestinationVm) || (pRuleInfo->bClear == TRUE)) {
          result = VMUnmap_NoCommit_Forced (eSrcVMTemp, attr.uOutputAddr, attr.uSize);
          if (result != E_SUCCESS) {
            return AC_ERR_VM_UNMAP_FAIL2;
          }
        }
      }

      if ((bMemClearDone != TRUE) && pRuleInfo->bClear) {
        eRetVal = ACClearMemory (pRuleInfo, eSrcVMTemp, attr, eSourceVmCfg);
        if (eRetVal != AC_SUCCESS) {
          return eRetVal;
        }

        bMemClearDone = TRUE;
      }

      if (bUnmapFromHyp && (bUnmapFromHypDone != TRUE)) {
        result = ACUnmapFromHypForicbly (pMappings[i].IPAaddr, attr.uSize);
        if (result != E_SUCCESS) {
          return AC_ERR_VM_UNMAP_FAIL3;
        }

        bUnmapFromHypDone = TRUE;
      }
    }

    //
    // Drop the region from the bookkeeping tables. A shared (SHM bridge)
    // region is only tracked in the shared table.
    //
    eStatus = ACIsMemoryCompletelyPartofList (pSharedMemoryTableHead, attr.uOutputAddr, attr.uSize);
    if (eStatus == AC_COMPLETE) {
      if (ACRemoveMemoryFromMemoryList (&pSharedMemoryTableHead, attr.uOutputAddr, attr.uSize) != AC_SUCCESS) {
        return AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
      }

      continue;
    }

    if (eStatus == AC_PARTIAL) {
      return AC_ERR_OVERLAPPING_MEMORY;
    }

    eStatus = ACIsMemoryCompletelyPartofList (pHlosUnmappedMemoryTableHead, attr.uOutputAddr, attr.uSize);
    if (eStatus == AC_COMPLETE) {
      if (ACRemoveMemoryFromMemoryList (&pHlosUnmappedMemoryTableHead, attr.uOutputAddr, attr.uSize) != AC_SUCCESS) {
        return AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
      }
    } else if (eStatus == AC_PARTIAL) {
      return AC_ERR_OVERLAPPING_MEMORY;
    }

    eStatus = ACIsMemoryCompletelyPartofList (pMasterSideMPUProtectedMemoryTableHead, attr.uOutputAddr, attr.uSize);
    if (eStatus == AC_COMPLETE) {
      if (ACRemoveMemoryFromMemoryList (&pMasterSideMPUProtectedMemoryTableHead, attr.uOutputAddr, attr.uSize) != AC_SUCCESS) {
        return AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
      }
    } else if (eStatus == AC_PARTIAL) {
      return AC_ERR_OVERLAPPING_MEMORY;
    }

    eStatus = ACIsMemoryCompletelyPartofList (pSharedVMMemoryTableHead, attr.uOutputAddr, attr.uSize);
    if (eStatus == AC_COMPLETE) {
      if (ACRemoveMemoryFromMemoryList (&pSharedVMMemoryTableHead, attr.uOutputAddr, attr.uSize) != AC_SUCCESS) {
        return AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
      }
    } else if (eStatus == AC_PARTIAL) {
      return AC_ERR_OVERLAPPING_MEMORY;
    }
  }

  return AC_SUCCESS;
}

/**
  Forward an assign to TZ (TZ_MEM_PROT_ASSIGN_ID) with page-aligned regions,
  through uncached buffers shared with TZ.

  Inlined into ACSmmuMapMemoryRange in stock (no symbol).

  @return AC_SUCCESS, the TZ status, AC_ERR_TZ_ASSIGN_SMC_FAILED or
          AC_ERR_UNCACHED_ALLOC_FAILED.
**/
static inline __attribute__ ((always_inline)) int
ACSmmuTZAssignExt (
  hyp_memprot_ipa_info_t         *pMappings,
  uint32                         uNumMappings,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  uint64                         *pOutPutAddresses
  )
{
  AC_ERROR_CODE                  eRetVal;
  int                            i;
  uint64                         uEndAddress;
  hyp_smc_rsp_t                  rsp;
  hyp_memprot_dstVM_perm_info_t  *destVMlist;
  hyp_memprot_ipa_info_t         *IPAinfo;
  uint32                         *pSrcVmList;

  destVMlist = (hyp_memprot_dstVM_perm_info_t *)ACSmmuAllocateMemory_UnCached (uNumDestinationVm * sizeof (hyp_memprot_dstVM_perm_info_t));
  if (destVMlist == NULL) {
    return AC_ERR_UNCACHED_ALLOC_FAILED;
  }

  IPAinfo = (hyp_memprot_ipa_info_t *)ACSmmuAllocateMemory_UnCached (uNumMappings * sizeof (hyp_memprot_ipa_info_t));
  if (IPAinfo == NULL) {
    ACSmmuFreeMemory_Aligned ((uint64 *)destVMlist, uNumDestinationVm * sizeof (hyp_memprot_dstVM_perm_info_t));
    return AC_ERR_UNCACHED_ALLOC_FAILED;
  }

  pSrcVmList = (uint32 *)ACSmmuAllocateMemory_UnCached (uNumSourceVm * sizeof (uint32));
  if (pSrcVmList == NULL) {
    ACSmmuFreeMemory_Aligned ((uint64 *)destVMlist, uNumDestinationVm * sizeof (hyp_memprot_dstVM_perm_info_t));
    ACSmmuFreeMemory_Aligned ((uint64 *)IPAinfo, uNumMappings * sizeof (hyp_memprot_ipa_info_t));
    return AC_ERR_UNCACHED_ALLOC_FAILED;
  }

  // TZ works on whole pages of physical memory.
  for (i = 0; i < uNumMappings; i++) {
    uint64  uStartAddress = (pOutPutAddresses != NULL) ? pOutPutAddresses[i] : pMappings[i].IPAaddr;

    uEndAddress = uStartAddress + pMappings[i].IPAsize;
    if ((uEndAddress & AC_PAGE_MASK) != 0) {
      uEndAddress = (uEndAddress + AC_PAGE_MASK) & ~AC_PAGE_MASK;
    }

    IPAinfo[i].IPAaddr = uStartAddress & ~AC_PAGE_MASK;
    IPAinfo[i].IPAsize = uEndAddress - (uStartAddress & ~AC_PAGE_MASK);
  }

  for (i = 0; i < uNumDestinationVm; i++) {
    destVMlist[i].dstVM     = pDestinationVMList[i].dstVM;
    destVMlist[i].dstVMperm = pDestinationVMList[i].dstVMperm;
    destVMlist[i].ctx       = pDestinationVMList[i].ctx;
    destVMlist[i].ctxsize   = pDestinationVMList[i].ctxsize;
  }

  for (i = 0; i < uNumSourceVm; i++) {
    pSrcVmList[i] = pSourceVmList[i];
  }

  if (hyp_make_smc (
        TZ_MEM_PROT_ASSIGN_ID,
        TZ_MEM_PROT_ASSIGN_PARAM_ID,
        0x7FFFFFFFu,
        1u,
        1u,
        IPAinfo,
        uNumMappings * sizeof (hyp_memprot_ipa_info_t),
        pSrcVmList,
        uNumSourceVm * sizeof (uint32),
        destVMlist,
        uNumDestinationVm * sizeof (hyp_memprot_dstVM_perm_info_t),
        0,
        &rsp
        ) != 0)
  {
    eRetVal = AC_ERR_TZ_ASSIGN_SMC_FAILED;
  } else {
    eRetVal = (AC_ERROR_CODE)rsp.data[0];
  }

  ACSmmuFreeMemory_Aligned ((uint64 *)destVMlist, uNumDestinationVm * sizeof (hyp_memprot_dstVM_perm_info_t));
  ACSmmuFreeMemory_Aligned ((uint64 *)IPAinfo, uNumMappings * sizeof (hyp_memprot_ipa_info_t));
  ACSmmuFreeMemory_Aligned ((uint64 *)pSrcVmList, uNumSourceVm * sizeof (uint32));
  return eRetVal;
}
/**
  Tell whether a region given to HLOS must also be mapped in the hypervisor
  stage 1 (HLOS mapped in EL2): when it comes from TZ, the modem, TZ/HLOS
  unmapped or SPSS, or when HLOS alone receives it from non content-protection VMs.

  Inlined into ACSmmuMapMemoryRange (through ACSmmuMapAndUpdateListExt) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) bool32
ACSmmuCheckForMapToEL2 (
  ACVirtualMachineId             *pSourceVmList,
  uint32                         uNumSourceVm,
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm
  )
{
  ACVirtualMachineId  eDestinationVmList[AC_VM_LAST];
  bool32              bHlosInDestList;
  bool32              bCPZInsrcList = FALSE;
  uint32              i;

  for (i = 0; i < uNumDestinationVm; i++) {
    eDestinationVmList[i] = (ACVirtualMachineId)pDestinationVMList[i].dstVM;
  }

  for (i = 0; i < uNumSourceVm; i++) {
    switch (pSourceVmList[i]) {
      case AC_VM_CP_TOUCH:
      case AC_VM_CP_BITSTREAM:
      case AC_VM_CP_PIXEL:
      case AC_VM_CP_NON_PIXEL:
      case AC_VM_CP_CAMERA:
      case AC_VM_CP_SECDISP:
      case AC_VM_CP_APP:
      case AC_VM_WLAN_COPYENG:
      case AC_VM_CP_NPU:
      case AC_VM_CP_CDSP:
        bCPZInsrcList = TRUE;
        break;
      default:
        break;
    }
  }

  bHlosInDestList = ACIsVminVmList (AC_VM_HLOS, eDestinationVmList, uNumDestinationVm);
  if (  bHlosInDestList
     && (  ACIsVminVmList (AC_VM_TZ, pSourceVmList, uNumSourceVm)
        || ACIsVminVmList (AC_VM_MSS_MSA, pSourceVmList, uNumSourceVm)
        || ACIsVminVmList (AC_VM_TZ_UNMAPPED, pSourceVmList, uNumSourceVm)
        || ACIsVminVmList (AC_VM_HLOS_UNMAPPED, pSourceVmList, uNumSourceVm)
        || ACIsVminVmList (AC_VM_SPSS_SP, pSourceVmList, uNumSourceVm)
        || ((uNumDestinationVm == 1) && !bCPZInsrcList)))
  {
    return TRUE;
  }

  return FALSE;
}

/**
  Second half of an assign: map every region in the destination VM stage 2s
  (and the hypervisor stage 1 when needed) and record it in the bookkeeping
  table that matches the destination.

  Inlined into ACSmmuMapMemoryRange in stock (no symbol).

  @return AC_SUCCESS, AC_ERR_SMMU_CFG_TYPE_INVALID, AC_ERR_VM_MAP_FAIL3 or
          AC_ERR_ADD_MEMORY_FROM_LIST_FAIL.
**/
static inline __attribute__ ((always_inline)) int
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
  )
{
  ACVirtualMachineId   eDestinationVmList[AC_VM_LAST];
  IxErrnoType          result;
  AC_ERROR_CODE        eRetVal   = AC_ERR_ADD_MEMORY_FROM_LIST_FAIL;
  bool32               bMapToHyp = FALSE;
  bool32               bHlosROMemory;
  ACSmmuCfgType        eSourceVmCfg;
  uint32               j;
  uint64               uSharedVmMask;
  uint64               uReadVmMask;
  uint64               uWriteVmMask;
  uint32               uDestVMTemp;
  uint32               i;
  ACMapAttributesType  attr;
  ACMapAddrType        mem_info;
  ACMapAttributesType  hypattr;

  eSourceVmCfg = ACSmmuGetVmCfgType (ACSharedVMConversion (pSourceVmList[0]));
  if (eSourceVmCfg > AC_SMMU_IPA_NOT_EQUALS_PA) {
    return AC_ERR_SMMU_CFG_TYPE_INVALID;
  }

  if (bHlosRegionMappedinEl2) {
    bMapToHyp = ACSmmuCheckForMapToEL2 (pSourceVmList, uNumSourceVm, pDestinationVMList, uNumDestinationVm);
  }

  for (i = 0; i < uNumDestinationVm; i++) {
    eDestinationVmList[i] = (ACVirtualMachineId)pDestinationVMList[i].dstVM;
  }

  uSharedVmMask = ACConvertVmlistToMask (eDestinationVmList, uNumDestinationVm);
  uReadVmMask   = ACConvertVmlistToReadMask (pDestinationVMList, uNumDestinationVm);
  uWriteVmMask  = ACConvertVmlistToWriteMask (pDestinationVMList, uNumDestinationVm);

  for (i = 0; i < uNumDestinationVm; i++) {
    uDestVMTemp       = ACSharedVMConversion ((ACVirtualMachineId)pDestinationVMList[i].dstVM);
    attr.uPermissions = pDestinationVMList[i].dstVMperm;
    if (pDestinationAttrInfo != NULL) {
      attr.eShareability  = pDestinationAttrInfo[i].eShareability;
      attr.eMemAttributes = pDestinationAttrInfo[i].eMemAttributes;
    } else {
      attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
      attr.eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
    }

    // HLOS read-only regions are recorded while booting (pHlosROMemoryTableHead).
    bHlosROMemory = (uDestVMTemp == AC_VM_HLOS) && (pDestinationVMList[i].dstVMperm == VM_PERM_R);

    for (j = 0; j < uNumMappings; j++) {
      attr.uSize       = pMappings[j].IPAsize;
      attr.uInputAddr  = pMappings[j].IPAaddr;
      attr.uOutputAddr = (pOutPutAddresses != NULL) ? pOutPutAddresses[j] : pMappings[j].IPAaddr;
      ACSmmuUpdateDefaultAttr (&attr);

      if (IsACVMTypeSmmu (uDestVMTemp)) {
        if (bMapToHyp) {
          hypattr.uSize          = attr.uSize;
          hypattr.uInputAddr     = attr.uInputAddr;
          hypattr.uOutputAddr    = attr.uOutputAddr;
          hypattr.uPermissions   = VM_PERM_RW;
          hypattr.eShareability  = AC_MEMORY_SHAREABLE_INNER;
          hypattr.eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
          if (VMMap_NoCommit_Forced (AC_VM_HYP, (const VMMapAttr_t *)&hypattr) != E_SUCCESS) {
            return AC_ERR_VM_MAP_FAIL3;
          }

          VMCommitMappings (AC_VM_HYP);
        }

        result = VMMap_NoCommit_Forced (uDestVMTemp, (const VMMapAttr_t *)&attr);
        if (result != E_SUCCESS) {
          hyp_log (3u, "VMMap_NoCommit failed %x", result);
          return AC_ERR_VM_MAP_FAIL3;
        }
      }

      if (bHlosROMemory && !bHypColdBootComplete) {
        mem_info.uSize       = attr.uSize;
        mem_info.uInputAddr  = attr.uInputAddr;
        mem_info.uOutputAddr = attr.uOutputAddr;
        if (ACAddMemoryInMemoryList (&pHlosROMemoryTableHead, &mem_info, uSharedVmMask, uReadVmMask, uWriteVmMask, AC_VM_NONE, 0, 0) != AC_SUCCESS) {
          return eRetVal;
        }
      }
    }
  }

  //
  // Record the regions: shared between VMs, owned by a shared VM, protected by
  // a master-side MPU, or given to HLOS unmapped.
  //
  for (j = 0; j < uNumMappings; j++) {
    ACMemoryInfoType  **pMemoryListHead = NULL;

    mem_info.uSize       = pMappings[j].IPAsize;
    mem_info.uInputAddr  = pMappings[j].IPAaddr;
    mem_info.uOutputAddr = (pOutPutAddresses != NULL) ? pOutPutAddresses[j] : pMappings[j].IPAaddr;
    if (uNumDestinationVm > 1) {
      pMemoryListHead = &pSharedMemoryTableHead;
    } else if (ACIsSharedVM ((ACVirtualMachineId)pDestinationVMList[0].dstVM)) {
      pMemoryListHead = &pSharedVMMemoryTableHead;
    } else if (ACTypeIs ((ACVirtualMachineId)pDestinationVMList[0].dstVM, AC_MASTER_XPU)) {
      pMemoryListHead = &pMasterSideMPUProtectedMemoryTableHead;
    } else if (pDestinationVMList[0].dstVM == AC_VM_HLOS_UNMAPPED) {
      pMemoryListHead = &pHlosUnmappedMemoryTableHead;
    }

    if (pMemoryListHead != NULL) {
      if (ACAddMemoryInMemoryList (pMemoryListHead, &mem_info, uSharedVmMask, uReadVmMask, uWriteVmMask, AC_VM_NONE, 0, 0) != AC_SUCCESS) {
        return AC_ERR_ADD_MEMORY_FROM_LIST_FAIL;
      }
    }
  }

  return AC_SUCCESS;
}

/**
  hyp_assign_phys: move regions from the source VMs to the destination VMs.
  Validates the request against the rules and the current ownership, unmaps
  the regions from the sources, forwards the assign to TZ when needed, then
  maps them in the destinations.

  Original: 0x8573659c
**/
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
  ACVirtualMachineId             eDestinationVmList[AC_VM_LAST];
  bool32                         bCallToTz;
  bool32                         bExternalFlag;
  AC_ERROR_CODE                  eRetVal;
  hyp_memprot_dstVM_perm_info_t  *pSourceVMAndPermList = NULL;
  uint32                         j;
  uint32                         i;
  ACSmmuCfgType                  eSourceVmCfg;
  ACSmmuCfgType                  eDestinationVmCfg;
  ACRulesInfo                    *pRuleInfo;
  ACMapAddrType                  attr;

  if ((uint64)uNumMappings * sizeof (uint32) < uNumMappings) {
    eRetVal = AC_ERR_NUM_MAPPING_OVERFLOW;
    goto Exit;
  }

  if (uNumSourceVm >= AC_VM_LAST) {
    eRetVal = AC_ERR_SRC_NUM_INVALID;
    goto Exit;
  }

  if ((pDestinationVMList == NULL) || (uNumDestinationVm == 0)) {
    eRetVal = AC_ERR_VALIDATION_FAIL1;
    goto Exit;
  }

  if (uNumDestinationVm >= AC_VM_LAST) {
    eRetVal = AC_ERR_DST_NUM_INVALID;
    goto Exit;
  }

  for (i = 0; i < uNumDestinationVm; i++) {
    eDestinationVmList[i] = (ACVirtualMachineId)pDestinationVMList[i].dstVM;
  }

  if ((pSourceVmList == NULL) || (uNumSourceVm == 0) || (pMappings == NULL) || (uNumMappings == 0)) {
    eRetVal = AC_ERR_VALIDATION_FAIL1;
    goto Exit;
  }

  for (i = 0; i < uNumMappings; i++) {
    if ((pMappings[i].IPAsize >> 32) != 0) {
      eRetVal = AC_ERR_SIZE_GREATER_THAN_32BITS;
      goto Exit;
    }
  }

  eSourceVmCfg      = ACSmmuGetVmCfgType (ACSharedVMConversion ((ACVirtualMachineId)pSourceVmList[0]));
  eDestinationVmCfg = ACSmmuGetVmCfgType (ACSharedVMConversion (eDestinationVmList[0]));
  if ((eSourceVmCfg > AC_SMMU_IPA_NOT_EQUALS_PA) || (eDestinationVmCfg > AC_SMMU_IPA_NOT_EQUALS_PA)) {
    eRetVal = AC_ERR_SMMU_CFG_TYPE_INVALID;
    goto Exit;
  }

  bExternalFlag = (pOutPutAddresses == NULL);
  pRuleInfo     = ACHypAssignFindAndValidateRule (
                    pSourceVmList,
                    uNumSourceVm,
                    pDestinationVMList,
                    uNumDestinationVm,
                    bExternalFlag,
                    pMappings,
                    uNumMappings
                    );
  if (pRuleInfo == NULL) {
    eRetVal = AC_ERR_RULE_NOT_FOUND;
    goto Exit;
  }

  // TZ performs the assign unless the hypervisor owns SHM bridges and neither modem nor RPM is involved.
  bCallToTz = !bSHMBridgeHypEnabled
              || ACIsVminVmList (AC_VM_MSS_MSA, (ACVirtualMachineId *)pSourceVmList, uNumSourceVm)
              || ACIsVminVmList (AC_VM_RPM, (ACVirtualMachineId *)pSourceVmList, uNumSourceVm)
              || ACIsVminVmList (AC_VM_MSS_MSA, eDestinationVmList, uNumDestinationVm)
              || ACIsVminVmList (AC_VM_RPM, eDestinationVmList, uNumDestinationVm);

  pSourceVMAndPermList = (hyp_memprot_dstVM_perm_info_t *)ACAllocateMemory (uNumSourceVm * sizeof (hyp_memprot_dstVM_perm_info_t));
  if (pSourceVMAndPermList == NULL) {
    eRetVal = AC_ERR_NULL_POINTER;
    goto Exit;
  }

  for (j = 0; j < uNumSourceVm; j++) {
    pSourceVMAndPermList[j].dstVM = pSourceVmList[j];
  }

  for (i = 0; i < uNumMappings; i++) {
    attr.uInputAddr  = pMappings[i].IPAaddr;
    attr.uOutputAddr = (pOutPutAddresses != NULL) ? pOutPutAddresses[i] : pMappings[i].IPAaddr;
    attr.uSize       = pMappings[i].IPAsize;
    eRetVal          = ACSmmuCheckIfVMsOwnTheRegion (pSourceVMAndPermList, uNumSourceVm, &attr, bExternalFlag);
    if (eRetVal != AC_SUCCESS) {
      goto Exit;
    }
  }

  for (i = 0; i < uNumDestinationVm; i++) {
    if ((pDestinationVMList[i].dstVM >= AC_VM_LAST) || (pDestinationVMList[i].dstVM == AC_VM_ALL)) {
      hyp_log (3u, "Incorrect Dest VM");
      eRetVal = AC_ERR_INCORRECT_VM;
      goto Exit;
    }

    // With IPA == PA, explicit output addresses must match the inputs (HLOS unmapped excepted).
    for (j = 0; j < uNumMappings; j++) {
      if (  (eDestinationVmCfg == AC_SMMU_IPA_EQUALS_PA)
         && (pOutPutAddresses != NULL)
         && (pDestinationVMList[i].dstVM != AC_VM_HLOS_UNMAPPED)
         && (pMappings[j].IPAaddr != pOutPutAddresses[j]))
      {
        hyp_log (3u, "Mismatch in i/o & o/p address");
        eRetVal = AC_ERR_IO_ADDRESS_MISMATCH;
        goto Exit;
      }
    }
  }

  eRetVal = ACSmmuUnmapAndUpdateListExt (
              pRuleInfo,
              (ACVirtualMachineId *)pSourceVmList,
              uNumSourceVm,
              pMappings,
              uNumMappings,
              pDestinationVMList,
              uNumDestinationVm
              );
  if (eRetVal != AC_SUCCESS) {
    hyp_log (3u, "ACSmmuUnmapAndUpdateListExt failed");
    goto Exit;
  }

  if (bCallToTz) {
    eRetVal = ACSmmuTZAssignExt (
                pMappings,
                uNumMappings,
                pDestinationVMList,
                uNumDestinationVm,
                (ACVirtualMachineId *)pSourceVmList,
                uNumSourceVm,
                pOutPutAddresses
                );
    if (eRetVal != AC_SUCCESS) {
      hyp_log (4u, "ACSmmuTZAssignExt failed %x", eRetVal);
      goto Exit;
    }
  }

  eRetVal = ACSmmuMapAndUpdateListExt (
              pRuleInfo,
              (ACVirtualMachineId *)pSourceVmList,
              uNumSourceVm,
              pDestinationVMList,
              uNumDestinationVm,
              pMappings,
              uNumMappings,
              pOutPutAddresses,
              pDestinationAttrInfo
              );
  if (eRetVal != AC_SUCCESS) {
    hyp_log (4u, "ACSmmuMapAndUpdateListExt failed %x", eRetVal);
    eRetVal = AC_FAILURE;
  }

Exit:
  if ((pSourceVmList != NULL) && (uNumSourceVm != 0)) {
    for (i = 0; i < uNumSourceVm; i++) {
      VMCommitMappings ((ACVirtualMachineId)pSourceVmList[i]);
    }
  }

  if ((pDestinationVMList != NULL) && (uNumDestinationVm != 0)) {
    for (i = 0; i < uNumDestinationVm; i++) {
      VMCommitMappings ((ACVirtualMachineId)pDestinationVMList[i].dstVM);
    }
  }

  if (pSourceVMAndPermList != NULL) {
    ACFreeMemory (pSourceVMAndPermList, uNumSourceVm * sizeof (hyp_memprot_dstVM_perm_info_t));
  }

  if (eRetVal != AC_SUCCESS) {
    hyp_log (3u, "Assign failed %d\n", eRetVal);
  }

  return eRetVal;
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

/**
  Drop one VM from a shared-memory (SHM bridge) entry. When a single VM is
  left, the entry leaves the shared table; it is first moved to the master-side
  MPU table or the shared-VM table when the remaining VM needs it.

  @param[in] uHandle         SHM bridge handle.
  @param[in] eCallerVmId     VM that created the bridge.
  @param[in] uVMToBeRemoved  VM to remove from the bridge.

  @return AC_SUCCESS, AC_ERR_SHM_BRIDGE_NOT_FOUND or AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL.

  Original: 0x85737dc4
**/
int
ACSmmuRemoveVMOwnershipFromSharedMemoryTable (
  uint64              uHandle,
  ACVirtualMachineId  eCallerVmId,
  ACVirtualMachineId  uVMToBeRemoved
  )
{
  bool32            bBridgeFound = FALSE;
  AC_ERROR_CODE     eRetVal      = AC_ERR_SHM_BRIDGE_NOT_FOUND;
  ACMemoryInfoType  *pMemoryList;
  ACMapAddrType     memory_info;

  if (uHandle == 0) {
    return eRetVal;
  }

  for (pMemoryList = pSharedMemoryTableHead; pMemoryList != NULL; pMemoryList = pMemoryList->pNext) {
    if (pMemoryList->uHandle == uHandle) {
      bBridgeFound = TRUE;
      break;
    }
  }

  if (!bBridgeFound || (pMemoryList->eCallerVmId != eCallerVmId)) {
    return AC_ERR_SHM_BRIDGE_NOT_FOUND;
  }

  if (ACCalculateNumBitsSet (pMemoryList->uSharedVmMask & ~(1ULL << uVMToBeRemoved)) != 1) {
    //
    // Other VMs still share the region: only drop this one.
    //
    pMemoryList->uSharedVmMask &= ~(1ULL << uVMToBeRemoved);
    pMemoryList->uReadVmMask   &= ~(1ULL << uVMToBeRemoved);
    pMemoryList->uWriteVmMask  &= ~(1ULL << uVMToBeRemoved);
    return AC_SUCCESS;
  }

  memory_info.uSize       = pMemoryList->uSize;
  memory_info.uInputAddr  = pMemoryList->uMemoryStart;
  memory_info.uOutputAddr = pMemoryList->uMemoryStart;

  if (  ACTypeIs (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uSharedVmMask & ~(1ULL << uVMToBeRemoved)), AC_MASTER_XPU)
     || ACTypeIs (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uReadVmMask & ~(1ULL << uVMToBeRemoved)), AC_MASTER_XPU)
     || ACTypeIs (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uWriteVmMask & ~(1ULL << uVMToBeRemoved)), AC_MASTER_XPU))
  {
    if (ACAddMemoryInMemoryList (
          &pMasterSideMPUProtectedMemoryTableHead,
          &memory_info,
          pMemoryList->uSharedVmMask & ~(1ULL << uVMToBeRemoved),
          pMemoryList->uReadVmMask & ~(1ULL << uVMToBeRemoved),
          pMemoryList->uWriteVmMask & ~(1ULL << uVMToBeRemoved),
          AC_VM_NONE,
          0,
          0
          ) != AC_SUCCESS)
    {
      return AC_ERR_SHM_BRIDGE_NOT_FOUND;
    }
  } else if (  ACIsSharedVM (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uSharedVmMask & ~(1ULL << uVMToBeRemoved)))
            || ACIsSharedVM (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uReadVmMask & ~(1ULL << uVMToBeRemoved)))
            || ACIsSharedVM (ACSmmuGetVmidFromMaskForSingleVM (pMemoryList->uWriteVmMask & ~(1ULL << uVMToBeRemoved))))
  {
    if (ACAddMemoryInMemoryList (
          &pSharedVMMemoryTableHead,
          &memory_info,
          pMemoryList->uSharedVmMask & ~(1ULL << uVMToBeRemoved),
          pMemoryList->uReadVmMask & ~(1ULL << uVMToBeRemoved),
          pMemoryList->uWriteVmMask & ~(1ULL << uVMToBeRemoved),
          AC_VM_NONE,
          0,
          0
          ) != AC_SUCCESS)
    {
      return AC_ERR_SHM_BRIDGE_NOT_FOUND;
    }
  }

  if (ACRemoveMemoryFromMemoryList (&pSharedMemoryTableHead, pMemoryList->uMemoryStart, pMemoryList->uSize) != AC_SUCCESS) {
    return AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL;
  }

  return AC_SUCCESS;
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

/**
  Append the entries of a memory list to a caller VM-info array.

  Inlined into ACGetVMPermsFromList in stock (no symbol).

  @param[in]  pMemoryList   First list entry to copy.
  @param[out] pVMInfo       Destination array.
  @param[in]  uEntryCount   Entries already used in pVMInfo.
  @param[in]  uVMInfoSize   Capacity of pVMInfo.

  @return Entries used in pVMInfo after the copy.
**/
static inline __attribute__ ((always_inline)) uint32
ACAddEntryFromListWithCount (
  ACMemoryInfoType  *pMemoryList,
  ACMemoryVmInfo    *pVMInfo,
  uint32            uEntryCount,
  uint32            uVMInfoSize
  )
{
  uint32  tempEntryCount = uEntryCount;

  while ((pMemoryList != NULL) && (tempEntryCount < uVMInfoSize)) {
    pVMInfo[tempEntryCount].uStart       = pMemoryList->uMemoryStart;
    pVMInfo[tempEntryCount].uSize        = pMemoryList->uSize;
    pVMInfo[tempEntryCount].uReadVmMask  = pMemoryList->uReadVmMask;
    pVMInfo[tempEntryCount].uWriteVmMask = pMemoryList->uWriteVmMask;
    tempEntryCount++;
    pMemoryList = pMemoryList->pNext;
  }

  return tempEntryCount;
}

/**
  Report the VM permissions of a memory list into pVMInfo, according to the
  lookup status of the queried range.

  @param[in]     MemoryList   List matching the range (AC_COMPLETE only).
  @param[out]    pVMInfo      Destination array.
  @param[in]     eStatus      Lookup status of the range.
  @param[in]     uVMInfoSize  Capacity of pVMInfo.
  @param[in,out] uEntryCount  Entries used in pVMInfo.

  @return AC_SUCCESS, AC_ERR_OVERLAPPING_MEMORY or AC_ERR_STRUCT_SIZE_LESS_THAN_EXPECTED.

  Original: 0x85738308
**/
AC_ERROR_CODE
ACGetVMPermsFromList (
  ACMemoryInfoType  *MemoryList,
  ACMemoryVmInfo    *pVMInfo,
  ACStatusTypeId    eStatus,
  uint32            uVMInfoSize,
  uint32            *uEntryCount
  )
{
  AC_ERROR_CODE  eRetVal = AC_SUCCESS;

  if (eStatus == AC_PARTIAL) {
    return AC_ERR_OVERLAPPING_MEMORY;
  }

  if (eStatus == AC_COMPLETE) {
    *uEntryCount = ACAddEntryFromListWithCount (MemoryList, pVMInfo, *uEntryCount, uVMInfoSize);
    if (*uEntryCount >= uVMInfoSize) {
      eRetVal = AC_ERR_STRUCT_SIZE_LESS_THAN_EXPECTED;
    }
  }

  return eRetVal;
}
