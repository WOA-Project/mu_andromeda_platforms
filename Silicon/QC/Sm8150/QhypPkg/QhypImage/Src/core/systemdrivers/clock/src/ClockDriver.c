/** @file
  QHYP port of core/systemdrivers/clock/src/ClockDriver.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static DALResult
Clock_EnableSource (
  ClockSource  *pSource
  );

static DALResult
Clock_DisableSource (
  ClockSource  *pSource
  );

static DALResult
Clock_EnableClockGroupInternal (
  ClockGroup  *pGroup
  );

static DALResult
Clock_DisableClockGroupInternal (
  ClockGroup  *pGroup
  );

//
// Data
//
static ClockDrvCtxtType  ClockDrvCtxt;
static tzbsp_mutex_t     ClockMutex;

/* 0x857718c0 HYP_RW */
static ClockDrvCtxtType  ClockDrvCtxt = {
  .pBSP          = &ClockTZBSPConfig,
  .aVoltageVotes = {
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF,
    CLOCK_VREG_LEVEL_OFF
  },
  .eMinLevel = CLOCK_VREG_LEVEL_OFF,
  .CXCmdSet  = {
    .set          = RPMH_SET_ACTIVE,
    .num_commands = 2,
    .commands     = {
      { .completion= 1 },   { .completion = 1 }
    }
  }
};

/* 0x858bed00 HYP_ZI */
static tzbsp_mutex_t  ClockMutex;

//
// Code
//

// Original: 0x857319e0
boolean
Clock_IsBSPSupported (
  const ClockHWVersionType  *pHWVersion
  )
{
  uint32               value;
  uint32               value2;
  ChipInfoVersionType  ChipVersion;

  if (pHWVersion) {
    value               = pHWVersion->Min.nMinor | (pHWVersion->Min.nMajor << 16);
    value2              = pHWVersion->Max.nMinor | (pHWVersion->Max.nMajor << 16);
    LOBYTE (pHWVersion) = !(value2 | value) || (ChipVersion = ChipInfo_GetChipVersion (), ChipVersion >= value) && ChipVersion < value2;
  }

  return (uint8)pHWVersion;
}

// Original: 0x85731a3c
DALResult
Clock_EnableClockDomain (
  ClockDomain  *pDomain
  )
{
  uint32       nReferenceCount;
  ClockSource  *pSource;

  if (pDomain) {
    nReferenceCount          = pDomain->nReferenceCount;
    pDomain->nReferenceCount = nReferenceCount + 1;
    if (nReferenceCount) {
      LODWORD (pSource) = 0;
    } else {
      pSource = pDomain->pSource;
      if (pSource) {
        Clock_EnableSource (pSource);
        LODWORD (pSource) = 0;
      }
    }
  } else {
    LODWORD (pSource) = -1;
  }

  return (int)pSource;
}

// Original: 0x85731a80
DALResult
Clock_EnableSource (
  ClockSource  *pSource
  )
{
  ClockSource  *pSource2;
  uint32       nReferenceCount;

  if (!pSource) {
    return -1;
  }

  pSource2 = pSource->pSource;
  if (pSource2) {
    if (Clock_EnableSource (pSource2)) {
      return -1;
    }
  }

  nReferenceCount          = pSource->nReferenceCount;
  pSource->nReferenceCount = nReferenceCount + 1;
  if (!nReferenceCount && !pSource->pRPM) {
    HAL_clk_EnableSource (&pSource->HALSource);
  }

  return 0;
}

// Original: 0x85731adc
DALResult
Clock_DisableClockDomain (
  ClockDomain  *pDomain
  )
{
  uint32       nReferenceCount;
  uint32       value;
  ClockSource  *pSource;

  if (pDomain) {
    nReferenceCount = pDomain->nReferenceCount;
    if (!nReferenceCount || (value = nReferenceCount - 1, ((pDomain->nReferenceCount = value) != 0))) {
      LODWORD (pSource) = 0;
    } else {
      pSource = pDomain->pSource;
      if (pSource) {
        Clock_DisableSource (pSource);
        LODWORD (pSource) = 0;
      }
    }
  } else {
    LODWORD (pSource) = -1;
  }

  return (int)pSource;
}

