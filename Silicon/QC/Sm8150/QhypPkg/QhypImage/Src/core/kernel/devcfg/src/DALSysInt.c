/** @file
  QHYP port of core/kernel/devcfg/src/DALSysInt.c (SC8180X hyp.elf, TZ.XF.5.7).

  Device configuration lookup: reads the SoC number from TCSR, picks the in-
  image SoC property table and the OEM devcfg segment, and serves the DAL
  property directory queries.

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

/**
  Logging hook of the devcfg framework; compiled out in this image.

  Original: 0x85726cc0
**/
void
DevCfg_log (
  const char  *errMsg,
  ...
  )
{
}

/**
  Select the SoC property segment matching the TCSR SoC number from the
  target table, unless one is already selected. As in stock, the walk does
  not stop at a match, so the last matching entry wins.

  Original: 0x85726cdc
**/
void
DALSYS_SOC_PropsSymLookUp (
  DEVCFG_TARGET_INFO  *pTargetInfoTableIter
  )
{
  if (pTargetInfoTableIter == NULL) {
    return;
  }

  if (SOC_PropInfo != NULL) {
    return;
  }

  for ( ; pTargetInfoTableIter->plinker_soc_seg_sym != NULL; pTargetInfoTableIter++) {
    if (pTargetInfoTableIter->tcsr_soc_info == gtcsrSOCHWVersion.soc_number) {
      SOC_PropInfo = pTargetInfoTableIter->plinker_soc_seg_sym;
    }
  }
}

/**
  Same as DALSYS_SOC_PropsSymLookUp for the OEM property segment.

  Original: 0x85726d20
**/
void
DALSYS_OEM_PropsSymLookUp (
  DEVCFG_TARGET_INFO  *pTargetInfoTableIter
  )
{
  if (pTargetInfoTableIter == NULL) {
    return;
  }

  if (OEM_PropInfo != NULL) {
    return;
  }

  for ( ; pTargetInfoTableIter->plinker_soc_seg_sym != NULL; pTargetInfoTableIter++) {
    if (pTargetInfoTableIter->tcsr_soc_info == gtcsrSOCHWVersion.soc_number) {
      OEM_PropInfo = pTargetInfoTableIter->plinker_soc_seg_sym;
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

/* In-image OEM override segment (QhypDalOem.c), resolved on first use. */
DALProps  *OEM_Override_PropInfo;

/**
  Select the in-image OEM override segment whose soc_number matches TCSR, and
  cache it. Mirrors DALSYS_OEM_PropsSymLookUp but reads the build-time
  devcfg_target_oem_info_hyp table instead of the device devcfg.mbn.

  Not a stock routine: part of the hyp_config_oem override.
**/
DALProps *
DALSYS_GetHypOemOverride (
  void
  )
{
  DEVCFG_TARGET_INFO  *pTargetInfoTableIter;

  if (OEM_Override_PropInfo != NULL) {
    return OEM_Override_PropInfo;
  }

  //
  // The override is keyed by the real TCSR soc_number, exactly like the SoC
  // and device-OEM tables. gtcsrSOCHWVersion is latched by DevCfg_Init before
  // any OEM lookup, but latch defensively in case this is the first reader.
  //
  if (gtcsrSOCHWVersion.soc_number == 0) {
    DALSYS_ReadSocHwInfo ();
  }

  for (pTargetInfoTableIter = devcfg_target_oem_info_hyp;
       pTargetInfoTableIter->plinker_soc_seg_sym != NULL;
       pTargetInfoTableIter++)
  {
    if (pTargetInfoTableIter->tcsr_soc_info == gtcsrSOCHWVersion.soc_number) {
      OEM_Override_PropInfo = pTargetInfoTableIter->plinker_soc_seg_sym;
    }
  }

  return OEM_Override_PropInfo;
}
/**
  Property segment of the given kind (SoC or OEM), looked up on first use.

  @return The segment, or NULL for any other kind.

  Original: 0x85726d80
**/
DALProps *
DALSYS_GetPropsInfo (
  DEVCFG_PROP_INFO_TYPE  dwInfoType
  )
{
  switch (dwInfoType) {
    case DEVCFG_PROP_INFO_SOC:
      if (SOC_PropInfo == NULL) {
        DevCfg_Init ();
      }

      return SOC_PropInfo;

    case DEVCFG_PROP_INFO_OEM:
      if (OEM_PropInfo == NULL) {
        DALSYS_OEM_PropsSymLookUp (devcfg_target_soc_info_hyp);
      }

      return OEM_PropInfo;

    default:
      return NULL;
  }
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

/**
  Property segment of the DAL module table (driver list).

  Original: 0x85726e20
**/
DALProps *
DALSYS_GetDAL_Mod (
  void
  )
{
  return (DALProps *)&DAL_Mod_Info;
}

/**
  Directory of the property segment of the given kind. pDALPropsDir is left
  unchanged if there is no such segment.

  Original: 0x85726e2c
**/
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

/**
  Structure pointer table of a property segment.

  Original: 0x85726e5c
**/
const DALSYSPropStructTblType *
DALSYS_GetPropStructPtrArray (
  DALProps  *PropsInfo
  )
{
  return PropsInfo->pDALPROP_StructPtrs;
}
