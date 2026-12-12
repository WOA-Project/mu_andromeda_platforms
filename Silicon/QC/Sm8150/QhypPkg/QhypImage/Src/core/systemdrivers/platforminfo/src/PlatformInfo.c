/** @file
  QHYP port of core/systemdrivers/platforminfo/src/PlatformInfo.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static PlatformInfoDrvCtxt  PlatformInfo_DriverCtxt;

/* 0x858bed80 HYP_ZI */
static PlatformInfoDrvCtxt  PlatformInfo_DriverCtxt;

//
// Code
//

// Original: 0x8573362c
DALResult
PlatformInfo_Init (
  void
  )
{
  int                          fusion2;
  DalPlatformInfoPlatformType  platform2;
  uint32                       version2;
  uint32                       nNumKVPS2;
  size_t                       dwSize;
  PlatformInfoKVPSType         *buffer;
  _DWORD                       *pGlbCtxt;

  if (PlatformInfo_DriverCtxt.PlatformInfo.platform) {
    return 0;
  }

  DALGLBCTXT_Init ();
  DALGLBCTXT_FindCtxt ("DAL_PLATFORM_INFO", (void **)&pGlbCtxt);
  if (!pGlbCtxt) {
    return 0;
  }

  fusion2                                                  = pGlbCtxt[11];
  platform2                                                = pGlbCtxt[8];
  version2                                                 = pGlbCtxt[9];
  PlatformInfo_DriverCtxt.PlatformInfo.subtype             = pGlbCtxt[10];
  nNumKVPS2                                                = pGlbCtxt[12];
  PlatformInfo_DriverCtxt.PlatformInfo.platform            = platform2;
  PlatformInfo_DriverCtxt.PlatformInfo.version             = version2;
  *(_DWORD *) &PlatformInfo_DriverCtxt.PlatformInfo.fusion = fusion2;
  PlatformInfo_DriverCtxt.nNumKVPS                         = nNumKVPS2;
  if (!nNumKVPS2) {
    return 0;
  }

  dwSize                        = 8 * nNumKVPS2;
  buffer                        = (PlatformInfoKVPSType *)hyp_malloc (dwSize);
  PlatformInfo_DriverCtxt.aKVPS = buffer;
  if (buffer) {
    memscpy (buffer, dwSize, pGlbCtxt + 13, dwSize);
    return 0;
  }

  return -1;
}

// Original: 0x857336f8
DalPlatformInfoPlatformType
PlatformInfo_GetPlatform (
  void
  )
{
  return PlatformInfo_DriverCtxt.PlatformInfo.platform;
}

// Original: 0x85733704
DALResult
PlatformInfo_GetPlatformInfo (
  DalPlatformInfoPlatformInfoType  *pInfo
  )
{
  if (!pInfo) {
    return -1;
  }

  *pInfo = PlatformInfo_DriverCtxt.PlatformInfo;
  return 0;
}

// Original: 0x85733744
DALResult
PlatformInfo_GetKeyValue (
  DalPlatformInfoKeyType  eKey,
  uint32                  *nValue
  )
{
  DALResult  result;
  int        value;
  uint32     *i;

  result = -1;
  if (nValue && PlatformInfo_DriverCtxt.nNumKVPS) {
    value  = 0;
    result = -1;
    for (i = &PlatformInfo_DriverCtxt.aKVPS->nValue; *(i - 1) != eKey; i += 2) {
      if (++value >= PlatformInfo_DriverCtxt.nNumKVPS) {
        return result;
      }
    }

    *nValue = *i;
    return 0;
  }

  return result;
}
