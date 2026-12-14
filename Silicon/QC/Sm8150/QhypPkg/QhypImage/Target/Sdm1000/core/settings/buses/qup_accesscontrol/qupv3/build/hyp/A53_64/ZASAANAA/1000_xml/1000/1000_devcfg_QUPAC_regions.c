/** @file
  QHYP port of core/settings/buses/qup_accesscontrol/qupv3/build/hyp/A53_64/ZASAANAA/1000_xml/1000/1000_devcfg_QUPAC_regions.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  QUP v3 access control regions: the register regions and internal SIDs of
  each serial engine.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static ACRegion  AC_REGION_QUP_0I0[1];
static ACRegion  AC_REGION_QUP_0I0I[1];
static uint32    AC_InternalSID_QUP_0I0I[1];
static ACRegion  AC_REGION_QUP_0I1[1];
static uint32    AC_InternalSID_QUP_0I1[1];
static ACRegion  AC_REGION_QUP_0I1I[1];
static uint32    AC_InternalSID_QUP_0I1I[1];
static ACRegion  AC_REGION_QUP_0I2[1];
static uint32    AC_InternalSID_QUP_0I2[1];
static ACRegion  AC_REGION_QUP_0I2I[1];
static uint32    AC_InternalSID_QUP_0I2I[1];
static ACRegion  AC_REGION_QUP_0I3[1];
static uint32    AC_InternalSID_QUP_0I3[1];
static ACRegion  AC_REGION_QUP_0I3I[1];
static uint32    AC_InternalSID_QUP_0I3I[1];
static ACRegion  AC_REGION_QUP_0I4[1];
static uint32    AC_InternalSID_QUP_0I4[1];
static ACRegion  AC_REGION_QUP_0I4I[1];
static uint32    AC_InternalSID_QUP_0I4I[1];
static ACRegion  AC_REGION_QUP_0I5[1];
static uint32    AC_InternalSID_QUP_0I5[1];
static ACRegion  AC_REGION_QUP_0I5I[1];
static uint32    AC_InternalSID_QUP_0I5I[1];
static ACRegion  AC_REGION_QUP_0I6[1];
static uint32    AC_InternalSID_QUP_0I6[1];
static ACRegion  AC_REGION_QUP_0I6I[1];
static uint32    AC_InternalSID_QUP_0I6I[1];
static ACRegion  AC_REGION_QUP_0I7[1];
static uint32    AC_InternalSID_QUP_0I7[1];
static ACRegion  AC_REGION_QUP_0I7I[1];
static uint32    AC_InternalSID_QUP_0I7I[1];
static ACRegion  AC_REGION_QUP_0I8[1];
static uint32    AC_InternalSID_QUP_0I8[1];
static ACRegion  AC_REGION_QUP_0I8I[1];
static uint32    AC_InternalSID_QUP_0I8I[1];
static ACRegion  AC_REGION_QUP_0I9[1];
static uint32    AC_InternalSID_QUP_0I9[1];
static ACRegion  AC_REGION_QUP_0I9I[1];
static uint32    AC_InternalSID_QUP_0I9I[1];
static ACRegion  AC_REGION_QUP_0I10[1];
static uint32    AC_InternalSID_QUP_0I10[1];
static ACRegion  AC_REGION_QUP_0I10I[1];
static uint32    AC_InternalSID_QUP_0I10I[1];
static ACRegion  AC_REGION_QUP_0I11[1];
static uint32    AC_InternalSID_QUP_0I11[1];
static ACRegion  AC_REGION_QUP_0I11I[1];
static uint32    AC_InternalSID_QUP_0I11I[1];
static ACRegion  AC_REGION_QUP_0I12[1];
static uint32    AC_InternalSID_QUP_0I12[1];
static ACRegion  AC_REGION_QUP_0I12I[1];
static uint32    AC_InternalSID_QUP_0I12I[1];
static ACRegion  AC_REGION_QUP_0S0[2];
static uint32    AC_InternalSID_QUP_0S0[1];
static ACRegion  AC_REGION_QUP_0S0S[1];
static ACRegion  AC_REGION_QUP_0S0G0[2];
static ACRegion  AC_REGION_QUP_0S0G2[2];
static ACRegion  AC_REGION_QUP_0S1[2];
static uint32    AC_InternalSID_QUP_0S1[1];
static ACRegion  AC_REGION_QUP_0S1S[1];
static ACRegion  AC_REGION_QUP_0S1G0[2];
static ACRegion  AC_REGION_QUP_0S1G2[2];
static ACRegion  AC_REGION_QUP_0S2[2];
static uint32    AC_InternalSID_QUP_0S2[1];
static ACRegion  AC_REGION_QUP_0S2S[1];
static ACRegion  AC_REGION_QUP_0S2G0[2];
static ACRegion  AC_REGION_QUP_0S2G2[2];
static ACRegion  AC_REGION_QUP_0S3[2];
static uint32    AC_InternalSID_QUP_0S3[1];
static ACRegion  AC_REGION_QUP_0S3S[1];
static ACRegion  AC_REGION_QUP_0S3G0[2];
static ACRegion  AC_REGION_QUP_0S3G2[2];
static ACRegion  AC_REGION_QUP_0S4[2];
static uint32    AC_InternalSID_QUP_0S4[1];
static ACRegion  AC_REGION_QUP_0S4S[1];
static ACRegion  AC_REGION_QUP_0S4G0[2];
static ACRegion  AC_REGION_QUP_0S4G2[2];
static ACRegion  AC_REGION_QUP_0S5[2];
static uint32    AC_InternalSID_QUP_0S5[1];
static ACRegion  AC_REGION_QUP_0S5S[1];
static ACRegion  AC_REGION_QUP_0S5G0[2];
static ACRegion  AC_REGION_QUP_0S5G2[2];
static ACRegion  AC_REGION_QUP_0S6[2];
static uint32    AC_InternalSID_QUP_0S6[1];
static ACRegion  AC_REGION_QUP_0S6S[1];
static ACRegion  AC_REGION_QUP_0S6G0[2];
static ACRegion  AC_REGION_QUP_0S6G2[2];
static ACRegion  AC_REGION_QUP_0S7[2];
static uint32    AC_InternalSID_QUP_0S7[1];
static ACRegion  AC_REGION_QUP_0S7S[1];
static ACRegion  AC_REGION_QUP_0S7G0[2];
static ACRegion  AC_REGION_QUP_0S7G2[2];
static ACRegion  AC_REGION_QUP_0C[4];
static ACRegion  AC_REGION_QUP_0CS[2];
static ACRegion  AC_REGION_QUP_1I0[1];
static ACRegion  AC_REGION_QUP_1I0I[1];
static uint32    AC_InternalSID_QUP_1I0I[1];
static ACRegion  AC_REGION_QUP_1I1[1];
static uint32    AC_InternalSID_QUP_1I1[1];
static ACRegion  AC_REGION_QUP_1I1I[1];
static uint32    AC_InternalSID_QUP_1I1I[1];
static ACRegion  AC_REGION_QUP_1I2[1];
static uint32    AC_InternalSID_QUP_1I2[1];
static ACRegion  AC_REGION_QUP_1I2I[1];
static uint32    AC_InternalSID_QUP_1I2I[1];
static ACRegion  AC_REGION_QUP_1I3[1];
static uint32    AC_InternalSID_QUP_1I3[1];
static ACRegion  AC_REGION_QUP_1I3I[1];
static uint32    AC_InternalSID_QUP_1I3I[1];
static ACRegion  AC_REGION_QUP_1I4[1];
static uint32    AC_InternalSID_QUP_1I4[1];
static ACRegion  AC_REGION_QUP_1I4I[1];
static uint32    AC_InternalSID_QUP_1I4I[1];
static ACRegion  AC_REGION_QUP_1I5[1];
static uint32    AC_InternalSID_QUP_1I5[1];
static ACRegion  AC_REGION_QUP_1I5I[1];
static uint32    AC_InternalSID_QUP_1I5I[1];
static ACRegion  AC_REGION_QUP_1I6[1];
static uint32    AC_InternalSID_QUP_1I6[1];
static ACRegion  AC_REGION_QUP_1I6I[1];
static uint32    AC_InternalSID_QUP_1I6I[1];
static ACRegion  AC_REGION_QUP_1I7[1];
static uint32    AC_InternalSID_QUP_1I7[1];
static ACRegion  AC_REGION_QUP_1I7I[1];
static uint32    AC_InternalSID_QUP_1I7I[1];
static ACRegion  AC_REGION_QUP_1I8[1];
static uint32    AC_InternalSID_QUP_1I8[1];
static ACRegion  AC_REGION_QUP_1I8I[1];
static uint32    AC_InternalSID_QUP_1I8I[1];
static ACRegion  AC_REGION_QUP_1I9[1];
static uint32    AC_InternalSID_QUP_1I9[1];
static ACRegion  AC_REGION_QUP_1I9I[1];
static uint32    AC_InternalSID_QUP_1I9I[1];
static ACRegion  AC_REGION_QUP_1I10[1];
static uint32    AC_InternalSID_QUP_1I10[1];
static ACRegion  AC_REGION_QUP_1I10I[1];
static uint32    AC_InternalSID_QUP_1I10I[1];
static ACRegion  AC_REGION_QUP_1I11[1];
static uint32    AC_InternalSID_QUP_1I11[1];
static ACRegion  AC_REGION_QUP_1I11I[1];
static uint32    AC_InternalSID_QUP_1I11I[1];
static ACRegion  AC_REGION_QUP_1I12[1];
static uint32    AC_InternalSID_QUP_1I12[1];
static ACRegion  AC_REGION_QUP_1I12I[1];
static uint32    AC_InternalSID_QUP_1I12I[1];
static ACRegion  AC_REGION_QUP_1S0[2];
static uint32    AC_InternalSID_QUP_1S0[1];
static ACRegion  AC_REGION_QUP_1S0S[1];
static ACRegion  AC_REGION_QUP_1S0G0[2];
static ACRegion  AC_REGION_QUP_1S0G2[2];
static ACRegion  AC_REGION_QUP_1S1[2];
static uint32    AC_InternalSID_QUP_1S1[1];
static ACRegion  AC_REGION_QUP_1S1S[1];
static ACRegion  AC_REGION_QUP_1S1G0[2];
static ACRegion  AC_REGION_QUP_1S1G2[2];
static ACRegion  AC_REGION_QUP_1S2[2];
static uint32    AC_InternalSID_QUP_1S2[1];
static ACRegion  AC_REGION_QUP_1S2S[1];
static ACRegion  AC_REGION_QUP_1S2G0[2];
static ACRegion  AC_REGION_QUP_1S2G2[2];
static ACRegion  AC_REGION_QUP_1S3[2];
static uint32    AC_InternalSID_QUP_1S3[1];
static ACRegion  AC_REGION_QUP_1S3S[1];
static ACRegion  AC_REGION_QUP_1S3G0[2];
static ACRegion  AC_REGION_QUP_1S3G2[2];
static ACRegion  AC_REGION_QUP_1S4[2];
static uint32    AC_InternalSID_QUP_1S4[1];
static ACRegion  AC_REGION_QUP_1S4S[1];
static ACRegion  AC_REGION_QUP_1S4G0[2];
static ACRegion  AC_REGION_QUP_1S4G2[2];
static ACRegion  AC_REGION_QUP_1S5[2];
static uint32    AC_InternalSID_QUP_1S5[1];
static ACRegion  AC_REGION_QUP_1S5S[1];
static ACRegion  AC_REGION_QUP_1S5G0[2];
static ACRegion  AC_REGION_QUP_1S5G2[2];
static ACRegion  AC_REGION_QUP_1C[4];
static ACRegion  AC_REGION_QUP_1CS[2];
static ACRegion  AC_REGION_QUP_2I0[1];
static ACRegion  AC_REGION_QUP_2I0I[1];
static uint32    AC_InternalSID_QUP_2I0I[1];
static ACRegion  AC_REGION_QUP_2I1[1];
static uint32    AC_InternalSID_QUP_2I1[1];
static ACRegion  AC_REGION_QUP_2I1I[1];
static uint32    AC_InternalSID_QUP_2I1I[1];
static ACRegion  AC_REGION_QUP_2I2[1];
static uint32    AC_InternalSID_QUP_2I2[1];
static ACRegion  AC_REGION_QUP_2I2I[1];
static uint32    AC_InternalSID_QUP_2I2I[1];
static ACRegion  AC_REGION_QUP_2I3[1];
static uint32    AC_InternalSID_QUP_2I3[1];
static ACRegion  AC_REGION_QUP_2I3I[1];
static uint32    AC_InternalSID_QUP_2I3I[1];
static ACRegion  AC_REGION_QUP_2I4[1];
static uint32    AC_InternalSID_QUP_2I4[1];
static ACRegion  AC_REGION_QUP_2I4I[1];
static uint32    AC_InternalSID_QUP_2I4I[1];
static ACRegion  AC_REGION_QUP_2I5[1];
static uint32    AC_InternalSID_QUP_2I5[1];
static ACRegion  AC_REGION_QUP_2I5I[1];
static uint32    AC_InternalSID_QUP_2I5I[1];
static ACRegion  AC_REGION_QUP_2I6[1];
static uint32    AC_InternalSID_QUP_2I6[1];
static ACRegion  AC_REGION_QUP_2I6I[1];
static uint32    AC_InternalSID_QUP_2I6I[1];
static ACRegion  AC_REGION_QUP_2I7[1];
static uint32    AC_InternalSID_QUP_2I7[1];
static ACRegion  AC_REGION_QUP_2I7I[1];
static uint32    AC_InternalSID_QUP_2I7I[1];
static ACRegion  AC_REGION_QUP_2I8[1];
static uint32    AC_InternalSID_QUP_2I8[1];
static ACRegion  AC_REGION_QUP_2I8I[1];
static uint32    AC_InternalSID_QUP_2I8I[1];
static ACRegion  AC_REGION_QUP_2I9[1];
static uint32    AC_InternalSID_QUP_2I9[1];
static ACRegion  AC_REGION_QUP_2I9I[1];
static uint32    AC_InternalSID_QUP_2I9I[1];
static ACRegion  AC_REGION_QUP_2I10[1];
static uint32    AC_InternalSID_QUP_2I10[1];
static ACRegion  AC_REGION_QUP_2I10I[1];
static uint32    AC_InternalSID_QUP_2I10I[1];
static ACRegion  AC_REGION_QUP_2I11[1];
static uint32    AC_InternalSID_QUP_2I11[1];
static ACRegion  AC_REGION_QUP_2I11I[1];
static uint32    AC_InternalSID_QUP_2I11I[1];
static ACRegion  AC_REGION_QUP_2I12[1];
static uint32    AC_InternalSID_QUP_2I12[1];
static ACRegion  AC_REGION_QUP_2I12I[1];
static uint32    AC_InternalSID_QUP_2I12I[1];
static ACRegion  AC_REGION_QUP_2S0[2];
static uint32    AC_InternalSID_QUP_2S0[1];
static ACRegion  AC_REGION_QUP_2S0S[1];
static ACRegion  AC_REGION_QUP_2S0G0[2];
static ACRegion  AC_REGION_QUP_2S0G2[2];
static ACRegion  AC_REGION_QUP_2S1[2];
static uint32    AC_InternalSID_QUP_2S1[1];
static ACRegion  AC_REGION_QUP_2S1S[1];
static ACRegion  AC_REGION_QUP_2S1G0[2];
static ACRegion  AC_REGION_QUP_2S1G2[2];
static ACRegion  AC_REGION_QUP_2S2[2];
static uint32    AC_InternalSID_QUP_2S2[1];
static ACRegion  AC_REGION_QUP_2S2S[1];
static ACRegion  AC_REGION_QUP_2S2G0[2];
static ACRegion  AC_REGION_QUP_2S2G2[2];
static ACRegion  AC_REGION_QUP_2S3[2];
static uint32    AC_InternalSID_QUP_2S3[1];
static ACRegion  AC_REGION_QUP_2S3S[1];
static ACRegion  AC_REGION_QUP_2S3G0[2];
static ACRegion  AC_REGION_QUP_2S3G2[2];
static ACRegion  AC_REGION_QUP_2S4[2];
static uint32    AC_InternalSID_QUP_2S4[1];
static ACRegion  AC_REGION_QUP_2S4S[1];
static ACRegion  AC_REGION_QUP_2S4G0[2];
static ACRegion  AC_REGION_QUP_2S4G2[2];
static ACRegion  AC_REGION_QUP_2S5[2];
static uint32    AC_InternalSID_QUP_2S5[1];
static ACRegion  AC_REGION_QUP_2S5S[1];
static ACRegion  AC_REGION_QUP_2S5G0[2];
static ACRegion  AC_REGION_QUP_2S5G2[2];
static ACRegion  AC_REGION_QUP_2C[4];
static ACRegion  AC_REGION_QUP_2CS[2];
static uint32    AC_InternalSID_QUP_0I0[1];
static uint32    AC_InternalSID_QUP_1I0[1];
static uint32    AC_InternalSID_QUP_2I0[1];

/* 0x8575b700 HYP_RW */
static ACRegion  AC_REGION_QUP_0I0[1] = {
  { .uMemoryStart = 0x820000, .uMemorySize = 0x4000 }
};

