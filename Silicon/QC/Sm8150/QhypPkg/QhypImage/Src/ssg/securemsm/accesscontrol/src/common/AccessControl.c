/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/AccessControl.c (SC8180X hyp.elf, TZ.XF.5.7).

  Common access control helpers: VM type and VM list masks, and the sorted
  memory info lists (one node per range with its sharing/read/write VM
  masks) kept by the AC components.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2.2) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define AC_PERM_W  0x2
#define AC_PERM_R  0x4

#if !QHYP_SDM855
//
// ACFatalError code for a range to remove that overflows (not an
// AC_ERROR_CODE value).
//
#define AC_ERR_REMOVE_RANGE_OVERFLOW  ((AC_ERROR_CODE)0x1001CA)
#endif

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

/**
  Free every node of a memory info list.

  Also inlined into most of its callers in stock.

  Original: 0x85738d10
**/
__attribute__ ((always_inline)) void
ACFreeMemoryList (
  ACMemoryInfoType  *pMemoryListHead
  )
{
  ACMemoryInfoType  *pNext;

  while (pMemoryListHead != NULL) {
    pNext = pMemoryListHead->pNext;
    ACFreeMemory (pMemoryListHead, sizeof (ACMemoryInfoType));
    pMemoryListHead = pNext;
  }
}

/**
  Original: 0x85738d44
**/
uint64
ACConvertVmlistToMask (
  ACVirtualMachineId  *pSourceVmList,
  uint32              uNumSourceVm
  )
{
  uint64  uVmMask;
  uint32  i;

  uVmMask = 0;

  for (i = 0; i < uNumSourceVm; i++) {
    uVmMask |= 1ULL << pSourceVmList[i];
  }

  return uVmMask;
}

/**
  Mask of the destination VMs given read permission.

  Original: 0x85738d80
**/
uint64
ACConvertVmlistToReadMask (
  const hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                               VMlistcnt
  )
{
  uint64  uVmReadMask;
  uint32  i;

  uVmReadMask = 0;

  for (i = 0; i < VMlistcnt; i++) {
    if (pVMList[i].dstVMperm & AC_PERM_R) {
      uVmReadMask |= 1ULL << pVMList[i].dstVM;
    }
  }

  return uVmReadMask;
}

/**
  Mask of the destination VMs given write permission.

  Original: 0x85738dcc
**/
uint64
ACConvertVmlistToWriteMask (
  const hyp_memprot_dstVM_perm_info_t  *pVMList,
  uint32                               VMlistcnt
  )
{
  uint64  uVmWriteMask;
  uint32  i;

  uVmWriteMask = 0;

  for (i = 0; i < VMlistcnt; i++) {
    if (pVMList[i].dstVMperm & AC_PERM_W) {
      uVmWriteMask |= 1ULL << pVMList[i].dstVM;
    }
  }

  return uVmWriteMask;
}

#if !QHYP_SDM855

/**
  Reject a range that wraps around and an out of range VM.

  Original: 0x85738e18
**/
uint32
ACValidateParams (
  uint64  uStart,
  uint64  uSize,
  uint32  eVm
  )
{
  uint32  ret;

  ret = AC_SUCCESS;

  if ((uStart + uSize) < uStart) {
    ret = AC_ERR_IPA_OVERFLOW;
  } else if (eVm > AC_VM_LAST) {
    ret = AC_ERR_INCORRECT_VM;
  }

  return ret;
}

#endif

/**
  Also inlined into its callers in stock.

  Original: 0x85738e34
**/
__attribute__ ((always_inline)) void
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
  pNode->uMemoryStart  = uMemoryStart;
  pNode->uSize         = uSize;
  pNode->uSharedVmMask = uSharedVmMask;
  pNode->uReadVmMask   = uReadVmMask;
  pNode->uWriteVmMask  = uWriteVmMask;
  pNode->uInUse        = uInUse;
  pNode->eCallerVmId   = eCallerVmId;
  pNode->uHandle       = uHandle;
  pNode->uTzPerm       = uTzPerm;
}

