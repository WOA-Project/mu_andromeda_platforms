/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlSHM.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_create_shm_bridge;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_enable_shm_bridge;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_delete_shm_bridge;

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

// Original: 0x85723984
bool32
ACIsSHMBridgeEnabled (
  void
  )
{
  return bSHMBridgeHypEnabled;
}

// Original: 0x85723990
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
  uint32                         value;
  uint32                         status;
  uint32                         uNumSharedVms;
  uint32                         *p_dstVMperm;
  uint64                         value2;
  uint64                         value3;
  uint32                         dstVMperm2;
  hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo;
  hyp_memprot_dstVM_perm_info_t  *pRuleInfo;
  uint64                         uHandle;
  hyp_memprot_ipa_info_t         pIPAinfo;
  ACMapAddrType                  attr;
  hyp_smc_rsp_t                  rsp; // stock: data[0] = status, data[1] = handle
  hyp_memprot_dstVM_perm_info_t  pDestVMlist[5];

  value            = ((uint32)uSizeAndFlags >> 9) & 7;
  attr.uInputAddr  = uIPFNAndSecurePermFlags & 0xFFFFFFFFFFFFF000LL;
  attr.uOutputAddr = uIPFNAndSecurePermFlags & 0xFFFFFFFFFFFFF000LL;
  pIPAinfo.IPAsize = uSizeAndFlags & 0xFFFFFFFFFFFFF000LL;
  attr.uSize       = uSizeAndFlags & 0xFFFFFFFFFFFFF000LL;
  pIPAinfo.IPAaddr = uIPFNAndSecurePermFlags & 0xFFFFFFFFFFFFF000LL;
  if (value > 4) {
    status = 88;
    goto LABEL_20;
  }

  uNumSharedVms = 0;
  if (value) {
    status      = 13;
    p_dstVMperm = &pDestVMlist[0].dstVMperm;
    value2      = uNSVmids;
    value3      = uPFNAndNSPermFlags;
    while ((uint64)(uint16)value2 - 1 <= 0x2E) {
      if ((value3 & 7) == 0) {
        hyp_log (3u, "NS perm incorrect  failed 0x%x", 0);
        goto LABEL_19;
      }

      ++uNumSharedVms;
      *(p_dstVMperm - 1) = (uint16)value2;
      *p_dstVMperm       = value3 & 7;
      p_dstVMperm       += 6;
      value2           >>= 16;
      value3           >>= 3;
      if (uNumSharedVms >= value) {
        goto LABEL_8;
      }
    }

    goto LABEL_20;
  }

LABEL_8:
  if ((uSizeAndFlags & 2) != 0) {
    dstVMperm2 = ((uint32)uSizeAndFlags >> 2) & 7;
    if (!dstVMperm2) {
      hyp_log (3u, "Caller perm incorrect  failed 0x%x", 0);
      goto LABEL_19;
    }

    hypMemprotDstVMPermInfo            = &pDestVMlist[uNumSharedVms++];
    hypMemprotDstVMPermInfo->dstVM     = eCallerVmId;
    hypMemprotDstVMPermInfo->dstVMperm = dstVMperm2;
  }

  if (!ACSHMFindAndValidateRule (pDestVMlist, uNumSharedVms, bExternalFlag, &pIPAinfo, 1u)) {
    status = 92;
    goto LABEL_20;
  }

  status = ACSmmuCheckIfVMsOwnTheRegion (pDestVMlist, uNumSharedVms, &attr, bExternalFlag);
  if (status) {
LABEL_20:
    hyp_log (3u, "ACCreateSHMBridge  failed 0x%x", status);
    return status;
  }

  if ((uIPFNAndSecurePermFlags & 1) != 0) {
LABEL_19:
    status = 68;
    goto LABEL_20;
  }

  pRuleInfo            = &pDestVMlist[uNumSharedVms];
  pRuleInfo->dstVM     = 1;
  pRuleInfo->dstVMperm = uIPFNAndSecurePermFlags & 7;
  if (hyp_make_smc (
        0x2000C1Eu,
        0x80000004,
        eCallerVmId,
        1u,
        1u,
        uPFNAndNSPermFlags,
        uIPFNAndSecurePermFlags,
        uSizeAndFlags,
        uNSVmids,
        &rsp
        ))
  {
    status = 87;
    goto LABEL_20;
  }

  status = rsp.data[0];
  if (!rsp.data[0]) {
    uHandle  = rsp.data[1];
    *pHandle = rsp.data[1];
    status   = ACMarkMemoryAsSHMBridge (pDestVMlist, uNumSharedVms + 1, &attr, uHandle, eCallerVmId);
  }

  if (status) {
    goto LABEL_20;
  }

  return status;
}