// Original: 0x85731b24
DALResult
Clock_DisableSource (
  ClockSource  *pSource
  )
{
  uint32  nReferenceCount;
  uint32  nReferenceCount2;

  do {
    if (!pSource) {
      break;
    }

    nReferenceCount = pSource->nReferenceCount;
    if (nReferenceCount) {
      nReferenceCount2         = nReferenceCount - 1;
      pSource->nReferenceCount = nReferenceCount2;
      if (!nReferenceCount2 && !pSource->pRPM) {
        HAL_clk_DisableSource (&pSource->HALSource);
      }
    }

    pSource = pSource->pSource;
  } while (pSource);

  return 0; // stock leaves w0 unspecified; callers ignore the result
}

// Original: 0x85731b70
void
Clock_WriteRegRegion (
  ClockRegRegionType  *pRegRegion
  )
{
  const uint32  *aValues;
  uint32        value;
  uintnt        nBaseAddr;
  uint32        value2;
  uint32        value3;

  if (pRegRegion->nValues) {
    aValues   = pRegRegion->aValues;
    value     = 0;
    nBaseAddr = pRegRegion->nBaseAddr;
    value2    = 0;
    do {
      value3                         = aValues[value2++];
      *(_DWORD *)(nBaseAddr + value) = value3;
      value                         += 4;
    } while (value2 < pRegRegion->nValues);
  }
}

// Original: 0x85731ba8
DALResult
Clock_Init (
  void
  )
{
  DALResult  result;

  if (ClockDrvCtxt.bInitialized) {
    return 0;
  }

  spinlock_init (&ClockMutex);
  result = Clock_InitImage (&ClockDrvCtxt);
  if (result) {
    return -1;
  }

  ClockDrvCtxt.bInitialized = 1;
  return result;
}

// Original: 0x85731c08
DALResult
Clock_TZInitDone (
  void
  )
{
  DALResult  result;

  if (ClockDrvCtxt.bTZInitDone) {
    return 0;
  }

  result = Clock_PostInitImage (&ClockDrvCtxt);
  if (result) {
    return -1;
  }

  ClockDrvCtxt.bTZInitDone = 1;
  return result;
}

// Original: 0x85731c5c
DALResult
Clock_GetClockId (
  const char  *szName,
  ClockId     *pnID
  )
{
  DALResult  result;
  Clock      *aClocks;
  uint8      *b;
  uint8      *ptr;

  result = -1;
  if (szName && pnID) {
    aClocks = ClockDrvCtxt.pBSP->aClocks;
    if (aClocks) {
      b = (uint8 *)aClocks->szName;
      if (aClocks->szName) {
        while (1) {
          result = strcmp (szName, b);
          if (!result) {
            break;
          }

          ptr = (uint8 *)aClocks[1].szName;
          ++aClocks;
          b = ptr;
          if (!ptr) {
            goto LABEL_7;
          }
        }

        *pnID = aClocks;
      } else {
LABEL_7:
        *pnID = 0;
        return -1;
      }
    } else {
      return -1;
    }
  }

  return result;
}

// Original: 0x85731cd8
DALResult
Clock_EnableClock (
  ClockId  nID
  )
{
  uint32_t               prevState;
  int                    value;
  HAL_clk_ClockDescType  *pClock;
  int64                  pPowerDomain;
  int                    value2;

  if (nID) {
    prevState = int_mask_at_cpu (0xDu);
    spinlock_obtain (&ClockMutex);
    value                 = *((_DWORD *)nID + 12);
    *((_DWORD *)nID + 12) = value + 1;
    if (  value
       || (  (Clock_EnableClockDomain (*((ClockDomain **)nID + 4)),
              pClock = (HAL_clk_ClockDescType *)((char *)nID + 8),
              HAL_clk_EnableClock ((HAL_clk_ClockDescType *)((char *)nID + 8)),
              ((pPowerDomain = *((_QWORD *)nID + 5)) == 0))
          || (value2 = *(_DWORD *)(pPowerDomain + 16), *(_DWORD *)(pPowerDomain + 16) = value2 + 1, value2)
          || (HAL_clk_EnablePowerDomain ((HAL_clk_PowerDomainDescType *)pPowerDomain),
              HAL_clk_WaitForPowerDomainOn ((HAL_clk_PowerDomainDescType *)pPowerDomain)))
       && HAL_clk_WaitForClockOn (pClock))
    {
      spinlock_release (&ClockMutex);
      int_restore_at_cpu (prevState);
      return 0;
    }

    spinlock_release (&ClockMutex);
    int_restore_at_cpu (prevState);
  }

  return -1;
}

