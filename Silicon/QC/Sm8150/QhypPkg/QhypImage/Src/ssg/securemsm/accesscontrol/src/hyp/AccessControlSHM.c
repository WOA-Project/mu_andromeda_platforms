/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlSHM.c (SC8180X hyp.elf, TZ.XF.5.7).

  SHM bridge: registers memory shared between HLOS/HYP and TZ with TZ, after
  validating the requested VM permissions against the SHM rules.

  The bridge parameters follow the TZ SCM encoding:
    uPFNAndNSPermFlags       PFN | NS permissions, 3 bits per NS VM
    uIPFNAndSecurePermFlags  IPFN | secure (TZ) permissions
    uSizeAndFlags            size | NS VM count << 9 | caller perm << 2 | 2 (caller included)
    uNSVmids                 NS VM ids, 16 bits each

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2.2) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define SHM_PAGE_MASK             0xFFFull
#define SHM_PERM_MASK             0x7u
#define SHM_PERM_BITS             3
#define SHM_VMID_MASK             0xFFFFu
#define SHM_VMID_BITS             16
#define SHM_NUM_NS_VMS_SHIFT      9
#define SHM_CALLER_PERM_SHIFT     2
#define SHM_FLAG_CALLER_INCLUDED  0x2u
#define SHM_SECURE_PERM_X         0x1u
#define SHM_MAX_NS_VMS            4
#define SHM_MAX_DESTINATIONS      4

#define TZ_SHM_BRIDGE_ENABLE_SMC_ID    0x02000C1Cu
#define TZ_SHM_BRIDGE_DELETE_SMC_ID    0x02000C1Du
#define TZ_SHM_BRIDGE_CREATE_SMC_ID    0x02000C1Eu
#define TZ_SHM_BRIDGE_ENABLE_PARAM_ID  0x80000000u
#define TZ_SHM_BRIDGE_DELETE_PARAM_ID  0x80000001u
#define TZ_SHM_BRIDGE_CREATE_PARAM_ID  0x80000004u

//
// Data
//
/* 0x85759550 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_create_shm_bridge = { .smc_id = 0x2000c1e, .param_id = 4, .flags = 0x80000000, .func = hyp_create_shm_bridge };

/* 0x85759568 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_enable_shm_bridge = { .smc_id = 0x2000c1c, .flags = 0x80000000, .func = hyp_enable_shm_bridge };

/* 0x85759580 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_delete_shm_bridge = { .smc_id = 0x2000c1d, .param_id = 1, .flags = 0x80000000, .func = hyp_delete_shm_bridge };

/* 0x858a9d98 HYP_ZI */
bool32  bSHMBridgeHypEnabled;

//
// Code
//

#if !QHYP_SDM855

/**
  Original: 0x85723984
**/
bool32
ACIsSHMBridgeEnabled (
  void
  )
{
  return bSHMBridgeHypEnabled;
}

#endif

