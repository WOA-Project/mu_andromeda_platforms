/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlHyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor front end of the access control (AC) component: the static AC
  configuration at boot, the TZ-subsystem secure channels, the locked
  wrappers around the SMMU AC back end, IO device assignment, SID to VM
  assignment, AC heap accounting and the hyp_assign timestamp log.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2.2) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0

//
// hyp_memprot permission bits.
//
#define AC_PERM_W   0x2
#define AC_PERM_R   0x4
#define AC_PERM_RW  (AC_PERM_R | AC_PERM_W)

//
// Qtimer CNTPCT_LO, sampled by the hyp_assign timestamp log.
//
#define AC_LOG_TIMESTAMP_REG  (*(volatile uint32 *)0x17C23000ULL)

//
// Data
//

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

/**
  Take the AC lock.

  Inlined into every caller in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
ACHypMutexLock (
  void
  )
{
  hyp_mutex_lock (&gAcMutex);
}

/**
  Release the AC lock.

  Inlined into every caller in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
ACHypMutexUnlock (
  void
  )
{
  hyp_mutex_unlock (&gAcMutex);
}

#if !QHYP_SDM855

/**
  Release the AC lock for the common AC code.

  @return 0.

  Original: 0x857337b8
**/
uint32
ACRWMutexUnlockCommon (
  void
  )
{
  ACHypMutexUnlock ();
  return 0;
}

/**
  Take the AC lock for the common AC code.

  @return 0.

  Original: 0x857337d8
**/
uint32
ACRWMutexLockCommon (
  void
  )
{
  ACHypMutexLock ();
  return 0;
}

#endif

/**
  Map a list of TZ-subsystem shared channels into the stage 2 of their
  destination VMs.

  Each channel is mapped 1:1, inner shareable and non-cacheable, from the
  given source VM into up to four destination VMs.

  @param[in]  src_vm     VM that owns the channels now.
  @param[in]  subsysptr  Channel list.
  @param[in]  ch_size    Number of channels.
  @param[out] rsp_idx    Index of the channel that failed, or ch_size.

  @return An AC_ERROR_CODE.

  Original: 0x857337f8
**/
int
ACSubsysChannelCreation (
  uint32                    src_vm,
  struct ACTZSubsysChannel  *subsysptr,
  uint32                    ch_size,
  uint32                    *rsp_idx
  )
{
  ACDestinationVmAndMemAttrType  ac_map_attr[4];
  ACVirtualMachineId             src_vmid;
  int32                          ret;
  uint8                          i;
  uint8                          j;
  ACMapAddrType                  map_attr;

  ret = AC_SUCCESS;

  memset (ac_map_attr, 0, sizeof (ac_map_attr));
  src_vmid = (ACVirtualMachineId)src_vm;
  memset (&map_attr, 0, sizeof (map_attr));

  for (i = 0; i < ch_size; i++) {
    if (subsysptr[i].dstVMCnt > 4) {
      ret = AC_ERR_VM_SIZE_OVERFLOW;
      break;
    }

    for (j = 0; j < subsysptr[i].dstVMCnt; j++) {
      ac_map_attr[j].eDestinationVm = (ACVirtualMachineId)subsysptr[i].dstVM[j];
      ac_map_attr[j].eShareability  = AC_MEMORY_SHAREABLE_INNER;
      ac_map_attr[j].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
      ac_map_attr[j].uPermissions   = subsysptr[i].dstVMperm[j];
      ac_map_attr[j].uCtxSize       = 0;
      ac_map_attr[j].ctx            = 0;
    }

    map_attr.uInputAddr  = subsysptr[i].IPAaddr;
    map_attr.uOutputAddr = subsysptr[i].IPAaddr;
    map_attr.uSize       = subsysptr[i].IPAsize;

    ret = ACMapMemoryRangeExt (ac_map_attr, subsysptr[i].dstVMCnt, &src_vmid, 1, &map_attr, 1);
    if (ret != AC_SUCCESS) {
      break;
    }
  }

  *rsp_idx = i;
  return ret;
}

