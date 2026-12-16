/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/ACMemProtect.c (SC8180X hyp.elf, TZ.XF.5.7).

  Locked regions: ranges whose VM permissions were pinned by ACLockRegion.
  Later permission changes are checked against them with
  ACLockedRegionsPermissionsAllowed / ACLockedRegionsModificationAllowed.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// IAccessControl_vmidPermission.perm values (stock names not in the DWARF).
//
#define AC_LOCK_PERM_READ                  1
#define AC_LOCK_PERM_READ_WRITE_DONT_CARE  2
#define AC_LOCK_PERM_READ_WRITE            3

//
// ACLockRegion validationType values (stock names not in the DWARF). The
// "_CURRENT" variants lock the intersection with the current permissions.
//
#define AC_LOCK_VALIDATE_EXACT           0
#define AC_LOCK_VALIDATE_EXACT_CURRENT   1
#define AC_LOCK_VALIDATE_SUBSET          2
#define AC_LOCK_VALIDATE_SUBSET_CURRENT  3

#define AC_LOCK_MAX_VM_INFO  15

#define AC_VM_BIT(Vm)  (1ULL << (Vm))

//
// TRUE if [Start1, Start1 + Size1) and [Start2, Start2 + Size2) overlap.
//
#define AC_REGIONS_OVERLAP(Start1, Size1, Start2, Size2)           \
  ((((Start1) < (Start2)) ? (Start2) : (Start1)) <                 \
   ((((Start2) + (Size2)) < ((Start1) + (Size1))) ?                \
    ((Start2) + (Size2)) : ((Start1) + (Size1))))

//
// qlist.h
//
#define QLIST_FOR_ALL(pList, pNode) \
  for ((pNode) = (pList)->n.pNext; (pNode) != &(pList)->n; (pNode) = (pNode)->pNext)

//
// Data
//

/* 0x85774940 HYP_RW (SM8150: 0x85775b28) */
static QList  qlLockedRegions = { .n = { .pNext = &qlLockedRegions.n, .pPrev = &qlLockedRegions.n } };

//
// Code
//

