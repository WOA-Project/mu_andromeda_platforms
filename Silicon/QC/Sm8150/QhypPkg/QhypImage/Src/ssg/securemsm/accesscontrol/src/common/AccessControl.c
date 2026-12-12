/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/AccessControl.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data without debug information (types and values recovered from the image)
//

//
// Code
//

/**
  TRUE when the VM is configured with the given VM type.

  Original: 0x85738cc4
**/
uint32
ACTypeIs (
  ACVirtualMachineId  eVm,
  ACVMTypeId          eType
  )
{
  uint32  i;

  for (i = 0; i < uVmidCfgArrCount; i++) {
    if (vmidCfgArr[i].eVM == eVm) {
      return vmidCfgArr[i].eVMType == eType;
    }
  }

  return 0;
}

// Original: 0x85738d10
void
ACFreeMemoryList (
  ACMemoryInfoType  *pMemoryListHead
  )
{
  ACMemoryInfoType  *pNext;

  if (pMemoryListHead) {
    do {
      pNext = pMemoryListHead->pNext;
      ACFreeMemory (pMemoryListHead, 0x48u);
      pMemoryListHead = pNext;
    } while (pNext);
  }
}

// Original: 0x85738d44
uint64
ACConvertVmlistToMask (
  ACVirtualMachineId  *pSourceVmList,
  uint32              uNumSourceVm
  )
{
  int64   uVmMask;
  uint64  result;
  int     value;

  if (!uNumSourceVm) {
    return 0;
  }

  uVmMask = 0;
  result  = 0;
  do {
    value = *pSourceVmList++;
    ++uVmMask;
    result |= 1LL << value;
  } while (uVmMask != uNumSourceVm);

  return result;
}

// Original: 0x85738d80
uint64
ACConvertVmlistToReadMask (
  const hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                               VMlistcnt
  )
{
  int64   uVmReadMask;
  uint64  result;
  uint32  *p_dstVMperm;

  if (!VMlistcnt) {
    return 0;
  }

  uVmReadMask = 0;
  result      = 0;
  p_dstVMperm = &pVMList->dstVMperm;
  do {
    if ((*(_BYTE *)p_dstVMperm & 4) != 0) {
      result |= 1LL << *(p_dstVMperm - 1);
    }

    ++uVmReadMask;
    p_dstVMperm += 6;
  } while (uVmReadMask != VMlistcnt);

  return result;
}

// Original: 0x85738dcc
uint64
ACConvertVmlistToWriteMask (
  const hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                               VMlistcnt
  )
{
  int64   uVmWriteMask;
  uint64  result;
  uint32  *p_dstVMperm;

  if (!VMlistcnt) {
    return 0;
  }

  uVmWriteMask = 0;
  result       = 0;
  p_dstVMperm  = &pVMList->dstVMperm;
  do {
    if ((*(_BYTE *)p_dstVMperm & 2) != 0) {
      result |= 1LL << *(p_dstVMperm - 1);
    }

    ++uVmWriteMask;
    p_dstVMperm += 6;
  } while (uVmWriteMask != VMlistcnt);

  return result;
}

// Original: 0x85738e18
uint32
ACValidateParams (
  uint64  uStart,
  uint64  uSize,
  uint32  eVm
  )
{
  uint32  ret;

  if (eVm <= 0x30) {
    ret = 0;
  } else {
    ret = 13;
  }

  if (__CFADD__ (uSize, uStart)) {
    return 44;
  } else {
    return ret;
  }
}

// Original: 0x85738e34
void
ACFillNode (
  ACMemoryInfoType    *pNode,
  uint64              uMemoryStart,
  uint64              uSize,
  uint64              uSharedVmMask,
  uint64              uReadVmMask,
  uint64              uWriteVmMask,
  uint32              uInUse,
  ACVirtualMachineId  eCallerVmId,
  uint64              uHandle,
  uint32              uTzPerm
  )
{
  pNode->uSize         = uSize;
  pNode->uMemoryStart  = uMemoryStart;
  pNode->uSharedVmMask = uSharedVmMask;
  pNode->uReadVmMask   = uReadVmMask;
  pNode->uWriteVmMask  = uWriteVmMask;
  pNode->eCallerVmId   = eCallerVmId;
  pNode->uInUse        = uInUse;
  pNode->uHandle       = uHandle;
  pNode->uTzPerm       = uTzPerm;
}

