/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfo.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8573c6dc
ChipInfoVersionType
ChipInfo_GetChipVersion (
  void
  )
{
  return ChipInfoCtxt.nVersion;
}

// Original: 0x8573c6ec
uint32
ChipInfo_GetRawChipVersion (
  void
  )
{
  return ChipInfoCtxt.nRevNumber;
}

// Original: 0x8573c6fc
ChipInfoIdType
ChipInfo_GetChipId (
  void
  )
{
  return ChipInfoCtxt.eChipInfoId;
}

// Original: 0x8573c70c
uint32
ChipInfo_GetRawChipId (
  void
  )
{
  return ChipInfoCtxt.nRawPartNum;
}

// Original: 0x8573c71c
DALResult
ChipInfo_GetChipIdString (
  char    *szChipIdStr,
  uint32  nMaxLen
  )
{
  uint32  len;

  if (nMaxLen >= 0x20) {
    len = 32;
  } else {
    len = nMaxLen;
  }

  ChipInfo_strcpy (szChipIdStr, ChipInfoCtxt.szChipIdString, len);
  return 0;
}

// Original: 0x8573c74c
ChipInfoFamilyType
ChipInfo_GetChipFamily (
  void
  )
{
  return ChipInfoCtxt.eFamilyId;
}

// Original: 0x8573c75c
DALResult
ChipInfo_GetMarketingNameString (
  char    *pszMarketingNameStr,
  uint32  nMaxlen
  )
{
  uint32  nMaxLen;

  if (nMaxlen >= 0x20) {
    nMaxLen = 32;
  } else {
    nMaxLen = nMaxlen;
  }

  ChipInfo_strcpy (pszMarketingNameStr, ChipInfoCtxt.szChipIdString, nMaxLen);
  return 0;
}

// Original: 0x8573c78c
ChipInfoModemType
ChipInfo_GetModemSupport (
  void
  )
{
  return ChipInfoCtxt.nModemSupported;
}

// Original: 0x8573c79c
ChipInfoSerialNumType
ChipInfo_GetSerialNumber (
  void
  )
{
  return ChipInfoCtxt.nSerialNum;
}

// Original: 0x8573c7ac
ChipInfoFoundryIdType
ChipInfo_GetFoundryId (
  void
  )
{
  return ChipInfoCtxt.eFoundryId;
}

// Original: 0x8573c7bc
uint32
ChipInfo_GetRawDeviceFamily (
  void
  )
{
  return ChipInfoCtxt.nRawFamilyId;
}

// Original: 0x8573c7cc
uint32
ChipInfo_GetRawDeviceNumber (
  void
  )
{
  return ChipInfoCtxt.nFamilyDeviceId;
}

// Original: 0x8573c7dc
ChipInfoQFPROMChipIdType
ChipInfo_GetQFPROMChipId (
  void
  )
{
  return ChipInfoCtxt.nQFPROMChipId;
}

// Original: 0x8573c7ec
DALResult
ChipInfo_GetDefectivePart (
  ChipInfoPartType  ePart,
  uint32            *pnMask
  )
{
  if (!pnMask) {
    return -1;
  }

  if ((uint32)ePart > CHIPINFO_PART_SPSS) {
    return -100;
  }

  *pnMask = ChipInfoCtxt.aDefectiveParts[ePart];
  return 0;
}

// Original: 0x8573c824
DALResult
ChipInfo_GetDefectiveCPUs (
  uint32  nCPUCluster,
  uint32  *pnMask
  )
{
  if (!pnMask) {
    return -1;
  }

  if (ChipInfoCtxt.nNumClusters <= nCPUCluster) {
    return -100;
  }

  *pnMask = ChipInfoCtxt.aCPUClusters[nCPUCluster];
  return 0;
}