/**
  Insert pn before me.
  qlist.h; inlined into ACLockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
QNode_insPrev (
  QNode  *me,
  QNode  *pn
  )
{
  QNode  *pPrev;

  pPrev        = me->pPrev;
  pn->pNext    = me;
  pn->pPrev    = pPrev;
  pPrev->pNext = pn;
  me->pPrev    = pn;
}

/**
  Unlink me and clear its links.
  qlist.h; inlined into ACUnlockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
QNode_dequeue (
  QNode  *me
  )
{
  QNode  *pNext;
  QNode  *pPrev;

  pNext        = me->pNext;
  pPrev        = me->pPrev;
  pPrev->pNext = pNext;
  pNext->pPrev = pPrev;
  me->pNext    = me->pPrev = NULL;
}

/**
  qlist.h; inlined into ACLockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
QNode_construct (
  QNode  *me
  )
{
  me->pNext = me->pPrev = NULL;
}

/**
  qlist.h; inlined into ACUnlockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
QNode_isQueued (
  QNode  *me
  )
{
  return (me->pNext != NULL);
}

/**
  qlist.h; inlined into ACLockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
QList_appendNode (
  QList  *me,
  QNode  *pn
  )
{
  QNode_insPrev (&me->n, pn);
}

/**
  Inlined into ACLockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) AC_ERROR_CODE
ACLockedRegionsAdd (
  ACLockedRegion  *pRegion
  )
{
  QNode_construct (&pRegion->qn);
  QList_appendNode (&qlLockedRegions, &pRegion->qn);

  return AC_SUCCESS;
}

/**
  Unlink and free a locked region.
  Inlined into ACUnlockRegion in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) AC_ERROR_CODE
ACLockedRegionsRemove (
  ACLockedRegion  *pRegion
  )
{
  AC_ERROR_CODE  eRetVal;

  eRetVal = AC_FAILURE;

  if (QNode_isQueued (&pRegion->qn)) {
    QNode_dequeue (&pRegion->qn);
    ACFreeMemory (pRegion, sizeof (ACLockedRegion));
    eRetVal = AC_SUCCESS;
  }

  return eRetVal;
}

/**
  AC_SUCCESS if the permissions in srcVMInfo satisfy lockedRegion under
  its validation type. TZ is ignored when the SHM bridge is enabled (the
  SDM855 build only drops it from the source masks).

  Original: 0x85738a64 (SM8150: 0x8573b3b4)
**/
static AC_ERROR_CODE
ACMatchWithLockedRegion (
  const ACMemoryVmInfo  *srcVMInfo,
  const ACLockedRegion  *lockedRegion
  )
{
  AC_ERROR_CODE  eRetVal;
  uint64_t       uSrcReadVmMask;
  uint64_t       uSrcWriteVmMask;
  uint64_t       uWriteVmMask;
  uint64_t       uReadVmMask;

  eRetVal         = AC_FAILURE;
  uSrcReadVmMask  = srcVMInfo->uReadVmMask;
  uSrcWriteVmMask = srcVMInfo->uWriteVmMask;
  uWriteVmMask    = lockedRegion->uWriteVmMask;
  uReadVmMask     = lockedRegion->uReadVmMask;

  if (ACIsSHMBridgeEnabled ()) {
    uSrcReadVmMask  &= ~AC_VM_BIT (AC_VM_TZ);
    uSrcWriteVmMask &= ~AC_VM_BIT (AC_VM_TZ);
 #if !QHYP_SDM855
    uReadVmMask  &= ~AC_VM_BIT (AC_VM_TZ);
    uWriteVmMask &= ~AC_VM_BIT (AC_VM_TZ);
 #endif
  }

  uSrcWriteVmMask &= lockedRegion->uWriteDCVmMask;

  switch (lockedRegion->uValidationType) {
    case AC_LOCK_VALIDATE_EXACT:
      if ((uSrcReadVmMask == uReadVmMask) && (uSrcWriteVmMask == uWriteVmMask)) {
        eRetVal = AC_SUCCESS;
      }

      break;

    case AC_LOCK_VALIDATE_EXACT_CURRENT:
      if (((uReadVmMask & uSrcReadVmMask) == uReadVmMask) &&
          ((uSrcWriteVmMask & uWriteVmMask) == uWriteVmMask) &&
          ((uSrcReadVmMask & ~uReadVmMask) == 0) &&
          ((uSrcWriteVmMask & ~uWriteVmMask) == 0))
      {
        eRetVal = AC_SUCCESS;
      }

      break;

    case AC_LOCK_VALIDATE_SUBSET:
    case AC_LOCK_VALIDATE_SUBSET_CURRENT:
      if (((uReadVmMask & uSrcReadVmMask) == uReadVmMask) &&
          ((uSrcWriteVmMask & uWriteVmMask) == uWriteVmMask))
      {
        eRetVal = AC_SUCCESS;
      }

      break;

    default:
      break;
  }

  return eRetVal;
}

