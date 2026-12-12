/** @file
  QHYP port of core/systemdrivers/clock/hw/v2/HALclk.c (SC8180X hyp.elf, TZ.XF.5.7).

  Generic clock HAL: branch (CBCR), PLL vote, RCG mux and GDSC register
  programming.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define inp32(Addr)        (*(volatile uint32 *)(uintptr_t)(Addr))
#define outp32(Addr, Val)  (*(volatile uint32 *)(uintptr_t)(Addr) = (Val))

/* Branch control (CBCR) */
#define HAL_CLK_CBCR_CLK_ENABLE_FMSK  0x00000001u
#define HAL_CLK_CBCR_HW_CTL_FMSK      0x00000002u
#define HAL_CLK_CBCR_CLK_OFF_FMSK     0x80000000u

/* PLL */
#define HAL_CLK_PLL_VOTE_ADDR         0x00156000u /* GCC PLL enable vote register */
#define HAL_CLK_PLL_MODE_ACTIVE_FMSK  0x40000000u

/* RCG command/config registers (offsets from the CMD_RCGR) */
#define HAL_CLK_CMD_RCGR_UPDATE_FMSK          0x00000001u
#define HAL_CLK_CFG_RCGR_SRC_DIV_FMSK         0x0000001Fu
#define HAL_CLK_CFG_RCGR_SRC_SEL_FMSK         0x00000700u
#define HAL_CLK_CFG_RCGR_SRC_SEL_SHFT         8
#define HAL_CLK_CFG_RCGR_MODE_FMSK            0x00003000u
#define HAL_CLK_CFG_RCGR_MODE_DUAL_EDGE       0x00002000u
#define HAL_CLK_CFG_RCGR_HW_CLK_CONTROL_FMSK  0x00100000u

#define HAL_CLK_CFG_RCGR_OFFS  0x04u
#define HAL_CLK_M_OFFS         0x08u
#define HAL_CLK_N_OFFS         0x0Cu
#define HAL_CLK_D_OFFS         0x10u

/* DFS (per performance level register banks) */
#define HAL_CLK_DFSR_OFFS          0x14u
#define HAL_CLK_DFSR_ENABLE_VAL    0x21u
#define HAL_CLK_PERF_CFG_OFFS      0x1Cu
#define HAL_CLK_PERF_M_OFFS        0x5Cu
#define HAL_CLK_PERF_N_OFFS        0x9Cu
#define HAL_CLK_PERF_D_OFFS        0xDCu

/* Power domain (GDSCR) */
#define HAL_CLK_GDSCR_SW_COLLAPSE_FMSK  0x00000001u
#define HAL_CLK_GDSCR_PWR_ON_FMSK       0x80000000u

#define HAL_CLK_CLOCK_ON_RETRIES         100
#define HAL_CLK_POWER_DOMAIN_ON_RETRIES  10000

//
// Code
//

/**
  Enables a branch clock, through its vote register when it has one.

  Original: 0x85732478
**/
void
HAL_clk_EnableClock (
  HAL_clk_ClockDescType  *pClock
  )
{
  uint32  nMask;
  uintnt  nAddr;
  uint32  nVal;

  if (pClock->VoteReg.nAddr != 0) {
    nAddr = pClock->VoteReg.nAddr;
    nMask = pClock->VoteReg.nMask;
  } else {
    nAddr = pClock->nCBCRAddr;
    nMask = HAL_CLK_CBCR_CLK_ENABLE_FMSK;
  }

  if (nAddr != 0) {
    nVal                 = inp32 (nAddr);
    pClock->bPrevEnabled = (nVal & nMask) ? TRUE : FALSE;
    outp32 (nAddr, nVal | nMask);
  }
}

/**
  Original: 0x857324b0
**/
void
HAL_clk_DisableClock (
  HAL_clk_ClockDescType  *pClock
  )
{
  uint32  nMask;
  uintnt  nAddr;

  if (pClock->VoteReg.nAddr != 0) {
    nAddr = pClock->VoteReg.nAddr;
    nMask = pClock->VoteReg.nMask;
  } else {
    nAddr = pClock->nCBCRAddr;
    nMask = HAL_CLK_CBCR_CLK_ENABLE_FMSK;
  }

  if (nAddr != 0) {
    outp32 (nAddr, inp32 (nAddr) & ~nMask);
  }
}

/**
  Votes a PLL on and waits for it to lock.

  Original: 0x857324e0
**/
void
HAL_clk_EnableSource (
  HAL_clk_SourceDescType  *pSource
  )
{
  uintnt  nAddr;

  if (pSource->nVoteMask != 0) {
    outp32 (HAL_CLK_PLL_VOTE_ADDR, inp32 (HAL_CLK_PLL_VOTE_ADDR) | pSource->nVoteMask);

    nAddr = pSource->nModeAddr;
    if (nAddr != 0) {
      while ((inp32 (nAddr) & HAL_CLK_PLL_MODE_ACTIVE_FMSK) == 0) {
      }
    }
  }
}