// Original: 0x85731db0
DALResult
Clock_DisableClock (
  ClockId  nID
  )
{
  uint32_t  intMaskAtCpu;
  int       value;
  int       value2;
  int64     pPowerDomain;
  int       value3;
  int       value4;

  if (!nID) {
    return -1;
  }

  intMaskAtCpu = int_mask_at_cpu (0xDu);
  spinlock_obtain (&ClockMutex);
  value = *((_DWORD *)nID + 12);
  if (value) {
    value2                = value - 1;
    *((_DWORD *)nID + 12) = value2;
    if (!value2) {
      HAL_clk_DisableClock ((HAL_clk_ClockDescType *)((char *)nID + 8));
      Clock_DisableClockDomain (*((ClockDomain **)nID + 4));
      pPowerDomain = *((_QWORD *)nID + 5);
      if (pPowerDomain) {
        value3 = *(_DWORD *)(pPowerDomain + 16);
        if (value3) {
          value4                         = value3 - 1;
          *(_DWORD *)(pPowerDomain + 16) = value4;
          if (!value4) {
            HAL_clk_DisablePowerDomain ((HAL_clk_PowerDomainDescType *)pPowerDomain);
          }
        }
      }
    }
  }

  spinlock_release (&ClockMutex);
  int_restore_at_cpu (intMaskAtCpu);
  return 0;
}

// Original: 0x85731e4c
DALResult
Clock_IsClockOn (
  ClockId  nID,
  boolean  *bOn
  )
{
  DALResult  result;
  boolean    clkIsClockOn;

  result = -1;
  if (nID) {
    if (bOn) {
      clkIsClockOn = HAL_clk_IsClockOn ((HAL_clk_ClockDescType *)((char *)nID + 8)) != 0;
      *bOn         = clkIsClockOn;
      return 0;
    }
  }

  return result;
}

// Original: 0x85731e90
DALResult
Clock_IsClockPowerDomainOn (
  ClockId  nID,
  boolean  *bOn
  )
{
  DALResult                    result;
  HAL_clk_PowerDomainDescType  *pClock;
  int                          IsPowerDomainOn;

  result = -1;
  if (nID && bOn) {
    pClock = (HAL_clk_PowerDomainDescType *)*((_QWORD *)nID + 5);
    if (!pClock || ((IsPowerDomainOn = HAL_clk_IsPowerDomainOn (pClock)) != 0)) {
      IsPowerDomainOn = 1;
    }

    *bOn = IsPowerDomainOn;
    return 0;
  }

  return result;
}