/**
  Lock the VM permissions of [uStart, uStart + uSize): later changes that
  do not match them under validationType are refused. *pLockedRegionRef
  receives the handle for ACUnlockRegion.

  The SDM855 build refuses TZ outright and reads the permissions without
  the TZ memory list.

  Original: 0x857387a4 (SM8150: 0x8573b12c)
**/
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
  ACMemoryVmInfo  VMInfo[AC_LOCK_MAX_VM_INFO];
  uint64_t        uWriteDCVmMask;
  uint64_t        uWriteVmMask;
  uint64_t        uReadVmMask;
  AC_ERROR_CODE   eRetVal;

 #if !QHYP_SDM855
  uint32  checkTzMemoryList;
 #endif
  uint32_t        i;
  uint32_t        uVmId;
  ACLockedRegion  lockedRegion;

  memset (VMInfo, 0, sizeof (VMInfo));
  memset (&lockedRegion, 0, sizeof (lockedRegion));

  if (pLockedRegionRef == NULL) {
    return AC_ERR_NULL_POINTER;
  }

  if (vmidPermissions_ptr == NULL) {
    return AC_ERR_SRC_LIST_NULL;
  }

  if ((vmidPermissions_len == 0) || (vmidPermissions_len > AC_VM_LAST)) {
    return AC_ERR_SRC_NUM_INVALID;
  }

  *pLockedRegionRef = 0;

  eRetVal = ACValidateParams (uStart, uSize, 0);
  if (eRetVal != AC_SUCCESS) {
    return eRetVal;
  }

  uWriteDCVmMask = 0;
  uWriteVmMask   = 0;
  uReadVmMask    = 0;
 #if !QHYP_SDM855
  checkTzMemoryList = FALSE;
 #endif

  for (i = 0; i < vmidPermissions_len; i++) {
    uVmId = vmidPermissions_ptr[i].vmid;
    if ((uVmId < AC_VM_TZ) || (uVmId >= AC_VM_LAST)) {
      return AC_ERR_INCORRECT_VM;
    }

    //
    // TZ memory can only be locked alone, with exact validation. SDM855 does
    // not lock TZ memory at all.
    //
 #if QHYP_SDM855
    if (uVmId == AC_VM_TZ) {
      return AC_ERR_USECASE_NOT_SUPPORTED;
    }

 #else
    if (uVmId == AC_VM_TZ) {
      checkTzMemoryList = TRUE;

      if ((vmidPermissions_len != 1) || (validationType != AC_LOCK_VALIDATE_EXACT)) {
        return AC_ERR_USECASE_NOT_SUPPORTED;
      }
    }

 #endif
    switch (vmidPermissions_ptr[i].perm) {
      case AC_LOCK_PERM_READ:
        uReadVmMask |= AC_VM_BIT (uVmId);
        break;

      case AC_LOCK_PERM_READ_WRITE_DONT_CARE:
        uReadVmMask    |= AC_VM_BIT (uVmId);
        uWriteDCVmMask |= AC_VM_BIT (uVmId);
        break;

      case AC_LOCK_PERM_READ_WRITE:
        uWriteVmMask |= AC_VM_BIT (uVmId);
        break;

      default:
        return AC_ERR_INVALID_PERM_TYPE;
    }
  }

  if (ACRWMutexLockCommon () != 0) {
    return AC_ERR_MUTEX_ACQUIRE_FAIL;
  }

 #if QHYP_SDM855
  eRetVal = ACGetMemoryPermCommon (uStart, uSize, VMInfo, AC_LOCK_MAX_VM_INFO);
 #else
  eRetVal = ACGetMemoryPermCommon (uStart, uSize, VMInfo, AC_LOCK_MAX_VM_INFO, checkTzMemoryList);
 #endif
  if (eRetVal != AC_SUCCESS) {
    goto exit;
  }

  if (VMInfo[0].uSize == 0) {
    eRetVal = AC_FAILURE;
    goto exit;
  }

  if ((validationType == AC_LOCK_VALIDATE_EXACT_CURRENT) ||
      (validationType == AC_LOCK_VALIDATE_SUBSET_CURRENT))
  {
    //
    // Lock only what the VMs have now. Write implies read.
    //
    uWriteVmMask &= VMInfo[0].uWriteVmMask;
    uReadVmMask   = (uReadVmMask & VMInfo[0].uReadVmMask) | uWriteVmMask;

    if (uReadVmMask == 0) {
      eRetVal = AC_FAILURE;
      goto exit;
    }
  } else {
    uReadVmMask |= uWriteVmMask;
  }

  lockedRegion.pAddr           = uStart;
  lockedRegion.uSize           = uSize;
  lockedRegion.uValidationType = validationType;
  lockedRegion.uReadVmMask     = uReadVmMask;
  lockedRegion.uWriteVmMask    = uWriteVmMask;
  lockedRegion.uWriteDCVmMask  = ~uWriteDCVmMask;

  //
  // The current permissions of the range must already match the lock.
  //
  for (i = 0; i < AC_LOCK_MAX_VM_INFO; i++) {
    if (VMInfo[i].uSize != 0) {
      eRetVal = ACMatchWithLockedRegion (&VMInfo[i], &lockedRegion);
      if (eRetVal != AC_SUCCESS) {
        goto exit;
      }
    }
  }

  {
    ACLockedRegion  *newLockedRegion;

    newLockedRegion = (ACLockedRegion *)ACAllocateMemory (sizeof (ACLockedRegion));
    if (newLockedRegion == NULL) {
      eRetVal = AC_ERR_MALLOC_FAILED;
      goto exit;
    }

    memcpy (newLockedRegion, &lockedRegion, sizeof (ACLockedRegion));
    eRetVal           = ACLockedRegionsAdd (newLockedRegion);
    *pLockedRegionRef = (uintptr_t)newLockedRegion;
  }