/* 0x8575b710 HYP_RW */
ACDeviceInfo  device_qup_0i0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I0,
  .pInternalSidList = &AC_InternalSID_QUP_0I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b740 HYP_RW */
static ACRegion  AC_REGION_QUP_0I0I[1] = {
  { .uMemoryStart = 0x810000, .uMemorySize = 0x1000 }
};

/* 0x8575b750 HYP_RW */
static uint32  AC_InternalSID_QUP_0I0I[1] = { 0x20 };

/* 0x8575b758 HYP_RW */
ACDeviceInfo  device_qup_0i0i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I0I,
  .pInternalSidList = &AC_InternalSID_QUP_0I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b788 HYP_RW */
static ACRegion  AC_REGION_QUP_0I1[1] = {
  { .uMemoryStart = 0x824000, .uMemorySize = 0x4000 }
};

/* 0x8575b798 HYP_RW */
static uint32  AC_InternalSID_QUP_0I1[1] = { 1 };

/* 0x8575b7a0 HYP_RW */
ACDeviceInfo  device_qup_0i1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I1,
  .pInternalSidList = &AC_InternalSID_QUP_0I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b7d0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I1I[1] = {
  { .uMemoryStart = 0x811000, .uMemorySize = 0x1000 }
};

/* 0x8575b7e0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I1I[1] = { 0x21 };

/* 0x8575b7e8 HYP_RW */
ACDeviceInfo  device_qup_0i1i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I1I,
  .pInternalSidList = &AC_InternalSID_QUP_0I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b818 HYP_RW */
static ACRegion  AC_REGION_QUP_0I2[1] = {
  { .uMemoryStart = 0x828000, .uMemorySize = 0x4000 }
};

/* 0x8575b828 HYP_RW */
static uint32  AC_InternalSID_QUP_0I2[1] = { 2 };

/* 0x8575b830 HYP_RW */
ACDeviceInfo  device_qup_0i2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I2,
  .pInternalSidList = &AC_InternalSID_QUP_0I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b860 HYP_RW */
static ACRegion  AC_REGION_QUP_0I2I[1] = {
  { .uMemoryStart = 0x812000, .uMemorySize = 0x1000 }
};

/* 0x8575b870 HYP_RW */
static uint32  AC_InternalSID_QUP_0I2I[1] = { 0x22 };

/* 0x8575b878 HYP_RW */
ACDeviceInfo  device_qup_0i2i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I2I,
  .pInternalSidList = &AC_InternalSID_QUP_0I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b8a8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I3[1] = {
  { .uMemoryStart = 0x82c000, .uMemorySize = 0x4000 }
};

