/** @file
  QHYP port of core/kernel/devcfg/src/DALSysInt.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* No address: declared in the stock debug info, not placed in the image. */
DALProps  *PLATFORM_PropInfo;

/* 0x858aad00 HYP_ZI */
DALProps  *SOC_PropInfo;

/* 0x858aad10 HYP_ZI */
DALProps  *OEM_PropInfo;

/* 0x858aad18 HYP_ZI */
DEVCFG_PLATFORM_INFO  gtcsrSOCHWVersion;

//
// Code
//

// Original: 0x85726cc0
void
DevCfg_log (
  const char  *errMsg,
  ...
  )
{
}

// Original: 0x85726cdc
void
DALSYS_SOC_PropsSymLookUp (
  DEVCFG_TARGET_INFO  *pTargetInfoTableIter
  )
{
  DALProps  *i;

  if (pTargetInfoTableIter) {
    if (!SOC_PropInfo) {
      for (i = pTargetInfoTableIter->plinker_soc_seg_sym; i; ++pTargetInfoTableIter) {
        if (pTargetInfoTableIter->tcsr_soc_info == gtcsrSOCHWVersion.soc_number) {
          SOC_PropInfo = i;
        }

        i = pTargetInfoTableIter[1].plinker_soc_seg_sym;
      }
    }
  }
}

// Original: 0x85726d20
void
DALSYS_OEM_PropsSymLookUp (
  DEVCFG_TARGET_INFO  *pTargetInfoTableIter
  )
{
  DALProps  *i;

  if (pTargetInfoTableIter) {
    if (!OEM_PropInfo) {
      for (i = pTargetInfoTableIter->plinker_soc_seg_sym; i; ++pTargetInfoTableIter) {
        if (pTargetInfoTableIter->tcsr_soc_info == gtcsrSOCHWVersion.soc_number) {
          OEM_PropInfo = i;
        }

        i = pTargetInfoTableIter[1].plinker_soc_seg_sym;
      }
    }
  }
}

/**
  Latch TCSR_SOC_HW_VERSION; the DAL tables are selected by its soc_number.

  Original: 0x85726d64
**/
void
DALSYS_ReadSocHwInfo (
  void
  )
{
  memscpy (&gtcsrSOCHWVersion, 4u, ((volatile void *)0x1FC8000ULL), 4u);
}

// Original: 0x85726d80
DALProps *
DALSYS_GetPropsInfo (
  DEVCFG_PROP_INFO_TYPE  dwInfoType
  )
{
  DALProps  *result;

  if (dwInfoType == DEVCFG_PROP_INFO_OEM) {
    result = OEM_PropInfo;
    if (!OEM_PropInfo) {
      DALSYS_OEM_PropsSymLookUp (devcfg_target_soc_info_hyp);
      return OEM_PropInfo;
    }
  } else if (dwInfoType) {
    return 0;
  } else {
    result = SOC_PropInfo;
    if (!SOC_PropInfo) {
      DevCfg_Init ();
      return SOC_PropInfo;
    }
  }

  return result;
}

/**
  Latch TCSR_SOC_HW_VERSION and select the SoC and OEM property tables that
  match its soc_number.

  Original: 0x85726de0
**/
void
DevCfg_Init (
  void
  )
{
  memscpy (&gtcsrSOCHWVersion, 4u, ((volatile void *)0x1FC8000ULL), 4u);
  DALSYS_SOC_PropsSymLookUp (devcfg_target_soc_info_hyp);

  //
  // The OEM properties come from the devcfg.mbn segment the boot loader
  // places inside the hypervisor carve-out; it starts with its own
  // DEVCFG_TARGET_INFO table.
  //
  DALSYS_OEM_PropsSymLookUp ((DEVCFG_TARGET_INFO *)QHYP_DEVCFG_OEM_BASE);
}

// Original: 0x85726e20
DALProps *
DALSYS_GetDAL_Mod (
  void
  )
{
  return (DALProps *)&DAL_Mod_Info;
}

// Original: 0x85726e2c
void
DALSYS_GetPropDir (
  DALPropsDir            **pDALPropsDir,
  DEVCFG_PROP_INFO_TYPE  dwInfoType
  )
{
  DALPropsDir  **PropsInfo;

  PropsInfo = (DALPropsDir **)DALSYS_GetPropsInfo (dwInfoType);
  if (PropsInfo) {
    *pDALPropsDir = *PropsInfo;
  }
}

// Original: 0x85726e5c
const DALSYSPropStructTblType *
DALSYS_GetPropStructPtrArray (
  DALProps  *PropsInfo
  )
{
  return PropsInfo->pDALPROP_StructPtrs;
}