// Original: 0x85731edc
DALResult
Clock_SetClockFrequency (
  ClockId  nID,
  uint32   nMinFreqKHz,
  uint32   *pnResultKHz
  )
{
  int64        pDomain;
  uint32       *ptr;
  int          value;
  uint32       value2;
  uint32       value3 = 0;
  uint32       value4;
  uint32_t     intMaskAtCpu;
  ClockSource  *pSource;
  ClockSource  *pNewSource;
  uint32       value5;

  if (!nID) {
    return -1;
  }

  pDomain = *((_QWORD *)nID + 4);
  if (!pDomain) {
    return -1;
  }

  ptr = *(uint32 **)(pDomain + 24);
  if (!ptr || !*ptr) {
    return -1;
  }

  value  = -1;
  value2 = 1000 * nMinFreqKHz;
  do {
    if (Clock_IsBSPSupported ((const ClockHWVersionType *)ptr + 5)) {
      value3 = *ptr;
      if ((*ptr >= value2) && (((*(_BYTE *)(pDomain + 58) & 0x80) == 0) || (*((uint8 *)ptr + 14) != 255))) {
        break;
      }
    }

    value4 = ptr[6];
    ptr   += 6;
  } while (value4);

  if (!value3 || (ptr[1] > 4)) {
    return -1;
  }

  if (pnResultKHz) {
    *pnResultKHz = value3 / 0x3E8;
  }

  if (*(uint32 **)(pDomain + 32) != ptr) {
    intMaskAtCpu = int_mask_at_cpu (0xDu);
    spinlock_obtain (&ClockMutex);
    pSource = &ClockDrvCtxt.pBSP->aSources[ptr[1]];
    if (*(_DWORD *)(pDomain + 48) && (pSource != *(ClockSource **)(pDomain + 40))) {
      Clock_EnableSource (pSource);
    }

    if ((*(_BYTE *)(pDomain + 58) & 0x80) == 0) {
      HAL_clk_ConfigClockMux ((HAL_clk_ClockDomainDescType *)pDomain, (const HAL_clk_ClockMuxConfigType *)(ptr + 1));
    }

    if (*(_DWORD *)(pDomain + 48)) {
      pNewSource = *(ClockSource **)(pDomain + 40);
      if (pSource != pNewSource) {
        if (pNewSource) {
          Clock_DisableSource (pNewSource);
        }
      }
    }

    value5                    = ptr[4];
    *(_QWORD *)(pDomain + 32) = ptr;
    *(_QWORD *)(pDomain + 40) = pSource;
    *(_DWORD *)(pDomain + 52) = value5;
    spinlock_release (&ClockMutex);
    int_restore_at_cpu (intMaskAtCpu);
  }

  return 0;
}

// Original: 0x85732054
DALResult
Clock_EnableClockGroup (
  ClockGroupType  eGroup
  )
{
  ClockGroup  *aClockGroups;
  ClockGroup  *pGroup;
  int64       value;
  uint32_t    prevState;
  ClockGroup  *pGroup2;
  uint32      nReferenceCount;

  if ((uint32)eGroup <= CLOCK_GROUP_INIT_SSC) {
    aClockGroups = ClockDrvCtxt.pBSP->aClockGroups;
    if (aClockGroups) {
      pGroup = &aClockGroups[eGroup];
      if (pGroup->aClocks) {
        value     = (uint32)eGroup;
        prevState = int_mask_at_cpu (0xDu);
        spinlock_obtain (&ClockMutex);
        pGroup2                  = &aClockGroups[value];
        nReferenceCount          = pGroup2->nReferenceCount;
        pGroup2->nReferenceCount = nReferenceCount + 1;
        if (nReferenceCount || !Clock_EnableClockGroupInternal (pGroup)) {
          spinlock_release (&ClockMutex);
          int_restore_at_cpu (prevState);
          return 0;
        }

        spinlock_release (&ClockMutex);
        int_restore_at_cpu (prevState);
      }
    }
  }

  return -1;
}

