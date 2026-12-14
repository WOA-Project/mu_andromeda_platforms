/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfoCore.c (SC8180X hyp.elf, TZ.XF.5.7).

  ChipInfo initialization: fills the ChipInfo context from SMEM socinfo.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define DAL_SUCCESS                  0
#define CHIPINFO_MAX_ID_LENGTH       32u
#define SOCINFO_FORMAT_CPU_CLUSTERS  14u

//
// Data
//

/* 0x85777028 HYP_RW */
ChipInfoCtxtType  ChipInfoCtxt;

//
// Code
//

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

/**
  Fill the chip information context from the SoC information in shared
  memory, once. Without it the chip is reported as "UNKNOWN".

  @return DAL_SUCCESS.

  Original: 0x857317d8
**/
DALResult
ChipInfo_Init (
  void
  )
{
  DalPlatformInfoSMemType  *pSMem;
  uint32                   nClusterArraySize;
  uint32                   *aCPUClusters;
  uint32                   *aDefectiveParts;

  if (ChipInfoCtxt.bInitComplete) {
    return DAL_SUCCESS;
  }

  pSMem = ChipInfo_GetSocInfo ();
  if (pSMem != NULL) {
    ChipInfoCtxt.nRawPartNum     = pSMem->nRawChipId;
    ChipInfoCtxt.eChipInfoId     = pSMem->eChipId;
    ChipInfoCtxt.nVersion        = pSMem->nChipVersion;
    ChipInfoCtxt.nRevNumber      = pSMem->nRawChipVersion;
    ChipInfoCtxt.eFamilyId       = pSMem->nChipFamily;
    ChipInfoCtxt.nFamilyDeviceId = pSMem->nRawDeviceNumber;
    ChipInfoCtxt.nRawFamilyId    = pSMem->nRawDeviceFamily;
    ChipInfoCtxt.eFoundryId      = pSMem->nFoundryId;
    ChipInfoCtxt.nSerialNum      = pSMem->nChipSerial;
    ChipInfoCtxt.nQFPROMChipId   = pSMem->nQFPROMChipId;
    ChipInfoCtxt.nModemSupported = pSMem->nModemSupported;
    ChipInfo_strcpy (ChipInfoCtxt.szChipIdString, pSMem->szChipIdStr, CHIPINFO_MAX_ID_LENGTH);

    //
    // CPU cluster and defective part arrays exist from format 14 on.
    //
    if (pSMem->nFormat >= SOCINFO_FORMAT_CPU_CLUSTERS) {
      ChipInfoCtxt.nNumClusters = pSMem->nNumClusters;
      if (ChipInfoCtxt.nNumClusters != 0) {
        aCPUClusters              = (uint32 *)((uint8 *)pSMem + pSMem->nClusterArrayOffset);
        nClusterArraySize         = ChipInfoCtxt.nNumClusters * sizeof (uint32);
        ChipInfoCtxt.aCPUClusters = (uint32 *)ChipInfo_malloc (nClusterArraySize);
        if (ChipInfoCtxt.aCPUClusters != NULL) {
          ChipInfo_memcpy (ChipInfoCtxt.aCPUClusters, nClusterArraySize, aCPUClusters, nClusterArraySize);
        }
      }

      aDefectiveParts = (uint32 *)((uint8 *)pSMem + pSMem->nDefectivePartsArrayOffset);
      ChipInfo_memcpy (
        ChipInfoCtxt.aDefectiveParts,
        sizeof (ChipInfoCtxt.aDefectiveParts),
        aDefectiveParts,
        pSMem->nNumDefectiveParts * sizeof (uint32)
        );
    }

    ChipInfo_UnmapSMem ();
  } else {
    ChipInfo_strcpy (ChipInfoCtxt.szChipIdString, "UNKNOWN", CHIPINFO_MAX_ID_LENGTH);
  }

  ChipInfoCtxt.bInitComplete = TRUE;

  return DAL_SUCCESS;
}
