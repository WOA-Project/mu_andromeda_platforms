/** @file
  QHYP port of core/kernel/devcfg/src/DALProps.c (SC8180X hyp.elf, TZ.XF.5.7).

  DAL property (devcfg) lookup: device handles by id or by name, and property
  values inside a device's property list.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0
#define DAL_ERROR    (-1)

//
// Property list encoding. Every entry starts with a 32-bit word holding the
// attribute type in bits 31:24 and the name offset (or id) in bits 23:0,
// followed by the value. A list ends with DALPROP_END_OF_PROPS.
//
#define DALPROP_END_OF_PROPS  0xFF00FF00u
#define DALPROP_NAME_IS_ID    0x00800000u   // bits 22:0 hold a numeric id

#define DALPROP_ATTR_TYPE_UINT32          0x02
#define DALPROP_ATTR_TYPE_BYTE_SEQ        0x08
#define DALPROP_ATTR_TYPE_STRING_PTR      0x11
#define DALPROP_ATTR_TYPE_STRUCT_PTR      0x12
#define DALPROP_ATTR_TYPE_UINT32_SEQ_PTR  0x14
#define DALPROP_ATTR_TYPE_BYTE_SEQ_PTR    0x18

//
// DALSYSPropertyVar.dwType values returned to callers.
//
#define DALSYS_PROP_TYPE_UINT32      0x02
#define DALSYS_PROP_TYPE_STR_PTR     0x10
#define DALSYS_PROP_TYPE_BYTE_PTR    0x11
#define DALSYS_PROP_TYPE_UINT32_PTR  0x12
#define DALSYS_PROP_TYPE_STRUCT_PTR  0x12

//
// Code
//

/**
  Find the property list of a device (by DAL device id) in one property blob.

  @param[in]  DeviceId           DAL device id.
  @param[in]  DALPROP_PropsInfo  Property blob to search.
  @param[out] hDALProps          { blob, offset of the device property list }.

  @return DAL_SUCCESS, or DAL_ERROR (handle zeroed) when the device is absent.

  Original: 0x8572639c
**/
DALResult
_DALSYS_GetDALPropertyInfo (
  DALDEVICEID           DeviceId,
  DALProps              *DALPROP_PropsInfo,
  DALSYSPropertyHandle  hDALProps
  )
{
  DALPropsDir  *pDALPropsDir;
  uint32       dwPropsIdx;

  pDALPropsDir = (DALPropsDir *)DALPROP_PropsInfo->pDALPROP_PropBin;
  if (pDALPropsDir != NULL) {
    for (dwPropsIdx = 0; dwPropsIdx < pDALPropsDir->dwNumDevices; dwPropsIdx++) {
      if (pDALPropsDir->dwPropsDeviceOffset[dwPropsIdx][0] == DeviceId) {
        hDALProps[0] = (DALSYSMemAddr)DALPROP_PropsInfo;
        hDALProps[1] = pDALPropsDir->dwPropsDeviceOffset[dwPropsIdx][1];

        return DAL_SUCCESS;
      }
    }
  }

  hDALProps[0] = 0;
  hDALProps[1] = 0;
  DevCfg_log ("Failed- DeviceId:0x%x", DeviceId);

  return DAL_ERROR;
}

/**
  Get the property handle of a device by DAL device id, from the SoC blob and
  then the platform blob.

  Original: 0x8572640c
**/
DALResult
DALSYS_GetDALPropertyHandle (
  DALDEVICEID           DeviceId,
  DALSYSPropertyHandle  hDALProps
  )
{
  DALResult  ret;
  DALProps   *DALPROP_PropsInfo;

  DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_SOC);
  if (DALPROP_PropsInfo == NULL) {
    return DAL_ERROR;
  }

  ret = _DALSYS_GetDALPropertyInfo (DeviceId, DALPROP_PropsInfo, hDALProps);
  if (ret != DAL_SUCCESS) {
    DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_PLATFORM);
    if (DALPROP_PropsInfo != NULL) {
      ret = _DALSYS_GetDALPropertyInfo (DeviceId, DALPROP_PropsInfo, hDALProps);
    }
  }

  return ret;
}