/**
  Map the TZ secure channels from HLOS to their subsystems.

  @return An AC_ERROR_CODE.

  Original: 0x85733c78
**/
int
ACSubsysSecureChannelInit (
  void
  )
{
  uint32  rsp_idx;
  int32   ret;

  rsp_idx = 0;

  ret = ACSubsysChannelCreation (AC_VM_HLOS, ACTZSecChannels, ACTZSecChannelLength, &rsp_idx);
  if (ret != AC_SUCCESS) {
    //
    // As in stock, the address of the failing channel's dstVM list is
    // logged as the subsystem ID.
    //
    HYP_LOGN (HYP_LOG_ERROR, "Failed to map TZ-subsys secure channel subsysID:%x ", ACTZSecChannels[rsp_idx].dstVM);
  }

  return ret;
}

/**
  Bring up the static AC configuration.

  Reads the SMMU AC disable flag (secure devices only) and the automotive
  custom policy flag from devcfg, programs the static SMMU apertures, then
  initializes SMEM partitions, the TZ secure channels, BAM, AOP and BLSP
  access control and the target specific apertures.

  @return An AC_ERROR_CODE.

  Original: 0x85733d0c
**/
int
ACStaticConfigInit (
  void
  )
{
  DevCfgMemAddr      hPropAC[2];
  void               *p_aperture_groups_auto;
  void               *p_aperture_groups;
  DALResult          status;
  uint32             uACAutoPolicyEnable;
  uint32             uSmmuDisable;
  uint32             uStatic_aperture_size;
  uint32             uStatic_aperture_size_auto;
  bool32             bIsNonSecureDevice;
  DALSYSPropertyVar  ACprop;
  int32              return_value;

  p_aperture_groups_auto     = NULL;
  p_aperture_groups          = NULL;
  uACAutoPolicyEnable        = 0;
  uSmmuDisable               = 0;
  uStatic_aperture_size      = 0;
  uStatic_aperture_size_auto = 0;

  if (ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice) != AC_SUCCESS) {
    bIsNonSecureDevice = FALSE;
  } else if (bIsNonSecureDevice) {
    status = DALSYS_GetDALPropertyHandleStrEx ("/ac/smmu", hPropAC, DEVCFG_PROP_INFO_OEM);
    if (status != DAL_SUCCESS) {
      status = DALSYS_GetDALPropertyHandleStr ("/ac/smmu", hPropAC);
    }

    if (status == DAL_SUCCESS) {
      if (DALSYS_GetPropertyValue (hPropAC, "disable_smmu_ac", 0, &ACprop) == DAL_SUCCESS) {
        uSmmuDisable = ACprop.Val.dwVal;
      }
    }
  }

  AcSmmuTargetApertureUpdate (&p_aperture_groups, &uStatic_aperture_size);

  return_value = ACSmmuStaticConfigInit (uSmmuDisable, p_aperture_groups, uStatic_aperture_size);
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  status = DALSYS_GetDALPropertyHandleStrEx ("/ac/autosmmuconfig", hPropAC, DEVCFG_PROP_INFO_OEM);
  if (status != DAL_SUCCESS) {
    status = DALSYS_GetDALPropertyHandleStr ("/ac/autosmmuconfig", hPropAC);
  }

  if (status == DAL_SUCCESS) {
    if (DALSYS_GetPropertyValue (hPropAC, "smmu_policy_custom_enable", 0, &ACprop) == DAL_SUCCESS) {
      uACAutoPolicyEnable = ACprop.Val.dwVal;
    }
  }

  AcSmmuAutoTargetApertureUpdate (&p_aperture_groups_auto, &uStatic_aperture_size_auto);

  if (uACAutoPolicyEnable == 1) {
    return_value = ACSmmuStaticConfigAutoCustom (uSmmuDisable, (aperture *)p_aperture_groups_auto, uStatic_aperture_size_auto);
    if (return_value != AC_SUCCESS) {
      return return_value;
    }
  }

  smem_init_partitions ();

  return_value = ACSubsysSecureChannelInit ();
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  return_value = bam_ac_init ();
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  return_value = aop_accesscontrol_init ();
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  return_value = hyp_blsp_initaccess ();
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  return_value = ACSmmuTargetSpecificApertureConfiguration ();
  if (return_value != AC_SUCCESS) {
    return return_value;
  }

  hyp_mutex_init (&gAcMutex);

  return AC_SUCCESS;
}

