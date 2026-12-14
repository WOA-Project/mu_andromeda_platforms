/** @file
  QHYP port of ssg/securemsm/accesscontrol/cfg/855/ACStaticConfig.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  Access control static configuration: device memory map, VM configuration,
  shared VMs, unmapped regions, TZ secure channels and SID whitelists.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

// TZ OEM configuration XPU regions. Not referenced by the hypervisor code.
/* 0x85773590 HYP_RW */
ACOEMConfigRegion  ACTZOEMConfigRegions[4] = {
  { .rgId = 11, .xpuId = 26 },
  { .rgId = 12, .xpuId = 26 },
  { .rgId = 13, .xpuId = 26 },
  { .rgId = 14, .xpuId = 26 },
};

/* 0x8575e2e8 HYP_CODE1 */
const uint32  ACTZOEMConfigRegionsCount = 4;

/* 0x8575e2c0 HYP_CODE1 */
const uint32  uDebugWhiteListCount;

/* 0x8575e2c4 HYP_CODE1 */
const uint16  uSidWhitelistCount = 0x36;

/* 0x8575e2c8 HYP_CODE1 */
const uint32  uUnmapRegionsCount = 5;

/* 0x8575e2cc HYP_CODE1 */
const uint32  uVmidCfgArrCount = 0x23;

/* 0x8575e2d0 HYP_CODE1 */
const ACDeviceMemoryInfo  ACDeviceMemoryMap[1] = {
  { .size = 0x80000000ULL, .valid = 1 }
};

/* 0x85773108 HYP_RW */
ACVmidCfg  vmidCfgArr[35] = {
  {
    .eVM       = AC_VM_RPM,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_MASTER_XPU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_HLOS,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_HYP,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU_NO_INIT,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_SSC_Q6_ELF,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_ADSP_Q6_ELF,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_TOUCH,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_BITSTREAM,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_PIXEL,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_NON_PIXEL,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_DSP_EXT,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_VIDEO_FW,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_NOT_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_CAMERA,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_CAMERA_PREVIEW,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_HLOS_UNMAPPED,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_MSS_MSA,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x20 },
    .eVMType   = AC_MASTER_XPU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_SECDISP,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_APP,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_TZ,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SEC,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_TZ_UNMAPPED,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SEC,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_TZ_STATIC,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SEC,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_LPASS,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_SPSS_SP,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_WLAN,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_WLAN_COPYENG,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CDSP_Q6_ELF,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_KERNEL_PROTECTION,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_SPSS_SP_SHARED,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_SPSS_HLOS_SHARED,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_ADSP_SHARED,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_NPU_FW,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_MSS_NAV,
    .attr      = { .inputBitSize = 0x20, .outputBitSize = 0x20 },
    .eVMType   = AC_MASTER_XPU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_SHARED_GPU_PIL,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_CP_CDSP,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_FUSION_MODEM,
    .attr      = { .inputBitSize = 0x24, .outputBitSize = 0x24 },
    .eVMType   = AC_SMMU,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  },
  {
    .eVM       = AC_VM_GUEST_OS_MLVM,
    .attr      = { .inputBitSize = 0x21, .outputBitSize = 0x24 },
    .eVMType   = AC_OTHER,
    .eSmmuType = AC_SMMU_IPA_EQUALS_PA
  }
};

/* 0x857733c4 HYP_RW */
ACSharedVMType  ACSharedVMList[4] = {
  { .eSharedVM = AC_VM_ADSP_SHARED,       .eMappingVM = AC_VM_ADSP_Q6_ELF },
  { .eSharedVM = AC_VM_SPSS_SP_SHARED,    .eMappingVM = AC_VM_SPSS_SP     },
  { .eSharedVM = AC_VM_SPSS_HLOS_SHARED,  .eMappingVM = AC_VM_SPSS_SP     },
  { .eSharedVM = AC_VM_KERNEL_PROTECTION, .eMappingVM = AC_VM_HLOS        }
};

/* 0x857733e4 HYP_RW */
uint32  uACSharedVMListMapSize = 4;

