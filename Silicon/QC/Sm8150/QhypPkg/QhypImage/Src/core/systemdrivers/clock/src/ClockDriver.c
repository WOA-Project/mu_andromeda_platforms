/** @file
  QHYP port of core/systemdrivers/clock/src/ClockDriver.c (SC8180X hyp.elf, TZ.XF.5.7).

  Clock driver: enable / disable of clocks, clock groups, domains, sources and
  power domains with reference counting, and frequency setting.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0
#define DAL_ERROR    (-1)

//
// ClockDomain.nFlags: the domain's mux is driven by DFS hardware.
//
#define CLOCK_FLAG_DOMAIN_DFS_CONTROLLED  0x00800000u

//
// HAL_clk_ClockMuxConfigType.nDFSIdx of a configuration with no DFS level.
//
#define HAL_CLK_DFS_INDEX_NONE  0xFFu

//
// Interrupt types masked by tzbsp_mutex_lock_irq (tzbsp_sys.h).
//
#define TZBSP_MUTEX_IRQ_INT_TYPES  0xDu

//
// ChipInfo version encoding: major in [31:16], minor in [15:0].
//
#define CHIPINFO_VERSION(major, minor)  (((uint32)(major) << 16) | (uint32)(minor))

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

/**
  Whether the running chip version is in [Min, Max). An all-zero range
  matches every version.

  Original: 0x857319e0
**/
boolean
Clock_IsBSPSupported (
  const ClockHWVersionType  *pHWVersion
  )
{
  uint32  nHWMinVersion;
  uint32  nHWMaxVersion;
  uint32  nHWVersion;

  if (pHWVersion == NULL) {
    return FALSE;
  }

  nHWMinVersion = CHIPINFO_VERSION (pHWVersion->Min.nMajor, pHWVersion->Min.nMinor);
  nHWMaxVersion = CHIPINFO_VERSION (pHWVersion->Max.nMajor, pHWVersion->Max.nMinor);

  if ((nHWMinVersion == 0) && (nHWMaxVersion == 0)) {
    return TRUE;
  }

  nHWVersion = ChipInfo_GetChipVersion ();
  if ((nHWVersion >= nHWMinVersion) && (nHWVersion < nHWMaxVersion)) {
    return TRUE;
  }

  return FALSE;
}

/**
  Take a reference on a clock domain, enabling its source on the first one.

  Original: 0x85731a3c
**/
DALResult
Clock_EnableClockDomain (
  ClockDomain  *pDomain
  )
{
  if (pDomain == NULL) {
    return DAL_ERROR;
  }

  if (pDomain->nReferenceCount++ == 0) {
    if (pDomain->pSource != NULL) {
      Clock_EnableSource (pDomain->pSource);
    }
  }

  return DAL_SUCCESS;
}

/**
  Take a reference on a source (and, first, on its parent), enabling it on
  the first one unless an RPM resource controls it.

  Original: 0x85731a80
**/
static DALResult
Clock_EnableSource (
  ClockSource  *pSource
  )
{
  if (pSource == NULL) {
    return DAL_ERROR;
  }

  if (pSource->pSource != NULL) {
    if (Clock_EnableSource (pSource->pSource) != DAL_SUCCESS) {
      return DAL_ERROR;
    }
  }

  if (pSource->nReferenceCount++ == 0) {
    if (pSource->pRPM == NULL) {
      HAL_clk_EnableSource (&pSource->HALSource);
    }
  }

  return DAL_SUCCESS;
}

/**
  Drop a reference on a clock domain, disabling its source on the last one.

  Original: 0x85731adc
**/
DALResult
Clock_DisableClockDomain (
  ClockDomain  *pDomain
  )
{
  if (pDomain == NULL) {
    return DAL_ERROR;
  }

  if (pDomain->nReferenceCount > 0) {
    pDomain->nReferenceCount--;

    if ((pDomain->nReferenceCount == 0) && (pDomain->pSource != NULL)) {
      Clock_DisableSource (pDomain->pSource);
    }
  }

  return DAL_SUCCESS;
}