/**
  Check whether [uAddress, uAddress + uSize) is covered by the list. When it
  is entirely (AC_COMPLETE), a copy of the covering nodes, clipped to the
  covered part as it walks, is returned (caller frees it); when it is only
  partly (AC_PARTIAL) or not at all (AC_ABSENT), NULL is returned.

  Original: 0x85738e58
**/
ACMemoryInfoType *
ACCheckMemoryInMemoryList (
  ACMemoryInfoType  *pMemoryListHead,
  uint64            uAddress,
  uint64            uSize,
  ACStatusTypeId    *pRetVal
  )
{
  ACMemoryInfoType  *pNode;
  ACMemoryInfoType  *pNewNode;
  ACMemoryInfoType  *pRetList;
  ACMemoryInfoType  *pTail;

  pRetList = NULL;
  pTail    = NULL;
  *pRetVal = AC_ABSENT;

  if (pMemoryListHead == NULL) {
    return NULL;
  }

  for (pNode = pMemoryListHead; pNode != NULL; pNode = pNode->pNext) {
    if (uAddress < pNode->uMemoryStart) {
      if ((uAddress + uSize) <= pNode->uMemoryStart) {
        if (pRetList != NULL) {
          //
          // A covered part, then a hole before this node.
          //
          *pRetVal = AC_PARTIAL;
          ACFreeMemoryList (pRetList);
          pRetList = NULL;
        } else {
          *pRetVal = AC_ABSENT;
        }
      } else {
        //
        // The range starts in a hole and runs into this node.
        //
        *pRetVal = AC_PARTIAL;
        ACFreeMemoryList (pRetList);
        pRetList = NULL;
      }

      return pRetList;
    }

    if (uAddress < (pNode->uMemoryStart + pNode->uSize)) {
      pNewNode = (ACMemoryInfoType *)ACAllocateMemory (sizeof (ACMemoryInfoType));

      if (pTail != NULL) {
        pTail->pNext = pNewNode;

        if (pNewNode == NULL) {
          //
          // Not inlined here in stock: a real call.
          //
          #pragma clang diagnostic push
          #pragma clang diagnostic ignored "-Wignored-attributes"
          [[clang::noinline]] ACFreeMemoryList (pRetList);
          #pragma clang diagnostic pop
          ACFatalError (AC_ERR_MALLOC_FAILED);

          return NULL;
        }
      } else if (pNewNode == NULL) {
        ACFatalError (AC_ERR_MALLOC_FAILED);
        return NULL;
      }

      if (pRetList == NULL) {
        pRetList = pNewNode;
      }

      ACFillNode (
        pNewNode,
        pNode->uMemoryStart,
        pNode->uSize,
        pNode->uSharedVmMask,
        pNode->uReadVmMask,
        pNode->uWriteVmMask,
        pNode->uInUse,
        pNode->eCallerVmId,
        pNode->uHandle,
        pNode->uTzPerm
        );

      if ((uAddress + uSize) <= (pNode->uMemoryStart + pNode->uSize)) {
        *pRetVal        = AC_COMPLETE;
        pNewNode->pNext = NULL;

        return pRetList;
      }

      uSize    = (uAddress + uSize) - (pNode->uMemoryStart + pNode->uSize);
      uAddress = pNode->uMemoryStart + pNode->uSize;
      pTail    = pNewNode;
    }
  }

  if (pRetList != NULL) {
    //
    // A covered part, then the end of the list.
    //
    *pRetVal = AC_PARTIAL;
    ACFreeMemoryList (pRetList);
    pRetList = NULL;
  } else {
    *pRetVal = AC_ABSENT;
  }

  return pRetList;
}