// Original: 0x85732114
DALResult
Clock_EnableClockGroupInternal (
  ClockGroup  *pGroup
  )
{
  ChipInfoFamilyType           ChipFamily;
  HAL_clk_ClockDescType        *aAccessClocks;
  ChipInfoFamilyType           chipInfoFamily;
  uintnt                       nCBCRAddr;
  HAL_clk_ClockDescType        *pClock;
  DALResult                    ret;
  HAL_clk_PowerDomainDescType  *aPowerDomains;
  uintnt                       nGDSCRAddr;
  uint32                       i;
  uintnt                       value;
  HAL_clk_PowerDomainDescType  *pPD;
  int                          value2;
  uintnt                       value3;
  HAL_clk_ClockDescType        *aClocks;
  uintnt                       value4;
  uint32                       j;
  uintnt                       value5;
  HAL_clk_ClockDescType        *pClock2;
  uintnt                       value6;
  ClockVersionedGroup          *aVersionedGroups;
  ChipInfoFamilyType           eChipFamily;
  ClockGroup                   *pVersionedGroup;
  ChipInfoFamilyType           aClocks2;

  ChipFamily     = ChipInfo_GetChipFamily ();
  aAccessClocks  = pGroup->aAccessClocks;
  chipInfoFamily = ChipFamily;
  if (aAccessClocks) {
    nCBCRAddr             = aAccessClocks->nCBCRAddr;
    pGroup->nAccessClocks = 0;
    if (nCBCRAddr) {
      pGroup->nAccessClocks = 1;
      HAL_clk_EnableClock (aAccessClocks);
      if (!HAL_clk_WaitForClockOn (aAccessClocks)) {
        return -1;
      }

      pClock = aAccessClocks + 1;
      ret    = -1;
      while (pClock->nCBCRAddr) {
        ++pGroup->nAccessClocks;
        HAL_clk_EnableClock (pClock);
        if (!HAL_clk_WaitForClockOn (pClock++)) {
          return ret;
        }
      }
    }
  }

  aPowerDomains = pGroup->aPowerDomains;
  if (!aPowerDomains) {
    goto LABEL_17;
  }

  nGDSCRAddr            = aPowerDomains->nGDSCRAddr;
  pGroup->nPowerDomains = 0;
  if (!nGDSCRAddr) {
    goto LABEL_17;
  }

  for (i = 1; ; i = pGroup->nPowerDomains + 1) {
    pGroup->nPowerDomains = i;
    HAL_clk_EnablePowerDomain (aPowerDomains);
    value = aPowerDomains[1].nGDSCRAddr;
    ++aPowerDomains;
    if (!value) {
      break;
    }
  }

  pPD = pGroup->aPowerDomains;
  if (pPD->nGDSCRAddr) {
    value2 = 0;
    do {
      value2 = (uint8)value2 | (HAL_clk_WaitForPowerDomainOn (pPD) == 0);
      value3 = pPD[1].nGDSCRAddr;
      ++pPD;
    } while (value3);
  } else {
LABEL_17:
    value2 = 0;
  }

  aClocks         = pGroup->aClocks;
  value4          = pGroup->aClocks->nCBCRAddr;
  pGroup->nClocks = 0;
  if (value4) {
    for (j = 1; ; j = pGroup->nClocks + 1) {
      pGroup->nClocks = j;
      HAL_clk_EnableClock (aClocks);
      value5 = aClocks[1].nCBCRAddr;
      ++aClocks;
      if (!value5) {
        break;
      }
    }

    pClock2 = pGroup->aClocks;
    if (pGroup->aClocks->nCBCRAddr) {
      do {
        value2 = (HAL_clk_WaitForClockOn (pClock2) == 0) | (uint8)value2;
        value6 = pClock2[1].nCBCRAddr;
        ++pClock2;
      } while (value6);
    }
  }

  if (value2) {
    return -1;
  }

  aVersionedGroups = pGroup->aVersionedGroups;
  if (!aVersionedGroups) {
    return 0;
  }

  eChipFamily = aVersionedGroups->eChipFamily;
  if (aVersionedGroups->eChipFamily == CHIPINFO_FAMILY_UNKNOWN) {
    return 0;
  }

  pVersionedGroup = (ClockGroup *)&aVersionedGroups[1];
  ret             = -1;
  while (eChipFamily != chipInfoFamily || !Clock_EnableClockGroupInternal (pVersionedGroup - 1)) {
    aClocks2        = (ChipInfoFamilyType)pVersionedGroup->aClocks;
    pVersionedGroup = (ClockGroup *)((char *)pVersionedGroup + 88);
    eChipFamily     = aClocks2;
    if (aClocks2 == CHIPINFO_FAMILY_UNKNOWN) {
      return 0;
    }
  }

  return ret;
}