// Original: 0x85738e58
ACMemoryInfoType *
ACCheckMemoryInMemoryList (
  ACMemoryInfoType  *pMemoryListHead,
  uint64            uAddress,
  uint64            uSize,
  ACStatusTypeId    *pRetVal
  )
{
  ACMemoryInfoType    *pNext2;
  ACMemoryInfoType    *acMemoryInfo;
  ACMemoryInfoType    *pNode;
  uint64              uMemoryStart;
  ACMemoryInfoType    *acAllocateMemory;
  uint64              uMemoryStart2;
  uint64              uSharedVmMask;
  uint64              uReadVmMask;
  uint64              uWriteVmMask;
  ACVirtualMachineId  eCallerVmId;
  uint32              uInUse;
  uint64              uHandle;
  uint32              uTzPerm;
  uint64              uMemoryStart3;
  uint64              uSize2;
  uint64              value;
  ACMemoryInfoType    *pNext;
  ACMemoryInfoType    *pNext3;
  ACMemoryInfoType    *pNext4;

  pNext2   = pMemoryListHead;
  *pRetVal = AC_ABSENT;
  if (!pMemoryListHead) {
    return 0;
  }

  acMemoryInfo = 0;
  pNode        = 0;
  while (1) {
    uMemoryStart = pNext2->uMemoryStart;
    if (uAddress < uMemoryStart) {
      break;
    }

    if (uAddress < pNext2->uSize + uMemoryStart) {
      acAllocateMemory = (ACMemoryInfoType *)ACAllocateMemory (0x48u);
      if (acMemoryInfo) {
        acMemoryInfo->pNext = acAllocateMemory;
        if (!acAllocateMemory) {
          ACFreeMemoryList (pNode);
LABEL_28:
          ACFatalError (AC_ERR_MALLOC_FAILED);
          return 0;
        }
      } else if (!acAllocateMemory) {
        goto LABEL_28;
      }

      uMemoryStart2 = pNext2->uMemoryStart;
      uSharedVmMask = pNext2->uSharedVmMask;
      uReadVmMask   = pNext2->uReadVmMask;
      uWriteVmMask  = pNext2->uWriteVmMask;
      eCallerVmId   = pNext2->eCallerVmId;
      uInUse        = pNext2->uInUse;
      uHandle       = pNext2->uHandle;
      if (!pNode) {
        pNode = acAllocateMemory;
      }

      uTzPerm                         = pNext2->uTzPerm;
      acAllocateMemory->uSize         = pNext2->uSize;
      acAllocateMemory->uMemoryStart  = uMemoryStart2;
      uSize2                          = pNext2->uSize;
      uMemoryStart3                   = pNext2->uMemoryStart;
      acAllocateMemory->uSharedVmMask = uSharedVmMask;
      acAllocateMemory->uReadVmMask   = uReadVmMask;
      value                           = uSize + uAddress;
      acAllocateMemory->uWriteVmMask  = uWriteVmMask;
      uAddress                        = uSize2 + uMemoryStart3;
      acAllocateMemory->eCallerVmId   = eCallerVmId;
      acAllocateMemory->uInUse        = uInUse;
      uSize                           = value - (uSize2 + uMemoryStart3);
      acAllocateMemory->uHandle       = uHandle;
      acAllocateMemory->uTzPerm       = uTzPerm;
      if (value <= uSize2 + uMemoryStart3) {
        *pRetVal                = AC_COMPLETE;
        acAllocateMemory->pNext = 0;
        return pNode;
      }

      acMemoryInfo = acAllocateMemory;
    }

    pNext2 = pNext2->pNext;
    if (!pNext2) {
      if (pNode) {
        *pRetVal = AC_PARTIAL;
        do {
          pNext = pNode->pNext;
          ACFreeMemory (pNode, 0x48u);
          pNode = pNext;
        } while (pNext);

        return pNode;
      }

LABEL_26:
      *pRetVal = AC_ABSENT;
      return pNode;
    }
  }

  if (uSize + uAddress <= uMemoryStart) {
    if (!pNode) {
      goto LABEL_26;
    }

    *pRetVal = AC_PARTIAL;
    do {
      pNext4 = pNode->pNext;
      ACFreeMemory (pNode, 0x48u);
      pNode = pNext4;
    } while (pNext4);
  } else {
    *pRetVal = AC_PARTIAL;
    if (pNode) {
      do {
        pNext3 = pNode->pNext;
        ACFreeMemory (pNode, 0x48u);
        pNode = pNext3;
      } while (pNext3);
    }
  }

  return pNode;
}