/**
  Validates an SHM bridge request, registers it with TZ and marks the memory
  as bridged.

  Original: 0x85723990
**/
uint64
ACHypCreateSHMBridge (
  uint64              uPFNAndNSPermFlags,
  uint64              uIPFNAndSecurePermFlags,
  uint64              uSizeAndFlags,
  uint64              uNSVmids,
  ACVirtualMachineId  eCallerVmId,
  uintnt              *pHandle,
  bool32              bExternalFlag
  )
{
  hyp_memprot_dstVM_perm_info_t  sharedVMList[5];
  uint64                         uPFNAndNSPermFlags_Local = uPFNAndNSPermFlags;
  uint64                         uNSVmids_Local           = uNSVmids;
  AC_ERROR_CODE                  eRetVal                  = AC_SUCCESS;
  uint64                         uIPAddress;
  uint64                         uSize;
  uint32                         uIdx;
  uint32                         uPerm;
  uint32                         uNumSharedVms = 0;
  uint32                         i;
  uint64                         uVM;
  hyp_memprot_ipa_info_t         IpaInfo;
  ACRulesInfo                    *pRuleInfo;
  ACMapAddrType                  attr;
  hyp_smc_rsp_t                  rsp;

  uIPAddress = uIPFNAndSecurePermFlags & ~SHM_PAGE_MASK;
  uSize      = uSizeAndFlags & ~SHM_PAGE_MASK;
  uIdx       = ((uint32)uSizeAndFlags >> SHM_NUM_NS_VMS_SHIFT) & 0x7;

  attr.uInputAddr  = uIPAddress;
  attr.uOutputAddr = uIPAddress;
  attr.uSize       = uSize;
  IpaInfo.IPAsize  = uSize;
  IpaInfo.IPAaddr  = uIPAddress;

  //
  // Only identity (PFN == IPFN) bridges are supported. SDM855 does not
  // check it.
  //
 #if !QHYP_SDM855
  if ((uPFNAndNSPermFlags & ~SHM_PAGE_MASK) != (uIPFNAndSecurePermFlags & ~SHM_PAGE_MASK)) {
    eRetVal = AC_ERR_MAPPING_TYPE_NOT_SUPPORTED;
    goto exit;
  }

 #endif
  if (uIdx > SHM_MAX_NS_VMS) {
    eRetVal = AC_ERR_VM_SIZE_OVERFLOW;
    goto exit;
  }

  //
  // NS VMs: one 16-bit id and one 3-bit permission each.
  //
  for (i = 0; i < uIdx; i++) {
    uVM   = uNSVmids_Local & SHM_VMID_MASK;
    uPerm = uPFNAndNSPermFlags_Local & SHM_PERM_MASK;

    if ((uVM <= AC_VM_NONE) || (uVM >= AC_VM_LAST)) {
      eRetVal = AC_ERR_INCORRECT_VM;
      goto exit;
    }

    if (uPerm == 0) {
      hyp_log (HYP_LOG_ERROR, "NS perm incorrect  failed 0x%x", eRetVal);
      eRetVal = AC_ERR_INCORRECT_PERM;
      goto exit;
    }

    sharedVMList[uNumSharedVms].dstVM     = (ACVirtualMachineId)uVM;
    sharedVMList[uNumSharedVms].dstVMperm = uPerm;
    uNumSharedVms++;

    uNSVmids_Local           >>= SHM_VMID_BITS;
    uPFNAndNSPermFlags_Local >>= SHM_PERM_BITS;
  }

  //
  // The caller itself, when included.
  //
  if (uSizeAndFlags & SHM_FLAG_CALLER_INCLUDED) {
    uPerm = ((uint32)uSizeAndFlags >> SHM_CALLER_PERM_SHIFT) & SHM_PERM_MASK;
    if (uPerm == 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Caller perm incorrect  failed 0x%x", eRetVal);
      eRetVal = AC_ERR_INCORRECT_PERM;
      goto exit;
    }

    sharedVMList[uNumSharedVms].dstVM     = eCallerVmId;
    sharedVMList[uNumSharedVms].dstVMperm = uPerm;
    uNumSharedVms++;
  }

  pRuleInfo = ACSHMFindAndValidateRule (sharedVMList, uNumSharedVms, bExternalFlag, &IpaInfo, 1);
  if (pRuleInfo == NULL) {
    eRetVal = AC_ERR_SHM_RULE_NOT_FOUND;
    goto exit;
  }

  eRetVal = ACSmmuCheckIfVMsOwnTheRegion (sharedVMList, uNumSharedVms, &attr, bExternalFlag);
  if (eRetVal != AC_SUCCESS) {
    goto exit;
  }

  //
  // TZ may not get execute permission.
  //
  if (uIPFNAndSecurePermFlags & SHM_SECURE_PERM_X) {
    eRetVal = AC_ERR_INCORRECT_PERM;
    goto exit;
  }

  sharedVMList[uNumSharedVms].dstVM     = AC_VM_TZ;
  sharedVMList[uNumSharedVms].dstVMperm = uIPFNAndSecurePermFlags & SHM_PERM_MASK;
  uNumSharedVms++;

  if (hyp_make_smc (
        TZ_SHM_BRIDGE_CREATE_SMC_ID,
        TZ_SHM_BRIDGE_CREATE_PARAM_ID,
        eCallerVmId,
        1,
        1,
        uPFNAndNSPermFlags,
        uIPFNAndSecurePermFlags,
        uSizeAndFlags,
        uNSVmids,
        &rsp
        ) != 0)
  {
    eRetVal = AC_ERR_TZ_SHM_CREATE_SMC_FAILED;
    goto exit;
  }

  if (rsp.data[0] == 0) {
    *pHandle = rsp.data[1];
    eRetVal  = ACMarkMemoryAsSHMBridge (sharedVMList, uNumSharedVms, &attr, rsp.data[1], eCallerVmId);
  } else {
    eRetVal = (AC_ERROR_CODE)rsp.data[0];
  }

exit:
  if (eRetVal != AC_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "ACCreateSHMBridge  failed 0x%x", eRetVal);
  }

  return eRetVal;
}