/**
  Check, under the AC lock, that the listed VMs own a region.

  Original: 0x85733eb0
**/
AC_ERROR_CODE
ACCheckIfVMsOwnTheRegion (
  hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                         uNumVms,
  ACMapAddrType                  *attr,
  bool32                         bExternalFlag
  )
{
  AC_ERROR_CODE  eRetVal;

  ACHypMutexLock ();
  eRetVal = ACSmmuCheckIfVMsOwnTheRegion (pVMList, uNumVms, attr, bExternalFlag);
  ACHypMutexUnlock ();

  return eRetVal;
}

/**
  Map IO register regions into a VM's SMMU stage 2.

  Also inlined into ACIODeviceAssignMultipleDest in stock.

  Original: 0x85733f1c
**/
__attribute__ ((always_inline)) int
ACMapIoRange (
  ACVirtualMachineId         eVm,
  const ACMapAttributesType  *pAttr,
  uint32                     uNumMappings
  )
{
  return ACSmmuMapIoRange (eVm, pAttr, uNumMappings);
}

/**
  Unmap IO register regions from a VM's SMMU stage 2.

  Also inlined into ACIODeviceAssignMultipleDest in stock.

  Original: 0x85733f20
**/
__attribute__ ((always_inline)) int
ACUnmapIoRange (
  ACVirtualMachineId           eVm,
  const ACUnmapAttributesType  *pUnmapAttributes,
  uint32                       uNumMappings
  )
{
  return ACSmmuUnmapIoRange (eVm, pUnmapAttributes, uNumMappings);
}

/**
  Map memory ranges into HLOS, under the AC lock.

  Original: 0x85733f24
**/
AC_ERROR_CODE
ACHlosMapMemoryRange (
  ACMapAddrType  *pMappings,
  uint32         uNumMappings,
  uint32         uPerm
  )
{
  AC_ERROR_CODE  eRetVal;

  ACHypMutexLock ();
  eRetVal = ACSmmuHlosMapMemoryRange (pMappings, uNumMappings, uPerm);
  ACHypMutexUnlock ();

  return eRetVal;
}

#if !QHYP_SDM855

/**
  Check that the destination VM permissions are allowed by every locked
  region the IPA ranges touch.

  @return AC_SUCCESS, or AC_ERR_MEMORY_IS_LOCKED.

  Inlined into ACMapMemoryRange in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) AC_ERROR_CODE
HypValidateAgainstLockedRegions (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAInfoSize,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize
  )
{
  uint64         uWriteVmMask;
  uint64         uReadVmMask;
  AC_ERROR_CODE  eRetVal;
  uint32         i;

  eRetVal = AC_SUCCESS;

  uReadVmMask  = ACConvertVmlistToReadMask (destVMlist, dstVMlistsize);
  uWriteVmMask = ACConvertVmlistToWriteMask (destVMlist, dstVMlistsize);

  for (i = 0; i < IPAInfoSize; i++) {
    eRetVal = ACLockedRegionsPermissionsAllowed (IPAinfo[i].IPAaddr, IPAinfo[i].IPAsize, uReadVmMask, uWriteVmMask);
    if (eRetVal != AC_SUCCESS) {
      return AC_ERR_MEMORY_IS_LOCKED;
    }
  }

  return eRetVal;
}

#endif

/**
  Move IPA ranges from the source VMs to the destination VMs, under the AC
  lock (on SDM1000 once the locked regions allow the new permissions).

  @return An AC_ERROR_CODE.

  Original: 0x85733f80
**/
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
  AC_ERROR_CODE  eRetVal;

  ACHypMutexLock ();

 #if QHYP_SDM855
  eRetVal = ACSmmuMapMemoryRange (
              pDestinationVMList,
              uNumDestinationVm,
              pSourceVmList,
              uNumSourceVm,
              pIPAinfo,
              uNumMappings,
              NULL,
              NULL
              );
 #else
  eRetVal = HypValidateAgainstLockedRegions (pIPAinfo, uNumMappings, pDestinationVMList, uNumDestinationVm);
  if (eRetVal == AC_SUCCESS) {
    eRetVal = ACSmmuMapMemoryRange (
                pDestinationVMList,
                uNumDestinationVm,
                pSourceVmList,
                uNumSourceVm,
                pIPAinfo,
                uNumMappings,
                NULL,
                NULL
                );
  }

 #endif

  ACHypMutexUnlock ();

  return eRetVal;
}