// Original: 0x85739000
int
ACRemoveMemoryFromMemoryList (
  ACMemoryInfoType  **pMemoryListHead,
  uint64            uStartAddr,
  uint64            uSize
  )
{
  uint64              value;
  ACMemoryInfoType    *pNext;
  ACMemoryInfoType    *acMemoryInfo;
  ACMemoryInfoType    *pNode;
  uint64              uMemoryStart;
  uint64              value2;
  ACMemoryInfoType    **pNext2;
  uint64              uSize2;
  uint64              value3;
  ACMemoryInfoType    *pNext3;
  uint64              value4;
  _ACMemoryInfoType   *acAllocateMemory;
  ACMemoryInfoType    *acMemoryInfo2;
  uint64              uMemoryStart2;
  uint64              uMemoryStart3;
  uint64              uSize3;
  uint64              uSharedVmMask2;
  uint64              uReadVmMask2;
  uint64              uWriteVmMask2;
  ACVirtualMachineId  eCallerVmId2;
  uint32              uInUse2;
  uint64              uHandle2;
  uint32              uTzPerm2;
  uint64              uMemoryStart4;
  uint64              uOriginalSize;
  uint32              uInUse;
  ACVirtualMachineId  eCallerVmId;
  uint64              uWriteVmMask;
  uint64              uReadVmMask;
  uint64              uSharedVmMask;
  uint64              uHandle;
  uint32              uTzPerm;
  ACMemoryInfoType    **p_pNext;
  uint64              value5;
  uint64              value6;
  int                 result;

  value = uStartAddr;
  pNext = *pMemoryListHead;
  if (!*pMemoryListHead) {
    return 0;
  }

  acMemoryInfo = 0;
  while (1) {
    pNode        = pNext;
    uMemoryStart = pNext->uMemoryStart;
    if ((uMemoryStart <= uStartAddr) && (pNode->uSize + uMemoryStart > uStartAddr)) {
      break;
    }

    pNext        = pNode->pNext;
    acMemoryInfo = pNode;
    if (!pNext) {
      return 0;
    }
  }

  value2 = uSize;
  while (1) {
    pNext2 = acMemoryInfo ? &acMemoryInfo->pNext : pMemoryListHead;
    while (value == pNode->uMemoryStart) {
      uSize2 = pNode->uSize;
      if (uSize2 > value2) {
        break;
      }

      value3  = value + value2;
      value  += uSize2;
      *pNext2 = pNode->pNext;
      value2  = value3 - value;
      pNext3  = pNode->pNext;
      value4  = value3 - value - 1;
      ACFreeMemory (pNode, 0x48u);
      pNode = pNext3;
      if (value4 >= uSize) {
        return 0;
      }
    }

    acAllocateMemory = (_ACMemoryInfoType *)ACAllocateMemory (0x48u);
    acMemoryInfo2    = acAllocateMemory;
    if (!acAllocateMemory) {
      return 1;
    }

    uMemoryStart2 = pNode->uMemoryStart;
    if (value == uMemoryStart2) {
      uMemoryStart3 = value + value2;
      uSize3        = pNode->uSize - value2;
LABEL_21:
      eCallerVmId                     = pNode->eCallerVmId;
      uInUse                          = pNode->uInUse;
      uReadVmMask                     = pNode->uReadVmMask;
      uWriteVmMask                    = pNode->uWriteVmMask;
      uSharedVmMask                   = pNode->uSharedVmMask;
      uHandle                         = pNode->uHandle;
      uTzPerm                         = pNode->uTzPerm;
      acAllocateMemory->uSize         = uSize3;
      acAllocateMemory->uMemoryStart  = uMemoryStart3;
      acAllocateMemory->uSharedVmMask = uSharedVmMask;
      acAllocateMemory->uReadVmMask   = uReadVmMask;
      acAllocateMemory->uWriteVmMask  = uWriteVmMask;
      acAllocateMemory->uInUse        = uInUse;
      uOriginalSize                   = pNode->uSize;
      uMemoryStart4                   = pNode->uMemoryStart;
      acAllocateMemory->eCallerVmId   = eCallerVmId;
      acAllocateMemory->uHandle       = uHandle;
      acAllocateMemory->uTzPerm       = uTzPerm;
      goto LABEL_22;
    }

    uSharedVmMask2                  = pNode->uSharedVmMask;
    uReadVmMask2                    = pNode->uReadVmMask;
    uWriteVmMask2                   = pNode->uWriteVmMask;
    uMemoryStart3                   = value + value2;
    eCallerVmId2                    = pNode->eCallerVmId;
    uInUse2                         = pNode->uInUse;
    uHandle2                        = pNode->uHandle;
    uTzPerm2                        = pNode->uTzPerm;
    acAllocateMemory->uSize         = value - uMemoryStart2;
    acAllocateMemory->uMemoryStart  = uMemoryStart2;
    acAllocateMemory->uSharedVmMask = uSharedVmMask2;
    uOriginalSize                   = pNode->uSize;
    uMemoryStart4                   = pNode->uMemoryStart;
    acAllocateMemory->uReadVmMask   = uReadVmMask2;
    acAllocateMemory->uWriteVmMask  = uWriteVmMask2;
    acAllocateMemory->eCallerVmId   = eCallerVmId2;
    acAllocateMemory->uInUse        = uInUse2;
    acAllocateMemory->uHandle       = uHandle2;
    acAllocateMemory->uTzPerm       = uTzPerm2;
    if (value + value2 < uOriginalSize + uMemoryStart4) {
      acAllocateMemory     = (_ACMemoryInfoType *)ACAllocateMemory (0x48u);
      acMemoryInfo2->pNext = acAllocateMemory;
      if (!acAllocateMemory) {
        return 1;
      }

      uSize3 = pNode->uMemoryStart - uMemoryStart3 + pNode->uSize;
      goto LABEL_21;
    }

LABEL_22:
    p_pNext                 = &acMemoryInfo->pNext;
    value5                  = value + value2;
    value                   = uOriginalSize + uMemoryStart4;
    acAllocateMemory->pNext = pNode->pNext;
    if (!acMemoryInfo) {
      p_pNext = pMemoryListHead;
    }

    value2   = value5 - value;
    value6   = value5 - value - 1;
    *p_pNext = acMemoryInfo2;
    ACFreeMemory (pNode, 0x48u);
    pNode        = acMemoryInfo2->pNext;
    result       = 0;
    acMemoryInfo = acMemoryInfo2;
    if (value6 >= uSize) {
      return result;
    }
  }
}