/**
  Drop a reference on a source and then on its parent, disabling it on the
  last one unless an RPM resource controls it. Stock turned the recursion
  into a loop and dropped the unused return value.

  Original: 0x85731b24
**/
static DALResult
Clock_DisableSource (
  ClockSource  *pSource
  )
{
  if (pSource == NULL) {
    return DAL_ERROR;
  }

  if (pSource->nReferenceCount > 0) {
    pSource->nReferenceCount--;

    if ((pSource->nReferenceCount == 0) && (pSource->pRPM == NULL)) {
      HAL_clk_DisableSource (&pSource->HALSource);
    }
  }

  if (pSource->pSource != NULL) {
    Clock_DisableSource (pSource->pSource);
  }

  return DAL_SUCCESS;
}

/**
  Write a block of consecutive registers.

  Original: 0x85731b70
**/
void
Clock_WriteRegRegion (
  ClockRegRegionType  *pRegRegion
  )
{
  uint32  i;

  for (i = 0; i < pRegRegion->nValues; i++) {
    *(volatile uint32 *)(pRegRegion->nBaseAddr + (uint32)(i * sizeof (uint32))) = pRegRegion->aValues[i];
  }
}

/**
  Original: 0x85731ba8
**/
DALResult
Clock_Init (
  void
  )
{
  if (ClockDrvCtxt.bInitialized) {
    return DAL_SUCCESS;
  }

  spinlock_init (&ClockMutex);

  if (Clock_InitImage (&ClockDrvCtxt) != DAL_SUCCESS) {
    return DAL_ERROR;
  }

  ClockDrvCtxt.bInitialized = TRUE;

  return DAL_SUCCESS;
}

/**
  Original: 0x85731c08
**/
DALResult
Clock_TZInitDone (
  void
  )
{
  if (ClockDrvCtxt.bTZInitDone) {
    return DAL_SUCCESS;
  }

  if (Clock_PostInitImage (&ClockDrvCtxt) != DAL_SUCCESS) {
    return DAL_ERROR;
  }

  ClockDrvCtxt.bTZInitDone = TRUE;

  return DAL_SUCCESS;
}

/**
  Look a clock up by name.

  Original: 0x85731c5c
**/
DALResult
Clock_GetClockId (
  const char  *szName,
  ClockId     *pnID
  )
{
  Clock  *pClock;

  if ((szName == NULL) || (pnID == NULL)) {
    return DAL_ERROR;
  }

  if (ClockDrvCtxt.pBSP->aClocks == NULL) {
    return DAL_ERROR;
  }

  for (pClock = ClockDrvCtxt.pBSP->aClocks; pClock->szName != NULL; pClock++) {
    if (strcmp (szName, pClock->szName) == 0) {
      *pnID = (ClockId)pClock;
      return DAL_SUCCESS;
    }
  }

  *pnID = (ClockId)NULL;

  return DAL_ERROR;
}

/**
  Mask interrupts and take a TZBSP mutex.

  Inlined in stock (no symbol); from ssg/api/securemsm/platform/arch/legacy/
  tzbsp_sys.h.
**/
static inline __attribute__ ((always_inline)) void
tzbsp_mutex_lock_irq (
  tzbsp_mutex_t  *mutex,
  uint32_t       *flags
  )
{
  uint32_t  tmp;

  tmp = int_mask_at_cpu (TZBSP_MUTEX_IRQ_INT_TYPES);
  spinlock_obtain (mutex);
  *flags = tmp;
}

/**
  Take a reference on a power domain, enabling it on the first one.

  Inlined into Clock_EnableClock in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) DALResult
Clock_EnablePowerDomain (
  ClockPowerDomain  *pPowerDomain
  )
{
  if (pPowerDomain->nReferenceCount++ == 0) {
    HAL_clk_EnablePowerDomain (&pPowerDomain->HALPowerDomain);

    if (!HAL_clk_WaitForPowerDomainOn (&pPowerDomain->HALPowerDomain)) {
      return DAL_ERROR;
    }
  }

  return DAL_SUCCESS;
}

/**
  Release a TZBSP mutex and restore the interrupt mask.

  Inlined in stock (no symbol); from ssg/api/securemsm/platform/arch/legacy/
  tzbsp_sys.h.
**/
static inline __attribute__ ((always_inline)) void
tzbsp_mutex_unlock_irq (
  tzbsp_mutex_t  *mutex,
  uint32_t       *flags
  )
{
  spinlock_release (mutex);
  int_restore_at_cpu (*flags);
}