/**
  Register a shared memory bridge, under the AC lock.

  Original: 0x857340f0
**/
int
ACMarkMemoryAsSHMBridge (
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList,
  uint32                         uNumDestinationVm,
  ACMapAddrType                  *pMappings,
  uint64                         uHandle,
  ACVirtualMachineId             eCallerVmId
  )
{
  AC_ERROR_CODE  eRetVal;

  ACHypMutexLock ();
  eRetVal = ACSmmuAddToSharedMemoryTable (pDestinationVMList, uNumDestinationVm, pMappings, uHandle, eCallerVmId);
  ACHypMutexUnlock ();

  return eRetVal;
}

/**
  Drop a VM's ownership of a shared memory bridge, under the AC lock.

  Original: 0x85734164
**/
int
ACHypDeleteSHMBridge (
  uint64              uHandle,
  ACVirtualMachineId  eCallerVmId
  )
{
  AC_ERROR_CODE  eRetVal;

  ACHypMutexLock ();
  eRetVal = ACSmmuRemoveVMOwnershipFromSharedMemoryTable (uHandle, eCallerVmId, AC_VM_TZ);
  ACHypMutexUnlock ();

  return eRetVal;
}

/**
  Map memory ranges with per destination memory attributes.

  The AC front end types are converted to the hyp_memprot types the SMMU
  back end takes (destination VM list, IPA list, output addresses and
  destination attributes), and the ranges are mapped under the AC lock.

  @return An AC_ERROR_CODE.

  Original: 0x85733948
**/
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
  uint64                         *pOutPutAddresses;
  ACDestinationAttrType          *pDestinationAttrInfo;
  int                            eRetVal;
  hyp_memprot_dstVM_perm_info_t  *pDestinationVMList;
  hyp_memprot_ipa_info_t         *pIPAinfo;
  uint32                         i;

  pOutPutAddresses     = NULL;
  pDestinationAttrInfo = NULL;
  pIPAinfo             = NULL;

  if ((pACDestinationVmAndMemAttrList == NULL) || (pSourceVmList == NULL) || (pMappings == NULL)) {
    return AC_ERR_NULL_POINTER;
  }

  if ((uNumDestinationVmAndMemAttr == 0) || (uNumSourceVm == 0) || (uNumMappings == 0)) {
    return AC_FAILURE;
  }

  pDestinationVMList = ACAllocateMemory (uNumDestinationVmAndMemAttr * sizeof (hyp_memprot_dstVM_perm_info_t));
  if (pDestinationVMList == NULL) {
    return AC_ERR_MALLOC_FAILED;
  }

  for (i = 0; i < uNumDestinationVmAndMemAttr; i++) {
    pDestinationVMList[i].dstVM     = pACDestinationVmAndMemAttrList[i].eDestinationVm;
    pDestinationVMList[i].dstVMperm = pACDestinationVmAndMemAttrList[i].uPermissions;
    pDestinationVMList[i].ctx       = pACDestinationVmAndMemAttrList[i].ctx;
    pDestinationVMList[i].ctxsize   = pACDestinationVmAndMemAttrList[i].uCtxSize;
  }

  pIPAinfo = ACAllocateMemory (uNumMappings * sizeof (hyp_memprot_ipa_info_t));
  if (pIPAinfo == NULL) {
    eRetVal = AC_ERR_MALLOC_FAILED;
    goto exit;
  }

  for (i = 0; i < uNumMappings; i++) {
    pIPAinfo[i].IPAaddr = pMappings[i].uInputAddr;
    pIPAinfo[i].IPAsize = pMappings[i].uSize;
  }

  pOutPutAddresses = ACAllocateMemory (uNumMappings * sizeof (uint64));
  if (pOutPutAddresses == NULL) {
    eRetVal = AC_ERR_MALLOC_FAILED;
    goto exit;
  }

  for (i = 0; i < uNumMappings; i++) {
    pOutPutAddresses[i] = pMappings[i].uOutputAddr;
  }

  pDestinationAttrInfo = ACAllocateMemory (uNumDestinationVmAndMemAttr * sizeof (ACDestinationAttrType));
  if (pDestinationAttrInfo == NULL) {
    eRetVal = AC_ERR_MALLOC_FAILED;
    goto exit;
  }

  for (i = 0; i < uNumDestinationVmAndMemAttr; i++) {
    pDestinationAttrInfo[i].eShareability  = pACDestinationVmAndMemAttrList[i].eShareability;
    pDestinationAttrInfo[i].eMemAttributes = pACDestinationVmAndMemAttrList[i].eMemAttributes;
  }

  ACHypMutexLock ();
  eRetVal = ACSmmuMapMemoryRange (
              pDestinationVMList,
              uNumDestinationVmAndMemAttr,
              (uint32 *)pSourceVmList,
              uNumSourceVm,
              pIPAinfo,
              uNumMappings,
              pOutPutAddresses,
              pDestinationAttrInfo
              );
  ACHypMutexUnlock ();

