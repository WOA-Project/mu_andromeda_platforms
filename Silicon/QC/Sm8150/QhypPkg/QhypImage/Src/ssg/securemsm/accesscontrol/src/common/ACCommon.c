/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/common/ACCommon.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85738574
uint32
ACIsVminVmList (
  ACVirtualMachineId  eVM,
  ACVirtualMachineId  *VMList,
  uint32              VMlistcnt
  )
{
  int64   value;
  uint32  result;
  int     bResult;

  if (!VMlistcnt) {
    return 0;
  }

  value  = 0;
  result = 0;
  do {
    bResult = *VMList++;
    if (bResult == eVM) {
      result = 1;
    }

    ++value;
  } while (value != VMlistcnt);

  return result;
}

// Original: 0x857385ac
uint32
ACIsAnyTZVminVmList (
  ACVirtualMachineId  *VMList,
  uint32              VMlistcnt
  )
{
  int64               value;
  int                 value2;
  ACVirtualMachineId  *acVirtualMachineId;
  int                 value3;
  int64               value4;
  ACVirtualMachineId  *acVirtualMachineId2;
  int                 value5;
  int64               i;
  int                 value6;

  if (!VMlistcnt) {
    return 0;
  }

  value              = 0;
  value2             = 0;
  acVirtualMachineId = VMList;
  do {
    value3 = *acVirtualMachineId++;
    if (value3 == 1) {
      value2 = 1;
    }

    ++value;
  } while (value != VMlistcnt);

  if (value2) {
    return 1;
  }

  value4              = 0;
  acVirtualMachineId2 = VMList;
  do {
    value5 = *acVirtualMachineId2++;
    if (value5 == 20) {
      value2 = 1;
    }

    ++value4;
  } while (value4 != VMlistcnt);

  if (value2) {
    return 1;
  }

  for (i = 0; i != VMlistcnt; ++i) {
    value6 = *VMList++;
    if (value6 == 21) {
      value2 = 1;
    }
  }

  return value2 != 0;
}

// Original: 0x85738638
AC_ERROR_CODE
ACIsDeviceMemoryRange (
  uint64  uAddress,
  uint64  uSize,
  uint32  *pRetVal
  )
{
  uint64   value;
  int64    value2;
  boolean  *i;
  uint64   value3;
  uint64   value4;
  uint64   value5;
  uint64   value6;

  if (!pRetVal) {
    return AC_ERR_NULL_POINTER;
  }

  value = uSize + uAddress;
  if (__CFADD__ (uSize, uAddress)) {
    return AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW;
  }

  *pRetVal = 1;
  if (!ACDeviceMemoryMapSize) {
    return AC_SUCCESS;
  }

  value2 = 0;
  for (i = &ACDeviceMemoryMap[0].valid; ; i += 24) {
    if (*i == 1) {
      value3 = *((_QWORD *)i - 2);
      value4 = *((_QWORD *)i - 1) + value3;
      value5 = value3 <= uAddress ? uAddress : *((_QWORD *)i - 2);
      value6 = value4 >= value ? uSize + uAddress : *((_QWORD *)i - 1) + value3;
      if (value5 < value6) {
        break;
      }
    }

    if (++value2 >= ACDeviceMemoryMapSize) {
      return AC_SUCCESS;
    }
  }

  if ((value3 > uAddress) || (value4 < value)) {
    *pRetVal = 2;
    return AC_SUCCESS;
  } else {
    *pRetVal = 0;
    return AC_SUCCESS;
  }
}

// Original: 0x857386e8
AC_ERROR_CODE
ACIsWithinRange (
  uint64  uAddress,
  uint64  uSize,
  uint64  uRangeStart,
  uint64  uRangeSize,
  uint32  *pRetVal
  )
{
  uint64  value;
  uint64  value2;
  uint64  value3;
  uint64  value4;
  uint32  value5;

  if (!pRetVal) {
    return AC_ERR_NULL_POINTER;
  }

  value = uSize + uAddress;
  if (__CFADD__ (uSize, uAddress)) {
    return AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW;
  }

  value2 = uRangeSize + uRangeStart;
  if (uRangeStart <= uAddress) {
    value3 = uAddress;
  } else {
    value3 = uRangeStart;
  }

  if (value2 >= value) {
    value4 = uSize + uAddress;
  } else {
    value4 = uRangeSize + uRangeStart;
  }

  if (value3 >= value4) {
    value5 = 1;
  } else {
    if ((uRangeStart <= uAddress) && (value2 >= value)) {
      *pRetVal = 0;
      return AC_SUCCESS;
    }

    value5 = 2;
  }

  *pRetVal = value5;
  return AC_SUCCESS;
}

// Original: 0x85738754
void *
secure_memset_hword (
  void    *ptr,
  int     value,
  size_t  len
  )
{
  _WORD  *iptr;
  int64  value2;
  int64  value3;

  if (len) {
    iptr = ptr;
    do {
      if ((len < 8) || (((uint8)iptr & 7) != 0)) {
        value2 = -2;
        *iptr  = value;
        value3 = 1;
      } else {
        value2          = -8;
        *(_QWORD *)iptr = (uint16)value
                          | ((uint16)value << 16)
                          | ((uint64)((uint16)value | ((uint16)value << 16)) << 32);
        value3 = 4;
      }

      len  += value2;
      iptr += value3;
    } while (len);
  }

  return ptr;
}