/**
  Get the property handle of a device by DAL device id from one blob.

  Original: 0x85726490
**/
DALResult
DALSYS_GetDALPropertyHandleEx (
  DALDEVICEID            DeviceId,
  DALSYSPropertyHandle   hDALProps,
  DEVCFG_PROP_INFO_TYPE  target_info_type
  )
{
  DALResult  ret;
  DALProps   *DALPROP_PropsInfo;

  DALPROP_PropsInfo = DALSYS_GetPropsInfo (target_info_type);
  if (DALPROP_PropsInfo == NULL) {
    return DAL_ERROR;
  }

  ret = _DALSYS_GetDALPropertyInfo (DeviceId, DALPROP_PropsInfo, hDALProps);

  return ret;
}

/**
  DJB2 string hash, as used for the string device table.

  Inlined into DAL_StringDeviceObjectLookup in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
DJB2_hash (
  const char  *pszDevName
  )
{
  uint32  dwHash = 5381;

  while (*pszDevName) {
    dwHash = ((dwHash << 5) + dwHash) + (byte)*pszDevName++;
  }

  return dwHash;
}

/**
  Find a string device by name: hash lookup, then a name compare among the
  entries that share the hash.

  @param[in]  pszDevName         Device name.
  @param[out] ppStringDeviceObj  Matching device.
  @param[in]  pDALPtr            Property blob.

  @return DAL_SUCCESS or DAL_ERROR.

  Original: 0x857264dc
**/
DALResult
DAL_StringDeviceObjectLookup (
  const char          *pszDevName,
  const StringDevice  **ppStringDeviceObj,
  DALProps            *pDALPtr
  )
{
  int           dwIndex;
  uint32        dwDriverHash;
  int           dwSize;
  const uint32  *pCollisionsIndexes;

  if (  (pDALPtr != NULL)
     && (pszDevName != NULL)
     && (pDALPtr->pDevices != NULL)
     && (ppStringDeviceObj != NULL)
     && (pDALPtr->dwDeviceSize != 0))
  {
    dwDriverHash = DJB2_hash (pszDevName);

    for (dwIndex = 0; dwIndex < pDALPtr->dwDeviceSize; dwIndex++) {
      if (pDALPtr->pDevices[dwIndex].dwHash == dwDriverHash) {
        break;
      }
    }

    if (dwIndex != pDALPtr->dwDeviceSize) {
      if (pDALPtr->pDevices[dwIndex].dwNumCollision == 0) {
        *ppStringDeviceObj = &pDALPtr->pDevices[dwIndex];
        return DAL_SUCCESS;
      }

      // Several names share this hash: compare the names.
      dwSize             = pDALPtr->pDevices[dwIndex].dwNumCollision;
      pCollisionsIndexes = pDALPtr->pDevices[dwIndex].pdwCollisions;

      for (dwIndex = 0; dwIndex < dwSize; dwIndex++) {
        if (strlen (pszDevName) == strlen (pDALPtr->pDevices[pCollisionsIndexes[dwIndex]].pszName)) {
          if (strncmp (pszDevName, pDALPtr->pDevices[pCollisionsIndexes[dwIndex]].pszName, strlen (pszDevName)) == 0) {
            *ppStringDeviceObj = &pDALPtr->pDevices[pCollisionsIndexes[dwIndex]];
            return DAL_SUCCESS;
          }
        }
      }
    }
  }

  DevCfg_log ("Failed- pszDevName:%s pDALPtr:0x%x", pszDevName, pDALPtr);

  return DAL_ERROR;
}