/**
  Take a reference on a clock. The first one enables its domain, the clock
  itself and its power domain, then waits for the clock to turn on.

  Original: 0x85731cd8
**/
DALResult
Clock_EnableClock (
  ClockId  nID
  )
{
  Clock      *pClock;
  DALResult  eResult;
  uint32     nIrq;

  pClock = (Clock *)nID;
  if (pClock == NULL) {
    return DAL_ERROR;
  }

  tzbsp_mutex_lock_irq (&ClockMutex, &nIrq);

  eResult = DAL_SUCCESS;

  if (pClock->nReferenceCount++ == 0) {
    Clock_EnableClockDomain (pClock->pDomain);
    HAL_clk_EnableClock (&pClock->HALClock);

    if (pClock->pPowerDomain != NULL) {
      eResult = Clock_EnablePowerDomain (pClock->pPowerDomain);
    }

    if ((eResult == DAL_SUCCESS) && !HAL_clk_WaitForClockOn (&pClock->HALClock)) {
      eResult = DAL_ERROR;
    }
  }

  tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);

  return eResult;
}

/**
  Drop a reference on a power domain, disabling it on the last one.

  Inlined into Clock_DisableClock in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) DALResult
Clock_DisablePowerDomain (
  ClockPowerDomain  *pPowerDomain
  )
{
  if (pPowerDomain == NULL) {
    return DAL_ERROR;
  }

  if (pPowerDomain->nReferenceCount > 0) {
    pPowerDomain->nReferenceCount--;

    if (pPowerDomain->nReferenceCount == 0) {
      HAL_clk_DisablePowerDomain (&pPowerDomain->HALPowerDomain);
    }
  }

  return DAL_SUCCESS;
}

/**
  Drop a reference on a clock. The last one disables the clock, its domain
  and its power domain.

  Original: 0x85731db0
**/
DALResult
Clock_DisableClock (
  ClockId  nID
  )
{
  Clock   *pClock;
  uint32  nIrq;

  pClock = (Clock *)nID;
  if (pClock == NULL) {
    return DAL_ERROR;
  }

  tzbsp_mutex_lock_irq (&ClockMutex, &nIrq);

  if (pClock->nReferenceCount > 0) {
    pClock->nReferenceCount--;

    if (pClock->nReferenceCount == 0) {
      HAL_clk_DisableClock (&pClock->HALClock);
      Clock_DisableClockDomain (pClock->pDomain);
      Clock_DisablePowerDomain (pClock->pPowerDomain);
    }
  }

  tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);

  return DAL_SUCCESS;
}

/**
  Original: 0x85731e4c
**/
DALResult
Clock_IsClockOn (
  ClockId  nID,
  boolean  *bOn
  )
{
  Clock  *pClock;

  pClock = (Clock *)nID;
  if ((pClock == NULL) || (bOn == NULL)) {
    return DAL_ERROR;
  }

  *bOn = HAL_clk_IsClockOn (&pClock->HALClock) ? TRUE : FALSE;

  return DAL_SUCCESS;
}

/**
  A clock without a power domain reports it as on.

  Original: 0x85731e90
**/
DALResult
Clock_IsClockPowerDomainOn (
  ClockId  nID,
  boolean  *bOn
  )
{
  Clock  *pClock;

  pClock = (Clock *)nID;
  if ((pClock == NULL) || (bOn == NULL)) {
    return DAL_ERROR;
  }

  if ((pClock->pPowerDomain == NULL) || HAL_clk_IsPowerDomainOn (&pClock->pPowerDomain->HALPowerDomain)) {
    *bOn = TRUE;
  } else {
    *bOn = FALSE;
  }

  return DAL_SUCCESS;
}