/* 0x8575b8b8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I3[1] = { 3 };

/* 0x8575b8c0 HYP_RW */
ACDeviceInfo  device_qup_0i3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I3,
  .pInternalSidList = &AC_InternalSID_QUP_0I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b8f0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I3I[1] = {
  { .uMemoryStart = 0x813000, .uMemorySize = 0x1000 }
};

/* 0x8575b900 HYP_RW */
static uint32  AC_InternalSID_QUP_0I3I[1] = { 0x23 };

/* 0x8575b908 HYP_RW */
ACDeviceInfo  device_qup_0i3i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I3I,
  .pInternalSidList = &AC_InternalSID_QUP_0I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b938 HYP_RW */
static ACRegion  AC_REGION_QUP_0I4[1] = {
  { .uMemoryStart = 0x830000, .uMemorySize = 0x4000 }
};

/* 0x8575b948 HYP_RW */
static uint32  AC_InternalSID_QUP_0I4[1] = { 4 };

/* 0x8575b950 HYP_RW */
ACDeviceInfo  device_qup_0i4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I4,
  .pInternalSidList = &AC_InternalSID_QUP_0I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b980 HYP_RW */
static ACRegion  AC_REGION_QUP_0I4I[1] = {
  { .uMemoryStart = 0x814000, .uMemorySize = 0x1000 }
};

/* 0x8575b990 HYP_RW */
static uint32  AC_InternalSID_QUP_0I4I[1] = { 0x24 };

/* 0x8575b998 HYP_RW */
ACDeviceInfo  device_qup_0i4i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I4I,
  .pInternalSidList = &AC_InternalSID_QUP_0I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575b9c8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I5[1] = {
  { .uMemoryStart = 0x834000, .uMemorySize = 0x4000 }
};

/* 0x8575b9d8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I5[1] = { 5 };

/* 0x8575b9e0 HYP_RW */
ACDeviceInfo  device_qup_0i5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I5,
  .pInternalSidList = &AC_InternalSID_QUP_0I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ba10 HYP_RW */
static ACRegion  AC_REGION_QUP_0I5I[1] = {
  { .uMemoryStart = 0x815000, .uMemorySize = 0x1000 }
};

/* 0x8575ba20 HYP_RW */
static uint32  AC_InternalSID_QUP_0I5I[1] = { 0x25 };

/* 0x8575ba28 HYP_RW */
ACDeviceInfo  device_qup_0i5i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I5I,
  .pInternalSidList = &AC_InternalSID_QUP_0I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ba58 HYP_RW */
static ACRegion  AC_REGION_QUP_0I6[1] = {
  { .uMemoryStart = 0x838000, .uMemorySize = 0x4000 }
};

/* 0x8575ba68 HYP_RW */
static uint32  AC_InternalSID_QUP_0I6[1] = { 6 };

/* 0x8575ba70 HYP_RW */
ACDeviceInfo  device_qup_0i6_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I6,
  .pInternalSidList = &AC_InternalSID_QUP_0I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575baa0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I6I[1] = {
  { .uMemoryStart = 0x816000, .uMemorySize = 0x1000 }
};

/* 0x8575bab0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I6I[1] = { 0x26 };

/* 0x8575bab8 HYP_RW */
ACDeviceInfo  device_qup_0i6i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I6I,
  .pInternalSidList = &AC_InternalSID_QUP_0I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bae8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I7[1] = {
  { .uMemoryStart = 0x83c000, .uMemorySize = 0x4000 }
};

/* 0x8575baf8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I7[1] = { 7 };

/* 0x8575bb00 HYP_RW */
ACDeviceInfo  device_qup_0i7_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I7,
  .pInternalSidList = &AC_InternalSID_QUP_0I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bb30 HYP_RW */
static ACRegion  AC_REGION_QUP_0I7I[1] = {
  { .uMemoryStart = 0x817000, .uMemorySize = 0x1000 }
};

/* 0x8575bb40 HYP_RW */
static uint32  AC_InternalSID_QUP_0I7I[1] = { 0x27 };

/* 0x8575bb48 HYP_RW */
ACDeviceInfo  device_qup_0i7i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I7I,
  .pInternalSidList = &AC_InternalSID_QUP_0I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bb78 HYP_RW */
static ACRegion  AC_REGION_QUP_0I8[1] = {
  { .uMemoryStart = 0x840000, .uMemorySize = 0x4000 }
};

/* 0x8575bb88 HYP_RW */
static uint32  AC_InternalSID_QUP_0I8[1] = { 8 };

/* 0x8575bb90 HYP_RW */
ACDeviceInfo  device_qup_0i8_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I8,
  .pInternalSidList = &AC_InternalSID_QUP_0I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bbc0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I8I[1] = {
  { .uMemoryStart = 0x818000, .uMemorySize = 0x1000 }
};

/* 0x8575bbd0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I8I[1] = { 0x28 };

/* 0x8575bbd8 HYP_RW */
ACDeviceInfo  device_qup_0i8i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I8I,
  .pInternalSidList = &AC_InternalSID_QUP_0I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bc08 HYP_RW */
static ACRegion  AC_REGION_QUP_0I9[1] = {
  { .uMemoryStart = 0x844000, .uMemorySize = 0x4000 }
};

/* 0x8575bc18 HYP_RW */
static uint32  AC_InternalSID_QUP_0I9[1] = { 9 };

/* 0x8575bc20 HYP_RW */
ACDeviceInfo  device_qup_0i9_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I9,
  .pInternalSidList = &AC_InternalSID_QUP_0I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bc50 HYP_RW */
static ACRegion  AC_REGION_QUP_0I9I[1] = {
  { .uMemoryStart = 0x819000, .uMemorySize = 0x1000 }
};

/* 0x8575bc60 HYP_RW */
static uint32  AC_InternalSID_QUP_0I9I[1] = { 0x29 };

/* 0x8575bc68 HYP_RW */
ACDeviceInfo  device_qup_0i9i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I9I,
  .pInternalSidList = &AC_InternalSID_QUP_0I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bc98 HYP_RW */
static ACRegion  AC_REGION_QUP_0I10[1] = {
  { .uMemoryStart = 0x848000, .uMemorySize = 0x4000 }
};

/* 0x8575bca8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I10[1] = { 0xa };

/* 0x8575bcb0 HYP_RW */
ACDeviceInfo  device_qup_0i10_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I10,
  .pInternalSidList = &AC_InternalSID_QUP_0I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bce0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I10I[1] = {
  { .uMemoryStart = 0x81a000, .uMemorySize = 0x1000 }
};

/* 0x8575bcf0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I10I[1] = { 0x2a };

/* 0x8575bcf8 HYP_RW */
ACDeviceInfo  device_qup_0i10i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I10I,
  .pInternalSidList = &AC_InternalSID_QUP_0I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bd28 HYP_RW */
static ACRegion  AC_REGION_QUP_0I11[1] = {
  { .uMemoryStart = 0x84c000, .uMemorySize = 0x4000 }
};

/* 0x8575bd38 HYP_RW */
static uint32  AC_InternalSID_QUP_0I11[1] = { 0xb };

/* 0x8575bd40 HYP_RW */
ACDeviceInfo  device_qup_0i11_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I11,
  .pInternalSidList = &AC_InternalSID_QUP_0I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bd70 HYP_RW */
static ACRegion  AC_REGION_QUP_0I11I[1] = {
  { .uMemoryStart = 0x81b000, .uMemorySize = 0x1000 }
};

/* 0x8575bd80 HYP_RW */
static uint32  AC_InternalSID_QUP_0I11I[1] = { 0x2b };

/* 0x8575bd88 HYP_RW */
ACDeviceInfo  device_qup_0i11i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I11I,
  .pInternalSidList = &AC_InternalSID_QUP_0I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575bdb8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I12[1] = {
  { .uMemoryStart = 0x850000, .uMemorySize = 0x4000 }
};

/* 0x8575bdc8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I12[1] = { 0xc };

/* 0x8575bdd0 HYP_RW */
ACDeviceInfo  device_qup_0i12_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I12,
  .pInternalSidList = &AC_InternalSID_QUP_0I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575be00 HYP_RW */
static ACRegion  AC_REGION_QUP_0I12I[1] = {
  { .uMemoryStart = 0x81c000, .uMemorySize = 0x1000 }
};

/* 0x8575be10 HYP_RW */
static uint32  AC_InternalSID_QUP_0I12I[1] = { 0x2c };

/* 0x8575be18 HYP_RW */
ACDeviceInfo  device_qup_0i12i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I12I,
  .pInternalSidList = &AC_InternalSID_QUP_0I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575be48 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0[2] = {
  { .uMemoryStart = 0x880000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x881000, .uMemorySize = 0x1000 }
};

/* 0x8575be68 HYP_RW */
static uint32  AC_InternalSID_QUP_0S0[1] = { 0x10 };

/* 0x8575be70 HYP_RW */
ACDeviceInfo  device_qup_0s0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S0,
  .pInternalSidList = &AC_InternalSID_QUP_0S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575bea0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0S[1] = {
  { .uMemoryStart = 0x882000, .uMemorySize = 0x1000 }
};

/* 0x8575beb0 HYP_RW */
ACDeviceInfo  device_qup_0s0s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0S,
  .uNumMappings    = 1
};

/* 0x8575bee0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0G0[2] = {
  { .uMemoryStart = 0x3100000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3101000, .uMemorySize = 0x1000 }
};

/* 0x8575bf00 HYP_RW */
ACDeviceInfo  device_qup_0s0g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0G0,
  .uNumMappings    = 2
};

/* 0x8575bf30 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0G2[2] = {
  { .uMemoryStart = 0x3102000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3103000, .uMemorySize = 0x1000 }
};

/* 0x8575bf50 HYP_RW */
ACDeviceInfo  device_qup_0s0g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0G2,
  .uNumMappings    = 2
};