/**
  Find the property list of a device (by name) in one property blob.

  @param[in]  pszDevName         Device name.
  @param[out] hDALProps          { blob, offset of the device property list }.
  @param[in]  DALPROP_PropsInfo  Property blob to search.

  @return DAL_SUCCESS, or DAL_ERROR (handle zeroed) when the device is absent.

  Original: 0x85726648
**/
DALResult
_DALSYS_GetDALPropertyStrInfo (
  const char            *pszDevName,
  DALSYSPropertyHandle  hDALProps,
  DALProps              *DALPROP_PropsInfo
  )
{
  const StringDevice  *pStringDeviceObj = NULL;

  if (DAL_StringDeviceObjectLookup (pszDevName, &pStringDeviceObj, DALPROP_PropsInfo) != DAL_SUCCESS) {
    hDALProps[0] = 0;
    hDALProps[1] = 0;
    DevCfg_log ("Failed- pszDevName:%s DALPROP_PropsInfo:0x%x", pszDevName, DALPROP_PropsInfo);

    return DAL_ERROR;
  }

  hDALProps[0] = (DALSYSMemAddr)DALPROP_PropsInfo;
  hDALProps[1] = pStringDeviceObj->dwOffset;

  return DAL_SUCCESS;
}

/**
  Get the property handle of a device by name, from the SoC blob and then the
  platform blob.

  Original: 0x857266dc
**/
DALResult
DALSYS_GetDALPropertyHandleStr (
  const char            *pszDevName,
  DALSYSPropertyHandle  hDALProps
  )
{
  DALResult  ret;
  DALProps   *DALPROP_PropsInfo;

  DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_SOC);
  if (DALPROP_PropsInfo == NULL) {
    return DAL_ERROR;
  }

  ret = _DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, DALPROP_PropsInfo);
  if (ret != DAL_SUCCESS) {
    DALPROP_PropsInfo = DALSYS_GetPropsInfo (DEVCFG_PROP_INFO_PLATFORM);
    if (DALPROP_PropsInfo != NULL) {
      ret = _DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, DALPROP_PropsInfo);
    }
  }

  return ret;
}

//
// OEM devcfg devices served from the in-image override (QhypDalOem.c) instead
// of the device devcfg.mbn. Everything not listed here (QUP/GPII access
// control, /ac/smmu, DALDEVICEID 0x1, ...) still comes from the device.
//
static const char *const  mHypOemOverrideDevices[] = {
  "/dev/hyp_config_oem",
};

static boolean
HypOemDeviceIsOverridden (
  const char  *pszDevName
  )
{
  uint32  i;

  if (pszDevName == NULL) {
    return FALSE;
  }

  for (i = 0; i < sizeof (mHypOemOverrideDevices) / sizeof (mHypOemOverrideDevices[0]); i++) {
    if (strcmp (pszDevName, mHypOemOverrideDevices[i]) == 0) {
      return TRUE;
    }
  }

  return FALSE;
}
/**
  Get the property handle of a device by name from one blob.

  Original: 0x85726760
**/
DALResult
DALSYS_GetDALPropertyHandleStrEx (
  const char             *pszDevName,
  DALSYSPropertyHandle   hDALProps,
  DEVCFG_PROP_INFO_TYPE  target_info_type
  )
{
  DALResult  ret;
  DALProps   *DALPROP_PropsInfo;

  //
  // For the allow-listed OEM devices, consult the in-image override first.
  // If the device is not present there, fall through to the device devcfg.mbn
  // segment below (same two-tier pattern as DALSYS_GetDALPropertyHandleStr).
  //
  if ((target_info_type == DEVCFG_PROP_INFO_OEM) && HypOemDeviceIsOverridden (pszDevName)) {
    DALPROP_PropsInfo = DALSYS_GetHypOemOverride ();
    if (DALPROP_PropsInfo != NULL) {
      ret = _DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, DALPROP_PropsInfo);
      if (ret == DAL_SUCCESS) {
        return ret;
      }
    }
  }
  DALPROP_PropsInfo = DALSYS_GetPropsInfo (target_info_type);
  if (DALPROP_PropsInfo == NULL) {
    return DAL_ERROR;
  }

  ret = _DALSYS_GetDALPropertyStrInfo (pszDevName, hDALProps, DALPROP_PropsInfo);

  return ret;
}