// Original: 0x857322c8
DALResult
Clock_DisableClockGroup (
  ClockGroupType  eGroup
  )
{
  ClockGroup  *aClockGroups;
  ClockGroup  *pGroup;
  int64       value;
  uint32_t    intMaskAtCpu;
  ClockGroup  *pGroup2;
  uint32      *p_nReferenceCount;
  uint32      value2;
  uint32      nReferenceCount;
  uint32      value3;

  if ((uint32)eGroup > CLOCK_GROUP_INIT_SSC) {
    return -1;
  }

  aClockGroups = ClockDrvCtxt.pBSP->aClockGroups;
  if (!aClockGroups) {
    return -1;
  }

  pGroup = &aClockGroups[eGroup];
  if (!pGroup->aClocks) {
    return -1;
  }

  value        = (uint32)eGroup;
  intMaskAtCpu = int_mask_at_cpu (0xDu);
  spinlock_obtain (&ClockMutex);
  pGroup2           = &aClockGroups[value];
  nReferenceCount   = pGroup2->nReferenceCount;
  p_nReferenceCount = &pGroup2->nReferenceCount;
  value2            = nReferenceCount;
  if (nReferenceCount) {
    value3             = value2 - 1;
    *p_nReferenceCount = value3;
    if (!value3) {
      Clock_DisableClockGroupInternal (pGroup);
    }
  }

  spinlock_release (&ClockMutex);
  int_restore_at_cpu (intMaskAtCpu);
  return 0;
}

// Original: 0x85732374
DALResult
Clock_DisableClockGroupInternal (
  ClockGroup  *pGroup
  )
{
  ChipInfoFamilyType           ChipFamily;
  ClockVersionedGroup          *aVersionedGroups;
  ChipInfoFamilyType           chipInfoFamily;
  ChipInfoFamilyType           eChipFamily;
  ClockGroup                   *pVersionedGroup;
  ChipInfoFamilyType           aClocks;
  HAL_clk_ClockDescType        *pClock;
  HAL_clk_ClockDescType        *i;
  HAL_clk_PowerDomainDescType  *aPowerDomains;
  HAL_clk_PowerDomainDescType  *j;
  HAL_clk_ClockDescType        *aAccessClocks;
  HAL_clk_ClockDescType        *k;

  ChipFamily       = ChipInfo_GetChipFamily ();
  aVersionedGroups = pGroup->aVersionedGroups;
  chipInfoFamily   = ChipFamily;
  if (aVersionedGroups) {
    eChipFamily = aVersionedGroups->eChipFamily;
    if (aVersionedGroups->eChipFamily) {
      pVersionedGroup = (ClockGroup *)&aVersionedGroups[1];
      do {
        if (eChipFamily == chipInfoFamily) {
          Clock_DisableClockGroupInternal (pVersionedGroup - 1);
        }

        aClocks         = (ChipInfoFamilyType)pVersionedGroup->aClocks;
        pVersionedGroup = (ClockGroup *)((char *)pVersionedGroup + 88);
        eChipFamily     = aClocks;
      } while (aClocks);
    }
  }

  pClock = pGroup->aClocks;
  for (i = &pGroup->aClocks[pGroup->nClocks - 1]; i >= pClock; --i) {
    if (!i->bPrevEnabled) {
      HAL_clk_DisableClock (i);
      pClock = pGroup->aClocks;
    }
  }

  aPowerDomains = pGroup->aPowerDomains;
  if (aPowerDomains) {
    for (j = &aPowerDomains[pGroup->nPowerDomains - 1]; j >= aPowerDomains; --j) {
      if (!j->bPrevEnabled) {
        HAL_clk_DisablePowerDomain (j);
        aPowerDomains = pGroup->aPowerDomains;
      }
    }
  }

  aAccessClocks = pGroup->aAccessClocks;
  if (aAccessClocks) {
    for (k = &aAccessClocks[pGroup->nAccessClocks - 1]; k >= aAccessClocks; --k) {
      if (!k->bPrevEnabled) {
        HAL_clk_DisableClock (k);
        aAccessClocks = pGroup->aAccessClocks;
      }
    }
  }

  return 0; // stock leaves w0 unspecified; callers ignore the result
}