/**
  Creates an SHM bridge on behalf of HYP itself.

  As in stock, bExternalFlag is not forwarded (FALSE is passed).

  Original: 0x85723bb8
**/
AC_ERROR_CODE
ACCreateSHMBridge (
  ACMapAddrType                        *pMappings,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist_hyp,
  uint32                               uNumDestinations,
  uint32                               uSecurePermissions,
  bool32                               bExternalFlag,
  uintnt                               *pHandle
  )
{
  bool32         isSelfOwnerPresent = FALSE;
  uint64         uTempPerm          = 0;
  uint64         uNSVmids           = 0;
  uint64         uSizeAndFlags;
  uint64         uIPFNAndSecurePermFlags;
  uint64         uPFNAndNSPermFlags;
  uint32         i;
  AC_ERROR_CODE  eRetVal = AC_ERR_NULL_POINTER;

  if ((pMappings == NULL) || (destVMlist_hyp == NULL) || (pHandle == NULL)) {
    return eRetVal;
  }

  if ((uNumDestinations == 0) || (uNumDestinations > SHM_MAX_DESTINATIONS)) {
    return AC_ERR_DST_NUM_INVALID;
  }

  if ((pMappings->uOutputAddr & SHM_PAGE_MASK) || (pMappings->uInputAddr & SHM_PAGE_MASK) || (pMappings->uSize & SHM_PAGE_MASK)) {
    return AC_ERR_NOT_4K_ALIGNED;
  }

  uSizeAndFlags = pMappings->uSize;

  for (i = 0; i < uNumDestinations; i++) {
    if (destVMlist_hyp[i].dstVM != AC_VM_HYP) {
      uNSVmids  = (uNSVmids << SHM_VMID_BITS) | destVMlist_hyp[i].dstVM;
      uTempPerm = (uTempPerm << SHM_PERM_BITS) | destVMlist_hyp[i].dstVMperm;
    } else {
      isSelfOwnerPresent = TRUE;
      uSizeAndFlags     |= (destVMlist_hyp[i].dstVMperm << SHM_CALLER_PERM_SHIFT) | SHM_FLAG_CALLER_INCLUDED;
    }
  }

  if (isSelfOwnerPresent) {
    uNumDestinations--;
  }

  uSizeAndFlags          |= (uNumDestinations << SHM_NUM_NS_VMS_SHIFT);
  uPFNAndNSPermFlags      = pMappings->uOutputAddr | uTempPerm;
  uIPFNAndSecurePermFlags = pMappings->uInputAddr | uSecurePermissions;

  eRetVal = ACHypCreateSHMBridge (uPFNAndNSPermFlags, uIPFNAndSecurePermFlags, uSizeAndFlags, uNSVmids, AC_VM_HYP, pHandle, FALSE);

  return eRetVal;
}

/**
  Deletes an SHM bridge in TZ, then locally.

  As in stock, an SMC failure returns the first response word.

  Original: 0x85723c9c
**/
uint32
ACDeleteSHMBridge (
  uintnt              uHandle,
  ACVirtualMachineId  eCallerVmId
  )
{
  uintnt         uWHandle;
  hyp_smc_rsp_t  rsp_hyp;

  uWHandle = uHandle & 0xFFFFFFFF;

  if (hyp_make_smc (TZ_SHM_BRIDGE_DELETE_SMC_ID, TZ_SHM_BRIDGE_DELETE_PARAM_ID, eCallerVmId, 1, 1, uWHandle, &rsp_hyp) != 0) {
    return (uint32)rsp_hyp.data[0];
  }

  return ACHypDeleteSHMBridge (uWHandle, eCallerVmId);
}

/**
  HLOS syscall: create an SHM bridge.

  Original: 0x85723d24
**/
uint64
hyp_create_shm_bridge (
  uint64           uPFNAndNSPermFlags,
  uint64           uIPFNAndSecurePermFlags,
  uint64           uSizeAndFlags,
  uint64           uNSVmids,
  tzbsp_smc_rsp_t  *rsp
  )
{
  uintnt              uHandle = 0;
  AC_ERROR_CODE       eRetVal;
  ACVirtualMachineId  eCallerVmId = AC_VM_HLOS;

  eRetVal = ACHypCreateSHMBridge (uPFNAndNSPermFlags, uIPFNAndSecurePermFlags, uSizeAndFlags, uNSVmids, eCallerVmId, &uHandle, TRUE);

  if (rsp != NULL) {
    rsp->rsp[0] = (uint32)eRetVal;
    rsp->rsp[1] = uHandle;
    rsp->rsp[2] = 0;
  }

  return 0;
}

/**
  HLOS syscall: delete an SHM bridge.

  Original: 0x85723d98
**/
uint64
hyp_delete_shm_bridge (
  uintnt           uHandle,
  tzbsp_smc_rsp_t  *rsp
  )
{
  ACVirtualMachineId  eCallerVmId = AC_VM_HLOS;
  AC_ERROR_CODE       eRetVal;

  eRetVal = ACDeleteSHMBridge (uHandle, eCallerVmId);

  if (rsp != NULL) {
    rsp->rsp[0] = (uint32)eRetVal;
    rsp->rsp[1] = 0;
    rsp->rsp[2] = 0;
  }

  return 0;
}

/**
  HLOS syscall: enable SHM bridging in TZ (once).

  Original: 0x85723dd0
**/
uint64
hyp_enable_shm_bridge (
  tzbsp_smc_rsp_t  *rsp
  )
{
  hyp_smc_rsp_t  rsp_hyp;

  if (bSHMBridgeHypEnabled == FALSE) {
    if (hyp_make_smc (TZ_SHM_BRIDGE_ENABLE_SMC_ID, TZ_SHM_BRIDGE_ENABLE_PARAM_ID, 0x7FFFFFFF, 1, 1, &rsp_hyp) != 0) {
      if (rsp != NULL) {
        rsp->rsp[0] = rsp_hyp.data[0];
        rsp->rsp[1] = 0;
        rsp->rsp[2] = 0;
      }
    } else {
      if (rsp != NULL) {
        rsp->rsp[0] = 0;
        rsp->rsp[1] = 0;
        rsp->rsp[2] = 0;
      }

      bSHMBridgeHypEnabled = TRUE;
    }
  }

  return 0;
}