/**
  Extract the name offset (or numeric id) of a property entry header.

  Inlined into DALSYS_GetHWVersionInfo and DALSYS_GetPropertyValue in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
GetNameOffsetOrIdVal (
  uint32  dwTypeNameOffset,
  byte    *pbCurPropsPos,
  uint32  *pdwId
  )
{
  uint32  dwName = dwTypeNameOffset & 0xFFFFFF;

  if (dwTypeNameOffset & DALPROP_NAME_IS_ID) {
    dwName &= ~DALPROP_NAME_IS_ID;
  }

  return dwName;
}

/**
  STRING_PTR: point at the string in the string section.

  Inlined into DALSYS_GetPropertyValue (through _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateStringProperty (
  DALSYSPropertyVar  *pPropVar,
  DALPropsDir        *pPropsDir,
  byte               *pbPropsBuf
  )
{
  uint32  dwOffset = 0;
  byte    *pPropBase;

  memscpy (&dwOffset, sizeof (uint32), pbPropsBuf, sizeof (uint32));
  pPropBase            = (byte *)pPropsDir + pPropsDir->dwPropsStringSectionOffset;
  pPropVar->Val.pszVal = (char *)pPropBase + dwOffset;
  pPropVar->dwLen      = strlen (pPropVar->Val.pszVal);
  pPropVar->dwType     = DALSYS_PROP_TYPE_STR_PTR;
}

/**
  UINT32: copy the inline value.

  Inlined into DALSYS_GetPropertyValue (through _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateUint32Property (
  DALSYSPropertyVar  *pPropVar,
  byte               *pbPropsBuf
  )
{
  memscpy (&pPropVar->Val, sizeof (uint32), pbPropsBuf, sizeof (uint32));
  pPropVar->dwType = DALSYS_PROP_TYPE_UINT32;
  pPropVar->dwLen  = sizeof (uint32);
}

/**
  BYTE_SEQ: point at the inline bytes (length byte first).

  Inlined into DALSYS_GetPropertyValue (through _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateByteSeqProperty (
  DALSYSPropertyVar  *pPropVar,
  byte               *pbPropsBuf
  )
{
  byte  bLen = *pbPropsBuf;

  pPropVar->Val.pbVal = pbPropsBuf + 1;
  pPropVar->dwType    = DALSYS_PROP_TYPE_BYTE_PTR;
  pPropVar->dwLen     = bLen + 1;
}

/**
  BYTE_SEQ_PTR: point at a byte sequence in the byte section.

  Inlined into DALSYS_GetPropertyValue (through _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateByteSeqPtrProperty (
  DALSYSPropertyVar  *pPropVar,
  DALPropsDir        *pPropsDir,
  byte               *pbPropsBuf
  )
{
  uint32  dwOffset = 0;
  byte    *pPropBase;

  memscpy (&dwOffset, sizeof (uint32), pbPropsBuf, sizeof (uint32));
  pPropBase           = (byte *)pPropsDir + pPropsDir->dwPropsByteSectionOffset + dwOffset;
  pPropVar->Val.pbVal = pPropBase + 1;
  pPropVar->dwType    = DALSYS_PROP_TYPE_BYTE_PTR;
  pPropVar->dwLen     = *pPropBase + 1;
}

/**
  UINT32_SEQ_PTR: point at a uint32 sequence in the uint32 section (count first).

  Inlined into DALSYS_GetHWVersionInfo and DALSYS_GetPropertyValue (through
  _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateUint32SeqPtrProperty (
  DALSYSPropertyVar  *pPropVar,
  DALPropsDir        *pPropsDir,
  byte               *pbPropsBuf
  )
{
  uint32  dwOffset = 0;
  byte    *pPropBase;

  memscpy (&dwOffset, sizeof (uint32), pbPropsBuf, sizeof (uint32));
  pPropBase            = (byte *)pPropsDir + pPropsDir->dwPropsUint32SectionOffset + dwOffset;
  pPropVar->Val.pdwVal = (uint32 *)pPropBase + 1;
  pPropVar->dwType     = DALSYS_PROP_TYPE_UINT32_PTR;
  pPropVar->dwLen      = *(uint32 *)pPropBase + 1;
}

/**
  STRUCT_PTR: look the structure up in the blob's structure table.

  Inlined into DALSYS_GetPropertyValue (through _PopulateProp) in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateStructPtrProperty (
  DALSYSPropertyVar  *pPropVar,
  DALProps           *DALPROP_PropsInfo,
  byte               *pbPropsBuf
  )
{
  uint32                         dwIdx;
  const DALSYSPropStructTblType  *pStruct;

  pStruct = DALSYS_GetPropStructPtrArray (DALPROP_PropsInfo);
  dwIdx   = 0;

  if (pStruct != NULL) {
    memscpy (&dwIdx, sizeof (uint32), pbPropsBuf, sizeof (uint32));
    pPropVar->Val.pStruct = pStruct[dwIdx].pStruct;
    pPropVar->dwType      = DALSYS_PROP_TYPE_STRUCT_PTR;
    pPropVar->dwLen       = pStruct[dwIdx].dwSize;
  }
}

/**
  Advance over the value of a property entry.

  Inlined into DALSYS_GetPropertyValue in stock (no symbol).

  @param[in,out] pbPropsBuf  Value of the entry; moved to the next entry header.
  @param[in]     pPropVar    dwType holds the attribute type of the entry.

  @return DAL_SUCCESS, or DAL_ERROR for an unknown attribute type.
**/
static inline __attribute__ ((always_inline)) DALResult
_SkipProp (
  byte               **pbPropsBuf,
  DALSYSPropertyVar  *pPropVar
  )
{
  byte  bLen;

  switch (pPropVar->dwType) {
    case DALPROP_ATTR_TYPE_UINT32:
    case DALPROP_ATTR_TYPE_STRING_PTR:
    case DALPROP_ATTR_TYPE_STRUCT_PTR:
    case DALPROP_ATTR_TYPE_UINT32_SEQ_PTR:
    case DALPROP_ATTR_TYPE_BYTE_SEQ_PTR:
      *pbPropsBuf += sizeof (uint32);
      break;
    case DALPROP_ATTR_TYPE_BYTE_SEQ:
      // Length byte, data and terminator, padded to a word.
      bLen         = **pbPropsBuf + 2;
      *pbPropsBuf += bLen;
      if (bLen & 3) {
        *pbPropsBuf += 4 - (bLen & 3);
      }

      break;
    default:
      DevCfg_log ("Unknown prop value- pPropVar:0x%x", pPropVar);
      return DAL_ERROR;
  }

  return DAL_SUCCESS;
}

