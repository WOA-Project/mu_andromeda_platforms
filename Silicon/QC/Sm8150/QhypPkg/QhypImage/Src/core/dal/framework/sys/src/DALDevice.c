/** @file
  QHYP port of core/dal/framework/sys/src/DALDevice.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static DALResult
_DALSYSCMN_GetDeviceObject (
  DALDEVICEID      DevId,
  const char       *pszArg,
  DalDeviceHandle  **phDevice
  );

//
// Data
//
static DALDEVICEID  DalSystem_DeviceId[1];

/* 0x85745a50 HYP_CODE1 */
const DALREG_DriverInfo  DALSystem_DriverInfo = { .pfnDALNewFunc = System_DalSystem_Attach, .pDeviceId = &DalSystem_DeviceId };

/* 0x8575f0b8 HYP_RW */
static DALDEVICEID  DalSystem_DeviceId[1] = { 0x2000003 };

/* 0x85776f80 HYP_RW */
DALREG_DriverInfoList  *gDALProcessDriverModList[1];

//
// Code
//

// Original: 0x85725f54
DALResult
System_DalSystem_Attach (
  const char       *pszArg,
  DALDEVICEID      DeviceId,
  DalDeviceHandle  **phDalDevice
  )
{
  *phDalDevice = 0;
  return -1;
}

// Original: 0x85725f60
DALResult
DAL_DeviceAttachEx (
  const char           *pszArg,
  DALDEVICEID          DevId,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDALDevice
  )
{
  DALResult        result;
  DalDeviceHandle  *h;
  DalDeviceInfo    info;

  result = DAL_DeviceAttachLocal (pszArg, DevId, phDALDevice);
  if (result) {
    *phDALDevice = 0;
    return result;
  }

  h = (DalDeviceHandle *)((uintptr_t)*phDALDevice & ~(uintptr_t)1);
  if (h->pVtbl->DalDevice.Info (h, &info, sizeof (info))) {
    return -1;
  }

  if ((info.Version ^ ClientVersion) >= 0x10000) {
    DAL_DeviceDetach (*phDALDevice);
    *phDALDevice = 0;
    return -1;
  }

  return 0;
}

// DAL interface helpers, inlined in stock (no symbols). Bit 0 of a handle marks
// a remote handle; it is masked off before the call, as in stock.
static DALResult
DalDevice_Init (
  DalDeviceHandle  *_h
  )
{
  _h = (DalDeviceHandle *)((uintptr_t)_h & ~(uintptr_t)1);
  return _h->pVtbl->DalDevice.Init (_h);
}

static DALResult
DalDevice_DeInit (
  DalDeviceHandle  *_h
  )
{
  _h = (DalDeviceHandle *)((uintptr_t)_h & ~(uintptr_t)1);
  return _h->pVtbl->DalDevice.DeInit (_h);
}

static uint32
DalDevice_Detach (
  DalDeviceHandle  *_h
  )
{
  _h = (DalDeviceHandle *)((uintptr_t)_h & ~(uintptr_t)1);
  return _h->pVtbl->DalDevice.Detach (_h);
}

// Original: 0x8572600c
DALResult
DAL_DeviceAttachLocal (
  const char       *pszArg,
  DALDEVICEID      DevId,
  DalDeviceHandle  **phDalDevice
  )
{
  DALResult        ret;
  DalDeviceHandle  *_h;

  *phDalDevice = 0;
  if (_DALSYSCMN_GetDeviceObject (DevId, pszArg, phDalDevice)) {
    return -82;
  }

  _h = *phDalDevice;
  if ((((uint32)*phDalDevice & 1) != 0) || (**((_DWORD **)_h->pClientCtxt + 2) != 1)) {
    return 0;
  }

  ret = DalDevice_Init (_h);
  if (ret) {
    DAL_DeviceDetach (*phDalDevice);
    *phDalDevice = 0;
  }

  return ret;
}

// Original: 0x85726094
DALResult
DAL_DeviceDetach (
  DalDeviceHandle  *hDalDevice
  )
{
  if ((((uint8)hDalDevice & 1) == 0) && (**((_DWORD **)hDalDevice->pClientCtxt + 2) == 1)) {
    DalDevice_DeInit (hDalDevice);
  }

  return DalDevice_Detach (hDalDevice);
}