exit:
  ACFreeMemory (pDestinationVMList, uNumDestinationVmAndMemAttr * sizeof (hyp_memprot_dstVM_perm_info_t));

  if (pIPAinfo != NULL) {
    ACFreeMemory (pIPAinfo, uNumMappings * sizeof (hyp_memprot_ipa_info_t));
  }

  if (pOutPutAddresses != NULL) {
    ACFreeMemory (pOutPutAddresses, uNumMappings * sizeof (uint64));
  }

  if (pDestinationAttrInfo != NULL) {
    ACFreeMemory (pDestinationAttrInfo, uNumDestinationVmAndMemAttr * sizeof (ACDestinationAttrType));
  }

  return eRetVal;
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

/**
  Assign whitelisted SIDs to a VM, under the AC lock.

  Assigning to TZ parks the SIDs on AC_VM_UNMAPPED; SIDs that have no entry
  yet (E_NO_ENTRY) are not an error then.

  @return AC_SUCCESS, AC_ERR_SID_VALIDATION_FAIL or
          AC_ERR_SID2VM_SMMU_API_FAILED.

  Original: 0x857342b0
**/
int
ACMapSidToVM (
  SMMU_Instance_e_type  uSmmuInstance,
  uint32                *pSIDList,
  uint32                uNumSIDs,
  ACVirtualMachineId    uDestinationVm
  )
{
  AC_ERROR_CODE  eRetVal;
  int            ret;

  eRetVal = AC_SUCCESS;

  ACHypMutexLock ();

  if (!ACValidateSid (pSIDList, uNumSIDs)) {
    eRetVal = AC_ERR_SID_VALIDATION_FAIL;
  } else if (uDestinationVm == AC_VM_TZ) {
    ret = (int)SMMU_SetDynamicSID2VMID (uSmmuInstance, pSIDList, uNumSIDs, AC_VM_UNMAPPED);
    if ((ret != 0) && (ret != E_NO_ENTRY)) {
      eRetVal = AC_ERR_SID2VM_SMMU_API_FAILED;
    }
  } else {
    //
    // As in stock, the full 64-bit result is tested here.
    //
    if (SMMU_SetDynamicSID2VMID (uSmmuInstance, pSIDList, uNumSIDs, uDestinationVm) != 0) {
      eRetVal = AC_ERR_SID2VM_SMMU_API_FAILED;
    }
  }

  ACHypMutexUnlock ();

  return eRetVal;
}