/**
  Fill a DALSYSPropertyVar from a property entry.

  Inlined into DALSYS_GetPropertyValue in stock (no symbol).

  @param[out] pPropVar           dwType holds the attribute type on entry.
  @param[in]  DALPROP_PropsInfo  Property blob.
  @param[in]  pbPropsBuf         Value of the entry.

  @return DAL_SUCCESS, or DAL_ERROR for an unknown attribute type.
**/
static inline __attribute__ ((always_inline)) DALResult
_PopulateProp (
  DALSYSPropertyVar  *pPropVar,
  DALProps           *DALPROP_PropsInfo,
  byte               *pbPropsBuf
  )
{
  DALPropsDir  *pPropsDir = (DALPropsDir *)DALPROP_PropsInfo->pDALPROP_PropBin;

  switch (pPropVar->dwType) {
    case DALPROP_ATTR_TYPE_STRING_PTR:
      _PopulateStringProperty (pPropVar, pPropsDir, pbPropsBuf);
      break;
    case DALPROP_ATTR_TYPE_BYTE_SEQ:
      _PopulateByteSeqProperty (pPropVar, pbPropsBuf);
      break;
    case DALPROP_ATTR_TYPE_STRUCT_PTR:
      _PopulateStructPtrProperty (pPropVar, DALPROP_PropsInfo, pbPropsBuf);
      break;
    case DALPROP_ATTR_TYPE_UINT32_SEQ_PTR:
      _PopulateUint32SeqPtrProperty (pPropVar, pPropsDir, pbPropsBuf);
      break;
    case DALPROP_ATTR_TYPE_BYTE_SEQ_PTR:
      _PopulateByteSeqPtrProperty (pPropVar, pPropsDir, pbPropsBuf);
      break;
    case DALPROP_ATTR_TYPE_UINT32:
      _PopulateUint32Property (pPropVar, pbPropsBuf);
      break;
    default:
      DevCfg_log ("Unknown type- pPropVar:0x%x", pPropVar);
      return DAL_ERROR;
  }

  return DAL_SUCCESS;
}