/* 0x8575bf80 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1[2] = {
  { .uMemoryStart = 0x884000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x885000, .uMemorySize = 0x1000 }
};

/* 0x8575bfa0 HYP_RW */
static uint32  AC_InternalSID_QUP_0S1[1] = { 0x11 };

/* 0x8575bfa8 HYP_RW */
ACDeviceInfo  device_qup_0s1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S1,
  .pInternalSidList = &AC_InternalSID_QUP_0S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575bfd8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1S[1] = {
  { .uMemoryStart = 0x886000, .uMemorySize = 0x1000 }
};

/* 0x8575bfe8 HYP_RW */
ACDeviceInfo  device_qup_0s1s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1S,
  .uNumMappings    = 1
};

/* 0x8575c018 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1G0[2] = {
  { .uMemoryStart = 0x3172000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3173000, .uMemorySize = 0x1000 }
};

/* 0x8575c038 HYP_RW */
ACDeviceInfo  device_qup_0s1g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1G0,
  .uNumMappings    = 2
};

/* 0x8575c068 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1G2[2] = {
  { .uMemoryStart = 0x3174000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3175000, .uMemorySize = 0x1000 }
};

/* 0x8575c088 HYP_RW */
ACDeviceInfo  device_qup_0s1g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1G2,
  .uNumMappings    = 2
};

/* 0x8575c0b8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2[2] = {
  { .uMemoryStart = 0x888000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x889000, .uMemorySize = 0x1000 }
};

/* 0x8575c0d8 HYP_RW */
static uint32  AC_InternalSID_QUP_0S2[1] = { 0x12 };

/* 0x8575c0e0 HYP_RW */
ACDeviceInfo  device_qup_0s2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S2,
  .pInternalSidList = &AC_InternalSID_QUP_0S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c110 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2S[1] = {
  { .uMemoryStart = 0x88a000, .uMemorySize = 0x1000 }
};

/* 0x8575c120 HYP_RW */
ACDeviceInfo  device_qup_0s2s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2S,
  .uNumMappings    = 1
};

/* 0x8575c150 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2G0[2] = {
  { .uMemoryStart = 0x317e000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x317f000, .uMemorySize = 0x1000 }
};

/* 0x8575c170 HYP_RW */
ACDeviceInfo  device_qup_0s2g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2G0,
  .uNumMappings    = 2
};

/* 0x8575c1a0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2G2[2] = {
  { .uMemoryStart = 0x3180000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3181000, .uMemorySize = 0x1000 }
};

/* 0x8575c1c0 HYP_RW */
ACDeviceInfo  device_qup_0s2g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2G2,
  .uNumMappings    = 2
};

/* 0x8575c1f0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3[2] = {
  { .uMemoryStart = 0x88c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x88d000, .uMemorySize = 0x1000 }
};

/* 0x8575c210 HYP_RW */
static uint32  AC_InternalSID_QUP_0S3[1] = { 0x13 };

/* 0x8575c218 HYP_RW */
ACDeviceInfo  device_qup_0s3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S3,
  .pInternalSidList = &AC_InternalSID_QUP_0S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c248 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3S[1] = {
  { .uMemoryStart = 0x88e000, .uMemorySize = 0x1000 }
};

/* 0x8575c258 HYP_RW */
ACDeviceInfo  device_qup_0s3s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3S,
  .uNumMappings    = 1
};

/* 0x8575c288 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3G0[2] = {
  { .uMemoryStart = 0x3190000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3191000, .uMemorySize = 0x1000 }
};

/* 0x8575c2a8 HYP_RW */
ACDeviceInfo  device_qup_0s3g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3G0,
  .uNumMappings    = 2
};

/* 0x8575c2d8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3G2[2] = {
  { .uMemoryStart = 0x3192000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3193000, .uMemorySize = 0x1000 }
};

/* 0x8575c2f8 HYP_RW */
ACDeviceInfo  device_qup_0s3g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3G2,
  .uNumMappings    = 2
};

/* 0x8575c328 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4[2] = {
  { .uMemoryStart = 0x890000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x891000, .uMemorySize = 0x1000 }
};

/* 0x8575c348 HYP_RW */
static uint32  AC_InternalSID_QUP_0S4[1] = { 0x14 };

/* 0x8575c350 HYP_RW */
ACDeviceInfo  device_qup_0s4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S4,
  .pInternalSidList = &AC_InternalSID_QUP_0S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c380 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4S[1] = {
  { .uMemoryStart = 0x892000, .uMemorySize = 0x1000 }
};

/* 0x8575c390 HYP_RW */
ACDeviceInfo  device_qup_0s4s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4S,
  .uNumMappings    = 1
};

/* 0x8575c3c0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4G0[2] = {
  { .uMemoryStart = 0x3133000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3134000, .uMemorySize = 0x1000 }
};

/* 0x8575c3e0 HYP_RW */
ACDeviceInfo  device_qup_0s4g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4G0,
  .uNumMappings    = 2
};

/* 0x8575c410 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4G2[2] = {
  { .uMemoryStart = 0x3135000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3136000, .uMemorySize = 0x1000 }
};

/* 0x8575c430 HYP_RW */
ACDeviceInfo  device_qup_0s4g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4G2,
  .uNumMappings    = 2
};

/* 0x8575c460 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5[2] = {
  { .uMemoryStart = 0x894000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x895000, .uMemorySize = 0x1000 }
};

/* 0x8575c480 HYP_RW */
static uint32  AC_InternalSID_QUP_0S5[1] = { 0x15 };

/* 0x8575c488 HYP_RW */
ACDeviceInfo  device_qup_0s5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S5,
  .pInternalSidList = &AC_InternalSID_QUP_0S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c4b8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5S[1] = {
  { .uMemoryStart = 0x896000, .uMemorySize = 0x1000 }
};

/* 0x8575c4c8 HYP_RW */
ACDeviceInfo  device_qup_0s5s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5S,
  .uNumMappings    = 1
};

/* 0x8575c4f8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5G0[2] = {
  { .uMemoryStart = 0x3179000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x317a000, .uMemorySize = 0x1000 }
};

/* 0x8575c518 HYP_RW */
ACDeviceInfo  device_qup_0s5g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5G0,
  .uNumMappings    = 2
};

/* 0x8575c548 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5G2[2] = {
  { .uMemoryStart = 0x3177000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3178000, .uMemorySize = 0x1000 }
};

/* 0x8575c568 HYP_RW */
ACDeviceInfo  device_qup_0s5g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5G2,
  .uNumMappings    = 2
};

/* 0x8575c598 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6[2] = {
  { .uMemoryStart = 0x898000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x899000, .uMemorySize = 0x1000 }
};

/* 0x8575c5b8 HYP_RW */
static uint32  AC_InternalSID_QUP_0S6[1] = { 0x16 };

/* 0x8575c5c0 HYP_RW */
ACDeviceInfo  device_qup_0s6_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S6,
  .pInternalSidList = &AC_InternalSID_QUP_0S6,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c5f0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6S[1] = {
  { .uMemoryStart = 0x89a000, .uMemorySize = 0x1000 }
};

/* 0x8575c600 HYP_RW */
ACDeviceInfo  device_qup_0s6s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6S,
  .uNumMappings    = 1
};

/* 0x8575c630 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6G0[2] = {
  { .uMemoryStart = 0x3106000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3107000, .uMemorySize = 0x1000 }
};

/* 0x8575c650 HYP_RW */
ACDeviceInfo  device_qup_0s6g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6G0,
  .uNumMappings    = 2
};

/* 0x8575c680 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6G2[2] = {
  { .uMemoryStart = 0x3104000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3105000, .uMemorySize = 0x1000 }
};

/* 0x8575c6a0 HYP_RW */
ACDeviceInfo  device_qup_0s6g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6G2,
  .uNumMappings    = 2
};

/* 0x8575c6d0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7[2] = {
  { .uMemoryStart = 0x89c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x89d000, .uMemorySize = 0x1000 }
};

/* 0x8575c6f0 HYP_RW */
static uint32  AC_InternalSID_QUP_0S7[1] = { 0x17 };

/* 0x8575c6f8 HYP_RW */
ACDeviceInfo  device_qup_0s7_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S7,
  .pInternalSidList = &AC_InternalSID_QUP_0S7,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575c728 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7S[1] = {
  { .uMemoryStart = 0x89e000, .uMemorySize = 0x1000 }
};

/* 0x8575c738 HYP_RW */
ACDeviceInfo  device_qup_0s7s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7S,
  .uNumMappings    = 1
};

/* 0x8575c768 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7G0[2] = {
  { .uMemoryStart = 0x3162000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3163000, .uMemorySize = 0x1000 }
};

/* 0x8575c788 HYP_RW */
ACDeviceInfo  device_qup_0s7g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7G0,
  .uNumMappings    = 2
};

/* 0x8575c7b8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7G2[2] = {
  { .uMemoryStart = 0x3164000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3165000, .uMemorySize = 0x1000 }
};

/* 0x8575c7d8 HYP_RW */
ACDeviceInfo  device_qup_0s7g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7G2,
  .uNumMappings    = 2
};

/* 0x8575c808 HYP_RW */
static ACRegion  AC_REGION_QUP_0C[4] = {
  { .uMemoryStart = 0x804000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x805000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0x807000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0x8c0000, .uMemorySize = 0x1000 }
};

/* 0x8575c848 HYP_RW */
ACDeviceInfo  device_qup_0c_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0C,
  .uNumMappings    = 4
};

/* 0x8575c878 HYP_RW */
static ACRegion  AC_REGION_QUP_0CS[2] = {
  { .uMemoryStart = 0x80f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x8c1000, .uMemorySize = 0x1000 }
};

/* 0x8575c898 HYP_RW */
ACDeviceInfo  device_qup_0cs_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0CS,
  .uNumMappings    = 2
};

/* 0x8575c8c8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I0[1] = {
  { .uMemoryStart = 0xa20000, .uMemorySize = 0x4000 }
};

/* 0x8575c8d8 HYP_RW */
ACDeviceInfo  device_qup_1i0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I0,
  .pInternalSidList = &AC_InternalSID_QUP_1I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575c908 HYP_RW */