// Original: 0x85723bb8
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
  AC_ERROR_CODE  result;
  uint32         value;
  uint64         uOutputAddr;
  uint64         uInputAddr;
  uint64         uSize;
  uint64         uNSVmids;
  int64          value2;
  int            value3;
  uint64         value4;
  uint32         *p_dstVMperm;
  int64          value5;

  result = AC_ERR_NULL_POINTER;
  if (pMappings && destVMlist_hyp && pHandle) {
    value = uNumDestinations - 1;
    if (uNumDestinations - 1 <= 3) {
      uOutputAddr = pMappings->uOutputAddr;
      if ((uOutputAddr & 0xFFF) != 0) {
        return AC_ERR_NOT_4K_ALIGNED;
      }

      uInputAddr = pMappings->uInputAddr;
      if ((uInputAddr & 0xFFF) != 0) {
        return AC_ERR_NOT_4K_ALIGNED;
      }

      uSize    = pMappings->uSize;
      uNSVmids = pMappings->uSize & 0xFFF;
      if (uNSVmids) {
        return AC_ERR_NOT_4K_ALIGNED;
      } else {
        value2      = 0;
        value3      = 0;
        value4      = 0;
        p_dstVMperm = &destVMlist_hyp->dstVMperm;
        do {
          value5 = *(p_dstVMperm - 1);
          if ((_DWORD)value5 == 4) {
            uSize |= (4 * *p_dstVMperm) | 2LL;
            value3 = 1;
          } else {
            uNSVmids = value5 | (uNSVmids << 16);
            value4   = *p_dstVMperm | (8 * value4);
          }

          ++value2;
          p_dstVMperm += 6;
        } while (value2 != uNumDestinations);

        if (!value3) {
          value = uNumDestinations;
        }

        return (uint32)ACHypCreateSHMBridge (
                         value4 | uOutputAddr,
                         uInputAddr | uSecurePermissions,
                         uSize | (value << 9),
                         uNSVmids,
                         AC_VM_HYP,
                         pHandle,
                         0
                         );
      }
    } else {
      return AC_ERR_DST_NUM_INVALID;
    }
  }

  return result;
}

// Original: 0x85723c9c
uint32
ACDeleteSHMBridge (
  uintnt              uHandle,
  ACVirtualMachineId  eCallerVmId
  )
{
  uint64  uHandle2;
  uint32  value[6];

  uHandle2 = (uint32)uHandle;
  if (hyp_make_smc (0x2000C1Du, 0x80000001, eCallerVmId, 1u, 1u, (uint32)uHandle, value)) {
    return value[0];
  } else {
    return ACHypDeleteSHMBridge (uHandle2, eCallerVmId);
  }
}

// Original: 0x85723d24
uint64
hyp_create_shm_bridge (
  uint64           uPFNAndNSPermFlags,
  uint64           uIPFNAndSecurePermFlags,
  uint64           uSizeAndFlags,
  uint64           uNSVmids,
  tzbsp_smc_rsp_t  *rsp
  )
{
  uint32  acHypCreateSHMBridge;
  uintnt  value;
  uintnt  uHandle;

  uHandle              = 0;
  acHypCreateSHMBridge = ACHypCreateSHMBridge (uPFNAndNSPermFlags, uIPFNAndSecurePermFlags, uSizeAndFlags, uNSVmids, AC_VM_HLOS, &uHandle, 1u);
  if (rsp) {
    value       = uHandle;
    rsp->rsp[2] = 0;
    rsp->rsp[0] = acHypCreateSHMBridge;
    rsp->rsp[1] = value;
  }

  return 0;
}

// Original: 0x85723d98
uint64
hyp_delete_shm_bridge (
  uintnt           uHandle,
  tzbsp_smc_rsp_t  *rsp
  )
{
  uint32  acDeleteSHMBridge;

  acDeleteSHMBridge = ACDeleteSHMBridge (uHandle, AC_VM_HLOS);
  if (rsp) {
    rsp->rsp[1] = 0;
    rsp->rsp[2] = 0;
    rsp->rsp[0] = acDeleteSHMBridge;
  }

  return 0;
}

// Original: 0x85723dd0
uint64
hyp_enable_shm_bridge (
  tzbsp_smc_rsp_t  *rsp
  )
{
  uintnt  value;
  uintnt  uintnt2[3];

  if (!bSHMBridgeHypEnabled) {
    if (hyp_make_smc (0x2000C1Cu, 0x80000000, 0x7FFFFFFFu, 1u, 1u, uintnt2)) {
      if (rsp) {
        value       = uintnt2[0];
        rsp->rsp[1] = 0;
        rsp->rsp[2] = 0;
        rsp->rsp[0] = value;
      }
    } else {
      if (rsp) {
        rsp->rsp[1] = 0;
        rsp->rsp[2] = 0;
        rsp->rsp[0] = 0;
      }

      bSHMBridgeHypEnabled = 1;
    }
  }

  return 0;
}
