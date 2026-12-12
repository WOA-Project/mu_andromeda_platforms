/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/ACMemProtect.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static AC_ERROR_CODE
ACMatchWithLockedRegion (
  const ACMemoryVmInfo  *srcVMInfo,
  const ACLockedRegion  *lockedRegion
  );

//
// Data
//
static QList  qlLockedRegions;

/* 0x85774940 HYP_RW */
static QList  qlLockedRegions = { .n = { .pNext = &qlLockedRegions, .pPrev = &qlLockedRegions } };

//
// Code
//

// Original: 0x857387a4
AC_ERROR_CODE
ACLockRegion (
  const ACVmidPermissionType  *vmidPermissions_ptr,
  size_t                      vmidPermissions_len,
  uint64_t                    uStart,
  uint64_t                    uSize,
  uint32_t                    validationType,
  uintptr_t                   *pLockedRegionRef
  )
{
  AC_ERROR_CODE   acValidateParams;
  size_t          size;
  bool32          checkTzMemoryList;
  int64           value;
  uint64_t        value2;
  int64           value3;
  uint32          value4;
  uint32_t        vmid;
  uint32_t        perm;
  uint64_t        uWriteVmMask2;
  uint32          value5;
  uint64_t        uReadVmMask2;
  ACMemoryVmInfo  *srcVMInfo;
  uint64          value6;
  QNode           *acAllocateMemory;
  QNode           *pNext2;
  QNode           *pPrev;
  ACLockedRegion  lockedRegion;
  ACMemoryVmInfo  pVMInfo[15];

  memset (pVMInfo, 0, sizeof (pVMInfo));
  memset (&lockedRegion, 0, sizeof (lockedRegion));
  if (!pLockedRegionRef) {
    return AC_ERR_NULL_POINTER;
  }

  if (!vmidPermissions_ptr) {
    return AC_ERR_SRC_LIST_NULL;
  }

  if (vmidPermissions_len - 1 <= 0x2F) {
    *pLockedRegionRef = 0;
    acValidateParams  = ACValidateParams (uStart, uSize, 0);
    if (acValidateParams) {
      return acValidateParams;
    }

    size              = 0;
    checkTzMemoryList = 0;
    value             = 0;
    value2            = 0;
    value3            = 0;
    acValidateParams  = AC_ERR_INCORRECT_VM;
    value4            = 1;
    do {
      vmid = vmidPermissions_ptr[size].vmid;
      if (vmid - 1 > 0x2E) {
        return acValidateParams;
      }

      if (vmid == 1) {
        checkTzMemoryList = 1;
      }

      if ((vmid == 1) && ((vmidPermissions_len != 1) || (validationType != 0))) {
        return AC_ERR_USECASE_NOT_SUPPORTED;
      }

      perm = vmidPermissions_ptr[size].perm;
      switch (perm) {
        case 3u:
          value2 |= 1LL << vmid;
          break;
        case 2u:
          value3 |= 1LL << vmid;
          value  |= 1LL << vmid;
          break;
        case 1u:
          value3 |= 1LL << vmid;
          break;
        default:
          return AC_ERR_INVALID_PERM_TYPE;
      }

      size = value4++;
    } while (size < vmidPermissions_len);

    uWriteVmMask2 = value2;
    if (ACRWMutexLockCommon ()) {
      return AC_ERR_MUTEX_ACQUIRE_FAIL;
    }

    acValidateParams = ACGetMemoryPermCommon (uStart, uSize, pVMInfo, 0xFu, checkTzMemoryList);
    if (acValidateParams) {
LABEL_39:
      if (ACRWMutexUnlockCommon ()) {
        return AC_ERR_MUTEX_RELEASE_FAIL;
      }

      return acValidateParams;
    }

    value5 = pVMInfo[0].uSize;
    if (pVMInfo[0].uSize) {
      if ((validationType | 2) == 3) {
        uWriteVmMask2 &= pVMInfo[0].uWriteVmMask;
        uReadVmMask2   = pVMInfo[0].uReadVmMask & value3 | uWriteVmMask2;
        if (!uReadVmMask2) {
          goto LABEL_29;
        }
      } else {
        uReadVmMask2 = uWriteVmMask2 | value3;
      }

      lockedRegion.pAddr           = uStart;
      lockedRegion.uSize           = uSize;
      lockedRegion.uValidationType = validationType;
      srcVMInfo                    = pVMInfo;
      value6                       = 1;
      lockedRegion.uReadVmMask     = uReadVmMask2;
      lockedRegion.uWriteVmMask    = uWriteVmMask2;
      lockedRegion.uWriteDCVmMask  = ~value;
      while (1) {
        if (value5) {
          acValidateParams = ACMatchWithLockedRegion (srcVMInfo, &lockedRegion);
          if (acValidateParams) {
            goto LABEL_39;
          }
        }

        if (value6 > 0xE) {
          acAllocateMemory = (QNode *)ACAllocateMemory (0x40u);
          pNext2           = acAllocateMemory;
          if (acAllocateMemory) {
            memcpy ((int64)acAllocateMemory, (int64)&lockedRegion, 64);
            pNext2->pPrev           = 0;
            acValidateParams        = AC_SUCCESS;
            pPrev                   = qlLockedRegions.n.pPrev;
            pNext2->pNext           = (QNode *)&qlLockedRegions;
            pNext2->pPrev           = pPrev;
            pPrev->pNext            = pNext2;
            qlLockedRegions.n.pPrev = pNext2;
            *pLockedRegionRef       = (uintptr_t)pNext2;
          } else {
            acValidateParams = AC_ERR_MALLOC_FAILED;
          }

          goto LABEL_39;
        }

        value5 = srcVMInfo[1].uSize;
        ++srcVMInfo;
        ++value6;
      }
    }

LABEL_29:
    acValidateParams = AC_FAILURE;
    goto LABEL_39;
  }

  return AC_ERR_SRC_NUM_INVALID;
}