static ACRegion  AC_REGION_QUP_1I0I[1] = {
  { .uMemoryStart = 0xa10000, .uMemorySize = 0x1000 }
};

/* 0x8575c918 HYP_RW */
static uint32  AC_InternalSID_QUP_1I0I[1] = { 0x20 };

/* 0x8575c920 HYP_RW */
ACDeviceInfo  device_qup_1i0i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I0I,
  .pInternalSidList = &AC_InternalSID_QUP_1I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575c950 HYP_RW */
static ACRegion  AC_REGION_QUP_1I1[1] = {
  { .uMemoryStart = 0xa24000, .uMemorySize = 0x4000 }
};

/* 0x8575c960 HYP_RW */
static uint32  AC_InternalSID_QUP_1I1[1] = { 1 };

/* 0x8575c968 HYP_RW */
ACDeviceInfo  device_qup_1i1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I1,
  .pInternalSidList = &AC_InternalSID_QUP_1I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575c998 HYP_RW */
static ACRegion  AC_REGION_QUP_1I1I[1] = {
  { .uMemoryStart = 0xa11000, .uMemorySize = 0x1000 }
};

/* 0x8575c9a8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I1I[1] = { 0x21 };

/* 0x8575c9b0 HYP_RW */
ACDeviceInfo  device_qup_1i1i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I1I,
  .pInternalSidList = &AC_InternalSID_QUP_1I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575c9e0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I2[1] = {
  { .uMemoryStart = 0xa28000, .uMemorySize = 0x4000 }
};

/* 0x8575c9f0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I2[1] = { 2 };

/* 0x8575c9f8 HYP_RW */
ACDeviceInfo  device_qup_1i2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I2,
  .pInternalSidList = &AC_InternalSID_QUP_1I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ca28 HYP_RW */
static ACRegion  AC_REGION_QUP_1I2I[1] = {
  { .uMemoryStart = 0xa12000, .uMemorySize = 0x1000 }
};

/* 0x8575ca38 HYP_RW */
static uint32  AC_InternalSID_QUP_1I2I[1] = { 0x22 };

/* 0x8575ca40 HYP_RW */
ACDeviceInfo  device_qup_1i2i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I2I,
  .pInternalSidList = &AC_InternalSID_QUP_1I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ca70 HYP_RW */
static ACRegion  AC_REGION_QUP_1I3[1] = {
  { .uMemoryStart = 0xa2c000, .uMemorySize = 0x4000 }
};

/* 0x8575ca80 HYP_RW */
static uint32  AC_InternalSID_QUP_1I3[1] = { 3 };

/* 0x8575ca88 HYP_RW */
ACDeviceInfo  device_qup_1i3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I3,
  .pInternalSidList = &AC_InternalSID_QUP_1I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cab8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I3I[1] = {
  { .uMemoryStart = 0xa13000, .uMemorySize = 0x1000 }
};

/* 0x8575cac8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I3I[1] = { 0x23 };

/* 0x8575cad0 HYP_RW */
ACDeviceInfo  device_qup_1i3i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I3I,
  .pInternalSidList = &AC_InternalSID_QUP_1I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cb00 HYP_RW */
static ACRegion  AC_REGION_QUP_1I4[1] = {
  { .uMemoryStart = 0xa30000, .uMemorySize = 0x4000 }
};

/* 0x8575cb10 HYP_RW */
static uint32  AC_InternalSID_QUP_1I4[1] = { 4 };

/* 0x8575cb18 HYP_RW */
ACDeviceInfo  device_qup_1i4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I4,
  .pInternalSidList = &AC_InternalSID_QUP_1I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cb48 HYP_RW */
static ACRegion  AC_REGION_QUP_1I4I[1] = {
  { .uMemoryStart = 0xa14000, .uMemorySize = 0x1000 }
};

/* 0x8575cb58 HYP_RW */
static uint32  AC_InternalSID_QUP_1I4I[1] = { 0x24 };

/* 0x8575cb60 HYP_RW */
ACDeviceInfo  device_qup_1i4i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I4I,
  .pInternalSidList = &AC_InternalSID_QUP_1I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cb90 HYP_RW */
static ACRegion  AC_REGION_QUP_1I5[1] = {
  { .uMemoryStart = 0xa34000, .uMemorySize = 0x4000 }
};

/* 0x8575cba0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I5[1] = { 5 };

/* 0x8575cba8 HYP_RW */
ACDeviceInfo  device_qup_1i5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I5,
  .pInternalSidList = &AC_InternalSID_QUP_1I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cbd8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I5I[1] = {
  { .uMemoryStart = 0xa15000, .uMemorySize = 0x1000 }
};

/* 0x8575cbe8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I5I[1] = { 0x25 };

/* 0x8575cbf0 HYP_RW */
ACDeviceInfo  device_qup_1i5i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I5I,
  .pInternalSidList = &AC_InternalSID_QUP_1I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cc20 HYP_RW */
static ACRegion  AC_REGION_QUP_1I6[1] = {
  { .uMemoryStart = 0xa38000, .uMemorySize = 0x4000 }
};

/* 0x8575cc30 HYP_RW */
static uint32  AC_InternalSID_QUP_1I6[1] = { 6 };

/* 0x8575cc38 HYP_RW */
ACDeviceInfo  device_qup_1i6_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I6,
  .pInternalSidList = &AC_InternalSID_QUP_1I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cc68 HYP_RW */
static ACRegion  AC_REGION_QUP_1I6I[1] = {
  { .uMemoryStart = 0xa16000, .uMemorySize = 0x1000 }
};

/* 0x8575cc78 HYP_RW */
static uint32  AC_InternalSID_QUP_1I6I[1] = { 0x26 };

/* 0x8575cc80 HYP_RW */
ACDeviceInfo  device_qup_1i6i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I6I,
  .pInternalSidList = &AC_InternalSID_QUP_1I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ccb0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I7[1] = {
  { .uMemoryStart = 0xa3c000, .uMemorySize = 0x4000 }
};

/* 0x8575ccc0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I7[1] = { 7 };

/* 0x8575ccc8 HYP_RW */
ACDeviceInfo  device_qup_1i7_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I7,
  .pInternalSidList = &AC_InternalSID_QUP_1I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ccf8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I7I[1] = {
  { .uMemoryStart = 0xa17000, .uMemorySize = 0x1000 }
};

/* 0x8575cd08 HYP_RW */
static uint32  AC_InternalSID_QUP_1I7I[1] = { 0x27 };

/* 0x8575cd10 HYP_RW */
ACDeviceInfo  device_qup_1i7i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I7I,
  .pInternalSidList = &AC_InternalSID_QUP_1I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cd40 HYP_RW */
static ACRegion  AC_REGION_QUP_1I8[1] = {
  { .uMemoryStart = 0xa40000, .uMemorySize = 0x4000 }
};

/* 0x8575cd50 HYP_RW */
static uint32  AC_InternalSID_QUP_1I8[1] = { 8 };

/* 0x8575cd58 HYP_RW */
ACDeviceInfo  device_qup_1i8_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I8,
  .pInternalSidList = &AC_InternalSID_QUP_1I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cd88 HYP_RW */
static ACRegion  AC_REGION_QUP_1I8I[1] = {
  { .uMemoryStart = 0xa18000, .uMemorySize = 0x1000 }
};

/* 0x8575cd98 HYP_RW */
static uint32  AC_InternalSID_QUP_1I8I[1] = { 0x28 };

/* 0x8575cda0 HYP_RW */
ACDeviceInfo  device_qup_1i8i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I8I,
  .pInternalSidList = &AC_InternalSID_QUP_1I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cdd0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I9[1] = {
  { .uMemoryStart = 0xa44000, .uMemorySize = 0x4000 }
};

/* 0x8575cde0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I9[1] = { 9 };

/* 0x8575cde8 HYP_RW */
ACDeviceInfo  device_qup_1i9_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I9,
  .pInternalSidList = &AC_InternalSID_QUP_1I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ce18 HYP_RW */
static ACRegion  AC_REGION_QUP_1I9I[1] = {
  { .uMemoryStart = 0xa19000, .uMemorySize = 0x1000 }
};

/* 0x8575ce28 HYP_RW */
static uint32  AC_InternalSID_QUP_1I9I[1] = { 0x29 };

/* 0x8575ce30 HYP_RW */
ACDeviceInfo  device_qup_1i9i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I9I,
  .pInternalSidList = &AC_InternalSID_QUP_1I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ce60 HYP_RW */
static ACRegion  AC_REGION_QUP_1I10[1] = {
  { .uMemoryStart = 0xa48000, .uMemorySize = 0x4000 }
};

/* 0x8575ce70 HYP_RW */
static uint32  AC_InternalSID_QUP_1I10[1] = { 0xa };

/* 0x8575ce78 HYP_RW */
ACDeviceInfo  device_qup_1i10_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I10,
  .pInternalSidList = &AC_InternalSID_QUP_1I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cea8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I10I[1] = {
  { .uMemoryStart = 0xa1a000, .uMemorySize = 0x1000 }
};

/* 0x8575ceb8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I10I[1] = { 0x2a };

/* 0x8575cec0 HYP_RW */
ACDeviceInfo  device_qup_1i10i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I10I,
  .pInternalSidList = &AC_InternalSID_QUP_1I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cef0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I11[1] = {
  { .uMemoryStart = 0xa4c000, .uMemorySize = 0x4000 }
};

/* 0x8575cf00 HYP_RW */
static uint32  AC_InternalSID_QUP_1I11[1] = { 0xb };

/* 0x8575cf08 HYP_RW */
ACDeviceInfo  device_qup_1i11_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I11,
  .pInternalSidList = &AC_InternalSID_QUP_1I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cf38 HYP_RW */
static ACRegion  AC_REGION_QUP_1I11I[1] = {
  { .uMemoryStart = 0xa1b000, .uMemorySize = 0x1000 }
};