// Original: 0x85739210
ACMemoryInfoType *
ACFindNodeToInsert (
  ACMemoryInfoType     **pMemoryListHead,
  const ACMapAddrType  *Attr
  )
{
  ACMemoryInfoType   *result;
  _ACMemoryInfoType  *pNext2;
  uint64             uOutputAddr;

  result = (ACMemoryInfoType *)ACAllocateMemory (0x48u);
  if (result) {
    pNext2      = *pMemoryListHead;
    uOutputAddr = Attr->uOutputAddr;
    if ((*pMemoryListHead)->uMemoryStart <= uOutputAddr) {
      do {
        pMemoryListHead = &pNext2->pNext;
        pNext2          = pNext2->pNext;
      } while (pNext2 && pNext2->uMemoryStart < uOutputAddr);
    }

    result->pNext    = pNext2;
    *pMemoryListHead = result;
  }

  return result;
}

// Original: 0x85739270
int
ACAddMemoryInMemoryList (
  ACMemoryInfoType     **pMemoryListHead,
  const ACMapAddrType  *attr,
  uint64               uSharedVmMask,
  uint64               uReadVmMask,
  uint64               uWriteVmMask,
  ACVirtualMachineId   eCallerVmId,
  uint32               uTzPerm,
  uint64               uHandle
  )
{
  uint64            uOutputAddr;
  uint64            uSize;
  ACMemoryInfoType  *pNode;
  uint64            uSize2;
  uint64            uOutputAddr2;
  ACMemoryInfoType  *pNewNode;
  uint64            uSize3;
  uint64            uOutputAddr3;
  ACMapAddrType     attr2;

  if (*pMemoryListHead) {
    uOutputAddr       = attr->uOutputAddr;
    uSize             = attr->uSize;
    attr2.uInputAddr  = attr->uInputAddr;
    attr2.uOutputAddr = uOutputAddr;
    attr2.uSize       = uSize;
    pNode             = ACFindNodeToInsert (pMemoryListHead, &attr2);
    if (pNode) {
      uSize2               = attr->uSize;
      uOutputAddr2         = attr->uOutputAddr;
      pNode->uSharedVmMask = uSharedVmMask;
      pNode->uReadVmMask   = uReadVmMask;
      pNode->uWriteVmMask  = uWriteVmMask;
      pNode->eCallerVmId   = eCallerVmId;
      pNode->uInUse        = 0;
      pNode->uSize         = uSize2;
      pNode->uMemoryStart  = uOutputAddr2;
      pNode->uHandle       = uHandle;
      pNode->uTzPerm       = uTzPerm;
      return 0;
    }
  } else {
    pNewNode = (ACMemoryInfoType *)ACAllocateMemory (0x48u);
    if (pNewNode) {
      uSize3                  = attr->uSize;
      uOutputAddr3            = attr->uOutputAddr;
      pNewNode->uSharedVmMask = uSharedVmMask;
      pNewNode->uReadVmMask   = uReadVmMask;
      pNewNode->uWriteVmMask  = uWriteVmMask;
      pNewNode->eCallerVmId   = eCallerVmId;
      pNewNode->uInUse        = 0;
      pNewNode->uSize         = uSize3;
      pNewNode->uMemoryStart  = uOutputAddr3;
      pNewNode->uTzPerm       = uTzPerm;
      pNewNode->uHandle       = uHandle;
      pNewNode->pNext         = 0;
      *pMemoryListHead        = pNewNode;
      return 0;
    }
  }

  return 1;
}

