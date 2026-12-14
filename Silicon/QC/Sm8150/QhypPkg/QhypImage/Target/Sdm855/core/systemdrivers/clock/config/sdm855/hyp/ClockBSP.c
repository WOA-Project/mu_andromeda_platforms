/** @file
  QHYP port of core/systemdrivers/clock/config/sdm855/hyp/ClockBSP.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  Clock BSP: the clocks, sources and power domains the hypervisor controls.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static Clock             aClocks[12];
static ClockSource       aSources[5];
static ClockDomain       XOVoteDomain;
static ClockPowerDomain  AggreNocMMUAudioTBUPD;
static ClockPowerDomain  AggreNocMMUTBU1PD;
static ClockPowerDomain  AggreNocMMUTBU2PD;
static ClockPowerDomain  AggreNocMMUPCIETBUPD;
static ClockPowerDomain  MMNOCMMUTBUSFPD;
static ClockPowerDomain  MMNOCMMUTBUHF0PD;
static ClockPowerDomain  MMNOCMMUTBUHF1PD;
static ClockPowerDomain  TuringMMUTBU0PD;
static ClockPowerDomain  TuringMMUTBU1PD;
static ClockPowerDomain  GPUSMMUPowerDomain;
static ClockRPMResource  RPMXOResource;

/* 0x857728a0 HYP_RW */
static Clock  aClocks[12] = {
  { .szName    = "gcc_mmu_tcu_clk", .HALClock = { .nCBCRAddr = 0x17c02c }, .pDomain = &XOVoteDomain },
  {
    .szName       = "gcc_aggre_noc_mmu_audio_tbu_clk",
    .HALClock     = { .nCBCRAddr = 0x17c004 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &AggreNocMMUAudioTBUPD
  },
  {
    .szName       = "gcc_aggre_noc_mmu_tbu1_clk",
    .HALClock     = { .nCBCRAddr = 0x17c008 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &AggreNocMMUTBU1PD
  },
  {
    .szName       = "gcc_aggre_noc_mmu_tbu2_clk",
    .HALClock     = { .nCBCRAddr = 0x17c00c },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &AggreNocMMUTBU2PD
  },
  {
    .szName       = "gcc_aggre_noc_mmu_pcie_tbu_clk",
    .HALClock     = { .nCBCRAddr = 0x17c010 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &AggreNocMMUPCIETBUPD
  },
  {
    .szName       = "gcc_mmnoc_mmu_tbu_sf_clk",
    .HALClock     = { .nCBCRAddr = 0x17c014 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &MMNOCMMUTBUSFPD
  },
  {
    .szName       = "gcc_mmnoc_mmu_tbu_hf0_clk",
    .HALClock     = { .nCBCRAddr = 0x17c018 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &MMNOCMMUTBUHF0PD
  },
  {
    .szName       = "gcc_mmnoc_mmu_tbu_hf1_clk",
    .HALClock     = { .nCBCRAddr = 0x17c01c },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &MMNOCMMUTBUHF1PD
  },
  {
    .szName       = "gcc_turing_mmu_tbu0_clk",
    .HALClock     = { .nCBCRAddr = 0x17c020 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &TuringMMUTBU0PD
  },
  {
    .szName       = "gcc_turing_mmu_tbu1_clk",
    .HALClock     = { .nCBCRAddr = 0x17c024 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &TuringMMUTBU1PD
  },
  {
    .szName       = "gpucc_gpu_smmu_clk",
    .HALClock     = { .nCBCRAddr = 0x2c92000 },
    .pDomain      = &XOVoteDomain,
    .pPowerDomain = &GPUSMMUPowerDomain
  }
};

/* 0x85772b40 HYP_RW */
static ClockSource  aSources[5] = {
  { .pRPM = &RPMXOResource }
};

/* 0x85772c08 HYP_RW */
ClockTZBSP  ClockTZBSPConfig = { .aClocks = &aClocks, .aSources = &aSources };

/* 0x85772c30 HYP_RW */
static ClockDomain  XOVoteDomain = { .pSource = &aSources, .eVRegLevel = CLOCK_VREG_LEVEL_OFF };

/* 0x85772c70 HYP_RW */
static ClockPowerDomain  AggreNocMMUAudioTBUPD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c040 } };

/* 0x85772c88 HYP_RW */
static ClockPowerDomain  AggreNocMMUTBU1PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c044 } };

/* 0x85772ca0 HYP_RW */
static ClockPowerDomain  AggreNocMMUTBU2PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c048 } };

/* 0x85772cb8 HYP_RW */
static ClockPowerDomain  AggreNocMMUPCIETBUPD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c04c } };

/* 0x85772cd0 HYP_RW */
static ClockPowerDomain  MMNOCMMUTBUSFPD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c054 } };

/* 0x85772ce8 HYP_RW */
static ClockPowerDomain  MMNOCMMUTBUHF0PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c050 } };

/* 0x85772d00 HYP_RW */
static ClockPowerDomain  MMNOCMMUTBUHF1PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c058 } };

/* 0x85772d18 HYP_RW */
static ClockPowerDomain  TuringMMUTBU0PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c05c } };

/* 0x85772d30 HYP_RW */
static ClockPowerDomain  TuringMMUTBU1PD = { .HALPowerDomain = { .nGDSCRAddr = 0x17c060 } };

/* 0x85772d48 HYP_RW */
static ClockPowerDomain  GPUSMMUPowerDomain = { .HALPowerDomain = { .nGDSCRAddr = 0x2c92004 } };

/* 0x85772d60 HYP_RW */
static ClockRPMResource  RPMXOResource = { .nKey = 0x62616e45, .nResource = 0x306b6c63 };
