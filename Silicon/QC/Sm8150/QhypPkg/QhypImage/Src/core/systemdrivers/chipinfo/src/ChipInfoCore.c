/**
  RCINIT entry point of the chip info driver.

  Original: 0x857317d4
**/
void
ChipInfo_Init_RCINIT (
  void
  )
{
  ChipInfo_Init ();
}

/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfoCore.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x85777028 HYP_RW */
ChipInfoCtxtType  ChipInfoCtxt;

//
// Code
//

// Original: 0x857317d8
DALResult
ChipInfo_Init (
  void
  )
{
  DalPlatformInfoSMemType   *SocInfo;
  DalPlatformInfoSMemType   *pSMem;
  uint32                    nRawChipVersion;
  ChipInfoIdType            eChipId;
  ChipInfoVersionType       nChipVersion;
  ChipInfoFamilyType        nChipFamily;
  uint32                    nRawDeviceNumber;
  uint32                    nRawDeviceFamily;
  ChipInfoQFPROMChipIdType  nQFPROMChipId;
  ChipInfoFoundryIdType     nFoundryId;
  ChipInfoSerialNumType     nChipSerial;
  ChipInfoModemType         nModemSupported;
  uint32                    nNumClusters;
  int64                     nClusterArrayOffset;
  uint32                    nClusterArraySize;
  uint32                    *chipInfoMalloc;

  if (!ChipInfoCtxt.bInitComplete) {
    SocInfo = ChipInfo_GetSocInfo ();
    pSMem   = SocInfo;
    if (SocInfo) {
      nRawChipVersion              = SocInfo->nRawChipVersion;
      eChipId                      = SocInfo->eChipId;
      nChipVersion                 = SocInfo->nChipVersion;
      ChipInfoCtxt.nRawPartNum     = SocInfo->nRawChipId;
      ChipInfoCtxt.eChipInfoId     = eChipId;
      nChipFamily                  = SocInfo->nChipFamily;
      ChipInfoCtxt.nVersion        = nChipVersion;
      ChipInfoCtxt.nRevNumber      = nRawChipVersion;
      nRawDeviceFamily             = SocInfo->nRawDeviceFamily;
      nRawDeviceNumber             = SocInfo->nRawDeviceNumber;
      ChipInfoCtxt.eFamilyId       = nChipFamily;
      nQFPROMChipId                = SocInfo->nQFPROMChipId;
      ChipInfoCtxt.nFamilyDeviceId = nRawDeviceNumber;
      nFoundryId                   = SocInfo->nFoundryId;
      nChipSerial                  = SocInfo->nChipSerial;
      ChipInfoCtxt.nRawFamilyId    = nRawDeviceFamily;
      nModemSupported              = SocInfo->nModemSupported;
      ChipInfoCtxt.eFoundryId      = nFoundryId;
      ChipInfoCtxt.nSerialNum      = nChipSerial;
      ChipInfoCtxt.nQFPROMChipId   = nQFPROMChipId;
      ChipInfoCtxt.nModemSupported = nModemSupported;
      ChipInfo_strcpy (ChipInfoCtxt.szChipIdString, SocInfo->szChipIdStr, 0x20u);
      if (pSMem->nFormat >= 0xE) {
        nNumClusters              = pSMem->nNumClusters;
        ChipInfoCtxt.nNumClusters = nNumClusters;
        if (nNumClusters) {
          nClusterArrayOffset       = pSMem->nClusterArrayOffset;
          nClusterArraySize         = 4 * nNumClusters;
          chipInfoMalloc            = (uint32 *)ChipInfo_malloc (4 * nNumClusters);
          ChipInfoCtxt.aCPUClusters = chipInfoMalloc;
          if (chipInfoMalloc) {
            ChipInfo_memcpy (chipInfoMalloc, nClusterArraySize, (char *)pSMem + nClusterArrayOffset, nClusterArraySize);
          }
        }

        ChipInfo_memcpy (
          ChipInfoCtxt.aDefectiveParts,
          0x30u,
          (char *)pSMem + pSMem->nDefectivePartsArrayOffset,
          4 * pSMem->nNumDefectiveParts
          );
      }

      ChipInfo_UnmapSMem ();
    } else {
      ChipInfo_strcpy (ChipInfoCtxt.szChipIdString, "UNKNOWN", 0x20u);
    }

    ChipInfoCtxt.bInitComplete = 1;
  }

  return 0;
}