// Original: 0x85739380
AC_ERROR_CODE
ACGetDeviceInfo (
  const char    *sDeviceName,
  ACDeviceInfo  **pDeviceInfo
  )
{
  AC_ERROR_CODE      result;
  DALSYSPropertyVar  pDALPropVar;
  DALSYSMemAddr      hDALProps[2];

  if (DALSYS_GetDALPropertyHandleStr (sDeviceName, hDALProps)) {
    return AC_ERR_DEVICE_NOT_FOUND;
  }

  result = DALSYS_GetPropertyValue (hDALProps, "di", 0, &pDALPropVar);
  if (result) {
    return AC_ERR_DEVICE_NOT_FOUND;
  }

  *pDeviceInfo = (ACDeviceInfo *)pDALPropVar.Val.pbVal;
  return result;
}

// Original: 0x85739400
uint32
ACIsMemoryCompletelyPartofList (
  ACMemoryInfoType  *pMemoryListHead,
  uint64            uAddress,
  uint64            uSize
  )
{
  ACMemoryInfoType  *pNode;
  ACMemoryInfoType  *pNext;
  ACStatusTypeId    pRetVal;

  pNode = ACCheckMemoryInMemoryList (pMemoryListHead, uAddress, uSize, &pRetVal);
  if (pNode) {
    do {
      pNext = pNode->pNext;
      ACFreeMemory (pNode, 0x48u);
      pNode = pNext;
    } while (pNext);
  }

  return pRetVal;
}

// Original: 0x8573946c
uint32
ACCalculateNumBitsSet (
  uint64  uValue
  )
{
  uint64  value;

  value = ((uValue - ((uValue >> 1) & 0x5555555555555555LL)) & 0x3333333333333333LL)
          + (((uValue - ((uValue >> 1) & 0x5555555555555555LL)) >> 2) & 0x3333333333333333LL);
  return (0x101010101010101LL * ((value + (value >> 4)) & 0xF0F0F0F0F0F0F0FLL)) >> 56;
}
