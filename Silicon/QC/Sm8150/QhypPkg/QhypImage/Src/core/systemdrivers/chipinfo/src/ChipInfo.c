/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfo.c (SC8180X hyp.elf, TZ.XF.5.7).

  ChipInfo queries: chip ID, version, family, foundry, serial number and
  defective parts, from the cached ChipInfo context.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define DAL_SUCCESS                       0
#define DAL_ERROR                         (-1)
#define DAL_ERROR_OUT_OF_RANGE_PARAMETER  (-100)
#define CHIPINFO_MAX_ID_LENGTH            32u

//
// Code
//

/**
  Chip version (major.minor) read at init.

  Original: 0x8573c6dc
**/
ChipInfoVersionType
ChipInfo_GetChipVersion (
  void
  )
{
  return ChipInfoCtxt.nVersion;
}

/**
  Raw revision number from the JTAG ID.

  Original: 0x8573c6ec
**/
uint32
ChipInfo_GetRawChipVersion (
  void
  )
{
  return ChipInfoCtxt.nRevNumber;
}

/**
  Chip ID, decoded from the raw part number.

  Original: 0x8573c6fc
**/
ChipInfoIdType
ChipInfo_GetChipId (
  void
  )
{
  return ChipInfoCtxt.eChipInfoId;
}

/**
  Raw part number from the JTAG ID.

  Original: 0x8573c70c
**/
uint32
ChipInfo_GetRawChipId (
  void
  )
{
  return ChipInfoCtxt.nRawPartNum;
}

/**
  Copy the chip ID name (for example "SC8180X") into szChipIdStr, at most
  nMaxLen bytes.

  Original: 0x8573c71c
**/
DALResult
ChipInfo_GetChipIdString (
  char    *szChipIdStr,
  uint32  nMaxLen
  )
{
  uint32  len;

  if (nMaxLen >= CHIPINFO_MAX_ID_LENGTH) {
    len = CHIPINFO_MAX_ID_LENGTH;
  } else {
    len = nMaxLen;
  }

  ChipInfo_strcpy (szChipIdStr, ChipInfoCtxt.szChipIdString, len);

  return DAL_SUCCESS;
}

/**
  Chip family, decoded from the raw family ID.

  Original: 0x8573c74c
**/
ChipInfoFamilyType
ChipInfo_GetChipFamily (
  void
  )
{
  return ChipInfoCtxt.eFamilyId;
}

/**
  Copy the marketing name into pszMarketingNameStr, at most nMaxlen bytes.
  As in stock, this is the chip ID string: there is no separate marketing
  name.

  Original: 0x8573c75c
**/
DALResult
ChipInfo_GetMarketingNameString (
  char    *pszMarketingNameStr,
  uint32  nMaxlen
  )
{
  uint32  nMaxLen;

  if (nMaxlen >= CHIPINFO_MAX_ID_LENGTH) {
    nMaxLen = CHIPINFO_MAX_ID_LENGTH;
  } else {
    nMaxLen = nMaxlen;
  }

  ChipInfo_strcpy (pszMarketingNameStr, ChipInfoCtxt.szChipIdString, nMaxLen);

  return DAL_SUCCESS;
}

/**
  Modem support bit mask.

  Original: 0x8573c78c
**/
ChipInfoModemType
ChipInfo_GetModemSupport (
  void
  )
{
  return ChipInfoCtxt.nModemSupported;
}

/**
  Chip serial number.

  Original: 0x8573c79c
**/
ChipInfoSerialNumType
ChipInfo_GetSerialNumber (
  void
  )
{
  return ChipInfoCtxt.nSerialNum;
}

/**
  Foundry ID.

  Original: 0x8573c7ac
**/
ChipInfoFoundryIdType
ChipInfo_GetFoundryId (
  void
  )
{
  return ChipInfoCtxt.eFoundryId;
}

/**
  Raw family ID from the TCSR SOC HW version register.

  Original: 0x8573c7bc
**/
uint32
ChipInfo_GetRawDeviceFamily (
  void
  )
{
  return ChipInfoCtxt.nRawFamilyId;
}

/**
  Raw device number within the family.

  Original: 0x8573c7cc
**/
uint32
ChipInfo_GetRawDeviceNumber (
  void
  )
{
  return ChipInfoCtxt.nFamilyDeviceId;
}

/**
  QFPROM chip ID.

  Original: 0x8573c7dc
**/
ChipInfoQFPROMChipIdType
ChipInfo_GetQFPROMChipId (
  void
  )
{
  return ChipInfoCtxt.nQFPROMChipId;
}

/**
  Fuse mask of the defective blocks of one part.

  Original: 0x8573c7ec
**/
DALResult
ChipInfo_GetDefectivePart (
  ChipInfoPartType  ePart,
  uint32            *pnMask
  )
{
  if (pnMask == NULL) {
    return DAL_ERROR;
  }

  if ((uint32)ePart > CHIPINFO_PART_SPSS) {
    return DAL_ERROR_OUT_OF_RANGE_PARAMETER;
  }

  *pnMask = ChipInfoCtxt.aDefectiveParts[ePart];
  return DAL_SUCCESS;
}

/**
  Fuse mask of the defective cores of one CPU cluster.

  Original: 0x8573c824
**/
DALResult
ChipInfo_GetDefectiveCPUs (
  uint32  nCPUCluster,
  uint32  *pnMask
  )
{
  if (pnMask == NULL) {
    return DAL_ERROR;
  }

  if (nCPUCluster >= ChipInfoCtxt.nNumClusters) {
    return DAL_ERROR_OUT_OF_RANGE_PARAMETER;
  }

  *pnMask = ChipInfoCtxt.aCPUClusters[nCPUCluster];
  return DAL_SUCCESS;
}
