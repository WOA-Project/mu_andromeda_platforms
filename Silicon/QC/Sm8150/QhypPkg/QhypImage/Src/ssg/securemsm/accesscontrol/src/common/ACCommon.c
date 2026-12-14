/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/ACCommon.c (SC8180X hyp.elf, TZ.XF.5.7).

  Access-control helpers: VM list lookups and address range checks.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

/* Range check results (*pRetVal) */
#define AC_RANGE_INSIDE   0u /* fully inside the range */
#define AC_RANGE_OUTSIDE  1u /* no overlap */
#define AC_RANGE_PARTIAL  2u /* overlaps but not inside */

#define AC_MAX(a, b)  (((a) > (b)) ? (a) : (b))
#define AC_MIN(a, b)  (((a) < (b)) ? (a) : (b))

//
// Code
//

/**
  Returns TRUE when eVM appears in VMList.

  Original: 0x85738574. Also inlined into ACIsAnyTZVminVmList in stock.
**/
__attribute__ ((always_inline))
uint32
ACIsVminVmList (
  ACVirtualMachineId  eVM,
  ACVirtualMachineId  *VMList,
  uint32              VMlistcnt
  )
{
  uint32  bResult = FALSE;
  uint32  i;

  //
  // As in stock, the whole list is scanned.
  //
  for (i = 0; i < VMlistcnt; i++) {
    if (VMList[i] == eVM) {
      bResult = TRUE;
    }
  }

  return bResult;
}

/**
  Returns TRUE when VMList contains any TZ VM.

  Original: 0x857385ac
**/
uint32
ACIsAnyTZVminVmList (
  ACVirtualMachineId  *VMList,
  uint32              VMlistcnt
  )
{
  return ACIsVminVmList (AC_VM_TZ, VMList, VMlistcnt) || ACIsVminVmList (AC_VM_TZ_UNMAPPED, VMList, VMlistcnt) ||
         ACIsVminVmList (AC_VM_TZ_STATIC, VMList, VMlistcnt);
}

/**
  Classifies [uAddress, uAddress + uSize) against the device memory map:
  AC_RANGE_OUTSIDE, or INSIDE/PARTIAL for the first overlapping entry.

  Original: 0x85738638
**/
AC_ERROR_CODE
ACIsDeviceMemoryRange (
  uint64  uAddress,
  uint64  uSize,
  uint32  *pRetVal
  )
{
  int  i;

  if (pRetVal == NULL) {
    return AC_ERR_NULL_POINTER;
  }

  if (uAddress + uSize < uAddress) {
    return AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW;
  }

  *pRetVal = AC_RANGE_OUTSIDE;

  for (i = 0; i < ACDeviceMemoryMapSize; i++) {
    if (ACDeviceMemoryMap[i].valid == TRUE) {
      if (  AC_MAX (ACDeviceMemoryMap[i].start, uAddress)
            < AC_MIN (ACDeviceMemoryMap[i].start + ACDeviceMemoryMap[i].size, uAddress + uSize))
      {
        if (  (ACDeviceMemoryMap[i].start <= uAddress)
           && (ACDeviceMemoryMap[i].start + ACDeviceMemoryMap[i].size >= uAddress + uSize))
        {
          *pRetVal = AC_RANGE_INSIDE;
        } else {
          *pRetVal = AC_RANGE_PARTIAL;
        }

        break;
      }
    }
  }

  return AC_SUCCESS;
}

/**
  Classifies [uAddress, uAddress + uSize) against
  [uRangeStart, uRangeStart + uRangeSize).

  Original: 0x857386e8
**/
AC_ERROR_CODE
ACIsWithinRange (
  uint64  uAddress,
  uint64  uSize,
  uint64  uRangeStart,
  uint64  uRangeSize,
  uint32  *pRetVal
  )
{
  if (pRetVal == NULL) {
    return AC_ERR_NULL_POINTER;
  }

  if (uAddress + uSize < uAddress) {
    return AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW;
  }

  if (AC_MAX (uRangeStart, uAddress) < AC_MIN (uRangeStart + uRangeSize, uAddress + uSize)) {
    if ((uRangeStart <= uAddress) && (uRangeStart + uRangeSize >= uAddress + uSize)) {
      *pRetVal = AC_RANGE_INSIDE;
    } else {
      *pRetVal = AC_RANGE_PARTIAL;
    }
  } else {
    *pRetVal = AC_RANGE_OUTSIDE;
  }

  return AC_SUCCESS;
}

/**
  Fills len bytes at ptr with the 16-bit value, using 64-bit stores where the
  destination is aligned. As in stock, len is consumed two bytes at a time.

  Original: 0x85738754
**/
void *
secure_memset_hword (
  void    *ptr,
  int     value,
  size_t  len
  )
{
  uint64_t  ivalue_dword;
  uint16_t  *iptr = (uint16_t *)ptr;
  uint16_t  ivalue_hword;

  ivalue_hword  = (uint16_t)value;
  ivalue_dword  = ivalue_hword | ((uint64_t)ivalue_hword << 16);
  ivalue_dword |= ivalue_dword << 32;

  while (len) {
    if ((len >= sizeof (uint64_t)) && (((uintptr_t)iptr & (sizeof (uint64_t) - 1)) == 0)) {
      *(uint64_t *)iptr = ivalue_dword;
      iptr             += sizeof (uint64_t) / sizeof (uint16_t);
      len              -= sizeof (uint64_t);
    } else {
      *iptr = ivalue_hword;
      iptr++;
      len -= sizeof (uint16_t);
    }
  }

  return ptr;
}