/* 0x8575cf48 HYP_RW */
static uint32  AC_InternalSID_QUP_1I11I[1] = { 0x2b };

/* 0x8575cf50 HYP_RW */
ACDeviceInfo  device_qup_1i11i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I11I,
  .pInternalSidList = &AC_InternalSID_QUP_1I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cf80 HYP_RW */
static ACRegion  AC_REGION_QUP_1I12[1] = {
  { .uMemoryStart = 0xa50000, .uMemorySize = 0x4000 }
};

/* 0x8575cf90 HYP_RW */
static uint32  AC_InternalSID_QUP_1I12[1] = { 0xc };

/* 0x8575cf98 HYP_RW */
ACDeviceInfo  device_qup_1i12_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I12,
  .pInternalSidList = &AC_InternalSID_QUP_1I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575cfc8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I12I[1] = {
  { .uMemoryStart = 0xa1c000, .uMemorySize = 0x1000 }
};

/* 0x8575cfd8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I12I[1] = { 0x2c };

/* 0x8575cfe0 HYP_RW */
ACDeviceInfo  device_qup_1i12i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I12I,
  .pInternalSidList = &AC_InternalSID_QUP_1I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d010 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0[2] = {
  { .uMemoryStart = 0xa80000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa81000, .uMemorySize = 0x1000 }
};

/* 0x8575d030 HYP_RW */
static uint32  AC_InternalSID_QUP_1S0[1] = { 0x10 };

/* 0x8575d038 HYP_RW */
ACDeviceInfo  device_qup_1s0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S0,
  .pInternalSidList = &AC_InternalSID_QUP_1S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d068 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0S[1] = {
  { .uMemoryStart = 0xa82000, .uMemorySize = 0x1000 }
};

/* 0x8575d078 HYP_RW */
ACDeviceInfo  device_qup_1s0s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0S,
  .uNumMappings    = 1
};

/* 0x8575d0a8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0G0[2] = {
  { .uMemoryStart = 0x3958000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3959000, .uMemorySize = 0x1000 }
};

/* 0x8575d0c8 HYP_RW */
ACDeviceInfo  device_qup_1s0g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0G0,
  .uNumMappings    = 2
};

/* 0x8575d0f8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0G2[2] = {
  { .uMemoryStart = 0x395a000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x395b000, .uMemorySize = 0x1000 }
};

/* 0x8575d118 HYP_RW */
ACDeviceInfo  device_qup_1s0g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0G2,
  .uNumMappings    = 2
};

/* 0x8575d148 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1[2] = {
  { .uMemoryStart = 0xa84000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa85000, .uMemorySize = 0x1000 }
};

/* 0x8575d168 HYP_RW */
static uint32  AC_InternalSID_QUP_1S1[1] = { 0x11 };

/* 0x8575d170 HYP_RW */
ACDeviceInfo  device_qup_1s1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S1,
  .pInternalSidList = &AC_InternalSID_QUP_1S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d1a0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1S[1] = {
  { .uMemoryStart = 0xa86000, .uMemorySize = 0x1000 }
};

/* 0x8575d1b0 HYP_RW */
ACDeviceInfo  device_qup_1s1s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1S,
  .uNumMappings    = 1
};

/* 0x8575d1e0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1G0[2] = {
  { .uMemoryStart = 0x3527000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3528000, .uMemorySize = 0x1000 }
};

/* 0x8575d200 HYP_RW */
ACDeviceInfo  device_qup_1s1g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1G0,
  .uNumMappings    = 2
};

/* 0x8575d230 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1G2[2] = {
  { .uMemoryStart = 0x3529000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x352a000, .uMemorySize = 0x1000 }
};

/* 0x8575d250 HYP_RW */
ACDeviceInfo  device_qup_1s1g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1G2,
  .uNumMappings    = 2
};

/* 0x8575d280 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2[2] = {
  { .uMemoryStart = 0xa88000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa89000, .uMemorySize = 0x1000 }
};

/* 0x8575d2a0 HYP_RW */
static uint32  AC_InternalSID_QUP_1S2[1] = { 0x12 };

/* 0x8575d2a8 HYP_RW */
ACDeviceInfo  device_qup_1s2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S2,
  .pInternalSidList = &AC_InternalSID_QUP_1S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d2d8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2S[1] = {
  { .uMemoryStart = 0xa8a000, .uMemorySize = 0x1000 }
};

/* 0x8575d2e8 HYP_RW */
ACDeviceInfo  device_qup_1s2s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2S,
  .uNumMappings    = 1
};

/* 0x8575d318 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2G0[2] = {
  { .uMemoryStart = 0x3509000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x350a000, .uMemorySize = 0x1000 }
};

/* 0x8575d338 HYP_RW */
ACDeviceInfo  device_qup_1s2g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2G0,
  .uNumMappings    = 2
};

/* 0x8575d368 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2G2[2] = {
  { .uMemoryStart = 0x350b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x350c000, .uMemorySize = 0x1000 }
};

/* 0x8575d388 HYP_RW */
ACDeviceInfo  device_qup_1s2g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2G2,
  .uNumMappings    = 2
};

/* 0x8575d3b8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3[2] = {
  { .uMemoryStart = 0xa8c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa8d000, .uMemorySize = 0x1000 }
};

/* 0x8575d3d8 HYP_RW */
static uint32  AC_InternalSID_QUP_1S3[1] = { 0x13 };

/* 0x8575d3e0 HYP_RW */
ACDeviceInfo  device_qup_1s3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S3,
  .pInternalSidList = &AC_InternalSID_QUP_1S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d410 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3S[1] = {
  { .uMemoryStart = 0xa8e000, .uMemorySize = 0x1000 }
};

/* 0x8575d420 HYP_RW */
ACDeviceInfo  device_qup_1s3s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3S,
  .uNumMappings    = 1
};

/* 0x8575d450 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3G0[2] = {
  { .uMemoryStart = 0x395e000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x355f000, .uMemorySize = 0x1000 }
};

/* 0x8575d470 HYP_RW */
ACDeviceInfo  device_qup_1s3g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3G0,
  .uNumMappings    = 2
};

/* 0x8575d4a0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3G2[2] = {
  { .uMemoryStart = 0x395c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x395d000, .uMemorySize = 0x1000 }
};

/* 0x8575d4c0 HYP_RW */
ACDeviceInfo  device_qup_1s3g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3G2,
  .uNumMappings    = 2
};

/* 0x8575d4f0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4[2] = {
  { .uMemoryStart = 0xa90000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa91000, .uMemorySize = 0x1000 }
};

/* 0x8575d510 HYP_RW */
static uint32  AC_InternalSID_QUP_1S4[1] = { 0x14 };

/* 0x8575d518 HYP_RW */
ACDeviceInfo  device_qup_1s4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S4,
  .pInternalSidList = &AC_InternalSID_QUP_1S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d548 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4S[1] = {
  { .uMemoryStart = 0xa92000, .uMemorySize = 0x1000 }
};

/* 0x8575d558 HYP_RW */
ACDeviceInfo  device_qup_1s4s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4S,
  .uNumMappings    = 1
};

/* 0x8575d588 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4G0[2] = {
  { .uMemoryStart = 0x3553000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3554000, .uMemorySize = 0x1000 }
};

/* 0x8575d5a8 HYP_RW */
ACDeviceInfo  device_qup_1s4g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4G0,
  .uNumMappings    = 2
};

/* 0x8575d5d8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4G2[2] = {
  { .uMemoryStart = 0x3555000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3556000, .uMemorySize = 0x1000 }
};

/* 0x8575d5f8 HYP_RW */
ACDeviceInfo  device_qup_1s4g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4G2,
  .uNumMappings    = 2
};

/* 0x8575d628 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5[2] = {
  { .uMemoryStart = 0xa94000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa95000, .uMemorySize = 0x1000 }
};

/* 0x8575d648 HYP_RW */
static uint32  AC_InternalSID_QUP_1S5[1] = { 0x15 };

/* 0x8575d650 HYP_RW */
ACDeviceInfo  device_qup_1s5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S5,
  .pInternalSidList = &AC_InternalSID_QUP_1S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575d680 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5S[1] = {
  { .uMemoryStart = 0xa96000, .uMemorySize = 0x1000 }
};

/* 0x8575d690 HYP_RW */
ACDeviceInfo  device_qup_1s5s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5S,
  .uNumMappings    = 1
};

/* 0x8575d6c0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5G0[2] = {
  { .uMemoryStart = 0x3556000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3555000, .uMemorySize = 0x1000 }
};

/* 0x8575d6e0 HYP_RW */
ACDeviceInfo  device_qup_1s5g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5G0,
  .uNumMappings    = 2
};

/* 0x8575d710 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5G2[2] = {
  { .uMemoryStart = 0x3554000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3553000, .uMemorySize = 0x1000 }
};

/* 0x8575d730 HYP_RW */
ACDeviceInfo  device_qup_1s5g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5G2,
  .uNumMappings    = 2
};

/* 0x8575d760 HYP_RW */
static ACRegion  AC_REGION_QUP_1C[4] = {
  { .uMemoryStart = 0xa04000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa05000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0xa07000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0xac0000, .uMemorySize = 0x1000 }
};

/* 0x8575d7a0 HYP_RW */
ACDeviceInfo  device_qup_1c_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1C,
  .uNumMappings    = 4
};

/* 0x8575d7d0 HYP_RW */
static ACRegion  AC_REGION_QUP_1CS[2] = {
  { .uMemoryStart = 0xa0f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xac1000, .uMemorySize = 0x1000 }
};

/* 0x8575d7f0 HYP_RW */
ACDeviceInfo  device_qup_1cs_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1CS,
  .uNumMappings    = 2
};

/* 0x8575d820 HYP_RW */
static ACRegion  AC_REGION_QUP_2I0[1] = {
  { .uMemoryStart = 0xc20000, .uMemorySize = 0x4000 }
};

/* 0x8575d830 HYP_RW */
ACDeviceInfo  device_qup_2i0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I0,
  .pInternalSidList = &AC_InternalSID_QUP_2I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d860 HYP_RW */