/**
  Tell whether a property entry has the requested name (or id when pszName
  is NULL).

  Inlined into DALSYS_GetHWVersionInfo and DALSYS_GetPropertyValue in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
_MatchProp (
  DALPropsDir  *pPropsDir,
  const char   *pszName,
  uint32       dwId,
  uint32       dwName,
  uint32       dwOffset
  )
{
  uint32  bPropFound       = 0;
  byte    *pbPropsBaseAddr = (byte *)pPropsDir;

  if (pszName != NULL) {
    if (strcmp ((char *)pbPropsBaseAddr + pPropsDir->dwPropsNameSectionOffset + dwName, pszName) == 0) {
      bPropFound = 1;
    }
  } else if (dwName == dwId) {
    bPropFound = 1;
  }

  return bPropFound;
}

/**
  When a device property list starts with a DevCfgVersionInfo table, return
  the property list that matches the SoC hardware version.

  @param[in]  pbDevicePropsPos     Device property list.
  @param[in]  pDALPropsDir         Property blob directory.
  @param[out] pbDeviceVerPropsPos  Property list for this hardware version.

  @return DAL_SUCCESS, or DAL_ERROR when there is no table or no match.

  Original: 0x857267ac
**/
DALResult
DALSYS_GetHWVersionInfo (
  byte         *pbDevicePropsPos,
  DALPropsDir  *pDALPropsDir,
  byte         **pbDeviceVerPropsPos
  )
{
  byte               *pbDeviceBaseAddr = pbDevicePropsPos;
  uint32             dwTypeNameOffset  = 0;
  uint32             dwVerCount;
  uint32             dwVersionOffset;
  uint32             dwVersionId;
  uint32             bPropFound;
  uint32             dwOffset = 0;
  uint32             dwName;
  uint32             dwType;
  DALSYSPropertyVar  propValue;

  memscpy (&dwTypeNameOffset, sizeof (uint32), pbDevicePropsPos, sizeof (uint32));
  dwType = dwTypeNameOffset >> 24;
  if (dwType != DALPROP_ATTR_TYPE_UINT32_SEQ_PTR) {
    return DAL_ERROR;
  }

  dwName     = GetNameOffsetOrIdVal (dwTypeNameOffset, pbDevicePropsPos, NULL);
  bPropFound = _MatchProp (pDALPropsDir, "DevCfgVersionInfo", 0, dwName, dwOffset);
  if (!bPropFound) {
    return DAL_ERROR;
  }

  // Each entry: hardware version in bits 31:16, list offset in bits 15:0.
  _PopulateUint32SeqPtrProperty (&propValue, pDALPropsDir, pbDevicePropsPos + sizeof (uint32));

  for (dwVerCount = 0; dwVerCount < propValue.dwLen; dwVerCount++) {
    dwVersionId     = propValue.Val.pdwVal[dwVerCount] >> 16;
    dwVersionOffset = propValue.Val.pdwVal[dwVerCount] & 0xFFFF;

    if (dwVersionId == gtcsrSOCHWVersion.hw_version) {
      *pbDeviceVerPropsPos = pbDeviceBaseAddr + dwVersionOffset;
      return DAL_SUCCESS;
    }
  }

  return DAL_ERROR;
}