/**
  Free AC heap memory, clearing it first.

  Also inlined into ACMapMemoryRangeExt in stock.

  Original: 0x857341fc
**/
__attribute__ ((always_inline)) void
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
  Allocate AC heap memory. Sizes of 4 GB or more are refused.

  Original: 0x857341bc
**/
void *
ACAllocateMemory (
  uint64  uSize
  )
{
  if ((uSize >> 32) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "AC malloc parameter size more than 32 bits");
    return NULL;
  }

  uACHypMemAllocSize += uSize;

  return hyp_malloc (uSize);
}

/**
  Log a fatal AC error.

  Original: 0x85734368
**/
void
ACFatalError (
  AC_ERROR_CODE  eError
  )
{
  HYP_LOGN (HYP_LOG_FATAL, "Hyp Fatal from AC %x", eError);
}

/**
  Advance the timestamp log to its next entry and clear it.

  Original: 0x85734380
**/
void
ACGetLogIndex (
  void
  )
{
  hyp_mutex_lock (&gAcLogMutex);

  if (ACLogHistoryInfoIdx + 1 > ARRAY_SIZE (ACLogHistoryInfo) - 1) {
    ACLogHistoryInfoIdx = 0;
  } else {
    ACLogHistoryInfoIdx = ACLogHistoryInfoIdx + 1;
  }

  memset (&ACLogHistoryInfo[ACLogHistoryInfoIdx], 0, sizeof (ACLogHistory));

  hyp_mutex_unlock (&gAcLogMutex);
}