/* 0x857733e8 HYP_RW */
ACRegion  unmapRegions[5] = {
  { .uMemoryStart = 0x87500000ULL, .uMemorySize = 0x400000  },
  { .uMemoryStart = 0x86300000ULL, .uMemorySize = 0x1200000 },
  { .uMemoryStart = 0x86200000ULL, .uMemorySize = 0xc0000   },
  { .uMemoryStart = 0x862c3000ULL, .uMemorySize = 0x19000   },
  { .uMemoryStart = 0x862dd000ULL, .uMemorySize = 0x23000   }
};

/* 0x85773438 HYP_RW */
uint16  sidWhitelist[54] = {
  0x1820,
  0x1821,
  0x1822,
  0x1823,
  0x1824,
  0x1825,
  0x1920,
  0x1921,
  0x1922,
  0x1923,
  0x1924,
  0x1925,
  0x1926,
  0x1927,
  0x1928,
  0x1929,
  0x192a,
  0x192b,
  0x192c,
  0x192d,
  0x192e,
  0x192f,
  0x1930,
  0x1931,
  0x1932,
  0x1933,
  0x1934,
  0x1935,
  0x1936,
  0x1937,
  0x1460,
  0x1461,
  0x1462,
  0x1463,
  0x1464,
  0x1465,
  0x1466,
  0x1467,
  0x1468,
  0x1469,
  0x146a,
  0x146b,
  0x146c,
  0x146d,
  0x146e,
  0x146f,
  0x1470,
  0x1471,
  0x1472,
  0x1473,
  0x1474,
  0x1475,
  0x1476,
  0x1477
};

/* 0x857734a8 HYP_RW */
ACTZSubsysSecChannel  ACTZSecChannels[4] = {
  {
    .IPAaddr   = 0x862c0000ULL,
    .IPAsize   = 0x1000,
    .dstVM     = { 0x15, 0xf  },
    .dstVMperm ={ 6,                   6    },
    .dstVMCnt  = 2
  },
  {
    .IPAaddr   = 0x862c1000ULL,
    .IPAsize   = 0x1000,
    .dstVM     = { 0x15, 0x16 },
    .dstVMperm ={ 6,                   6    },
    .dstVMCnt  = 2
  },
  {
    .IPAaddr   = 0x862c2000ULL,
    .IPAsize   = 0x1000,
    .dstVM     = { 0x15, 0x18 },
    .dstVMperm ={ 6,                   6    },
    .dstVMCnt  = 2
  },
  {
    .IPAaddr   = 0x862dc000ULL,
    .IPAsize   = 0x1000,
    .dstVM     = { 0x15, 0x2a },
    .dstVMperm ={ 6,                   6    },
    .dstVMCnt  = 2
  }
};

/* 0x85773588 HYP_RW */
uint32  ACTZSecChannelLength = 4;

/* 0x8577358c HYP_RW */
uint8  ACDeviceMemoryMapSize = 1;

/* 0x857735b0 HYP_RW */
ACTZSubsysMSAChannel  ACIPADatabuffer[3] = {
  {
    .IPAaddr   = 0xa0000000ULL,
    .IPAsize   = 0x1000000,
    .dstVM     = { 0x1c, 0xf, 0x2b },
    .dstVMperm ={ 4,                   6,   6    },
    .dstVMCnt  = 3
  },
  {
    .IPAaddr   = 0xa1000000ULL,
    .IPAsize   = 0x2c00000,
    .dstVM     = { 0x1c, 0xf, 0x2b },
    .dstVMperm ={ 6,                   6,   6    },
    .dstVMCnt  = 3
  },
  {
    .IPAaddr   = 0xa3c00000ULL,
    .IPAsize   = 0x1000000,
    .dstVM     = { 0x1c, 3 },
    .dstVMperm ={ 6,                   6 },
    .dstVMCnt  = 2
  }
};

/* 0x85773658 HYP_RW */
uint32  uACIPADatabufferSize = 3;

/* 0x858bc668 HYP_ZI */
// Ranges ACAllowAccessToSmmuProtectedRegions may open up; empty on this
// target (uDebugWhiteListCount is 0), so it takes no storage.
ACRegion  debugWhiteList[0];