/**
  Look a property up by name (or by id when pszName is NULL): in the device
  list for the current hardware version, then in the device's common list,
  then in the global (device id 0) list.

  @param[in]  hDALProps    Device property handle.
  @param[in]  pszName      Property name, or NULL to match dwId.
  @param[in]  dwId         Property id when pszName is NULL.
  @param[out] pDALPropVar  Property value.

  @return DAL_SUCCESS or DAL_ERROR.

  Original: 0x857268dc
**/
DALResult
DALSYS_GetPropertyValue (
  DALSYSPropertyHandle  hDALProps,
  const char            *pszName,
  uint32                dwId,
  DALSYSPropertyVar     *pDALPropVar
  )
{
  DevCfgMemAddr  hDALGlobalProps[2];
  uint32         dwTypeNameOffset = 0;
  uint32         dwOffset         = 0;
  uint32         bCheckedGlobal;
  uint32         bPropFound;
  uint32         dwName;
  DALProps       *DALPROP_PropsInfo   = (DALProps *)hDALProps[0];
  byte           *pbDeviceVerPropsPos = NULL;
  uint32         bCheckedCommon;
  byte           *pbDevicePropsPos;
  DALPropsDir    *pDALPropsDir;

  if (DALPROP_PropsInfo == NULL) {
    DevCfg_log ("DALPROP_PropsInfo is NULL- pszName:%s", pszName);
    return DAL_ERROR;
  }

  pDALPropsDir     = (DALPropsDir *)DALPROP_PropsInfo->pDALPROP_PropBin;
  pbDevicePropsPos = (byte *)pDALPropsDir + hDALProps[1];
  if ((pDALPropsDir == NULL) || (pbDevicePropsPos == NULL)) {
    DevCfg_log ("pDALPropsDir or pbDevicePropsPos is NULL- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x", pszName, pDALPropsDir, pbDevicePropsPos);
    return DAL_ERROR;
  }

  // Without global properties there is nothing to fall back to.
  bCheckedGlobal = (DALSYS_GetDALPropertyHandle (0, (DALSYSPropertyHandle)hDALGlobalProps) != DAL_SUCCESS);

  // Start with the list for this hardware version when the device has one.
  if (DALSYS_GetHWVersionInfo (pbDevicePropsPos, pDALPropsDir, &pbDeviceVerPropsPos) != DAL_ERROR) {
    pbDevicePropsPos = pbDeviceVerPropsPos;
    bCheckedCommon   = 0;
  } else {
    bCheckedCommon = 1;
  }

  while (1) {
    memscpy (&dwTypeNameOffset, sizeof (uint32), pbDevicePropsPos, sizeof (uint32));
    pDALPropVar->dwType = dwTypeNameOffset >> 24;

    if (dwTypeNameOffset == DALPROP_END_OF_PROPS) {
      if (!bCheckedCommon) {
        bCheckedCommon   = 1;
        pbDevicePropsPos = (byte *)pDALPropsDir + hDALProps[1];
        continue;
      }

      if (!bCheckedGlobal) {
        bCheckedGlobal   = 1;
        pbDevicePropsPos = (byte *)pDALPropsDir + pDALPropsDir->dwPropsDeviceOffset[0][1];
        continue;
      }

      break;
    }

    pbDevicePropsPos += sizeof (uint32);
    dwName            = GetNameOffsetOrIdVal (dwTypeNameOffset, pbDevicePropsPos, NULL);
    bPropFound        = _MatchProp (pDALPropsDir, pszName, dwId, dwName, dwOffset);
    if (bPropFound) {
      return _PopulateProp (pDALPropVar, DALPROP_PropsInfo, pbDevicePropsPos);
    }

    if (_SkipProp (&pbDevicePropsPos, pDALPropVar) != DAL_SUCCESS) {
      DevCfg_log ("SkipProp error- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x", pszName, pDALPropsDir, pbDevicePropsPos);
      return DAL_ERROR;
    }
  }

  DevCfg_log ("Property not found- pszName:%s pDALPropsDir:0x%x pbDevicePropsPos:0x%x", pszName, pDALPropsDir, pbDevicePropsPos);

  return DAL_ERROR;
}