static ACRegion  AC_REGION_QUP_2I0I[1] = {
  { .uMemoryStart = 0xc10000, .uMemorySize = 0x1000 }
};

/* 0x8575d870 HYP_RW */
static uint32  AC_InternalSID_QUP_2I0I[1] = { 0x20 };

/* 0x8575d878 HYP_RW */
ACDeviceInfo  device_qup_2i0i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I0I,
  .pInternalSidList = &AC_InternalSID_QUP_2I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d8a8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I1[1] = {
  { .uMemoryStart = 0xc24000, .uMemorySize = 0x4000 }
};

/* 0x8575d8b8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I1[1] = { 1 };

/* 0x8575d8c0 HYP_RW */
ACDeviceInfo  device_qup_2i1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I1,
  .pInternalSidList = &AC_InternalSID_QUP_2I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d8f0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I1I[1] = {
  { .uMemoryStart = 0xc11000, .uMemorySize = 0x1000 }
};

/* 0x8575d900 HYP_RW */
static uint32  AC_InternalSID_QUP_2I1I[1] = { 0x21 };

/* 0x8575d908 HYP_RW */
ACDeviceInfo  device_qup_2i1i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I1I,
  .pInternalSidList = &AC_InternalSID_QUP_2I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d938 HYP_RW */
static ACRegion  AC_REGION_QUP_2I2[1] = {
  { .uMemoryStart = 0xc28000, .uMemorySize = 0x4000 }
};

/* 0x8575d948 HYP_RW */
static uint32  AC_InternalSID_QUP_2I2[1] = { 2 };

/* 0x8575d950 HYP_RW */
ACDeviceInfo  device_qup_2i2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I2,
  .pInternalSidList = &AC_InternalSID_QUP_2I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d980 HYP_RW */
static ACRegion  AC_REGION_QUP_2I2I[1] = {
  { .uMemoryStart = 0xc12000, .uMemorySize = 0x1000 }
};

/* 0x8575d990 HYP_RW */
static uint32  AC_InternalSID_QUP_2I2I[1] = { 0x22 };

/* 0x8575d998 HYP_RW */
ACDeviceInfo  device_qup_2i2i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I2I,
  .pInternalSidList = &AC_InternalSID_QUP_2I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575d9c8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I3[1] = {
  { .uMemoryStart = 0xc2c000, .uMemorySize = 0x4000 }
};

/* 0x8575d9d8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I3[1] = { 3 };

/* 0x8575d9e0 HYP_RW */
ACDeviceInfo  device_qup_2i3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I3,
  .pInternalSidList = &AC_InternalSID_QUP_2I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575da10 HYP_RW */
static ACRegion  AC_REGION_QUP_2I3I[1] = {
  { .uMemoryStart = 0xc13000, .uMemorySize = 0x1000 }
};

/* 0x8575da20 HYP_RW */
static uint32  AC_InternalSID_QUP_2I3I[1] = { 0x23 };

/* 0x8575da28 HYP_RW */
ACDeviceInfo  device_qup_2i3i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I3I,
  .pInternalSidList = &AC_InternalSID_QUP_2I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575da58 HYP_RW */
static ACRegion  AC_REGION_QUP_2I4[1] = {
  { .uMemoryStart = 0xc30000, .uMemorySize = 0x4000 }
};

/* 0x8575da68 HYP_RW */
static uint32  AC_InternalSID_QUP_2I4[1] = { 4 };

/* 0x8575da70 HYP_RW */
ACDeviceInfo  device_qup_2i4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I4,
  .pInternalSidList = &AC_InternalSID_QUP_2I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575daa0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I4I[1] = {
  { .uMemoryStart = 0xc14000, .uMemorySize = 0x1000 }
};

/* 0x8575dab0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I4I[1] = { 0x24 };

/* 0x8575dab8 HYP_RW */
ACDeviceInfo  device_qup_2i4i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I4I,
  .pInternalSidList = &AC_InternalSID_QUP_2I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dae8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I5[1] = {
  { .uMemoryStart = 0xc34000, .uMemorySize = 0x4000 }
};

/* 0x8575daf8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I5[1] = { 5 };

/* 0x8575db00 HYP_RW */
ACDeviceInfo  device_qup_2i5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I5,
  .pInternalSidList = &AC_InternalSID_QUP_2I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575db30 HYP_RW */
static ACRegion  AC_REGION_QUP_2I5I[1] = {
  { .uMemoryStart = 0xc15000, .uMemorySize = 0x1000 }
};

/* 0x8575db40 HYP_RW */
static uint32  AC_InternalSID_QUP_2I5I[1] = { 0x25 };

/* 0x8575db48 HYP_RW */
ACDeviceInfo  device_qup_2i5i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I5I,
  .pInternalSidList = &AC_InternalSID_QUP_2I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575db78 HYP_RW */
static ACRegion  AC_REGION_QUP_2I6[1] = {
  { .uMemoryStart = 0xc38000, .uMemorySize = 0x4000 }
};

/* 0x8575db88 HYP_RW */
static uint32  AC_InternalSID_QUP_2I6[1] = { 6 };

/* 0x8575db90 HYP_RW */
ACDeviceInfo  device_qup_2i6_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I6,
  .pInternalSidList = &AC_InternalSID_QUP_2I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dbc0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I6I[1] = {
  { .uMemoryStart = 0xc16000, .uMemorySize = 0x1000 }
};

/* 0x8575dbd0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I6I[1] = { 0x26 };

/* 0x8575dbd8 HYP_RW */
ACDeviceInfo  device_qup_2i6i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I6I,
  .pInternalSidList = &AC_InternalSID_QUP_2I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dc08 HYP_RW */
static ACRegion  AC_REGION_QUP_2I7[1] = {
  { .uMemoryStart = 0xc3c000, .uMemorySize = 0x4000 }
};

/* 0x8575dc18 HYP_RW */
static uint32  AC_InternalSID_QUP_2I7[1] = { 7 };

/* 0x8575dc20 HYP_RW */
ACDeviceInfo  device_qup_2i7_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I7,
  .pInternalSidList = &AC_InternalSID_QUP_2I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dc50 HYP_RW */
static ACRegion  AC_REGION_QUP_2I7I[1] = {
  { .uMemoryStart = 0xc17000, .uMemorySize = 0x1000 }
};

/* 0x8575dc60 HYP_RW */
static uint32  AC_InternalSID_QUP_2I7I[1] = { 0x27 };

/* 0x8575dc68 HYP_RW */
ACDeviceInfo  device_qup_2i7i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I7I,
  .pInternalSidList = &AC_InternalSID_QUP_2I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dc98 HYP_RW */
static ACRegion  AC_REGION_QUP_2I8[1] = {
  { .uMemoryStart = 0xc40000, .uMemorySize = 0x4000 }
};

/* 0x8575dca8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I8[1] = { 8 };

/* 0x8575dcb0 HYP_RW */
ACDeviceInfo  device_qup_2i8_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I8,
  .pInternalSidList = &AC_InternalSID_QUP_2I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dce0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I8I[1] = {
  { .uMemoryStart = 0xc18000, .uMemorySize = 0x1000 }
};

/* 0x8575dcf0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I8I[1] = { 0x28 };

/* 0x8575dcf8 HYP_RW */
ACDeviceInfo  device_qup_2i8i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I8I,
  .pInternalSidList = &AC_InternalSID_QUP_2I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dd28 HYP_RW */
static ACRegion  AC_REGION_QUP_2I9[1] = {
  { .uMemoryStart = 0xc44000, .uMemorySize = 0x4000 }
};

/* 0x8575dd38 HYP_RW */
static uint32  AC_InternalSID_QUP_2I9[1] = { 9 };

/* 0x8575dd40 HYP_RW */
ACDeviceInfo  device_qup_2i9_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I9,
  .pInternalSidList = &AC_InternalSID_QUP_2I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575dd70 HYP_RW */
static ACRegion  AC_REGION_QUP_2I9I[1] = {
  { .uMemoryStart = 0xc19000, .uMemorySize = 0x1000 }
};

/* 0x8575dd80 HYP_RW */
static uint32  AC_InternalSID_QUP_2I9I[1] = { 0x29 };

/* 0x8575dd88 HYP_RW */
ACDeviceInfo  device_qup_2i9i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I9I,
  .pInternalSidList = &AC_InternalSID_QUP_2I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ddb8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I10[1] = {
  { .uMemoryStart = 0xc48000, .uMemorySize = 0x4000 }
};

/* 0x8575ddc8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I10[1] = { 0xa };

/* 0x8575ddd0 HYP_RW */
ACDeviceInfo  device_qup_2i10_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I10,
  .pInternalSidList = &AC_InternalSID_QUP_2I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575de00 HYP_RW */
static ACRegion  AC_REGION_QUP_2I10I[1] = {
  { .uMemoryStart = 0xc1a000, .uMemorySize = 0x1000 }
};

/* 0x8575de10 HYP_RW */
static uint32  AC_InternalSID_QUP_2I10I[1] = { 0x2a };

/* 0x8575de18 HYP_RW */
ACDeviceInfo  device_qup_2i10i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I10I,
  .pInternalSidList = &AC_InternalSID_QUP_2I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575de48 HYP_RW */
static ACRegion  AC_REGION_QUP_2I11[1] = {
  { .uMemoryStart = 0xc4c000, .uMemorySize = 0x4000 }
};

/* 0x8575de58 HYP_RW */
static uint32  AC_InternalSID_QUP_2I11[1] = { 0xb };

/* 0x8575de60 HYP_RW */
ACDeviceInfo  device_qup_2i11_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I11,
  .pInternalSidList = &AC_InternalSID_QUP_2I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575de90 HYP_RW */
static ACRegion  AC_REGION_QUP_2I11I[1] = {
  { .uMemoryStart = 0xc1b000, .uMemorySize = 0x1000 }
};