/**
  Replace pNode by what is left of it once [uStartAddr, uStartAddr + uSize)
  is cut out: a head node, a tail node, or both (head linked to tail). The
  last new node takes over pNode's link.

  Inlined into ACRemoveMemoryFromMemoryList in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) ACMemoryInfoType *
ACRemoveAndModifyPartialNode (
  ACMemoryInfoType  *pNode,
  uint64            uStartAddr,
  int64             uSize
  )
{
  ACMemoryInfoType  *pNewNode;

  //
  // As in stock, an overflowing range is only reported. SDM855 does not
  // check it.
  //
 #if !QHYP_SDM855
  if (uStartAddr > ~(uint64)uSize) {
    ACFatalError (AC_ERR_REMOVE_RANGE_OVERFLOW);
  }

 #endif

  pNewNode = (ACMemoryInfoType *)ACAllocateMemory (sizeof (ACMemoryInfoType));
  if (pNewNode == NULL) {
    return NULL;
  }

  if (uStartAddr != pNode->uMemoryStart) {
    ACFillNode (
      pNewNode,
      pNode->uMemoryStart,
      uStartAddr - pNode->uMemoryStart,
      pNode->uSharedVmMask,
      pNode->uReadVmMask,
      pNode->uWriteVmMask,
      pNode->uInUse,
      pNode->eCallerVmId,
      pNode->uHandle,
      pNode->uTzPerm
      );

    if ((uStartAddr + uSize) < (pNode->uMemoryStart + pNode->uSize)) {
      //
      // As in stock, pNewNode is leaked if the tail node cannot be allocated.
      //
      pNewNode->pNext = (ACMemoryInfoType *)ACAllocateMemory (sizeof (ACMemoryInfoType));
      if (pNewNode->pNext == NULL) {
        return NULL;
      }

      ACFillNode (
        pNewNode->pNext,
        uStartAddr + uSize,
        (pNode->uMemoryStart + pNode->uSize) - (uStartAddr + uSize),
        pNode->uSharedVmMask,
        pNode->uReadVmMask,
        pNode->uWriteVmMask,
        pNode->uInUse,
        pNode->eCallerVmId,
        pNode->uHandle,
        pNode->uTzPerm
        );
      pNewNode->pNext->pNext = pNode->pNext;
    } else {
      pNewNode->pNext = pNode->pNext;
    }
  } else {
    ACFillNode (
      pNewNode,
      uStartAddr + uSize,
      pNode->uSize - uSize,
      pNode->uSharedVmMask,
      pNode->uReadVmMask,
      pNode->uWriteVmMask,
      pNode->uInUse,
      pNode->eCallerVmId,
      pNode->uHandle,
      pNode->uTzPerm
      );
    pNewNode->pNext = pNode->pNext;
  }

  return pNewNode;
}

/**
  Cut [uStartAddr, uStartAddr + uSize) out of the list, node by node from the
  node holding uStartAddr. Returns 1 on allocation failure.

  Original: 0x85739000
**/
int
ACRemoveMemoryFromMemoryList (
  ACMemoryInfoType  **pMemoryListHead,
  uint64            uStartAddr,
  uint64            uSize
  )
{
  ACMemoryInfoType  *pNode;
  ACMemoryInfoType  *pPrev;
  ACMemoryInfoType  *pNext;
  ACMemoryInfoType  *pNewNode;
  ACMemoryInfoType  **ppLink;
  uint64            uEnd;
  uint64            uRemaining;

  pPrev = NULL;

  for (pNode = *pMemoryListHead; pNode != NULL; pNode = pNode->pNext) {
    if ((pNode->uMemoryStart <= uStartAddr) && ((pNode->uMemoryStart + pNode->uSize) > uStartAddr)) {
      break;
    }

    pPrev = pNode;
  }

  if (pNode == NULL) {
    return 0;
  }

  uRemaining = uSize;

  do {
    ppLink = (pPrev == NULL) ? pMemoryListHead : &pPrev->pNext;

    if ((uStartAddr == pNode->uMemoryStart) && (pNode->uSize <= uRemaining)) {
      //
      // The whole node goes.
      //
      *ppLink    = pNode->pNext;
      uEnd       = uStartAddr + uRemaining;
      uStartAddr = uStartAddr + pNode->uSize;
      uRemaining = uEnd - uStartAddr;

      pNext = pNode->pNext;
      ACFreeMemory (pNode, sizeof (ACMemoryInfoType));
      pNode = pNext;
    } else {
      pNewNode = ACRemoveAndModifyPartialNode (pNode, uStartAddr, uRemaining);
      if (pNewNode == NULL) {
        return 1;
      }

      *ppLink    = pNewNode;
      uEnd       = uStartAddr + uRemaining;
      uStartAddr = pNode->uMemoryStart + pNode->uSize;
      uRemaining = uEnd - uStartAddr;

      ACFreeMemory (pNode, sizeof (ACMemoryInfoType));

      pNode = pNewNode->pNext;
      pPrev = pNewNode;
    }
  } while ((uRemaining != 0) && (uRemaining <= uSize));

  return 0;
}