/**
  Switch a clock's domain to the first supported configuration of at least
  nMinFreqKHz, moving the domain's source reference if it is enabled.

  Original: 0x85731edc
**/
DALResult
Clock_SetClockFrequency (
  ClockId  nID,
  uint32   nMinFreqKHz,
  uint32   *pnResultKHz
  )
{
  ClockMuxConfigType  *pNewConfig;
  uint32              nMinFreqHz;
  Clock               *pClock;
  ClockDomain         *pDomain;
  ClockSource         *pNewSource;
  uint32              nIrq;

  pClock = (Clock *)nID;
  if ((pClock == NULL) || (pClock->pDomain == NULL) || (pClock->pDomain->aBSPConfig == NULL)) {
    return DAL_ERROR;
  }

  pDomain    = pClock->pDomain;
  nMinFreqHz = nMinFreqKHz * 1000;

  for (pNewConfig = pDomain->aBSPConfig; pNewConfig->nFreqHz != 0; pNewConfig++) {
    if (  Clock_IsBSPSupported (&pNewConfig->HWVersion)
       && (pNewConfig->nFreqHz >= nMinFreqHz)
       && (  ((pDomain->nFlags & CLOCK_FLAG_DOMAIN_DFS_CONTROLLED) == 0)
          || (pNewConfig->HALConfig.nDFSIdx != HAL_CLK_DFS_INDEX_NONE)))
    {
      break;
    }
  }

  if ((pNewConfig->nFreqHz == 0) || (pNewConfig->HALConfig.eSource >= HAL_CLK_SOURCE_TOTAL)) {
    return DAL_ERROR;
  }

  if (pnResultKHz != NULL) {
    *pnResultKHz = pNewConfig->nFreqHz / 1000;
  }

  if (pDomain->pActiveConfig == pNewConfig) {
    return DAL_SUCCESS;
  }

  tzbsp_mutex_lock_irq (&ClockMutex, &nIrq);

  pNewSource = &ClockDrvCtxt.pBSP->aSources[pNewConfig->HALConfig.eSource];

  //
  // An enabled domain keeps its new source on while it switches.
  //
  if ((pDomain->nReferenceCount > 0) && (pNewSource != pDomain->pSource)) {
    Clock_EnableSource (pNewSource);
  }

  if ((pDomain->nFlags & CLOCK_FLAG_DOMAIN_DFS_CONTROLLED) == 0) {
    HAL_clk_ConfigClockMux (&pDomain->HALClockDomain, &pNewConfig->HALConfig);
  }

  if ((pDomain->nReferenceCount > 0) && (pNewSource != pDomain->pSource)) {
    if (pDomain->pSource != NULL) {
      Clock_DisableSource (pDomain->pSource);
    }
  }

  pDomain->pActiveConfig = pNewConfig;
  pDomain->pSource       = pNewSource;
  pDomain->eVRegLevel    = pNewConfig->eVRegLevel;

  tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);

  return DAL_SUCCESS;
}

/**
  Take a reference on a clock group, enabling it on the first one.

  Original: 0x85732054
**/
DALResult
Clock_EnableClockGroup (
  ClockGroupType  eGroup
  )
{
  ClockGroup  *pGroup;
  uint32      nIrq;

  if ((eGroup >= CLOCK_GROUP_TOTAL) || (ClockDrvCtxt.pBSP->aClockGroups == NULL)) {
    return DAL_ERROR;
  }

  pGroup = &ClockDrvCtxt.pBSP->aClockGroups[eGroup];
  if (pGroup->aClocks == NULL) {
    return DAL_ERROR;
  }

  tzbsp_mutex_lock_irq (&ClockMutex, &nIrq);

  if (pGroup->nReferenceCount++ == 0) {
    if (Clock_EnableClockGroupInternal (pGroup) != DAL_SUCCESS) {
      tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);
      return DAL_ERROR;
    }
  }

  tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);

  return DAL_SUCCESS;
}

