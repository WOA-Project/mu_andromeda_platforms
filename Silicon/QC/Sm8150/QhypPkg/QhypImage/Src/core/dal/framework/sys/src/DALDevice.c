/** @file
  QHYP port of core/dal/framework/sys/src/DALDevice.c (SC8180X hyp.elf, TZ.XF.5.7).

  DAL device framework: attach and detach of DAL devices by numeric or string
  ID, plus the DAL system driver's own device interface.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Bit 0 of a DAL handle marks a remote handle; it is masked off before the
// handle is dereferenced.
//
#define DALISREMOTEHANDLE(h)  ((uintptr_t)(h) & 1)
#define DALLOCALHANDLE(h)     ((DalDeviceHandle *)((uintptr_t)(h) & ~(uintptr_t)1))

//
// Status codes used here (stock values).
//
#define DAL_SUCCESS                 0
#define DAL_ERROR                   (-1)
#define DAL_ERROR_DEVICE_NOT_FOUND  (-82)

//
// Interface versions differing in the major (upper 16 bit) part are
// incompatible.
//
#define DALINTERFACE_COMPATIBLE(a, b)  (((a) ^ (b)) < 0x10000)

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

/**
  The DAL system driver has no device object in the hypervisor.

  Original: 0x85725f54
**/
DALResult
System_DalSystem_Attach (
  const char       *pszArg,
  DALDEVICEID      DeviceId,
  DalDeviceHandle  **phDalDevice
  )
{
  *phDalDevice = NULL;
  return DAL_ERROR;
}

/**
  DalDevice interface wrappers. Inlined in stock (no out-of-line copies).
**/
static inline __attribute__ ((always_inline)) uint32
DalDevice_Detach (
  DalDeviceHandle  *_h
  )
{
  _h = DALLOCALHANDLE (_h);
  return _h->pVtbl->DalDevice.Detach (_h);
}

static inline __attribute__ ((always_inline)) DALResult
DalDevice_Init (
  DalDeviceHandle  *_h
  )
{
  _h = DALLOCALHANDLE (_h);
  return _h->pVtbl->DalDevice.Init (_h);
}

static inline __attribute__ ((always_inline)) DALResult
DalDevice_DeInit (
  DalDeviceHandle  *_h
  )
{
  _h = DALLOCALHANDLE (_h);
  return _h->pVtbl->DalDevice.DeInit (_h);
}

static inline __attribute__ ((always_inline)) DALResult
DalDevice_Info (
  DalDeviceHandle  *_h,
  DalDeviceInfo    *info,
  uint32           infoSize
  )
{
  _h = DALLOCALHANDLE (_h);
  return _h->pVtbl->DalDevice.Info (_h, info, infoSize);
}

/**
  Reference count of the device context behind a local handle.
**/
#define DALDEVICE_REFS(h)  (((DALClientCtxt *)(h)->pClientCtxt)->pDALDevCtxt->dwRefs)

/**
  Attach to the device DevId and check that its interface version is
  compatible with ClientVersion.

  Original: 0x85725f60
**/
DALResult
DAL_DeviceAttachEx (
  const char           *pszArg,
  DALDEVICEID          DevId,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDALDevice
  )
{
  DALResult      ret;
  DalDeviceInfo  DeviceInfo;

  ret = DAL_DeviceAttachLocal (pszArg, DevId, phDALDevice);
  if (ret == DAL_SUCCESS) {
    if (DalDevice_Info (*phDALDevice, &DeviceInfo, sizeof (DeviceInfo)) != DAL_SUCCESS) {
      return DAL_ERROR;
    }

    if (DALINTERFACE_COMPATIBLE (DeviceInfo.Version, ClientVersion)) {
      return DAL_SUCCESS;
    }

    DAL_DeviceDetach (*phDALDevice);
    ret = DAL_ERROR;
  }

  *phDALDevice = NULL;
  return ret;
}

/**
  Attach to the local device DevId; the first client initialises it.

  Original: 0x8572600c
**/
DALResult
DAL_DeviceAttachLocal (
  const char       *pszArg,
  DALDEVICEID      DevId,
  DalDeviceHandle  **phDalDevice
  )
{
  *phDalDevice = NULL;
  if (_DALSYSCMN_GetDeviceObject (DevId, pszArg, phDalDevice) != DAL_SUCCESS) {
    return DAL_ERROR_DEVICE_NOT_FOUND;
  }

  if (!DALISREMOTEHANDLE (*phDalDevice) && (DALDEVICE_REFS (*phDalDevice) == 1)) {
    DALResult  ret;

    ret = DalDevice_Init (*phDalDevice);
    if (ret != DAL_SUCCESS) {
      DAL_DeviceDetach (*phDalDevice);
      *phDalDevice = NULL;
    }

    return ret;
  }

  return DAL_SUCCESS;
}

/**
  Detach from a device; the last local client de-initialises it.

  Original: 0x85726094
**/
DALResult
DAL_DeviceDetach (
  DalDeviceHandle  *hDalDevice
  )
{
  if (!DALISREMOTEHANDLE (hDalDevice) && (DALDEVICE_REFS (hDalDevice) == 1)) {
    DalDevice_DeInit (hDalDevice);
  }

  return DalDevice_Detach (hDalDevice);
}