// Original: 0x85738a64
AC_ERROR_CODE
ACMatchWithLockedRegion (
  const ACMemoryVmInfo  *srcVMInfo,
  const ACLockedRegion  *lockedRegion
  )
{
  uint64    uReadVmMask;
  uint64    uWriteVmMask;
  uint64_t  uSrcWriteVmMask;
  uint64_t  uSrcReadVmMask;
  uint32_t  uValidationType;
  uint64_t  value;

  uReadVmMask     = srcVMInfo->uReadVmMask;
  uWriteVmMask    = srcVMInfo->uWriteVmMask;
  uSrcReadVmMask  = lockedRegion->uReadVmMask;
  uSrcWriteVmMask = lockedRegion->uWriteVmMask;
  if (ACIsSHMBridgeEnabled ()) {
    uReadVmMask     &= ~2uLL;
    uWriteVmMask    &= ~2uLL;
    uSrcReadVmMask  &= ~2uLL;
    uSrcWriteVmMask &= ~2uLL;
  }

  uValidationType = lockedRegion->uValidationType;
  value           = lockedRegion->uWriteDCVmMask & uWriteVmMask;
  if (uValidationType - 2 < 2) {
    if ((uSrcReadVmMask & uReadVmMask) != uSrcReadVmMask) {
      return AC_FAILURE;
    }

    value &= uSrcWriteVmMask;
  } else {
    if (uValidationType == 1) {
      return (uSrcReadVmMask & uReadVmMask) != uSrcReadVmMask || (value & uSrcWriteVmMask) != uSrcWriteVmMask || (uReadVmMask & ~uSrcReadVmMask) != 0 || (value & ~uSrcWriteVmMask) != 0;
    }

    if (uValidationType || (uReadVmMask != uSrcReadVmMask)) {
      return AC_FAILURE;
    }
  }

  return value != uSrcWriteVmMask;
}