/**
  Enable a clock group: access clocks (one at a time), power domains and
  clocks (all enabled, then all waited for), then the versioned groups
  matching the chip family. The counts record what was enabled, for
  Clock_DisableClockGroupInternal.

  Original: 0x85732114
**/
static DALResult
Clock_EnableClockGroupInternal (
  ClockGroup  *pGroup
  )
{
  HAL_clk_ClockDescType        *pClock;
  boolean                      bTimeout;
  ChipInfoFamilyType           eChipFamily;
  HAL_clk_PowerDomainDescType  *pPD;
  ClockVersionedGroup          *pVersionedGroup;

  eChipFamily = ChipInfo_GetChipFamily ();

  if (pGroup->aAccessClocks != NULL) {
    pGroup->nAccessClocks = 0;
    for (pClock = pGroup->aAccessClocks; pClock->nCBCRAddr != 0; pClock++) {
      pGroup->nAccessClocks++;
      HAL_clk_EnableClock (pClock);

      if (!HAL_clk_WaitForClockOn (pClock)) {
        return DAL_ERROR;
      }
    }
  }

  bTimeout = FALSE;

  if (pGroup->aPowerDomains != NULL) {
    pGroup->nPowerDomains = 0;
    for (pPD = pGroup->aPowerDomains; pPD->nGDSCRAddr != 0; pPD++) {
      pGroup->nPowerDomains++;
      HAL_clk_EnablePowerDomain (pPD);
    }

    for (pPD = pGroup->aPowerDomains; pPD->nGDSCRAddr != 0; pPD++) {
      bTimeout |= !HAL_clk_WaitForPowerDomainOn (pPD);
    }
  }

  pGroup->nClocks = 0;
  for (pClock = pGroup->aClocks; pClock->nCBCRAddr != 0; pClock++) {
    pGroup->nClocks++;
    HAL_clk_EnableClock (pClock);
  }

  for (pClock = pGroup->aClocks; pClock->nCBCRAddr != 0; pClock++) {
    bTimeout |= !HAL_clk_WaitForClockOn (pClock);
  }

  if (bTimeout) {
    return DAL_ERROR;
  }

  if (pGroup->aVersionedGroups != NULL) {
    for (pVersionedGroup = pGroup->aVersionedGroups; pVersionedGroup->eChipFamily != CHIPINFO_FAMILY_UNKNOWN; pVersionedGroup++) {
      if (pVersionedGroup->eChipFamily == eChipFamily) {
        if (Clock_EnableClockGroupInternal (&pVersionedGroup->aClockGroup) != DAL_SUCCESS) {
          return DAL_ERROR;
        }
      }
    }
  }

  return DAL_SUCCESS;
}

/**
  Drop a reference on a clock group, disabling it on the last one.

  Original: 0x857322c8
**/
DALResult
Clock_DisableClockGroup (
  ClockGroupType  eGroup
  )
{
  ClockGroup  *pGroup;
  uint32      nIrq;

  if ((eGroup >= CLOCK_GROUP_TOTAL) || (ClockDrvCtxt.pBSP->aClockGroups == NULL)) {
    return DAL_ERROR;
  }

  pGroup = &ClockDrvCtxt.pBSP->aClockGroups[eGroup];
  if (pGroup->aClocks == NULL) {
    return DAL_ERROR;
  }

  tzbsp_mutex_lock_irq (&ClockMutex, &nIrq);

  if (pGroup->nReferenceCount > 0) {
    pGroup->nReferenceCount--;

    if (pGroup->nReferenceCount == 0) {
      Clock_DisableClockGroupInternal (pGroup);
    }
  }

  tzbsp_mutex_unlock_irq (&ClockMutex, &nIrq);

  return DAL_SUCCESS;
}

/**
  Disable a clock group in reverse order: matching versioned groups, then
  clocks, power domains and access clocks that were not already enabled
  before the group. Stock dropped the unused return value.

  Original: 0x85732374
**/
static DALResult
Clock_DisableClockGroupInternal (
  ClockGroup  *pGroup
  )
{
  ClockVersionedGroup          *pVersionedGroup;
  ChipInfoFamilyType           eChipFamily;
  HAL_clk_ClockDescType        *pClock;
  HAL_clk_PowerDomainDescType  *pPD;

  eChipFamily = ChipInfo_GetChipFamily ();

  if (pGroup->aVersionedGroups != NULL) {
    for (pVersionedGroup = pGroup->aVersionedGroups; pVersionedGroup->eChipFamily != CHIPINFO_FAMILY_UNKNOWN; pVersionedGroup++) {
      if (pVersionedGroup->eChipFamily == eChipFamily) {
        Clock_DisableClockGroupInternal (&pVersionedGroup->aClockGroup);
      }
    }
  }

  for (pClock = pGroup->aClocks + pGroup->nClocks - 1; pClock >= pGroup->aClocks; pClock--) {
    if (!pClock->bPrevEnabled) {
      HAL_clk_DisableClock (pClock);
    }
  }

  if (pGroup->aPowerDomains != NULL) {
    for (pPD = pGroup->aPowerDomains + pGroup->nPowerDomains - 1; pPD >= pGroup->aPowerDomains; pPD--) {
      if (!pPD->bPrevEnabled) {
        HAL_clk_DisablePowerDomain (pPD);
      }
    }
  }

  if (pGroup->aAccessClocks != NULL) {
    for (pClock = pGroup->aAccessClocks + pGroup->nAccessClocks - 1; pClock >= pGroup->aAccessClocks; pClock--) {
      if (!pClock->bPrevEnabled) {
        HAL_clk_DisableClock (pClock);
      }
    }
  }

  return DAL_SUCCESS;
}