/**
  Record a hyp_assign timestamp in the current log entry. The entry stage
  opens a new entry.

  Original: 0x857343e0
**/
void
ACLogTimeStamp (
  ACSmmuTimeStampLocaiton  eType
  )
{
  switch (eType) {
    case AC_HYP_ASSIGN_ENTRY:
      ACGetLogIndex ();
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_entry = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_HYP_ASSIGN_BEFORE_MAP_AND_COPY_AND_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAc_hyp_assign_before_map_and_copy_and_unmap = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_HYP_ASSIGN_AFTER_MAP_AND_COPY_AND_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAc_hyp_assign_after_map_and_copy_and_unmap = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_HYP_ASSIGN_BEFOREAC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_beforeAC = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_AFTER_VALIDATIONS:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_validations = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_BEFORE_TZ_ASSIGN:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_TZ_assign = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_AFTER_TZ_ASSIGN:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_TZ_assign = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_BEFORE_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_unmap = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_AFTER_UNMAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_unmap = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_BEFORE_MAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_map = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_AFTER_MAP:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_map = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_HYP_ASSIGN_AFTERAC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_afterAC = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_HYP_ASSIGN_EXIT:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uHyp_assign_exit = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_BEFORE_SMC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_before_smc = AC_LOG_TIMESTAMP_REG;
      break;
    case AC_AC_AFTER_SMC:
      ACLogHistoryInfo[ACLogHistoryInfoIdx].uAC_after_smc = AC_LOG_TIMESTAMP_REG;
      break;
    default:
      break;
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
  uint32                 j;
  uint32                 i;
  ACVirtualMachineId     eSourceVm;
  ACVirtualMachineId     eDestVm;

  pDeviceInfo = NULL;

  if ((pSourceVmList == NULL) || (pDestVMlist == NULL)) {
    return AC_ERR_NULL_POINTER;
  }

  if (sDeviceName == NULL) {
    return AC_ERR_INCORRECT_DEVICE;
  }

  if ((uNumSource - 1 > AC_VM_HIGHEST - 1) || (uNumDestinations - 1 > AC_VM_HIGHEST - 1)) {
    return AC_ERR_DST_NUM_INVALID;
  }

  for (i = 0; i < uNumSource; i++) {
    if (pSourceVmList[i] > AC_VM_HIGHEST) {
      return AC_ERR_INCORRECT_VM;
    }
  }

  for (i = 0; i < uNumDestinations; i++) {
    if (pDestVMlist[i].dstVM > AC_VM_HIGHEST) {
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
      eRetVal = ACUnmapIoRange (eSourceVm, pUnmapAttr, uNumMappings);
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
      eRetVal = ACMapIoRange (eDestVm, pMapAttr, uNumMappings);
      if (eRetVal != AC_SUCCESS) {
        break;
      }
    }
  }

  return eRetVal;

  #undef AC_IO_DEVICE_MAX_MAPPINGS
}

/**
  Move an IO device from one VM to another with read/write access.

  Original: 0x857348a8
**/
int
ACIODeviceAssign (
  const char          *sDeviceName,
  ACVirtualMachineId  uSourceVm,
  ACVirtualMachineId  uDestinationVm
  )
{
  hyp_memprot_dstVM_perm_info_t  destinationInfo;

  destinationInfo.dstVM     = uDestinationVm;
  destinationInfo.dstVMperm = AC_PERM_RW;
  destinationInfo.ctx       = 0;
  destinationInfo.ctxsize   = 0;

  return ACIODeviceAssignMultipleDest (sDeviceName, &uSourceVm, 1, &destinationInfo, 1);
}

#if !QHYP_SDM855

/**
  Common memory permission query. As in stock, checkTzMemoryList is
  ignored and the query tail-calls ACHypGetMemoryPerm.

  Original: 0x8573490c
**/
uint32
ACGetMemoryPermCommon (
  uint64          uStart,
  uint64          uSize,
  ACMemoryVmInfo  *pVMInfo,
  uint32          uVMInfoSize,
  bool32          checkTzMemoryList
  )
{
  return ACHypGetMemoryPerm (uStart, uSize, pVMInfo, uVMInfoSize);
}

/**
  Clear the TZ secure channel shared with a VM.

  The first channel listing the VM as a destination is mapped into the
  hypervisor stage 1, zeroed and unmapped again.

  @return AC_SUCCESS, or AC_FAILURE when the channel is not found or
          cannot be mapped or unmapped.

  Original: 0x85734910
**/
int
ACResetSharedChannel (
  ACVirtualMachineId  uChannelVm
  )
{
  uint32_t     i;
  uint32_t     j;
  VMMapAttr_t  vm_map_attr;

  vm_map_attr.perm      = VM_PERM_RW;
  vm_map_attr.shareAttr = VM_SHARE_INNER;
  vm_map_attr.cacheAttr = VM_CACHE_OUTER_WT_INNER_WT;

  for (i = 0; i < ACTZSecChannelLength; i++) {
    for (j = 0; j < ACTZSecChannels[i].dstVMCnt; j++) {
      if (ACTZSecChannels[i].dstVM[j] == uChannelVm) {
        goto found;
      }
    }
  }

  hyp_log (HYP_LOG_ERROR, "%s Channel not found.", __func__);

  return AC_FAILURE;

found:
  vm_map_attr.inputAddr  = ACTZSecChannels[i].IPAaddr;
  vm_map_attr.outputAddr = ACTZSecChannels[i].IPAaddr;
  vm_map_attr.size       = ACTZSecChannels[i].IPAsize;

  if (VMMap (AC_VM_HYP, &vm_map_attr) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Channel VMMap Failed.", __func__);
    return AC_FAILURE;
  }

  memset ((void *)ACTZSecChannels[i].IPAaddr, 0, ACTZSecChannels[i].IPAsize);

  if (VMUnmap (AC_VM_HYP, ACTZSecChannels[i].IPAaddr, ACTZSecChannels[i].IPAsize) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Channel VMUnmap Failed.", __func__);
    return AC_FAILURE;
  }

  return AC_SUCCESS;
}

#endif
