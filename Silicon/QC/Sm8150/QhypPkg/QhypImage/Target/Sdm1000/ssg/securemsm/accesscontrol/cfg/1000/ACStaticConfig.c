/** @file
  QHYP port of ssg/securemsm/accesscontrol/cfg/1000/ACStaticConfig.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Access control static configuration: device memory map, VM configuration,
  shared VMs, unmapped regions, TZ secure channels and SID whitelists.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x85756968 HYP_CODE1 */
const uint32  uDebugWhiteListCount;

/* 0x8575696c HYP_CODE1 */
// The stock symbol is 2 bytes, but ACValidateSid reads it as 32 bits together
// with the 2 zero pad bytes that follow; uint32 gives the same value.
const uint32  uSidWhitelistCount;

/* 0x85756970 HYP_CODE1 */
const uint32  uUnmapRegionsCount = 4;

/* 0x85756974 HYP_CODE1 */
const uint32  uVmidCfgArrCount = 0x1f;

/* 0x85756978 HYP_CODE1 */
const ACDeviceMemoryInfo  ACDeviceMemoryMap[2] = {
  { .size  = 0x80000000ULL,  .valid = 1 },
  { .start = 0x400000000ULL, .size  = 0x300000000ULL, .valid = 1}
};

/* 0x85772288 HYP_RW */
ACVmidCfg  vmidCfgArr[31] = {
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
  }
};

/* 0x857724f4 HYP_RW */
ACSharedVMType  ACSharedVMList[4] = {
  { .eSharedVM = AC_VM_ADSP_SHARED,       .eMappingVM = AC_VM_ADSP_Q6_ELF },
  { .eSharedVM = AC_VM_SPSS_SP_SHARED,    .eMappingVM = AC_VM_SPSS_SP     },
  { .eSharedVM = AC_VM_SPSS_HLOS_SHARED,  .eMappingVM = AC_VM_SPSS_SP     },
  { .eSharedVM = AC_VM_KERNEL_PROTECTION, .eMappingVM = AC_VM_HLOS        }
};

/* 0x85772514 HYP_RW */
uint32  uACSharedVMListMapSize = 4;

/* 0x85772518 HYP_RW */
ACRegion  unmapRegions[4] = {
  { .uMemoryStart = 0x87500000ULL, .uMemorySize = 0x500000  },
  { .uMemoryStart = 0x86300000ULL, .uMemorySize = 0x1200000 },
  { .uMemoryStart = 0x86200000ULL, .uMemorySize = 0xc0000   },
  { .uMemoryStart = 0x862c3000ULL, .uMemorySize = 0x3d000   }
};

/* 0x85772558 HYP_RW */
ACTZSubsysSecChannel  ACTZSecChannels[3] = {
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
  }
};

/* 0x85772600 HYP_RW */
uint32  ACTZSecChannelLength = 3;

/* 0x85772604 HYP_RW */
uint8  ACDeviceMemoryMapSize = 2;

/* 0x85772608 HYP_RW */
struct ACTZSubsysChannel  ACWlanDataBuffers[2] = {
  {
    .IPAaddr   = 0x8bc00000ULL,
    .IPAsize   = 0x4000,
    .dstVM     = { 0xf, 0x18, 3 },
    .dstVMperm ={ 6,                  6,    4 },
    .dstVMCnt  = 3
  },
  {
    .IPAaddr   = 0x8bc04000ULL,
    .IPAsize   = 0x17c000,
    .dstVM     = { 0xf, 0x18, 0x19, 3 },
    .dstVMperm ={ 6,                  6,    6, 4},
    .dstVMCnt  = 4
  }
};

/* 0x85772678 HYP_RW */
uint32  ACWlanDataBuffersSize = 2;

/* 0x858bede0 HYP_ZI */
// Ranges ACAllowAccessToSmmuProtectedRegions may open up; empty on this
// target (uDebugWhiteListCount is 0), so it takes no storage.
ACRegion  debugWhiteList[0];

/* 0x858bede0 HYP_ZI */
// SIDs ACValidateSid accepts; empty on this target (uSidWhitelistCount is 0).
uint32  sidWhitelist[0];