/* 0x8575dea0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I11I[1] = { 0x2b };

/* 0x8575dea8 HYP_RW */
ACDeviceInfo  device_qup_2i11i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I11I,
  .pInternalSidList = &AC_InternalSID_QUP_2I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575ded8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I12[1] = {
  { .uMemoryStart = 0xc50000, .uMemorySize = 0x4000 }
};

/* 0x8575dee8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I12[1] = { 0xc };

/* 0x8575def0 HYP_RW */
ACDeviceInfo  device_qup_2i12_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I12,
  .pInternalSidList = &AC_InternalSID_QUP_2I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575df20 HYP_RW */
static ACRegion  AC_REGION_QUP_2I12I[1] = {
  { .uMemoryStart = 0xc1c000, .uMemorySize = 0x1000 }
};

/* 0x8575df30 HYP_RW */
static uint32  AC_InternalSID_QUP_2I12I[1] = { 0x2c };

/* 0x8575df38 HYP_RW */
ACDeviceInfo  device_qup_2i12i_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I12I,
  .pInternalSidList = &AC_InternalSID_QUP_2I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x8575df68 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0[2] = {
  { .uMemoryStart = 0xc80000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc81000, .uMemorySize = 0x1000 }
};

/* 0x8575df88 HYP_RW */
static uint32  AC_InternalSID_QUP_2S0[1] = { 0x10 };

/* 0x8575df90 HYP_RW */
ACDeviceInfo  device_qup_2s0_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S0,
  .pInternalSidList = &AC_InternalSID_QUP_2S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575dfc0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0S[1] = {
  { .uMemoryStart = 0xc82000, .uMemorySize = 0x1000 }
};

/* 0x8575dfd0 HYP_RW */
ACDeviceInfo  device_qup_2s0s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0S,
  .uNumMappings    = 1
};

/* 0x8575e000 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0G0[2] = {
  { .uMemoryStart = 0x3137000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3138000, .uMemorySize = 0x1000 }
};

/* 0x8575e020 HYP_RW */
ACDeviceInfo  device_qup_2s0g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0G0,
  .uNumMappings    = 2
};

/* 0x8575e050 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0G2[2] = {
  { .uMemoryStart = 0x3139000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x313a000, .uMemorySize = 0x1000 }
};

/* 0x8575e070 HYP_RW */
ACDeviceInfo  device_qup_2s0g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0G2,
  .uNumMappings    = 2
};

/* 0x8575e0a0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1[2] = {
  { .uMemoryStart = 0xc84000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc85000, .uMemorySize = 0x1000 }
};

/* 0x8575e0c0 HYP_RW */
static uint32  AC_InternalSID_QUP_2S1[1] = { 0x11 };

/* 0x8575e0c8 HYP_RW */
ACDeviceInfo  device_qup_2s1_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S1,
  .pInternalSidList = &AC_InternalSID_QUP_2S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575e0f8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1S[1] = {
  { .uMemoryStart = 0xc86000, .uMemorySize = 0x1000 }
};

/* 0x8575e108 HYP_RW */
ACDeviceInfo  device_qup_2s1s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1S,
  .uNumMappings    = 1
};

/* 0x8575e138 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1G0[2] = {
  { .uMemoryStart = 0x3517000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3518000, .uMemorySize = 0x1000 }
};

/* 0x8575e158 HYP_RW */
ACDeviceInfo  device_qup_2s1g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1G0,
  .uNumMappings    = 2
};

/* 0x8575e188 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1G2[2] = {
  { .uMemoryStart = 0x3519000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351a000, .uMemorySize = 0x1000 }
};

/* 0x8575e1a8 HYP_RW */
ACDeviceInfo  device_qup_2s1g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1G2,
  .uNumMappings    = 2
};

/* 0x8575e1d8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2[2] = {
  { .uMemoryStart = 0xc88000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc89000, .uMemorySize = 0x1000 }
};

/* 0x8575e1f8 HYP_RW */
static uint32  AC_InternalSID_QUP_2S2[1] = { 0x12 };

/* 0x8575e200 HYP_RW */
ACDeviceInfo  device_qup_2s2_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S2,
  .pInternalSidList = &AC_InternalSID_QUP_2S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575e230 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2S[1] = {
  { .uMemoryStart = 0xc8a000, .uMemorySize = 0x1000 }
};

/* 0x8575e240 HYP_RW */
ACDeviceInfo  device_qup_2s2s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2S,
  .uNumMappings    = 1
};

/* 0x8575e270 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2G0[2] = {
  { .uMemoryStart = 0x3dd3000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3dd4000, .uMemorySize = 0x1000 }
};

/* 0x8575e290 HYP_RW */
ACDeviceInfo  device_qup_2s2g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2G0,
  .uNumMappings    = 2
};

/* 0x8575e2c0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2G2[2] = {
  { .uMemoryStart = 0x3dd5000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3dd6000, .uMemorySize = 0x1000 }
};

/* 0x8575e2e0 HYP_RW */
ACDeviceInfo  device_qup_2s2g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2G2,
  .uNumMappings    = 2
};

/* 0x8575e310 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3[2] = {
  { .uMemoryStart = 0xc8c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc8d000, .uMemorySize = 0x1000 }
};

/* 0x8575e330 HYP_RW */
static uint32  AC_InternalSID_QUP_2S3[1] = { 0x13 };

/* 0x8575e338 HYP_RW */
ACDeviceInfo  device_qup_2s3_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S3,
  .pInternalSidList = &AC_InternalSID_QUP_2S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575e368 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3S[1] = {
  { .uMemoryStart = 0xc8e000, .uMemorySize = 0x1000 }
};

/* 0x8575e378 HYP_RW */
ACDeviceInfo  device_qup_2s3s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3S,
  .uNumMappings    = 1
};

/* 0x8575e3a8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3G0[2] = {
  { .uMemoryStart = 0x352b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x352c000, .uMemorySize = 0x1000 }
};

/* 0x8575e3c8 HYP_RW */
ACDeviceInfo  device_qup_2s3g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3G0,
  .uNumMappings    = 2
};

/* 0x8575e3f8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3G2[2] = {
  { .uMemoryStart = 0x352d000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x352e000, .uMemorySize = 0x1000 }
};

/* 0x8575e418 HYP_RW */
ACDeviceInfo  device_qup_2s3g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3G2,
  .uNumMappings    = 2
};

/* 0x8575e448 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4[2] = {
  { .uMemoryStart = 0xc90000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc91000, .uMemorySize = 0x1000 }
};

/* 0x8575e468 HYP_RW */
static uint32  AC_InternalSID_QUP_2S4[1] = { 0x14 };

/* 0x8575e470 HYP_RW */
ACDeviceInfo  device_qup_2s4_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S4,
  .pInternalSidList = &AC_InternalSID_QUP_2S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575e4a0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4S[1] = {
  { .uMemoryStart = 0xc92000, .uMemorySize = 0x1000 }
};

/* 0x8575e4b0 HYP_RW */
ACDeviceInfo  device_qup_2s4s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4S,
  .uNumMappings    = 1
};

/* 0x8575e4e0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4G0[2] = {
  { .uMemoryStart = 0x352f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3530000, .uMemorySize = 0x1000 }
};

/* 0x8575e500 HYP_RW */
ACDeviceInfo  device_qup_2s4g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4G0,
  .uNumMappings    = 2
};

/* 0x8575e530 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4G2[2] = {
  { .uMemoryStart = 0x3531000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3532000, .uMemorySize = 0x1000 }
};

/* 0x8575e550 HYP_RW */
ACDeviceInfo  device_qup_2s4g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4G2,
  .uNumMappings    = 2
};

/* 0x8575e580 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5[2] = {
  { .uMemoryStart = 0xc94000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc95000, .uMemorySize = 0x1000 }
};

/* 0x8575e5a0 HYP_RW */
static uint32  AC_InternalSID_QUP_2S5[1] = { 0x15 };

/* 0x8575e5a8 HYP_RW */
ACDeviceInfo  device_qup_2s5_1000_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S5,
  .pInternalSidList = &AC_InternalSID_QUP_2S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x8575e5d8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5S[1] = {
  { .uMemoryStart = 0xc96000, .uMemorySize = 0x1000 }
};

/* 0x8575e5e8 HYP_RW */
ACDeviceInfo  device_qup_2s5s_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5S,
  .uNumMappings    = 1
};

/* 0x8575e618 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5G0[2] = {
  { .uMemoryStart = 0x351b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351c000, .uMemorySize = 0x1000 }
};

/* 0x8575e638 HYP_RW */
ACDeviceInfo  device_qup_2s5g0_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5G0,
  .uNumMappings    = 2
};

/* 0x8575e668 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5G2[2] = {
  { .uMemoryStart = 0x351d000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351e000, .uMemorySize = 0x1000 }
};

/* 0x8575e688 HYP_RW */
ACDeviceInfo  device_qup_2s5g2_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5G2,
  .uNumMappings    = 2
};

/* 0x8575e6b8 HYP_RW */
static ACRegion  AC_REGION_QUP_2C[4] = {
  { .uMemoryStart = 0xc04000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc05000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0xc07000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0xcc0000, .uMemorySize = 0x1000 }
};

/* 0x8575e6f8 HYP_RW */
ACDeviceInfo  device_qup_2c_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2C,
  .uNumMappings    = 4
};

/* 0x8575e728 HYP_RW */
static ACRegion  AC_REGION_QUP_2CS[2] = {
  { .uMemoryStart = 0xc0f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xcc1000, .uMemorySize = 0x1000 }
};

/* 0x8575e748 HYP_RW */
ACDeviceInfo  device_qup_2cs_1000_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2CS,
  .uNumMappings    = 2
};

/* 0x858a9d8c HYP_ZI */
static uint32  AC_InternalSID_QUP_0I0[1];

/* 0x858a9d90 HYP_ZI */
static uint32  AC_InternalSID_QUP_1I0[1];

/* 0x858a9d94 HYP_ZI */
static uint32  AC_InternalSID_QUP_2I0[1];