exit:
  if (ACRWMutexUnlockCommon () != 0) {
    return AC_ERR_MUTEX_RELEASE_FAIL;
  }

  return eRetVal;
}

/**
  Remove a lock made by ACLockRegion.

  Original: 0x85738b2c
**/
AC_ERROR_CODE
ACUnlockRegion (
  uintptr_t  pLockedRegionRef
  )
{
  AC_ERROR_CODE  eRetVal;

  if (pLockedRegionRef == 0) {
    return AC_ERR_NULL_POINTER;
  }

  if (ACRWMutexLockCommon () != 0) {
    return AC_ERR_MUTEX_ACQUIRE_FAIL;
  }

  eRetVal = ACLockedRegionsRemove ((ACLockedRegion *)pLockedRegionRef);

  if (ACRWMutexUnlockCommon () != 0) {
    return AC_ERR_MUTEX_RELEASE_FAIL;
  }

  return eRetVal;
}

/**
  AC_SUCCESS unless giving [uStart, uStart + uSize) these read/write VM
  masks would break a locked region it overlaps.

  Original: 0x85738ba4
**/
AC_ERROR_CODE
ACLockedRegionsPermissionsAllowed (
  uint64_t  uStart,
  uint64_t  uSize,
  uint64_t  uReadVMPerm,
  uint64_t  uWriteVMPerm
  )
{
  AC_ERROR_CODE   eRetVal;
  QNode           *pqn;
  ACMemoryVmInfo  VMInfo;

  eRetVal = AC_SUCCESS;

  //
  // As in stock, uSize is truncated to 32 bits in VMInfo but not in the
  // overlap check.
  //
  VMInfo.uStart       = uStart;
  VMInfo.uSize        = uSize;
  VMInfo.uReadVmMask  = uReadVMPerm;
  VMInfo.uWriteVmMask = uWriteVMPerm;
  VMInfo.uTzPerm      = 0;

  QLIST_FOR_ALL (&qlLockedRegions, pqn) {
    ACLockedRegion  *pRegion;

    pRegion = (ACLockedRegion *)pqn;
    if (AC_REGIONS_OVERLAP (pRegion->pAddr, pRegion->uSize, uStart, uSize)) {
      eRetVal = ACMatchWithLockedRegion (&VMInfo, pRegion);
      if (eRetVal != AC_SUCCESS) {
        eRetVal = AC_ERR_MEMORY_IS_LOCKED;
        break;
      }
    }
  }

  return eRetVal;
}

/* Not in the SDM855 build. */
#if !QHYP_SDM855

/**
  AC_SUCCESS unless [uStart, uStart + uSize) overlaps a locked region.

  Original: 0x85738c6c
**/
AC_ERROR_CODE
ACLockedRegionsModificationAllowed (
  uint64_t  uStart,
  uint64_t  uSize
  )
{
  AC_ERROR_CODE  eRetVal;
  QNode          *pqn;

  eRetVal = AC_SUCCESS;

  QLIST_FOR_ALL (&qlLockedRegions, pqn) {
    ACLockedRegion  *pRegion;

    pRegion = (ACLockedRegion *)pqn;
    if (AC_REGIONS_OVERLAP (pRegion->pAddr, pRegion->uSize, uStart, uSize)) {
      eRetVal = AC_ERR_MEMORY_IS_LOCKED;
      break;
    }
  }

  return eRetVal;
}

#endif