// Original: 0x857260e4
DALResult
DAL_DeviceAttach (
  DALDEVICEID      DevId,
  DalDeviceHandle  **phDalDevice
  )
{
  DALResult        DeviceObject;
  DalDeviceHandle  *_h;

  DeviceObject = _DALSYSCMN_GetDeviceObject (DevId, 0, phDalDevice);
  if (!DeviceObject) {
    _h = *phDalDevice;
    if ((((uint32)*phDalDevice & 1) != 0) || (**((_DWORD **)_h->pClientCtxt + 2) != 1)) {
      return 0;
    } else {
      DeviceObject = DalDevice_Init (_h);
      if (DeviceObject) {
        DAL_DeviceDetach (*phDalDevice);
        *phDalDevice = 0;
      }
    }
  }

  return DeviceObject;
}

// Original: 0x85726160
DALResult
_DALSYSCMN_GetDeviceObject (
  DALDEVICEID      DevId,
  const char       *pszArg,
  DalDeviceHandle  **phDevice
  )
{
  DALREG_DriverInfoList  *pModDriverInfoList;
  uint32                 dwLen;
  DALREG_DriverInfo      **pDriverInfo;
  uint32                 value;
  DALREG_DriverInfo      *dalregDriverInfo;
  uint32                 dwNumDevices;
  DALDEVICEID            *pDeviceId;
  uint32                 value2;

  pModDriverInfoList = gDALProcessDriverModList[0];
  dwLen              = gDALProcessDriverModList[0]->dwLen;
  *phDevice          = 0;
  if (!dwLen) {
    return -1;
  }

  pDriverInfo = pModDriverInfoList->pDriverInfo;
  value       = 0;
  while (1) {
    dalregDriverInfo = *pDriverInfo;
    dwNumDevices     = (*pDriverInfo)->dwNumDevices;
    if (dwNumDevices) {
      break;
    }

LABEL_7:
    ++value;
    ++pDriverInfo;
    if (value >= dwLen) {
      return -1;
    }
  }

  pDeviceId = dalregDriverInfo->pDeviceId;
  value2    = 0;
  while (*pDeviceId != DevId) {
    ++value2;
    ++pDeviceId;
    if (value2 >= dwNumDevices) {
      goto LABEL_7;
    }
  }

  return dalregDriverInfo->pfnDALNewFunc (pszArg, DevId, phDevice);
}

// Original: 0x857261d8
DALResult
DAL_DeviceAttachRemote (
  const char           *pszArg,
  DALDEVICEID          DevId,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDALDevice
  )
{
  return -1;
}

// Original: 0x857261e0
DALResult
DAL_StringDeviceAttach (
  const char       *pszDevName,
  DalDeviceHandle  **phDalDevice
  )
{
  return DAL_StringDeviceAttachLocal (pszDevName, pszDevName, phDalDevice);
}

// Original: 0x857261f0
DALResult
DAL_StringDeviceAttachLocal (
  const char       *pszArg,
  const char       *pszDevName,
  DalDeviceHandle  **phDalDevice
  )
{
  DALResult           ret;
  DalDeviceHandle     *_h;
  const StringDevice  *pStringDeviceObj;

  *phDalDevice     = 0;
  pStringDeviceObj = 0;
  if (  DAL_StringDeviceObjectLookup (pszDevName, &pStringDeviceObj, (DALProps *)&DAL_Mod_Info)
     || pStringDeviceObj->pFunctionName->pfnDALNewFunc (pszDevName, 0, phDalDevice))
  {
    return -82;
  }

  _h = *phDalDevice;
  if ((((uint32)*phDalDevice & 1) != 0) || (**((_DWORD **)_h->pClientCtxt + 2) != 1)) {
    return 0;
  }

  ret = DalDevice_Init (_h);
  if (ret) {
    DAL_DeviceDetach (*phDalDevice);
    *phDalDevice = 0;
  }

  return ret;
}

// Original: 0x857262d0
DALResult
DAL_StringDeviceAttachEx (
  const char           *pszArg,
  const char           *pszDevName,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDalDevice
  )
{
  DALResult        result;
  DalDeviceHandle  *h;
  DalDeviceInfo    info;

  result = DAL_StringDeviceAttachLocal (pszArg, pszDevName, phDalDevice);
  if (result) {
    *phDalDevice = 0;
    return result;
  }

  h = (DalDeviceHandle *)((uintptr_t)*phDalDevice & ~(uintptr_t)1);
  if (h->pVtbl->DalDevice.Info (h, &info, sizeof (info))) {
    return -1;
  }

  if ((info.Version ^ ClientVersion) >= 0x10000) {
    DAL_DeviceDetach (*phDalDevice);
    *phDalDevice = 0;
    return -1;
  }

  return 0;
}

// Original: 0x8572637c
void
DALDeviceFwk_Init (
  void
  )
{
  gDALProcessDriverModList[0] = &gDALModDriverInfoList;
}

// Original: 0x85726390
void
DALDeviceFwk_DeInit (
  void
  )
{
  gDALProcessDriverModList[0] = 0;
}