/**
  Attach to the local device DevId without an argument string; the first
  client initialises it.

  Original: 0x857260e4
**/
DALResult
DAL_DeviceAttach (
  DALDEVICEID      DevId,
  DalDeviceHandle  **phDalDevice
  )
{
  DALResult  ret;

  ret = _DALSYSCMN_GetDeviceObject (DevId, NULL, phDalDevice);
  if ((ret == DAL_SUCCESS) && !DALISREMOTEHANDLE (*phDalDevice) && (DALDEVICE_REFS (*phDalDevice) == 1)) {
    ret = DalDevice_Init (*phDalDevice);
    if (ret != DAL_SUCCESS) {
      DAL_DeviceDetach (*phDalDevice);
      *phDalDevice = NULL;
    }
  }

  return ret;
}

/**
  Look DevId up in the registered driver lists and create its device object.

  Original: 0x85726160
**/
DALResult
_DALSYSCMN_GetDeviceObject (
  DALDEVICEID      DevId,
  const char       *pszArg,
  DalDeviceHandle  **phDevice
  )
{
  uint32                 dwDriverIdx;
  DALREG_DriverInfoList  *pModDriverInfoList;

  pModDriverInfoList = gDALProcessDriverModList[0];
  *phDevice          = NULL;

  for (dwDriverIdx = 0; dwDriverIdx < pModDriverInfoList->dwLen; dwDriverIdx++) {
    uint32             dwDeviceIdx;
    DALREG_DriverInfo  *pDriverInfo;

    pDriverInfo = pModDriverInfoList->pDriverInfo[dwDriverIdx];
    for (dwDeviceIdx = 0; dwDeviceIdx < pDriverInfo->dwNumDevices; dwDeviceIdx++) {
      if (pDriverInfo->pDeviceId[dwDeviceIdx] == DevId) {
        return pDriverInfo->pfnDALNewFunc (pszArg, DevId, phDevice);
      }
    }
  }

  return DAL_ERROR;
}

/**
  Remote devices are not supported in the hypervisor.

  Original: 0x857261d8
**/
DALResult
DAL_DeviceAttachRemote (
  const char           *pszArg,
  DALDEVICEID          DevId,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDALDevice
  )
{
  return DAL_ERROR;
}

/**
  Attach to a device by name.

  Original: 0x857261e0
**/
DALResult
DAL_StringDeviceAttach (
  const char       *pszDevName,
  DalDeviceHandle  **phDalDevice
  )
{
  return DAL_StringDeviceAttachLocal (pszDevName, pszDevName, phDalDevice);
}

/**
  Look pszDevName up in the string device table and create its device object.

  Inlined into DAL_StringDeviceAttachLocal in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) DALResult
_DALSYSCMN_GetStringDeviceObject (
  const char       *pszDevName,
  const char       *pszArg,
  DalDeviceHandle  **phDevice
  )
{
  const StringDevice  *pStringDeviceObj;
  DALREG_DriverInfo   *pDriverInfo;

  pStringDeviceObj = NULL;
  if (DAL_StringDeviceObjectLookup (pszDevName, &pStringDeviceObj, (DALProps *)&DAL_Mod_Info) == DAL_SUCCESS) {
    pDriverInfo = pStringDeviceObj->pFunctionName;
    if (pDriverInfo->pfnDALNewFunc (pszDevName, 0, phDevice) == DAL_SUCCESS) {
      return DAL_SUCCESS;
    }
  }

  return DAL_ERROR_DEVICE_NOT_FOUND;
}

/**
  Attach to the local device pszDevName; the first client initialises it.

  Original: 0x857261f0
**/
DALResult
DAL_StringDeviceAttachLocal (
  const char       *pszArg,
  const char       *pszDevName,
  DalDeviceHandle  **phDalDevice
  )
{
  *phDalDevice = NULL;
  if (_DALSYSCMN_GetStringDeviceObject (pszDevName, pszArg, phDalDevice) != DAL_SUCCESS) {
    return DAL_ERROR_DEVICE_NOT_FOUND;
  }

  if (!DALISREMOTEHANDLE (*phDalDevice) && (DALDEVICE_REFS (*phDalDevice) == 1)) {
    DALResult  ret;

    ret = DalDevice_Init (*phDalDevice);
    if (ret != DAL_SUCCESS) {
      DAL_DeviceDetach (*phDalDevice);
      *phDalDevice = NULL;
    }

    return ret;
  }

  return DAL_SUCCESS;
}

/**
  Attach to the device pszDevName and check that its interface version is
  compatible with ClientVersion.

  Original: 0x857262d0
**/
DALResult
DAL_StringDeviceAttachEx (
  const char           *pszArg,
  const char           *pszDevName,
  DALInterfaceVersion  ClientVersion,
  DalDeviceHandle      **phDalDevice
  )
{
  DALResult      ret;
  DalDeviceInfo  DeviceInfo;

  ret = DAL_StringDeviceAttachLocal (pszArg, pszDevName, phDalDevice);
  if (ret == DAL_SUCCESS) {
    if (DalDevice_Info (*phDalDevice, &DeviceInfo, sizeof (DeviceInfo)) != DAL_SUCCESS) {
      return DAL_ERROR;
    }

    if (DALINTERFACE_COMPATIBLE (DeviceInfo.Version, ClientVersion)) {
      return DAL_SUCCESS;
    }

    DAL_DeviceDetach (*phDalDevice);
    ret = DAL_ERROR;
  }

  *phDalDevice = NULL;
  return ret;
}

/**
  Register the driver list of this image.

  Original: 0x8572637c
**/
void
DALDeviceFwk_Init (
  void
  )
{
  gDALProcessDriverModList[0] = &gDALModDriverInfoList;
}

/**
  Unregister the driver list of this image.

  Original: 0x85726390
**/
void
DALDeviceFwk_DeInit (
  void
  )
{
  gDALProcessDriverModList[0] = NULL;
}
