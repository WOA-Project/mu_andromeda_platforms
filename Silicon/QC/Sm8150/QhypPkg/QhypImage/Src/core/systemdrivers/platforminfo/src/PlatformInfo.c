/** @file
  QHYP port of core/systemdrivers/platforminfo/src/PlatformInfo.c (SC8180X hyp.elf, TZ.XF.5.7).

  Platform info (platform type, version, subtype and key/value pairs) copied
  from the "DAL_PLATFORM_INFO" DAL global context published by the boot
  loader.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0
#define DAL_ERROR    (-1)

//
// Data
//

/* 0x858bed80 HYP_ZI */
static PlatformInfoDrvCtxt  PlatformInfo_DriverCtxt;

//
// Code
//

/**
  Inlined into PlatformInfo_Init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void *
PlatformInfo_Malloc (
  size_t  nSize
  )
{
  return hyp_malloc (nSize);
}

/**
  Copy the platform info and key/value pairs out of the DAL global context,
  once.

  Original: 0x8573362c
**/
DALResult
PlatformInfo_Init (
  void
  )
{
  PlatformInfoGlbCtxType  *pGlbCtxt;
  uint32                  nSize;
  PlatformInfoDrvCtxt     *pDrvCtxt;

  pDrvCtxt = &PlatformInfo_DriverCtxt;

  if (pDrvCtxt->PlatformInfo.platform != DALPLATFORMINFO_TYPE_UNKNOWN) {
    return DAL_SUCCESS;
  }

  DALGLBCTXT_Init ();
  DALGLBCTXT_FindCtxt ("DAL_PLATFORM_INFO", (void **)&pGlbCtxt);

  if (pGlbCtxt == NULL) {
    return DAL_SUCCESS;
  }

  pDrvCtxt->PlatformInfo = pGlbCtxt->PlatformInfo;
  pDrvCtxt->nNumKVPS     = pGlbCtxt->nNumKVPS;

  if (pDrvCtxt->nNumKVPS != 0) {
    nSize           = pDrvCtxt->nNumKVPS * sizeof (PlatformInfoKVPSType);
    pDrvCtxt->aKVPS = PlatformInfo_Malloc (nSize);
    if (pDrvCtxt->aKVPS == NULL) {
      return DAL_ERROR;
    }

    memscpy (pDrvCtxt->aKVPS, nSize, pGlbCtxt->aKVPS, nSize);
  }

  return DAL_SUCCESS;
}

/**
  Original: 0x857336f4
**/
void
PlatformInfo_DriverInit (
  void
  )
{
  PlatformInfo_Init ();
}

/**
  Original: 0x857336f8
**/
DalPlatformInfoPlatformType
PlatformInfo_GetPlatform (
  void
  )
{
  return PlatformInfo_DriverCtxt.PlatformInfo.platform;
}

/**
  Original: 0x85733704
**/
DALResult
PlatformInfo_GetPlatformInfo (
  DalPlatformInfoPlatformInfoType  *pInfo
  )
{
  if (pInfo == NULL) {
    return DAL_ERROR;
  }

  *pInfo = PlatformInfo_DriverCtxt.PlatformInfo;

  return DAL_SUCCESS;
}

/**
  Look up the value of a platform info key.

  Original: 0x85733744
**/
DALResult
PlatformInfo_GetKeyValue (
  DalPlatformInfoKeyType  eKey,
  uint32                  *nValue
  )
{
  PlatformInfoDrvCtxt  *pDrvCtxt;
  uint32               i;

  pDrvCtxt = &PlatformInfo_DriverCtxt;

  if (nValue == NULL) {
    return DAL_ERROR;
  }

  for (i = 0; i < pDrvCtxt->nNumKVPS; i++) {
    if (pDrvCtxt->aKVPS[i].nKey == eKey) {
      *nValue = pDrvCtxt->aKVPS[i].nValue;
      return DAL_SUCCESS;
    }
  }

  return DAL_ERROR;
}
