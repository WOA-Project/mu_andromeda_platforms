/** @file
  QHYP port of core/kernel/devcfg/src/DALProps.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static DALResult
_SkipProp (
  byte               **pbPropsBuf,
  DALSYSPropertyVar  *pPropVar
  );

//
// Code
//

// Original: 0x8572639c
DALResult
DALSYS_GetDALPropertyInfo (
  DALDEVICEID           DeviceId,
  DALProps              *DALPROP_PropsInfo,
  DALSYSPropertyHandle  hDALProps
  )
{
  const byte     *pDALPROP_PropBin;
  uint32         value;
  uint32         value2;
  uint32         *pDALPropsDir;
  DALSYSMemAddr  value3;

  pDALPROP_PropBin = DALPROP_PropsInfo->pDALPROP_PropBin;
  if (DALPROP_PropsInfo->pDALPROP_PropBin && ((value = *((_DWORD *)pDALPROP_PropBin + 5)) != 0)) {
    value2       = 0;
    pDALPropsDir = (uint32 *)(pDALPROP_PropBin + 28);
    while (*(pDALPropsDir - 1) != DeviceId) {
      ++value2;
      pDALPropsDir += 2;
      if (value2 >= value) {
        goto LABEL_6;
      }
    }

    value3       = *pDALPropsDir;
    *hDALProps   = (DALSYSMemAddr)DALPROP_PropsInfo;
    hDALProps[1] = value3;
    return 0;
  } else {
LABEL_6:
    *hDALProps   = 0;
    hDALProps[1] = 0;
    DevCfg_log ("Failed- DeviceId:0x%x", DeviceId);
    return -1;
  }
}

// Original: 0x8572640c
DALResult
DALSYS_GetDALPropertyHandle (
  DALDEVICEID           DeviceId,
  DALSYSPropertyHandle  hDALProps
  )
{
  DALProps   *PropsInfo;
  DALResult  DALPropertyInfo;
  DALProps   *DALPROP_PropsInfo;

  PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_SOC);
  if (!PropsInfo) {
    return -1;
  }

  DALPropertyInfo = DALSYS_GetDALPropertyInfo (DeviceId, PropsInfo, hDALProps);
  if (DALPropertyInfo) {
    DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_PLATFORM);
    if (DALPROP_PropsInfo) {
      return DALSYS_GetDALPropertyInfo (DeviceId, DALPROP_PropsInfo, hDALProps);
    }
  }

  return DALPropertyInfo;
}

// Original: 0x85726490
DALResult
DALSYS_GetDALPropertyHandleEx (
  DALDEVICEID            DeviceId,
  DALSYSPropertyHandle   hDALProps,
  DEVCFG_PROP_INFO_TYPE  target_info_type
  )
{
  DALProps  *PropsInfo;

  PropsInfo = DALSYS_GetPropsInfo (target_info_type);
  if (PropsInfo) {
    return DALSYS_GetDALPropertyInfo (DeviceId, PropsInfo, hDALProps);
  } else {
    return -1;
  }
}

// Original: 0x857264dc
DALResult
DAL_StringDeviceObjectLookup (
  const char          *pszDevName,
  const StringDevice  **ppStringDeviceObj,
  DALProps            *pDALPtr
  )
{
  int                 value;
  const StringDevice  *pDevices;
  uint32              dwDeviceSize;
  uint8               byteValue;
  const char          *str;
  int                 value2;
  int                 value3;
  uint32              value4;
  uint32              *p_dwHash;
  DALResult           result;
  int64               dwNumCollision;
  const uint32        *pdwCollisions;
  int64               length;
  int64               value5;
  int64               value6;
  uint32              value7;
  char                *pszName;

  value = (int)pDALPtr;
  if (!pDALPtr) {
    goto LABEL_15;
  }

  if (!pszDevName) {
    goto LABEL_15;
  }

  pDevices = pDALPtr->pDevices;
  if (!pDevices) {
    goto LABEL_15;
  }

  if (!ppStringDeviceObj) {
    goto LABEL_15;
  }

  dwDeviceSize = pDALPtr->dwDeviceSize;
  if (!dwDeviceSize) {
    goto LABEL_15;
  }

  byteValue = *pszDevName;
  if (*pszDevName) {
    str    = pszDevName + 1;
    value2 = 5381;
    do {
      value2    = 33 * value2 + byteValue;
      value3    = *(uint8 *)str++;
      byteValue = value3;
    } while (value3);
  } else {
    value2 = 5381;
  }

  value4   = 0;
  p_dwHash = &pDevices->dwHash;
  do {
    if (value2 == *p_dwHash) {
      break;
    }

    ++value4;
    p_dwHash += 10;
  } while (dwDeviceSize > value4);

  if (value4 == dwDeviceSize) {
    goto LABEL_15;
  }

  dwNumCollision = (int)pDevices[value4].dwNumCollision;
  if ((_DWORD)dwNumCollision) {
    if ((int)dwNumCollision < 1) {
LABEL_15:
      DevCfg_log ("Failed- pszDevName:%s pDALPtr:0x%x", pszDevName, value);
      return -1;
    }

    pdwCollisions = pDevices[value4].pdwCollisions;
    length        = strlen ((int64)pszDevName);
    value5        = 0;
    while (1) {
      value7  = *pdwCollisions++;
      value6  = value7;
      pszName = (char *)pDevices[value7].pszName;
      if (length == strlen ((int64)pszName)) {
        result = strncmp (pszDevName, pszName, length);
        if (!result) {
          break;
        }
      }

      if (++value5 >= dwNumCollision) {
        goto LABEL_15;
      }
    }

    *ppStringDeviceObj = &pDevices[value6];
  } else {
    *ppStringDeviceObj = &pDevices[value4];
    return 0;
  }

  return result;
}

// Original: 0x85726648
DALResult
DALSYS_GetDALPropertyStrInfo (
  const char            *pszDevName,
  DALSYSPropertyHandle  hDALProps,
  DALProps              *DALPROP_PropsInfo
  )
{
  DALResult           result;
  DALSYSMemAddr       dwOffset;
  const StringDevice  *pStringDeviceObj;

  pStringDeviceObj = 0;
  result           = DAL_StringDeviceObjectLookup (pszDevName, &pStringDeviceObj, DALPROP_PropsInfo);
  if (result) {
    *hDALProps   = 0;
    hDALProps[1] = 0;
    DevCfg_log ("Failed- pszDevName:%s DALPROP_PropsInfo:0x%x", pszDevName, (_DWORD)DALPROP_PropsInfo);
    return -1;
  } else {
    dwOffset     = pStringDeviceObj->dwOffset;
    *hDALProps   = (DALSYSMemAddr)DALPROP_PropsInfo;
    hDALProps[1] = dwOffset;
  }

  return result;
}

// Original: 0x857266dc
DALResult
DALSYS_GetDALPropertyHandleStr (
  const char            *pszDevName,
  DALSYSPropertyHandle  hDALProps
  )
{
  DALProps   *PropsInfo;
  DALResult  DALPropertyStrInfo;
  DALProps   *DALPROP_PropsInfo;

  PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_SOC);
  if (!PropsInfo) {
    return -1;
  }

  DALPropertyStrInfo = DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, PropsInfo);
  if (DALPropertyStrInfo) {
    DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_PLATFORM);
    if (DALPROP_PropsInfo) {
      return DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, DALPROP_PropsInfo);
    }
  }

  return DALPropertyStrInfo;
}

// Original: 0x85726760
DALResult
DALSYS_GetDALPropertyHandleStrEx (
  const char             *pszDevName,
  DALSYSPropertyHandle   hDALProps,
  DEVCFG_PROP_INFO_TYPE  target_info_type
  )
{
  DALProps  *PropsInfo;

  PropsInfo = DALSYS_GetPropsInfo (target_info_type);
  if (PropsInfo) {
    return DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, PropsInfo);
  } else {
    return -1;
  }
}

// Original: 0x857267ac
DALResult
DALSYS_GetHWVersionInfo (
  byte         *pbDevicePropsPos,
  DALPropsDir  *pDALPropsDir,
  byte         **pbDeviceVerPropsPos
  )
{
  DALResult  result;
  int64      dwPropsUint32SectionOffset;
  uint32     value;
  _DWORD     *ptr;
  uint32     dst2;
  uint32     dst;

  dst2 = 0;
  memscpy (&dst2, 4u, pbDevicePropsPos, 4u);
  if (HIBYTE (dst2) != 20) {
    return -1;
  }

  if ((uint32)strcmp (
                (_BYTE *)pDALPropsDir
                + pDALPropsDir->dwPropsNameSectionOffset
                + ((dst2 & 0x800000 ^ 0xFFFFFF) & dst2),
                "DevCfgVersionInfo"
                ))
  {
    return -1;
  }

  dst = 0;
  memscpy (&dst, 4u, pbDevicePropsPos + 4, 4u);
  dwPropsUint32SectionOffset = pDALPropsDir->dwPropsUint32SectionOffset;
  if (*(uint32 *)((char *)&pDALPropsDir->dwLen + dwPropsUint32SectionOffset + dst) == -1) {
    return -1;
  }

  value  = 0;
  ptr    = (uint32 *)((char *)&pDALPropsDir->dwPropsNameSectionOffset + dst + dwPropsUint32SectionOffset);
  result = -1;
  while (HIWORD (*ptr) != gtcsrSOCHWVersion.hw_version) {
    ++value;
    ++ptr;
    if (value >= *(uint32 *)((char *)&pDALPropsDir->dwLen + dwPropsUint32SectionOffset + dst) + 1) {
      return result;
    }
  }

  *pbDeviceVerPropsPos = &pbDevicePropsPos[(uint16)*ptr];
  return 0;
}

// Original: 0x857268dc
DALResult
DALSYS_GetPropertyValue (
  DALSYSPropertyHandle  hDALProps,
  const char            *pszName,
  uint32                dwId,
  DALSYSPropertyVar     *pDALPropVar
  )
{
  DALProps                       *DALPROP_PropsInfo;
  byte                           *pDALPROP_PropBin;
  byte                           *src;
  bool                           flag;
  const char                     *errMsg;
  const char                     *str;
  byte                           *ptr;
  byte                           *ptr2;
  DALResult                      HWVersionInfo;
  _BOOL4                         flag2;
  uint32                         value;
  uint32                         hibyte;
  uint32                         value2;
  _BYTE                          *ptr3;
  uint32                         *pPropVar;
  byte                           *s;
  uint32                         length;
  DALResult                      result;
  int                            value3;
  const DALSYSPropStructTblType  *PropStructPtrArray;
  const DALSYSPropStructTblType  *dwLen2;
  byte                           *pStruct;
  char                           *str2;
  int                            value4;
  uint8                          *dwLen3;
  _BOOL4                         status;
  DALProps                       *PropsInfo;
  int                            i;
  byte                           *pbDeviceVerPropsPos;
  uint32                         dst;
  int                            dst2;
  DALSYSMemAddr                  hDALGlobalProps[2];

  DALPROP_PropsInfo   = (DALProps *)*hDALProps;
  dst                 = 0;
  pbDeviceVerPropsPos = 0;
  if (DALPROP_PropsInfo) {
    pDALPROP_PropBin = (byte *)DALPROP_PropsInfo->pDALPROP_PropBin;
    src              = (byte *)&DALPROP_PropsInfo->pDALPROP_PropBin[hDALProps[1]];
    if (DALPROP_PropsInfo->pDALPROP_PropBin) {
      flag = src == 0;
    } else {
      flag = 1;
    }

    if (flag) {
      errMsg = "pDALPropsDir or pbDevicePropsPos is NULL- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x";
    } else {
      PropsInfo     = DALPROP_PropsInfo;
      status        = DALSYS_GetDALPropertyHandle (0, hDALGlobalProps) != 0;
      HWVersionInfo = DALSYS_GetHWVersionInfo (src, (DALPropsDir *)pDALPROP_PropBin, &pbDeviceVerPropsPos);
      flag2         = HWVersionInfo == -1;
      if (HWVersionInfo != -1) {
        src = pbDeviceVerPropsPos;
      }

      while (2) {
        for (i = flag2; ; i = 1) {
          while (1) {
            memscpy (&dst, 4u, src, 4u);
            value               = dst;
            hibyte              = HIBYTE (dst);
            flag                = dst == -16711936;
            pDALPropVar->dwType = HIBYTE (dst);
            if (flag) {
              break;
            }

            value2 = (value & 0x800000 ^ 0xFFFFFF) & value;
            ptr3   = src + 4;
            if (pszName) {
              if (!(uint32)strcmp (
                             &pDALPROP_PropBin[*((uint32 *)pDALPROP_PropBin + 1) + value2],
                             (uint8 *)pszName
                             ))
              {
                goto LABEL_31;
              }
            } else if (value2 == dwId) {
LABEL_31:
              pPropVar = (uint32 *)PropsInfo->pDALPROP_PropBin;
              switch ((char)hibyte) {
                case 17:
                  dst2 = 0;
                  memscpy (&dst2, 4u, src + 4, 4u);
                  s                      = (byte *)pPropVar + pPropVar[2] + dst2;
                  pDALPropVar->Val.pbVal = s;
                  length                 = strlen ((int64)s);
                  result                 = 0;
                  pDALPropVar->dwType    = 16;
                  pDALPropVar->dwLen     = length;
                  return result;
                case 18:
                  PropStructPtrArray = DALSYS_GetPropStructPtrArray (PropsInfo);
                  dst2               = 0;
                  if (PropStructPtrArray) {
                    memscpy (&dst2, 4u, src + 4, 4u);
                    dwLen2                 = &PropStructPtrArray[dst2];
                    pStruct                = (byte *)dwLen2->pStruct;
                    LODWORD (dwLen2)       = dwLen2->dwSize;
                    pDALPropVar->Val.pbVal = pStruct;
                    pDALPropVar->dwType    = 18;
                    pDALPropVar->dwLen     = (uint32)dwLen2;
                  }

                  return 0;
                case 19:
                case 21:
                case 22:
                case 23:
                  goto LABEL_40;
                case 20:
                  dst2 = 0;
                  memscpy (&dst2, 4u, src + 4, 4u);
                  result                 = 0;
                  str2                   = (char *)pPropVar + pPropVar[4] + dst2;
                  value4                 = *(_DWORD *)str2;
                  pDALPropVar->Val.pbVal = (byte *)(str2 + 4);
                  pDALPropVar->dwType    = 18;
                  pDALPropVar->dwLen     = value4 + 1;
                  return result;
                case 24:
                  dst2 = 0;
                  memscpy (&dst2, 4u, src + 4, 4u);
                  result                 = 0;
                  dwLen3                 = (uint8 *)pPropVar + pPropVar[3] + dst2;
                  pDALPropVar->Val.pbVal = dwLen3 + 1;
                  LODWORD (dwLen3)       = *dwLen3 + 1;
                  pDALPropVar->dwType    = 17;
                  pDALPropVar->dwLen     = (uint32)dwLen3;
                  return result;
                default:
                  if ((uint8)hibyte == 2) {
                    memscpy (&pDALPropVar->Val, 4u, src + 4, 4u);
                    *(_QWORD *) &pDALPropVar->dwType = 0x400000002LL;
                    return 0;
                  }

                  if ((uint8)hibyte == 8) {
                    value3                 = src[4];
                    pDALPropVar->Val.pbVal = src + 5;
                    pDALPropVar->dwType    = 17;
                    pDALPropVar->dwLen     = value3 + 1;
                    return 0;
                  }

LABEL_40:
                  DevCfg_log ("Unknown type- pPropVar:0x%x");
                  break;
              }

              return -1;
            }

            if ((uint8)hibyte > 0x18u) {
              goto LABEL_33;
            }

            if (((1 << hibyte) & 0x1160004) != 0) {
              src += 8;
            } else {
              if ((uint8)hibyte != 8) {
LABEL_33:
                DevCfg_log ("Unknown prop value- pPropVar:0x%x", (_DWORD)pDALPropVar);
                errMsg = "_SkipProp error- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x";
                str    = pszName;
                ptr    = pDALPROP_PropBin;
                ptr2   = src + 4;
                goto LABEL_34;
              }

              if (((*ptr3 + 2) & 3) != 0) {
                src = &ptr3[(uint8)(*ptr3 + 2) + 4LL - ((*ptr3 + 2) & 3)];
              } else {
                src = &ptr3[(uint8)(*ptr3 + 2)];
              }
            }
          }

          flag2 = i;
          if (i) {
            break;
          }

          src = &pDALPROP_PropBin[hDALProps[1]];
        }

        if (!status) {
          src    = &pDALPROP_PropBin[*((uint32 *)pDALPROP_PropBin + 7)];
          status = 1;
          continue;
        }

        break;
      }

      errMsg = "Property not found- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x";
    }

    str  = pszName;
    ptr  = pDALPROP_PropBin;
    ptr2 = src;
LABEL_34:
    DevCfg_log (errMsg, str, ptr, ptr2);
  } else {
    DevCfg_log ("DALPROP_PropsInfo is NULL- pszName:%s");
  }

  return -1;
}
