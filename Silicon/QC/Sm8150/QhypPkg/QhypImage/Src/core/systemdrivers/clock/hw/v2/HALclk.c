/** @file
  QHYP port of core/systemdrivers/clock/hw/v2/HALclk.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
HAL_clk_GenericConfigMuxOffs (
  HAL_clk_ClockDomainDescType       *pmClockDomainDesc,
  const HAL_clk_ClockMuxConfigType  *pmConfig,
  uint32                            nCfgCGROffs,
  uint32                            nMOffs,
  uint32                            nNOffs,
  uint32                            nDOffs
  );

//
// Code
//

// Original: 0x85732478
void
HAL_clk_EnableClock (
  HAL_clk_ClockDescType  *pClock
  )
{
  uintnt  nAddr;
  uint32  nMask;
  int     nVal;

  nAddr = pClock->VoteReg.nAddr;
  if ((_DWORD)nAddr) {
    nMask = pClock->VoteReg.nMask;
  } else {
    nAddr = pClock->nCBCRAddr;
    if (!pClock->nCBCRAddr) {
      return;
    }

    nMask = 1;
  }

  nVal                 = *(_DWORD *)nAddr;
  pClock->bPrevEnabled = (*(_DWORD *)nAddr & nMask) != 0;
  *(_DWORD *)nAddr     = nVal | nMask;
}

// Original: 0x857324b0
void
HAL_clk_DisableClock (
  HAL_clk_ClockDescType  *pClock
  )
{
  uintnt  nAddr;
  uint32  value;

  nAddr = pClock->VoteReg.nAddr;
  if ((_DWORD)nAddr) {
    value = ~pClock->VoteReg.nMask;
  } else {
    nAddr = pClock->nCBCRAddr;
    if (!pClock->nCBCRAddr) {
      return;
    }

    value = -2;
  }

  *(_DWORD *)nAddr &= value;
}

// Original: 0x857324e0
void
HAL_clk_EnableSource (
  HAL_clk_SourceDescType  *pSource
  )
{
  uint32  nVoteMask;

  nVoteMask = pSource->nVoteMask;
  if (nVoteMask) {
    (*(volatile uint32 *)0x156000ULL) |= nVoteMask;
    if (pSource->nModeAddr) {
      while ((*(_DWORD *)pSource->nModeAddr & 0x40000000) == 0) {
      }
    }
  }
}

// Original: 0x85732510
void
HAL_clk_DisableSource (
  HAL_clk_SourceDescType  *pSource
  )
{
  uint32  nVoteMask;

  nVoteMask = pSource->nVoteMask;
  if (nVoteMask) {
    (*(volatile uint32 *)0x156000ULL) &= ~nVoteMask;
  }
}

// Original: 0x85732530
boolean
HAL_clk_IsClockOn (
  HAL_clk_ClockDescType  *pClock
  )
{
  return pClock->nCBCRAddr && *(_DWORD *)pClock->nCBCRAddr >= 0;
}

// Original: 0x85732550
boolean
HAL_clk_WaitForClockOn (
  HAL_clk_ClockDescType  *pClock
  )
{
  _DWORD  *nCBCRAddr;
  int     nRetry;

  nCBCRAddr = (_DWORD *)pClock->nCBCRAddr;
  if (!pClock->nCBCRAddr) {
    return 0;
  }

  if ((*nCBCRAddr & 2) != 0) {
    return 1;
  }

  nRetry = 100;
  while (!nCBCRAddr || (*nCBCRAddr & 0x80000000) != 0) {
    if (!--nRetry) {
      break;
    }

    busywait (1u);
    nCBCRAddr = (_DWORD *)pClock->nCBCRAddr;
  }

  return nRetry != 0;
}

// Original: 0x857325bc
void
HAL_clk_ConfigClockMux (
  HAL_clk_ClockDomainDescType       *pmClockDomainDesc,
  const HAL_clk_ClockMuxConfigType  *pmConfig
  )
{
  _DWORD  *nCGRAddr;

  if (pmClockDomainDesc && pmConfig && pmClockDomainDesc->nCGRAddr) {
    HAL_clk_GenericConfigMuxOffs (pmClockDomainDesc, pmConfig, 4u, 8u, 0xCu, 0x10u);
    nCGRAddr                                = (_DWORD *)pmClockDomainDesc->nCGRAddr;
    *(_DWORD *)pmClockDomainDesc->nCGRAddr |= 1u;
    while ((*nCGRAddr & 1) != 0) {
    }
  }
}

// Original: 0x85732618
void
HAL_clk_GenericConfigMuxOffs (
  HAL_clk_ClockDomainDescType       *pmClockDomainDesc,
  const HAL_clk_ClockMuxConfigType  *pmConfig,
  uint32                            nCfgCGROffs,
  uint32                            nMOffs,
  uint32                            nNOffs,
  uint32                            nDOffs
  )
{
  uintnt  nCGRAddr;
  int     nDiv2x;
  bool    flag;
  int     value;
  uint32  nM;
  uint32  value2;
  uint32  nN;

  if (pmClockDomainDesc) {
    if (pmConfig) {
      nCGRAddr = pmClockDomainDesc->nCGRAddr;
      if (pmClockDomainDesc->nCGRAddr) {
        nDiv2x = pmConfig->nDiv2x;
        flag   = nDiv2x == 0;
        value  = ((_BYTE)nDiv2x + 31) & 0x1F;
        nM     = pmConfig->nM;
        if (flag) {
          value = 0;
        }

        value2 = *(_DWORD *)(nCGRAddr + nCfgCGROffs) & 0xFFEFC8E0
                 | ((pmClockDomainDesc->aSourceMap[pmConfig->eSource] & 7) << 8)
                 | value;
        if (pmConfig->nM) {
          nN = pmConfig->nN;
          if (nM < nN) {
            *(_DWORD *)(nCGRAddr + nMOffs) = nM;
            value2                        |= 0x2000u;
            *(_DWORD *)(nCGRAddr + nNOffs) = ~(nN - nM);
            *(_DWORD *)(nCGRAddr + nDOffs) = ~nN;
          }
        }

        *(_DWORD *)(nCfgCGROffs + nCGRAddr) = value2;
      }
    }
  }
}

// Original: 0x8573269c
void
HAL_clk_EnablePowerDomain (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  _DWORD  *nGDSCRAddr;
  uint32  value;

  nGDSCRAddr = (_DWORD *)pPowerDomain->nGDSCRAddr;
  if (pPowerDomain->nGDSCRAddr) {
    value                      = *nGDSCRAddr & 0xFFFFFFFE;
    pPowerDomain->bPrevEnabled = (*nGDSCRAddr & 1) == 0;
    *nGDSCRAddr                = value;
  }
}

// Original: 0x857326c0
void
HAL_clk_DisablePowerDomain (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  if (pPowerDomain->nGDSCRAddr) {
    *(_DWORD *)pPowerDomain->nGDSCRAddr |= 1u;
  }
}

// Original: 0x857326d8
boolean
HAL_clk_IsPowerDomainOn (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  if (pPowerDomain->nGDSCRAddr) {
    return *(_DWORD *)pPowerDomain->nGDSCRAddr >> 31;
  }

  return 0;
}

// Original: 0x857326f4
boolean
HAL_clk_WaitForPowerDomainOn (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  int  nRetry;

  busywait (1u);
  nRetry = 10000;
  while (!pPowerDomain->nGDSCRAddr || (*(_DWORD *)pPowerDomain->nGDSCRAddr & 0x80000000) == 0) {
    if (!--nRetry) {
      break;
    }

    busywait (1u);
  }

  return nRetry != 0;
}

// Original: 0x85732748
void
HAL_clk_EnableDFS (
  HAL_clk_ClockDomainDescType  *pmClkDomainDesc
  )
{
  if (pmClkDomainDesc->nCGRAddr) {
    if (pmClkDomainDesc->nDFSStates) {
      *(_DWORD *)(pmClkDomainDesc->nCGRAddr + 20) = 33;
    }
  }
}

// Original: 0x85732764
void
HAL_clk_ConfigDFSMux (
  HAL_clk_ClockDomainDescType  *pmClockDomainDesc,
  HAL_clk_ClockMuxConfigType   *pmConfig
  )
{
  uint32  nDFSIdx;

  if (pmClockDomainDesc) {
    nDFSIdx = pmConfig->nDFSIdx;
    if (pmClockDomainDesc->nDFSStates > nDFSIdx) {
      HAL_clk_GenericConfigMuxOffs (
        pmClockDomainDesc,
        pmConfig,
        4 * nDFSIdx + 28,
        4 * nDFSIdx + 92,
        4 * nDFSIdx + 156,
        4 * nDFSIdx + 220
        );
    }
  }
}