/**
  Allocate a node and link it in the list, sorted by start address, before
  the first node starting at or above Attr.uOutputAddr. The list must not be
  empty.

  Original: 0x85739210
**/
ACMemoryInfoType *
ACFindNodeToInsert (
  ACMemoryInfoType     **pMemoryListHead,
  const ACMapAddrType  Attr
  )
{
  ACMemoryInfoType  *pNewNode;
  ACMemoryInfoType  *pNode;

  pNewNode = (ACMemoryInfoType *)ACAllocateMemory (sizeof (ACMemoryInfoType));
  if (pNewNode == NULL) {
    return NULL;
  }

  pNode = *pMemoryListHead;

  if (pNode->uMemoryStart > Attr.uOutputAddr) {
    pNewNode->pNext  = pNode;
    *pMemoryListHead = pNewNode;
  } else {
    while ((pNode->pNext != NULL) && (pNode->pNext->uMemoryStart < Attr.uOutputAddr)) {
      pNode = pNode->pNext;
    }

    pNewNode->pNext = pNode->pNext;
    pNode->pNext    = pNewNode;
  }

  return pNewNode;
}

/**
  Add the range attr (at its output address) to the list with its VM masks.
  Returns 1 on allocation failure.

  Original: 0x85739270
**/
int
ACAddMemoryInMemoryList (
  ACMemoryInfoType     **pMemoryListHead,
  const ACMapAddrType  attr,
  uint64               uSharedVmMask,
  uint64               uReadVmMask,
  uint64               uWriteVmMask,
  ACVirtualMachineId   eCallerVmId,
  uint32               uTzPerm,
  uint64               uHandle
  )
{
  ACMemoryInfoType  *pNode;

  if (*pMemoryListHead == NULL) {
    pNode = (ACMemoryInfoType *)ACAllocateMemory (sizeof (ACMemoryInfoType));
    if (pNode == NULL) {
      return 1;
    }

    ACFillNode (pNode, attr.uOutputAddr, attr.uSize, uSharedVmMask, uReadVmMask, uWriteVmMask, FALSE, eCallerVmId, uHandle, uTzPerm);
    pNode->pNext     = NULL;
    *pMemoryListHead = pNode;
  } else {
    pNode = ACFindNodeToInsert (pMemoryListHead, attr);
    if (pNode == NULL) {
      return 1;
    }

    ACFillNode (pNode, attr.uOutputAddr, attr.uSize, uSharedVmMask, uReadVmMask, uWriteVmMask, FALSE, eCallerVmId, uHandle, uTzPerm);
  }

  return 0;
}

/**
  Look up the "di" (device info) DAL property of a device.

  Original: 0x85739380
**/
AC_ERROR_CODE
ACGetDeviceInfo (
  const char    *sDeviceName,
  ACDeviceInfo  **pDeviceInfo
  )
{
  DALSYSPropertyVar  pDALPropVar;
  DALSYSMemAddr      hDALProps[2];

  if (DALSYS_GetDALPropertyHandleStr (sDeviceName, hDALProps) != 0) {
    return AC_ERR_DEVICE_NOT_FOUND;
  }

  if (DALSYS_GetPropertyValue (hDALProps, "di", 0, &pDALPropVar) != 0) {
    return AC_ERR_DEVICE_NOT_FOUND;
  }

  *pDeviceInfo = (ACDeviceInfo *)pDALPropVar.Val.pbVal;

  return AC_SUCCESS;
}

/**
  Coverage status (AC_COMPLETE/AC_PARTIAL/AC_ABSENT) of a range in the list.

  Original: 0x85739400
**/
uint32
ACIsMemoryCompletelyPartofList (
  ACMemoryInfoType  *pMemoryListHead,
  uint64            uAddress,
  uint64            uSize
  )
{
  ACMemoryInfoType  *pNode;
  ACStatusTypeId    eRetVal;

  pNode = ACCheckMemoryInMemoryList (pMemoryListHead, uAddress, uSize, &eRetVal);
  if (pNode != NULL) {
    ACFreeMemoryList (pNode);
  }

  return eRetVal;
}

/**
  Population count.

  Original: 0x8573946c
**/
uint32
ACCalculateNumBitsSet (
  uint64  uValue
  )
{
  uValue = uValue - ((uValue >> 1) & 0x5555555555555555ULL);
  uValue = (uValue & 0x3333333333333333ULL) + ((uValue >> 2) & 0x3333333333333333ULL);
  uValue = (uValue + (uValue >> 4)) & 0x0F0F0F0F0F0F0F0FULL;

  return (uint32)((uValue * 0x0101010101010101ULL) >> 56);
}