/**
  Original: 0x85732510
**/
void
HAL_clk_DisableSource (
  HAL_clk_SourceDescType  *pSource
  )
{
  if (pSource->nVoteMask != 0) {
    outp32 (HAL_CLK_PLL_VOTE_ADDR, inp32 (HAL_CLK_PLL_VOTE_ADDR) & ~pSource->nVoteMask);
  }
}

/**
  Original: 0x85732530. Also inlined into HAL_clk_WaitForClockOn in stock.
**/
__attribute__ ((always_inline))
boolean
HAL_clk_IsClockOn (
  HAL_clk_ClockDescType  *pClock
  )
{
  if (pClock->nCBCRAddr != 0) {
    return (inp32 (pClock->nCBCRAddr) & HAL_CLK_CBCR_CLK_OFF_FMSK) ? FALSE : TRUE;
  }

  return FALSE;
}

/**
  Waits up to ~100 us for a branch clock to turn on. Hardware-controlled
  clocks are reported on immediately.

  Original: 0x85732550
**/
boolean
HAL_clk_WaitForClockOn (
  HAL_clk_ClockDescType  *pClock
  )
{
  uint32  nRetry = HAL_CLK_CLOCK_ON_RETRIES;

  if (pClock->nCBCRAddr == 0) {
    return FALSE;
  }

  if (inp32 (pClock->nCBCRAddr) & HAL_CLK_CBCR_HW_CTL_FMSK) {
    return TRUE;
  }

  while (!HAL_clk_IsClockOn (pClock) && --nRetry) {
    busywait (1);
  }

  return (nRetry != 0);
}

/**
  Programs the source, divider and M/N/D of an RCG at the given register
  offsets. The caller latches the configuration.

  Original: 0x85732618
**/
static void
HAL_clk_GenericConfigMuxOffs (
  HAL_clk_ClockDomainDescType       *pmClockDomainDesc,
  const HAL_clk_ClockMuxConfigType  *pmConfig,
  uint32                            nCfgCGROffs,
  uint32                            nMOffs,
  uint32                            nNOffs,
  uint32                            nDOffs
  )
{
  uint32  nCfgCGRVal;
  uint32  nSourceIndex;
  uintnt  nCfgCGRAddr;
  uintnt  nMAddr;
  uintnt  nNAddr;
  uintnt  nDAddr;

  if ((pmClockDomainDesc == NULL) || (pmConfig == NULL) ||
      (pmClockDomainDesc->nCGRAddr == 0))
  {
    return;
  }

  nCfgCGRAddr = pmClockDomainDesc->nCGRAddr + nCfgCGROffs;
  nCfgCGRVal  = inp32 (nCfgCGRAddr);

  nCfgCGRVal &= ~(HAL_CLK_CFG_RCGR_SRC_SEL_FMSK | HAL_CLK_CFG_RCGR_SRC_DIV_FMSK |
                  HAL_CLK_CFG_RCGR_MODE_FMSK | HAL_CLK_CFG_RCGR_HW_CLK_CONTROL_FMSK);

  nSourceIndex = pmClockDomainDesc->aSourceMap[pmConfig->eSource];
  nCfgCGRVal  |= (nSourceIndex << HAL_CLK_CFG_RCGR_SRC_SEL_SHFT) & HAL_CLK_CFG_RCGR_SRC_SEL_FMSK;
  nCfgCGRVal  |= pmConfig->nDiv2x ? ((pmConfig->nDiv2x - 1) & HAL_CLK_CFG_RCGR_SRC_DIV_FMSK) : 0;

  //
  // M/N:D counter, only when it divides.
  //
  if ((pmConfig->nM != 0) && (pmConfig->nM < pmConfig->nN)) {
    nMAddr = pmClockDomainDesc->nCGRAddr + nMOffs;
    nNAddr = pmClockDomainDesc->nCGRAddr + nNOffs;
    nDAddr = pmClockDomainDesc->nCGRAddr + nDOffs;

    outp32 (nMAddr, pmConfig->nM);
    outp32 (nNAddr, ~(pmConfig->nN - pmConfig->nM));
    outp32 (nDAddr, ~pmConfig->nN);

    nCfgCGRVal |= HAL_CLK_CFG_RCGR_MODE_DUAL_EDGE;
  }

  outp32 (nCfgCGRAddr, nCfgCGRVal);
}