// Original: 0x85738b2c
AC_ERROR_CODE
ACUnlockRegion (
  uintptr_t  pLockedRegionRef
  )
{
  AC_ERROR_CODE  ret;
  int64          value;
  _QWORD         *ptr;

  if (!pLockedRegionRef) {
    return AC_ERR_NULL_POINTER;
  }

  if (ACRWMutexLockCommon ()) {
    return AC_ERR_MUTEX_ACQUIRE_FAIL;
  }

  value = *(_QWORD *)pLockedRegionRef;
  if (*(_QWORD *)pLockedRegionRef) {
    ptr                               = *(_QWORD **)(pLockedRegionRef + 8);
    *ptr                              = value;
    *(_QWORD *)(value + 8)            = ptr;
    *(_QWORD *)pLockedRegionRef       = 0;
    *(_QWORD *)(pLockedRegionRef + 8) = 0;
    ACFreeMemory ((void *)pLockedRegionRef, 0x40u);
    ret = AC_SUCCESS;
  } else {
    ret = AC_FAILURE;
  }

  if (ACRWMutexUnlockCommon ()) {
    return AC_ERR_MUTEX_RELEASE_FAIL;
  }

  return ret;
}

// Original: 0x85738ba4
AC_ERROR_CODE
ACLockedRegionsPermissionsAllowed (
  uint64_t  uStart,
  uint64_t  uSize,
  uint64_t  uReadVMPerm,
  uint64_t  uWriteVMPerm
  )
{
  const ACLockedRegion  *pNext;
  uint64_t              value;
  AC_ERROR_CODE         ret;
  uint64_t              pAddr;
  size_t                size;
  ACMemoryVmInfo        VMInfo;

  pNext               = (const ACLockedRegion *)qlLockedRegions.n.pNext;
  VMInfo.uStart       = uStart;
  VMInfo.uSize        = uSize;
  VMInfo.uReadVmMask  = uReadVMPerm;
  VMInfo.uWriteVmMask = uWriteVMPerm;
  VMInfo.uTzPerm      = 0;
  if ((QList *)qlLockedRegions.n.pNext == &qlLockedRegions) {
    return AC_SUCCESS;
  }

  value = uSize + uStart;
  ret   = AC_ERR_MEMORY_IS_LOCKED;
  while (1) {
    pAddr = pNext->pAddr;
    size  = pNext->uSize + pAddr;
    if (pAddr < uStart) {
      pAddr = uStart;
    }

    if (value < size) {
      size = value;
    }

    if ((pAddr < size) && ACMatchWithLockedRegion (&VMInfo, pNext)) {
      break;
    }

    pNext = (const ACLockedRegion *)pNext->qn.pNext;
    if (pNext == (const ACLockedRegion *)&qlLockedRegions) {
      return AC_SUCCESS;
    }
  }

  return ret;
}

// Original: 0x85738c6c
AC_ERROR_CODE
ACLockedRegionsModificationAllowed (
  uint64_t  uStart,
  uint64_t  uSize
  )
{
  QList          *pNext;
  uint64_t       value;
  AC_ERROR_CODE  result;
  uint64_t       value2;
  uint64_t       value3;

  pNext = (QList *)qlLockedRegions.n.pNext;
  if ((QList *)qlLockedRegions.n.pNext == &qlLockedRegions) {
    return AC_SUCCESS;
  }

  value  = uSize + uStart;
  result = AC_ERR_MEMORY_IS_LOCKED;
  while (1) {
    value2 = (uint64_t)pNext[1].n.pNext;
    value3 = (uint64_t)pNext[1].n.pPrev + value2;
    if (value2 < uStart) {
      value2 = uStart;
    }

    if (value < value3) {
      value3 = uSize + uStart;
    }

    if (value2 < value3) {
      break;
    }

    pNext = (QList *)pNext->n.pNext;
    if (pNext == &qlLockedRegions) {
      return AC_SUCCESS;
    }
  }

  return result;
}