/**
  Configures an RCG and latches the new configuration.

  Original: 0x857325bc
**/
void
HAL_clk_ConfigClockMux (
  HAL_clk_ClockDomainDescType       *pmClockDomainDesc,
  const HAL_clk_ClockMuxConfigType  *pmConfig
  )
{
  uint32  nCmdCGRVal;
  uintnt  nCmdCGRAddr;

  if ((pmClockDomainDesc == NULL) || (pmConfig == NULL) ||
      (pmClockDomainDesc->nCGRAddr == 0))
  {
    return;
  }

  HAL_clk_GenericConfigMuxOffs (pmClockDomainDesc, pmConfig, HAL_CLK_CFG_RCGR_OFFS, HAL_CLK_M_OFFS, HAL_CLK_N_OFFS, HAL_CLK_D_OFFS);

  //
  // Latch the configuration and wait for the update to complete.
  //
  nCmdCGRAddr = pmClockDomainDesc->nCGRAddr;
  nCmdCGRVal  = inp32 (nCmdCGRAddr);
  nCmdCGRVal |= HAL_CLK_CMD_RCGR_UPDATE_FMSK;
  outp32 (nCmdCGRAddr, nCmdCGRVal);

  while (inp32 (nCmdCGRAddr) & HAL_CLK_CMD_RCGR_UPDATE_FMSK) {
  }
}

/**
  Releases a GDSC from software collapse.

  Original: 0x8573269c
**/
void
HAL_clk_EnablePowerDomain (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  uint32  nMask = HAL_CLK_GDSCR_SW_COLLAPSE_FMSK;
  uintnt  nAddr;
  uint32  nVal;

  nAddr = pPowerDomain->nGDSCRAddr;

  if (nAddr != 0) {
    nVal                       = inp32 (nAddr);
    pPowerDomain->bPrevEnabled = !(nVal & nMask);
    outp32 (nAddr, nVal & ~nMask);
  }
}

/**
  Original: 0x857326c0
**/
void
HAL_clk_DisablePowerDomain (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  uintnt  nAddr;

  nAddr = pPowerDomain->nGDSCRAddr;
  if (nAddr != 0) {
    outp32 (nAddr, inp32 (nAddr) | HAL_CLK_GDSCR_SW_COLLAPSE_FMSK);
  }
}

/**
  Original: 0x857326d8. Also inlined into HAL_clk_WaitForPowerDomainOn in stock.
**/
__attribute__ ((always_inline))
boolean
HAL_clk_IsPowerDomainOn (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  if (pPowerDomain->nGDSCRAddr != 0) {
    return (inp32 (pPowerDomain->nGDSCRAddr) & HAL_CLK_GDSCR_PWR_ON_FMSK) ? TRUE : FALSE;
  }

  return FALSE;
}

/**
  Waits up to ~10 ms for a GDSC to power on.

  Original: 0x857326f4
**/
boolean
HAL_clk_WaitForPowerDomainOn (
  HAL_clk_PowerDomainDescType  *pPowerDomain
  )
{
  uint32  nRetry;

  busywait (1);
  nRetry = HAL_CLK_POWER_DOMAIN_ON_RETRIES;

  while (!HAL_clk_IsPowerDomainOn (pPowerDomain) && --nRetry) {
    busywait (1);
  }

  return (nRetry != 0);
}

/**
  Hands an RCG over to DFS control.

  Original: 0x85732748
**/
void
HAL_clk_EnableDFS (
  HAL_clk_ClockDomainDescType  *pmClkDomainDesc
  )
{
  uintnt  nCmdCGRAddr;
  uint32  nDFSRVal;
  uintnt  nDFSRAddr;

  nCmdCGRAddr = pmClkDomainDesc->nCGRAddr;

  if ((nCmdCGRAddr != 0) && (pmClkDomainDesc->nDFSStates != 0)) {
    nDFSRAddr = nCmdCGRAddr + HAL_CLK_DFSR_OFFS;
    nDFSRVal  = HAL_CLK_DFSR_ENABLE_VAL;
    outp32 (nDFSRAddr, nDFSRVal);
  }
}

/**
  Programs one DFS performance level.

  Original: 0x85732764
**/
void
HAL_clk_ConfigDFSMux (
  HAL_clk_ClockDomainDescType  *pmClockDomainDesc,
  HAL_clk_ClockMuxConfigType   *pmConfig
  )
{
  uint32  nPerfOffset;

  if ((pmClockDomainDesc != NULL) &&
      (pmConfig->nDFSIdx < pmClockDomainDesc->nDFSStates))
  {
    nPerfOffset = pmConfig->nDFSIdx * 4;

    HAL_clk_GenericConfigMuxOffs (
      pmClockDomainDesc,
      pmConfig,
      HAL_CLK_PERF_CFG_OFFS + nPerfOffset,
      HAL_CLK_PERF_M_OFFS + nPerfOffset,
      HAL_CLK_PERF_N_OFFS + nPerfOffset,
      HAL_CLK_PERF_D_OFFS + nPerfOffset
      );
  }
}
