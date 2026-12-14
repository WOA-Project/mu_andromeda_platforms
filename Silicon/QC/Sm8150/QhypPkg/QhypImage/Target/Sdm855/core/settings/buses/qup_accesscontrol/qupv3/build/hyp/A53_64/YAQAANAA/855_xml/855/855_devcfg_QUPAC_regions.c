/** @file
  QHYP port of core/settings/buses/qup_accesscontrol/qupv3/build/hyp/A53_64/YAQAANAA/855_xml/855/855_devcfg_QUPAC_regions.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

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
static ACRegion  AC_REGION_QUP_SI0[1];
static ACRegion  AC_REGION_QUP_SI0I[1];
static uint32    AC_InternalSID_QUP_SI0I[1];
static ACRegion  AC_REGION_QUP_SI1[1];
static uint32    AC_InternalSID_QUP_SI1[1];
static ACRegion  AC_REGION_QUP_SI10[1];
static uint32    AC_InternalSID_QUP_SI10[1];
static ACRegion  AC_REGION_QUP_SI10I[1];
static uint32    AC_InternalSID_QUP_SI10I[1];
static ACRegion  AC_REGION_QUP_SI11[1];
static uint32    AC_InternalSID_QUP_SI11[1];
static ACRegion  AC_REGION_QUP_SI11I[1];
static uint32    AC_InternalSID_QUP_SI11I[1];
static ACRegion  AC_REGION_QUP_SI12[1];
static uint32    AC_InternalSID_QUP_SI12[1];
static ACRegion  AC_REGION_QUP_SI12I[1];
static uint32    AC_InternalSID_QUP_SI12I[1];
static ACRegion  AC_REGION_QUP_SI1I[1];
static uint32    AC_InternalSID_QUP_SI1I[1];
static ACRegion  AC_REGION_QUP_SI2[1];
static uint32    AC_InternalSID_QUP_SI2[1];
static ACRegion  AC_REGION_QUP_SI2I[1];
static uint32    AC_InternalSID_QUP_SI2I[1];
static ACRegion  AC_REGION_QUP_SI3[1];
static uint32    AC_InternalSID_QUP_SI3[1];
static ACRegion  AC_REGION_QUP_SI3I[1];
static uint32    AC_InternalSID_QUP_SI3I[1];
static ACRegion  AC_REGION_QUP_SI4[1];
static uint32    AC_InternalSID_QUP_SI4[1];
static ACRegion  AC_REGION_QUP_SI4I[1];
static uint32    AC_InternalSID_QUP_SI4I[1];
static ACRegion  AC_REGION_QUP_SI5[1];
static uint32    AC_InternalSID_QUP_SI5[1];
static ACRegion  AC_REGION_QUP_SI5I[1];
static uint32    AC_InternalSID_QUP_SI5I[1];
static ACRegion  AC_REGION_QUP_SI6[1];
static uint32    AC_InternalSID_QUP_SI6[1];
static ACRegion  AC_REGION_QUP_SI6I[1];
static uint32    AC_InternalSID_QUP_SI6I[1];
static ACRegion  AC_REGION_QUP_SI7[1];
static uint32    AC_InternalSID_QUP_SI7[1];
static ACRegion  AC_REGION_QUP_SI7I[1];
static uint32    AC_InternalSID_QUP_SI7I[1];
static ACRegion  AC_REGION_QUP_SI8[1];
static uint32    AC_InternalSID_QUP_SI8[1];
static ACRegion  AC_REGION_QUP_SI8I[1];
static uint32    AC_InternalSID_QUP_SI8I[1];
static ACRegion  AC_REGION_QUP_SI9[1];
static uint32    AC_InternalSID_QUP_SI9[1];
static ACRegion  AC_REGION_QUP_SI9I[1];
static uint32    AC_InternalSID_QUP_SI9I[1];
static ACRegion  AC_REGION_QUP_SS0[2];
static uint32    AC_InternalSID_QUP_SS0[1];
static ACRegion  AC_REGION_QUP_SS0G0[2];
static ACRegion  AC_REGION_QUP_SS0G2[2];
static ACRegion  AC_REGION_QUP_SS0S[1];
static ACRegion  AC_REGION_QUP_SS1[2];
static uint32    AC_InternalSID_QUP_SS1[1];
static ACRegion  AC_REGION_QUP_SS1G0[2];
static ACRegion  AC_REGION_QUP_SS1G2[2];
static ACRegion  AC_REGION_QUP_SS1S[1];
static ACRegion  AC_REGION_QUP_SS2[2];
static uint32    AC_InternalSID_QUP_SS2[1];
static ACRegion  AC_REGION_QUP_SS2G0[2];
static ACRegion  AC_REGION_QUP_SS2G2[2];
static ACRegion  AC_REGION_QUP_SS2S[1];
static ACRegion  AC_REGION_QUP_SS3[2];
static uint32    AC_InternalSID_QUP_SS3[1];
static ACRegion  AC_REGION_QUP_SS3G0[2];
static ACRegion  AC_REGION_QUP_SS3G2[2];
static ACRegion  AC_REGION_QUP_SS3S[1];
static ACRegion  AC_REGION_QUP_SS4[2];
static uint32    AC_InternalSID_QUP_SS4[1];
static ACRegion  AC_REGION_QUP_SS4G0[2];
static ACRegion  AC_REGION_QUP_SS4G2[2];
static ACRegion  AC_REGION_QUP_SS4S[1];
static ACRegion  AC_REGION_QUP_SS5[2];
static uint32    AC_InternalSID_QUP_SS5[1];
static ACRegion  AC_REGION_QUP_SS5G0[2];
static ACRegion  AC_REGION_QUP_SS5G2[2];
static ACRegion  AC_REGION_QUP_SS5S[1];
static ACRegion  AC_REGION_QUP_SC[4];
static ACRegion  AC_REGION_QUP_SCS[2];
static uint32    AC_InternalSID_QUP_0I0[1];
static uint32    AC_InternalSID_QUP_1I0[1];
static uint32    AC_InternalSID_QUP_2I0[1];
static uint32    AC_InternalSID_QUP_SI0[1];

/* 0x85762bd0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I0[1] = {
  { .uMemoryStart = 0x820000, .uMemorySize = 0x4000 }
};

/* 0x85762be0 HYP_RW */
ACDeviceInfo  device_qup_0i0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I0,
  .pInternalSidList = &AC_InternalSID_QUP_0I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762c10 HYP_RW */
static ACRegion  AC_REGION_QUP_0I0I[1] = {
  { .uMemoryStart = 0x810000, .uMemorySize = 0x1000 }
};

/* 0x85762c20 HYP_RW */
static uint32  AC_InternalSID_QUP_0I0I[1] = { 0x20 };

/* 0x85762c28 HYP_RW */
ACDeviceInfo  device_qup_0i0i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I0I,
  .pInternalSidList = &AC_InternalSID_QUP_0I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762c58 HYP_RW */
static ACRegion  AC_REGION_QUP_0I1[1] = {
  { .uMemoryStart = 0x824000, .uMemorySize = 0x4000 }
};

/* 0x85762c68 HYP_RW */
static uint32  AC_InternalSID_QUP_0I1[1] = { 1 };

/* 0x85762c70 HYP_RW */
ACDeviceInfo  device_qup_0i1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I1,
  .pInternalSidList = &AC_InternalSID_QUP_0I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762ca0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I1I[1] = {
  { .uMemoryStart = 0x811000, .uMemorySize = 0x1000 }
};

/* 0x85762cb0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I1I[1] = { 0x21 };

/* 0x85762cb8 HYP_RW */
ACDeviceInfo  device_qup_0i1i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I1I,
  .pInternalSidList = &AC_InternalSID_QUP_0I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762ce8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I2[1] = {
  { .uMemoryStart = 0x828000, .uMemorySize = 0x4000 }
};

/* 0x85762cf8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I2[1] = { 2 };

/* 0x85762d00 HYP_RW */
ACDeviceInfo  device_qup_0i2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I2,
  .pInternalSidList = &AC_InternalSID_QUP_0I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762d30 HYP_RW */
static ACRegion  AC_REGION_QUP_0I2I[1] = {
  { .uMemoryStart = 0x812000, .uMemorySize = 0x1000 }
};

/* 0x85762d40 HYP_RW */
static uint32  AC_InternalSID_QUP_0I2I[1] = { 0x22 };

/* 0x85762d48 HYP_RW */
ACDeviceInfo  device_qup_0i2i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I2I,
  .pInternalSidList = &AC_InternalSID_QUP_0I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762d78 HYP_RW */
static ACRegion  AC_REGION_QUP_0I3[1] = {
  { .uMemoryStart = 0x82c000, .uMemorySize = 0x4000 }
};

/* 0x85762d88 HYP_RW */
static uint32  AC_InternalSID_QUP_0I3[1] = { 3 };

/* 0x85762d90 HYP_RW */
ACDeviceInfo  device_qup_0i3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I3,
  .pInternalSidList = &AC_InternalSID_QUP_0I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762dc0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I3I[1] = {
  { .uMemoryStart = 0x813000, .uMemorySize = 0x1000 }
};

/* 0x85762dd0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I3I[1] = { 0x23 };

/* 0x85762dd8 HYP_RW */
ACDeviceInfo  device_qup_0i3i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I3I,
  .pInternalSidList = &AC_InternalSID_QUP_0I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762e08 HYP_RW */
static ACRegion  AC_REGION_QUP_0I4[1] = {
  { .uMemoryStart = 0x830000, .uMemorySize = 0x4000 }
};

/* 0x85762e18 HYP_RW */
static uint32  AC_InternalSID_QUP_0I4[1] = { 4 };

/* 0x85762e20 HYP_RW */
ACDeviceInfo  device_qup_0i4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I4,
  .pInternalSidList = &AC_InternalSID_QUP_0I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762e50 HYP_RW */
static ACRegion  AC_REGION_QUP_0I4I[1] = {
  { .uMemoryStart = 0x814000, .uMemorySize = 0x1000 }
};

/* 0x85762e60 HYP_RW */
static uint32  AC_InternalSID_QUP_0I4I[1] = { 0x24 };

/* 0x85762e68 HYP_RW */
ACDeviceInfo  device_qup_0i4i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I4I,
  .pInternalSidList = &AC_InternalSID_QUP_0I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762e98 HYP_RW */
static ACRegion  AC_REGION_QUP_0I5[1] = {
  { .uMemoryStart = 0x834000, .uMemorySize = 0x4000 }
};

/* 0x85762ea8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I5[1] = { 5 };

/* 0x85762eb0 HYP_RW */
ACDeviceInfo  device_qup_0i5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I5,
  .pInternalSidList = &AC_InternalSID_QUP_0I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762ee0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I5I[1] = {
  { .uMemoryStart = 0x815000, .uMemorySize = 0x1000 }
};

/* 0x85762ef0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I5I[1] = { 0x25 };

/* 0x85762ef8 HYP_RW */
ACDeviceInfo  device_qup_0i5i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I5I,
  .pInternalSidList = &AC_InternalSID_QUP_0I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762f28 HYP_RW */
static ACRegion  AC_REGION_QUP_0I6[1] = {
  { .uMemoryStart = 0x838000, .uMemorySize = 0x4000 }
};

/* 0x85762f38 HYP_RW */
static uint32  AC_InternalSID_QUP_0I6[1] = { 6 };

/* 0x85762f40 HYP_RW */
ACDeviceInfo  device_qup_0i6_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I6,
  .pInternalSidList = &AC_InternalSID_QUP_0I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762f70 HYP_RW */
static ACRegion  AC_REGION_QUP_0I6I[1] = {
  { .uMemoryStart = 0x816000, .uMemorySize = 0x1000 }
};

/* 0x85762f80 HYP_RW */
static uint32  AC_InternalSID_QUP_0I6I[1] = { 0x26 };

/* 0x85762f88 HYP_RW */
ACDeviceInfo  device_qup_0i6i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I6I,
  .pInternalSidList = &AC_InternalSID_QUP_0I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85762fb8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I7[1] = {
  { .uMemoryStart = 0x83c000, .uMemorySize = 0x4000 }
};

/* 0x85762fc8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I7[1] = { 7 };

/* 0x85762fd0 HYP_RW */
ACDeviceInfo  device_qup_0i7_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I7,
  .pInternalSidList = &AC_InternalSID_QUP_0I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763000 HYP_RW */
static ACRegion  AC_REGION_QUP_0I7I[1] = {
  { .uMemoryStart = 0x817000, .uMemorySize = 0x1000 }
};

/* 0x85763010 HYP_RW */
static uint32  AC_InternalSID_QUP_0I7I[1] = { 0x27 };

/* 0x85763018 HYP_RW */
ACDeviceInfo  device_qup_0i7i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I7I,
  .pInternalSidList = &AC_InternalSID_QUP_0I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763048 HYP_RW */
static ACRegion  AC_REGION_QUP_0I8[1] = {
  { .uMemoryStart = 0x840000, .uMemorySize = 0x4000 }
};

/* 0x85763058 HYP_RW */
static uint32  AC_InternalSID_QUP_0I8[1] = { 8 };

/* 0x85763060 HYP_RW */
ACDeviceInfo  device_qup_0i8_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I8,
  .pInternalSidList = &AC_InternalSID_QUP_0I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763090 HYP_RW */
static ACRegion  AC_REGION_QUP_0I8I[1] = {
  { .uMemoryStart = 0x818000, .uMemorySize = 0x1000 }
};

/* 0x857630a0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I8I[1] = { 0x28 };

/* 0x857630a8 HYP_RW */
ACDeviceInfo  device_qup_0i8i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I8I,
  .pInternalSidList = &AC_InternalSID_QUP_0I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857630d8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I9[1] = {
  { .uMemoryStart = 0x844000, .uMemorySize = 0x4000 }
};

/* 0x857630e8 HYP_RW */
static uint32  AC_InternalSID_QUP_0I9[1] = { 9 };

/* 0x857630f0 HYP_RW */
ACDeviceInfo  device_qup_0i9_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I9,
  .pInternalSidList = &AC_InternalSID_QUP_0I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763120 HYP_RW */
static ACRegion  AC_REGION_QUP_0I9I[1] = {
  { .uMemoryStart = 0x819000, .uMemorySize = 0x1000 }
};

/* 0x85763130 HYP_RW */
static uint32  AC_InternalSID_QUP_0I9I[1] = { 0x29 };

/* 0x85763138 HYP_RW */
ACDeviceInfo  device_qup_0i9i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I9I,
  .pInternalSidList = &AC_InternalSID_QUP_0I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763168 HYP_RW */
static ACRegion  AC_REGION_QUP_0I10[1] = {
  { .uMemoryStart = 0x848000, .uMemorySize = 0x4000 }
};

/* 0x85763178 HYP_RW */
static uint32  AC_InternalSID_QUP_0I10[1] = { 0xa };

/* 0x85763180 HYP_RW */
ACDeviceInfo  device_qup_0i10_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I10,
  .pInternalSidList = &AC_InternalSID_QUP_0I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857631b0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I10I[1] = {
  { .uMemoryStart = 0x81a000, .uMemorySize = 0x1000 }
};

/* 0x857631c0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I10I[1] = { 0x2a };

/* 0x857631c8 HYP_RW */
ACDeviceInfo  device_qup_0i10i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I10I,
  .pInternalSidList = &AC_InternalSID_QUP_0I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857631f8 HYP_RW */
static ACRegion  AC_REGION_QUP_0I11[1] = {
  { .uMemoryStart = 0x84c000, .uMemorySize = 0x4000 }
};

/* 0x85763208 HYP_RW */
static uint32  AC_InternalSID_QUP_0I11[1] = { 0xb };

/* 0x85763210 HYP_RW */
ACDeviceInfo  device_qup_0i11_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I11,
  .pInternalSidList = &AC_InternalSID_QUP_0I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763240 HYP_RW */
static ACRegion  AC_REGION_QUP_0I11I[1] = {
  { .uMemoryStart = 0x81b000, .uMemorySize = 0x1000 }
};

/* 0x85763250 HYP_RW */
static uint32  AC_InternalSID_QUP_0I11I[1] = { 0x2b };

/* 0x85763258 HYP_RW */
ACDeviceInfo  device_qup_0i11i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I11I,
  .pInternalSidList = &AC_InternalSID_QUP_0I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763288 HYP_RW */
static ACRegion  AC_REGION_QUP_0I12[1] = {
  { .uMemoryStart = 0x850000, .uMemorySize = 0x4000 }
};

/* 0x85763298 HYP_RW */
static uint32  AC_InternalSID_QUP_0I12[1] = { 0xc };

/* 0x857632a0 HYP_RW */
ACDeviceInfo  device_qup_0i12_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I12,
  .pInternalSidList = &AC_InternalSID_QUP_0I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857632d0 HYP_RW */
static ACRegion  AC_REGION_QUP_0I12I[1] = {
  { .uMemoryStart = 0x81c000, .uMemorySize = 0x1000 }
};

/* 0x857632e0 HYP_RW */
static uint32  AC_InternalSID_QUP_0I12I[1] = { 0x2c };

/* 0x857632e8 HYP_RW */
ACDeviceInfo  device_qup_0i12i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0I12I,
  .pInternalSidList = &AC_InternalSID_QUP_0I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763318 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0[2] = {
  { .uMemoryStart = 0x880000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x881000, .uMemorySize = 0x1000 }
};

/* 0x85763338 HYP_RW */
static uint32  AC_InternalSID_QUP_0S0[1] = { 0x10 };

/* 0x85763340 HYP_RW */
ACDeviceInfo  device_qup_0s0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S0,
  .pInternalSidList = &AC_InternalSID_QUP_0S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763370 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0S[1] = {
  { .uMemoryStart = 0x882000, .uMemorySize = 0x1000 }
};

/* 0x85763380 HYP_RW */
ACDeviceInfo  device_qup_0s0s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0S,
  .uNumMappings    = 1
};

/* 0x857633b0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0G0[2] = {
  { .uMemoryStart = 0x3d00000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d01000, .uMemorySize = 0x1000 }
};

/* 0x857633d0 HYP_RW */
ACDeviceInfo  device_qup_0s0g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0G0,
  .uNumMappings    = 2
};

/* 0x85763400 HYP_RW */
static ACRegion  AC_REGION_QUP_0S0G2[2] = {
  { .uMemoryStart = 0x3d02000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d03000, .uMemorySize = 0x1000 }
};

/* 0x85763420 HYP_RW */
ACDeviceInfo  device_qup_0s0g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S0G2,
  .uNumMappings    = 2
};

/* 0x85763450 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1[2] = {
  { .uMemoryStart = 0x884000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x885000, .uMemorySize = 0x1000 }
};

/* 0x85763470 HYP_RW */
static uint32  AC_InternalSID_QUP_0S1[1] = { 0x11 };

/* 0x85763478 HYP_RW */
ACDeviceInfo  device_qup_0s1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S1,
  .pInternalSidList = &AC_InternalSID_QUP_0S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857634a8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1S[1] = {
  { .uMemoryStart = 0x886000, .uMemorySize = 0x1000 }
};

/* 0x857634b8 HYP_RW */
ACDeviceInfo  device_qup_0s1s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1S,
  .uNumMappings    = 1
};

/* 0x857634e8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1G0[2] = {
  { .uMemoryStart = 0x3d72000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d73000, .uMemorySize = 0x1000 }
};

/* 0x85763508 HYP_RW */
ACDeviceInfo  device_qup_0s1g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1G0,
  .uNumMappings    = 2
};

/* 0x85763538 HYP_RW */
static ACRegion  AC_REGION_QUP_0S1G2[2] = {
  { .uMemoryStart = 0x3d74000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d75000, .uMemorySize = 0x1000 }
};

/* 0x85763558 HYP_RW */
ACDeviceInfo  device_qup_0s1g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S1G2,
  .uNumMappings    = 2
};

/* 0x85763588 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2[2] = {
  { .uMemoryStart = 0x888000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x889000, .uMemorySize = 0x1000 }
};

/* 0x857635a8 HYP_RW */
static uint32  AC_InternalSID_QUP_0S2[1] = { 0x12 };

/* 0x857635b0 HYP_RW */
ACDeviceInfo  device_qup_0s2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S2,
  .pInternalSidList = &AC_InternalSID_QUP_0S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857635e0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2S[1] = {
  { .uMemoryStart = 0x88a000, .uMemorySize = 0x1000 }
};

/* 0x857635f0 HYP_RW */
ACDeviceInfo  device_qup_0s2s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2S,
  .uNumMappings    = 1
};

/* 0x85763620 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2G0[2] = {
  { .uMemoryStart = 0x3d7e000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d7f000, .uMemorySize = 0x1000 }
};

/* 0x85763640 HYP_RW */
ACDeviceInfo  device_qup_0s2g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2G0,
  .uNumMappings    = 2
};

/* 0x85763670 HYP_RW */
static ACRegion  AC_REGION_QUP_0S2G2[2] = {
  { .uMemoryStart = 0x3d80000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d81000, .uMemorySize = 0x1000 }
};

/* 0x85763690 HYP_RW */
ACDeviceInfo  device_qup_0s2g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S2G2,
  .uNumMappings    = 2
};

/* 0x857636c0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3[2] = {
  { .uMemoryStart = 0x88c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x88d000, .uMemorySize = 0x1000 }
};

/* 0x857636e0 HYP_RW */
static uint32  AC_InternalSID_QUP_0S3[1] = { 0x13 };

/* 0x857636e8 HYP_RW */
ACDeviceInfo  device_qup_0s3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S3,
  .pInternalSidList = &AC_InternalSID_QUP_0S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763718 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3S[1] = {
  { .uMemoryStart = 0x88e000, .uMemorySize = 0x1000 }
};

/* 0x85763728 HYP_RW */
ACDeviceInfo  device_qup_0s3s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3S,
  .uNumMappings    = 1
};

/* 0x85763758 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3G0[2] = {
  { .uMemoryStart = 0x3d90000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d91000, .uMemorySize = 0x1000 }
};

/* 0x85763778 HYP_RW */
ACDeviceInfo  device_qup_0s3g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3G0,
  .uNumMappings    = 2
};

/* 0x857637a8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S3G2[2] = {
  { .uMemoryStart = 0x3d92000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d93000, .uMemorySize = 0x1000 }
};

/* 0x857637c8 HYP_RW */
ACDeviceInfo  device_qup_0s3g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S3G2,
  .uNumMappings    = 2
};

/* 0x857637f8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4[2] = {
  { .uMemoryStart = 0x890000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x891000, .uMemorySize = 0x1000 }
};

/* 0x85763818 HYP_RW */
static uint32  AC_InternalSID_QUP_0S4[1] = { 0x14 };

/* 0x85763820 HYP_RW */
ACDeviceInfo  device_qup_0s4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S4,
  .pInternalSidList = &AC_InternalSID_QUP_0S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763850 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4S[1] = {
  { .uMemoryStart = 0x892000, .uMemorySize = 0x1000 }
};

/* 0x85763860 HYP_RW */
ACDeviceInfo  device_qup_0s4s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4S,
  .uNumMappings    = 1
};

/* 0x85763890 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4G0[2] = {
  { .uMemoryStart = 0x3d33000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d34000, .uMemorySize = 0x1000 }
};

/* 0x857638b0 HYP_RW */
ACDeviceInfo  device_qup_0s4g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4G0,
  .uNumMappings    = 2
};

/* 0x857638e0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S4G2[2] = {
  { .uMemoryStart = 0x3d35000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d36000, .uMemorySize = 0x1000 }
};

/* 0x85763900 HYP_RW */
ACDeviceInfo  device_qup_0s4g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S4G2,
  .uNumMappings    = 2
};

/* 0x85763930 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5[2] = {
  { .uMemoryStart = 0x894000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x895000, .uMemorySize = 0x1000 }
};

/* 0x85763950 HYP_RW */
static uint32  AC_InternalSID_QUP_0S5[1] = { 0x15 };

/* 0x85763958 HYP_RW */
ACDeviceInfo  device_qup_0s5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S5,
  .pInternalSidList = &AC_InternalSID_QUP_0S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763988 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5S[1] = {
  { .uMemoryStart = 0x896000, .uMemorySize = 0x1000 }
};

/* 0x85763998 HYP_RW */
ACDeviceInfo  device_qup_0s5s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5S,
  .uNumMappings    = 1
};

/* 0x857639c8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5G0[2] = {
  { .uMemoryStart = 0x3d79000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d7a000, .uMemorySize = 0x1000 }
};

/* 0x857639e8 HYP_RW */
ACDeviceInfo  device_qup_0s5g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5G0,
  .uNumMappings    = 2
};

/* 0x85763a18 HYP_RW */
static ACRegion  AC_REGION_QUP_0S5G2[2] = {
  { .uMemoryStart = 0x3d77000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d78000, .uMemorySize = 0x1000 }
};

/* 0x85763a38 HYP_RW */
ACDeviceInfo  device_qup_0s5g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S5G2,
  .uNumMappings    = 2
};

/* 0x85763a68 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6[2] = {
  { .uMemoryStart = 0x898000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x899000, .uMemorySize = 0x1000 }
};

/* 0x85763a88 HYP_RW */
static uint32  AC_InternalSID_QUP_0S6[1] = { 0x16 };

/* 0x85763a90 HYP_RW */
ACDeviceInfo  device_qup_0s6_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S6,
  .pInternalSidList = &AC_InternalSID_QUP_0S6,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763ac0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6S[1] = {
  { .uMemoryStart = 0x89a000, .uMemorySize = 0x1000 }
};

/* 0x85763ad0 HYP_RW */
ACDeviceInfo  device_qup_0s6s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6S,
  .uNumMappings    = 1
};

/* 0x85763b00 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6G0[2] = {
  { .uMemoryStart = 0x3d06000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d07000, .uMemorySize = 0x1000 }
};

/* 0x85763b20 HYP_RW */
ACDeviceInfo  device_qup_0s6g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6G0,
  .uNumMappings    = 2
};

/* 0x85763b50 HYP_RW */
static ACRegion  AC_REGION_QUP_0S6G2[2] = {
  { .uMemoryStart = 0x3d04000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d05000, .uMemorySize = 0x1000 }
};

/* 0x85763b70 HYP_RW */
ACDeviceInfo  device_qup_0s6g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S6G2,
  .uNumMappings    = 2
};

/* 0x85763ba0 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7[2] = {
  { .uMemoryStart = 0x89c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x89d000, .uMemorySize = 0x1000 }
};

/* 0x85763bc0 HYP_RW */
static uint32  AC_InternalSID_QUP_0S7[1] = { 0x17 };

/* 0x85763bc8 HYP_RW */
ACDeviceInfo  device_qup_0s7_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP1_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_0S7,
  .pInternalSidList = &AC_InternalSID_QUP_0S7,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85763bf8 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7S[1] = {
  { .uMemoryStart = 0x89e000, .uMemorySize = 0x1000 }
};

/* 0x85763c08 HYP_RW */
ACDeviceInfo  device_qup_0s7s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7S,
  .uNumMappings    = 1
};

/* 0x85763c38 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7G0[2] = {
  { .uMemoryStart = 0x3d62000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d63000, .uMemorySize = 0x1000 }
};

/* 0x85763c58 HYP_RW */
ACDeviceInfo  device_qup_0s7g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7G0,
  .uNumMappings    = 2
};

/* 0x85763c88 HYP_RW */
static ACRegion  AC_REGION_QUP_0S7G2[2] = {
  { .uMemoryStart = 0x3d64000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d65000, .uMemorySize = 0x1000 }
};

/* 0x85763ca8 HYP_RW */
ACDeviceInfo  device_qup_0s7g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0S7G2,
  .uNumMappings    = 2
};

/* 0x85763cd8 HYP_RW */
static ACRegion  AC_REGION_QUP_0C[4] = {
  { .uMemoryStart = 0x804000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x805000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0x807000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0x8c0000, .uMemorySize = 0x1000 }
};

/* 0x85763d18 HYP_RW */
ACDeviceInfo  device_qup_0c_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0C,
  .uNumMappings    = 4
};

/* 0x85763d48 HYP_RW */
static ACRegion  AC_REGION_QUP_0CS[2] = {
  { .uMemoryStart = 0x80f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x8c1000, .uMemorySize = 0x1000 }
};

/* 0x85763d68 HYP_RW */
ACDeviceInfo  device_qup_0cs_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_0CS,
  .uNumMappings    = 2
};

/* 0x85763d98 HYP_RW */
static ACRegion  AC_REGION_QUP_1I0[1] = {
  { .uMemoryStart = 0xa20000, .uMemorySize = 0x4000 }
};

/* 0x85763da8 HYP_RW */
ACDeviceInfo  device_qup_1i0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I0,
  .pInternalSidList = &AC_InternalSID_QUP_1I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763dd8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I0I[1] = {
  { .uMemoryStart = 0xa10000, .uMemorySize = 0x1000 }
};

/* 0x85763de8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I0I[1] = { 0x20 };

/* 0x85763df0 HYP_RW */
ACDeviceInfo  device_qup_1i0i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I0I,
  .pInternalSidList = &AC_InternalSID_QUP_1I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763e20 HYP_RW */
static ACRegion  AC_REGION_QUP_1I1[1] = {
  { .uMemoryStart = 0xa24000, .uMemorySize = 0x4000 }
};

/* 0x85763e30 HYP_RW */
static uint32  AC_InternalSID_QUP_1I1[1] = { 1 };

/* 0x85763e38 HYP_RW */
ACDeviceInfo  device_qup_1i1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I1,
  .pInternalSidList = &AC_InternalSID_QUP_1I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763e68 HYP_RW */
static ACRegion  AC_REGION_QUP_1I1I[1] = {
  { .uMemoryStart = 0xa11000, .uMemorySize = 0x1000 }
};

/* 0x85763e78 HYP_RW */
static uint32  AC_InternalSID_QUP_1I1I[1] = { 0x21 };

/* 0x85763e80 HYP_RW */
ACDeviceInfo  device_qup_1i1i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I1I,
  .pInternalSidList = &AC_InternalSID_QUP_1I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763eb0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I2[1] = {
  { .uMemoryStart = 0xa28000, .uMemorySize = 0x4000 }
};

/* 0x85763ec0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I2[1] = { 2 };

/* 0x85763ec8 HYP_RW */
ACDeviceInfo  device_qup_1i2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I2,
  .pInternalSidList = &AC_InternalSID_QUP_1I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763ef8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I2I[1] = {
  { .uMemoryStart = 0xa12000, .uMemorySize = 0x1000 }
};

/* 0x85763f08 HYP_RW */
static uint32  AC_InternalSID_QUP_1I2I[1] = { 0x22 };

/* 0x85763f10 HYP_RW */
ACDeviceInfo  device_qup_1i2i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I2I,
  .pInternalSidList = &AC_InternalSID_QUP_1I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763f40 HYP_RW */
static ACRegion  AC_REGION_QUP_1I3[1] = {
  { .uMemoryStart = 0xa2c000, .uMemorySize = 0x4000 }
};

/* 0x85763f50 HYP_RW */
static uint32  AC_InternalSID_QUP_1I3[1] = { 3 };

/* 0x85763f58 HYP_RW */
ACDeviceInfo  device_qup_1i3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I3,
  .pInternalSidList = &AC_InternalSID_QUP_1I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763f88 HYP_RW */
static ACRegion  AC_REGION_QUP_1I3I[1] = {
  { .uMemoryStart = 0xa13000, .uMemorySize = 0x1000 }
};

/* 0x85763f98 HYP_RW */
static uint32  AC_InternalSID_QUP_1I3I[1] = { 0x23 };

/* 0x85763fa0 HYP_RW */
ACDeviceInfo  device_qup_1i3i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I3I,
  .pInternalSidList = &AC_InternalSID_QUP_1I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85763fd0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I4[1] = {
  { .uMemoryStart = 0xa30000, .uMemorySize = 0x4000 }
};

/* 0x85763fe0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I4[1] = { 4 };

/* 0x85763fe8 HYP_RW */
ACDeviceInfo  device_qup_1i4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I4,
  .pInternalSidList = &AC_InternalSID_QUP_1I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764018 HYP_RW */
static ACRegion  AC_REGION_QUP_1I4I[1] = {
  { .uMemoryStart = 0xa14000, .uMemorySize = 0x1000 }
};

/* 0x85764028 HYP_RW */
static uint32  AC_InternalSID_QUP_1I4I[1] = { 0x24 };

/* 0x85764030 HYP_RW */
ACDeviceInfo  device_qup_1i4i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I4I,
  .pInternalSidList = &AC_InternalSID_QUP_1I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764060 HYP_RW */
static ACRegion  AC_REGION_QUP_1I5[1] = {
  { .uMemoryStart = 0xa34000, .uMemorySize = 0x4000 }
};

/* 0x85764070 HYP_RW */
static uint32  AC_InternalSID_QUP_1I5[1] = { 5 };

/* 0x85764078 HYP_RW */
ACDeviceInfo  device_qup_1i5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I5,
  .pInternalSidList = &AC_InternalSID_QUP_1I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857640a8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I5I[1] = {
  { .uMemoryStart = 0xa15000, .uMemorySize = 0x1000 }
};

/* 0x857640b8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I5I[1] = { 0x25 };

/* 0x857640c0 HYP_RW */
ACDeviceInfo  device_qup_1i5i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I5I,
  .pInternalSidList = &AC_InternalSID_QUP_1I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857640f0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I6[1] = {
  { .uMemoryStart = 0xa38000, .uMemorySize = 0x4000 }
};

/* 0x85764100 HYP_RW */
static uint32  AC_InternalSID_QUP_1I6[1] = { 6 };

/* 0x85764108 HYP_RW */
ACDeviceInfo  device_qup_1i6_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I6,
  .pInternalSidList = &AC_InternalSID_QUP_1I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764138 HYP_RW */
static ACRegion  AC_REGION_QUP_1I6I[1] = {
  { .uMemoryStart = 0xa16000, .uMemorySize = 0x1000 }
};

/* 0x85764148 HYP_RW */
static uint32  AC_InternalSID_QUP_1I6I[1] = { 0x26 };

/* 0x85764150 HYP_RW */
ACDeviceInfo  device_qup_1i6i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I6I,
  .pInternalSidList = &AC_InternalSID_QUP_1I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764180 HYP_RW */
static ACRegion  AC_REGION_QUP_1I7[1] = {
  { .uMemoryStart = 0xa3c000, .uMemorySize = 0x4000 }
};

/* 0x85764190 HYP_RW */
static uint32  AC_InternalSID_QUP_1I7[1] = { 7 };

/* 0x85764198 HYP_RW */
ACDeviceInfo  device_qup_1i7_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I7,
  .pInternalSidList = &AC_InternalSID_QUP_1I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857641c8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I7I[1] = {
  { .uMemoryStart = 0xa17000, .uMemorySize = 0x1000 }
};

/* 0x857641d8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I7I[1] = { 0x27 };

/* 0x857641e0 HYP_RW */
ACDeviceInfo  device_qup_1i7i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I7I,
  .pInternalSidList = &AC_InternalSID_QUP_1I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764210 HYP_RW */
static ACRegion  AC_REGION_QUP_1I8[1] = {
  { .uMemoryStart = 0xa40000, .uMemorySize = 0x4000 }
};

/* 0x85764220 HYP_RW */
static uint32  AC_InternalSID_QUP_1I8[1] = { 8 };

/* 0x85764228 HYP_RW */
ACDeviceInfo  device_qup_1i8_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I8,
  .pInternalSidList = &AC_InternalSID_QUP_1I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764258 HYP_RW */
static ACRegion  AC_REGION_QUP_1I8I[1] = {
  { .uMemoryStart = 0xa18000, .uMemorySize = 0x1000 }
};

/* 0x85764268 HYP_RW */
static uint32  AC_InternalSID_QUP_1I8I[1] = { 0x28 };

/* 0x85764270 HYP_RW */
ACDeviceInfo  device_qup_1i8i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I8I,
  .pInternalSidList = &AC_InternalSID_QUP_1I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857642a0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I9[1] = {
  { .uMemoryStart = 0xa44000, .uMemorySize = 0x4000 }
};

/* 0x857642b0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I9[1] = { 9 };

/* 0x857642b8 HYP_RW */
ACDeviceInfo  device_qup_1i9_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I9,
  .pInternalSidList = &AC_InternalSID_QUP_1I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857642e8 HYP_RW */
static ACRegion  AC_REGION_QUP_1I9I[1] = {
  { .uMemoryStart = 0xa19000, .uMemorySize = 0x1000 }
};

/* 0x857642f8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I9I[1] = { 0x29 };

/* 0x85764300 HYP_RW */
ACDeviceInfo  device_qup_1i9i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I9I,
  .pInternalSidList = &AC_InternalSID_QUP_1I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764330 HYP_RW */
static ACRegion  AC_REGION_QUP_1I10[1] = {
  { .uMemoryStart = 0xa48000, .uMemorySize = 0x4000 }
};

/* 0x85764340 HYP_RW */
static uint32  AC_InternalSID_QUP_1I10[1] = { 0xa };

/* 0x85764348 HYP_RW */
ACDeviceInfo  device_qup_1i10_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I10,
  .pInternalSidList = &AC_InternalSID_QUP_1I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764378 HYP_RW */
static ACRegion  AC_REGION_QUP_1I10I[1] = {
  { .uMemoryStart = 0xa1a000, .uMemorySize = 0x1000 }
};

/* 0x85764388 HYP_RW */
static uint32  AC_InternalSID_QUP_1I10I[1] = { 0x2a };

/* 0x85764390 HYP_RW */
ACDeviceInfo  device_qup_1i10i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I10I,
  .pInternalSidList = &AC_InternalSID_QUP_1I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857643c0 HYP_RW */
static ACRegion  AC_REGION_QUP_1I11[1] = {
  { .uMemoryStart = 0xa4c000, .uMemorySize = 0x4000 }
};

/* 0x857643d0 HYP_RW */
static uint32  AC_InternalSID_QUP_1I11[1] = { 0xb };

/* 0x857643d8 HYP_RW */
ACDeviceInfo  device_qup_1i11_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I11,
  .pInternalSidList = &AC_InternalSID_QUP_1I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764408 HYP_RW */
static ACRegion  AC_REGION_QUP_1I11I[1] = {
  { .uMemoryStart = 0xa1b000, .uMemorySize = 0x1000 }
};

/* 0x85764418 HYP_RW */
static uint32  AC_InternalSID_QUP_1I11I[1] = { 0x2b };

/* 0x85764420 HYP_RW */
ACDeviceInfo  device_qup_1i11i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I11I,
  .pInternalSidList = &AC_InternalSID_QUP_1I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764450 HYP_RW */
static ACRegion  AC_REGION_QUP_1I12[1] = {
  { .uMemoryStart = 0xa50000, .uMemorySize = 0x4000 }
};

/* 0x85764460 HYP_RW */
static uint32  AC_InternalSID_QUP_1I12[1] = { 0xc };

/* 0x85764468 HYP_RW */
ACDeviceInfo  device_qup_1i12_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I12,
  .pInternalSidList = &AC_InternalSID_QUP_1I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764498 HYP_RW */
static ACRegion  AC_REGION_QUP_1I12I[1] = {
  { .uMemoryStart = 0xa1c000, .uMemorySize = 0x1000 }
};

/* 0x857644a8 HYP_RW */
static uint32  AC_InternalSID_QUP_1I12I[1] = { 0x2c };

/* 0x857644b0 HYP_RW */
ACDeviceInfo  device_qup_1i12i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1I12I,
  .pInternalSidList = &AC_InternalSID_QUP_1I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857644e0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0[2] = {
  { .uMemoryStart = 0xa80000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa81000, .uMemorySize = 0x1000 }
};

/* 0x85764500 HYP_RW */
static uint32  AC_InternalSID_QUP_1S0[1] = { 0x10 };

/* 0x85764508 HYP_RW */
ACDeviceInfo  device_qup_1s0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S0,
  .pInternalSidList = &AC_InternalSID_QUP_1S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85764538 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0S[1] = {
  { .uMemoryStart = 0xa82000, .uMemorySize = 0x1000 }
};

/* 0x85764548 HYP_RW */
ACDeviceInfo  device_qup_1s0s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0S,
  .uNumMappings    = 1
};

/* 0x85764578 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0G0[2] = {
  { .uMemoryStart = 0x3958000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3959000, .uMemorySize = 0x1000 }
};

/* 0x85764598 HYP_RW */
ACDeviceInfo  device_qup_1s0g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0G0,
  .uNumMappings    = 2
};

/* 0x857645c8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S0G2[2] = {
  { .uMemoryStart = 0x395a000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x395b000, .uMemorySize = 0x1000 }
};

/* 0x857645e8 HYP_RW */
ACDeviceInfo  device_qup_1s0g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S0G2,
  .uNumMappings    = 2
};

/* 0x85764618 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1[2] = {
  { .uMemoryStart = 0xa84000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa85000, .uMemorySize = 0x1000 }
};

/* 0x85764638 HYP_RW */
static uint32  AC_InternalSID_QUP_1S1[1] = { 0x11 };

/* 0x85764640 HYP_RW */
ACDeviceInfo  device_qup_1s1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S1,
  .pInternalSidList = &AC_InternalSID_QUP_1S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85764670 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1S[1] = {
  { .uMemoryStart = 0xa86000, .uMemorySize = 0x1000 }
};

/* 0x85764680 HYP_RW */
ACDeviceInfo  device_qup_1s1s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1S,
  .uNumMappings    = 1
};

/* 0x857646b0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1G0[2] = {
  { .uMemoryStart = 0x3927000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3928000, .uMemorySize = 0x1000 }
};

/* 0x857646d0 HYP_RW */
ACDeviceInfo  device_qup_1s1g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1G0,
  .uNumMappings    = 2
};

/* 0x85764700 HYP_RW */
static ACRegion  AC_REGION_QUP_1S1G2[2] = {
  { .uMemoryStart = 0x3929000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x392a000, .uMemorySize = 0x1000 }
};

/* 0x85764720 HYP_RW */
ACDeviceInfo  device_qup_1s1g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S1G2,
  .uNumMappings    = 2
};

/* 0x85764750 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2[2] = {
  { .uMemoryStart = 0xa88000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa89000, .uMemorySize = 0x1000 }
};

/* 0x85764770 HYP_RW */
static uint32  AC_InternalSID_QUP_1S2[1] = { 0x12 };

/* 0x85764778 HYP_RW */
ACDeviceInfo  device_qup_1s2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S2,
  .pInternalSidList = &AC_InternalSID_QUP_1S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857647a8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2S[1] = {
  { .uMemoryStart = 0xa8a000, .uMemorySize = 0x1000 }
};

/* 0x857647b8 HYP_RW */
ACDeviceInfo  device_qup_1s2s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2S,
  .uNumMappings    = 1
};

/* 0x857647e8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2G0[2] = {
  { .uMemoryStart = 0x3909000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x390a000, .uMemorySize = 0x1000 }
};

/* 0x85764808 HYP_RW */
ACDeviceInfo  device_qup_1s2g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2G0,
  .uNumMappings    = 2
};

/* 0x85764838 HYP_RW */
static ACRegion  AC_REGION_QUP_1S2G2[2] = {
  { .uMemoryStart = 0x390b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x390c000, .uMemorySize = 0x1000 }
};

/* 0x85764858 HYP_RW */
ACDeviceInfo  device_qup_1s2g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S2G2,
  .uNumMappings    = 2
};

/* 0x85764888 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3[2] = {
  { .uMemoryStart = 0xa8c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa8d000, .uMemorySize = 0x1000 }
};

/* 0x857648a8 HYP_RW */
static uint32  AC_InternalSID_QUP_1S3[1] = { 0x13 };

/* 0x857648b0 HYP_RW */
ACDeviceInfo  device_qup_1s3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S3,
  .pInternalSidList = &AC_InternalSID_QUP_1S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857648e0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3S[1] = {
  { .uMemoryStart = 0xa8e000, .uMemorySize = 0x1000 }
};

/* 0x857648f0 HYP_RW */
ACDeviceInfo  device_qup_1s3s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3S,
  .uNumMappings    = 1
};

/* 0x85764920 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3G0[2] = {
  { .uMemoryStart = 0x395e000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x395f000, .uMemorySize = 0x1000 }
};

/* 0x85764940 HYP_RW */
ACDeviceInfo  device_qup_1s3g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3G0,
  .uNumMappings    = 2
};

/* 0x85764970 HYP_RW */
static ACRegion  AC_REGION_QUP_1S3G2[2] = {
  { .uMemoryStart = 0x395c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x395d000, .uMemorySize = 0x1000 }
};

/* 0x85764990 HYP_RW */
ACDeviceInfo  device_qup_1s3g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S3G2,
  .uNumMappings    = 2
};

/* 0x857649c0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4[2] = {
  { .uMemoryStart = 0xa90000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa91000, .uMemorySize = 0x1000 }
};

/* 0x857649e0 HYP_RW */
static uint32  AC_InternalSID_QUP_1S4[1] = { 0x14 };

/* 0x857649e8 HYP_RW */
ACDeviceInfo  device_qup_1s4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S4,
  .pInternalSidList = &AC_InternalSID_QUP_1S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85764a18 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4S[1] = {
  { .uMemoryStart = 0xa92000, .uMemorySize = 0x1000 }
};

/* 0x85764a28 HYP_RW */
ACDeviceInfo  device_qup_1s4s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4S,
  .uNumMappings    = 1
};

/* 0x85764a58 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4G0[2] = {
  { .uMemoryStart = 0x3953000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3954000, .uMemorySize = 0x1000 }
};

/* 0x85764a78 HYP_RW */
ACDeviceInfo  device_qup_1s4g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4G0,
  .uNumMappings    = 2
};

/* 0x85764aa8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S4G2[2] = {
  { .uMemoryStart = 0x3955000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3956000, .uMemorySize = 0x1000 }
};

/* 0x85764ac8 HYP_RW */
ACDeviceInfo  device_qup_1s4g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S4G2,
  .uNumMappings    = 2
};

/* 0x85764af8 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5[2] = {
  { .uMemoryStart = 0xa94000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa95000, .uMemorySize = 0x1000 }
};

/* 0x85764b18 HYP_RW */
static uint32  AC_InternalSID_QUP_1S5[1] = { 0x15 };

/* 0x85764b20 HYP_RW */
ACDeviceInfo  device_qup_1s5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP2_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_1S5,
  .pInternalSidList = &AC_InternalSID_QUP_1S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85764b50 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5S[1] = {
  { .uMemoryStart = 0xa96000, .uMemorySize = 0x1000 }
};

/* 0x85764b60 HYP_RW */
ACDeviceInfo  device_qup_1s5s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5S,
  .uNumMappings    = 1
};

/* 0x85764b90 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5G0[2] = {
  { .uMemoryStart = 0x3956000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3955000, .uMemorySize = 0x1000 }
};

/* 0x85764bb0 HYP_RW */
ACDeviceInfo  device_qup_1s5g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5G0,
  .uNumMappings    = 2
};

/* 0x85764be0 HYP_RW */
static ACRegion  AC_REGION_QUP_1S5G2[2] = {
  { .uMemoryStart = 0x3954000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3953000, .uMemorySize = 0x1000 }
};

/* 0x85764c00 HYP_RW */
ACDeviceInfo  device_qup_1s5g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1S5G2,
  .uNumMappings    = 2
};

/* 0x85764c30 HYP_RW */
static ACRegion  AC_REGION_QUP_1C[4] = {
  { .uMemoryStart = 0xa04000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xa05000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0xa07000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0xac0000, .uMemorySize = 0x1000 }
};

/* 0x85764c70 HYP_RW */
ACDeviceInfo  device_qup_1c_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1C,
  .uNumMappings    = 4
};

/* 0x85764ca0 HYP_RW */
static ACRegion  AC_REGION_QUP_1CS[2] = {
  { .uMemoryStart = 0xa0f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xac1000, .uMemorySize = 0x1000 }
};

/* 0x85764cc0 HYP_RW */
ACDeviceInfo  device_qup_1cs_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_1CS,
  .uNumMappings    = 2
};

/* 0x85764cf0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I0[1] = {
  { .uMemoryStart = 0xc20000, .uMemorySize = 0x4000 }
};

/* 0x85764d00 HYP_RW */
ACDeviceInfo  device_qup_2i0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I0,
  .pInternalSidList = &AC_InternalSID_QUP_2I0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764d30 HYP_RW */
static ACRegion  AC_REGION_QUP_2I0I[1] = {
  { .uMemoryStart = 0xc10000, .uMemorySize = 0x1000 }
};

/* 0x85764d40 HYP_RW */
static uint32  AC_InternalSID_QUP_2I0I[1] = { 0x20 };

/* 0x85764d48 HYP_RW */
ACDeviceInfo  device_qup_2i0i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I0I,
  .pInternalSidList = &AC_InternalSID_QUP_2I0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764d78 HYP_RW */
static ACRegion  AC_REGION_QUP_2I1[1] = {
  { .uMemoryStart = 0xc24000, .uMemorySize = 0x4000 }
};

/* 0x85764d88 HYP_RW */
static uint32  AC_InternalSID_QUP_2I1[1] = { 1 };

/* 0x85764d90 HYP_RW */
ACDeviceInfo  device_qup_2i1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I1,
  .pInternalSidList = &AC_InternalSID_QUP_2I1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764dc0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I1I[1] = {
  { .uMemoryStart = 0xc11000, .uMemorySize = 0x1000 }
};

/* 0x85764dd0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I1I[1] = { 0x21 };

/* 0x85764dd8 HYP_RW */
ACDeviceInfo  device_qup_2i1i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I1I,
  .pInternalSidList = &AC_InternalSID_QUP_2I1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764e08 HYP_RW */
static ACRegion  AC_REGION_QUP_2I2[1] = {
  { .uMemoryStart = 0xc28000, .uMemorySize = 0x4000 }
};

/* 0x85764e18 HYP_RW */
static uint32  AC_InternalSID_QUP_2I2[1] = { 2 };

/* 0x85764e20 HYP_RW */
ACDeviceInfo  device_qup_2i2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I2,
  .pInternalSidList = &AC_InternalSID_QUP_2I2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764e50 HYP_RW */
static ACRegion  AC_REGION_QUP_2I2I[1] = {
  { .uMemoryStart = 0xc12000, .uMemorySize = 0x1000 }
};

/* 0x85764e60 HYP_RW */
static uint32  AC_InternalSID_QUP_2I2I[1] = { 0x22 };

/* 0x85764e68 HYP_RW */
ACDeviceInfo  device_qup_2i2i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I2I,
  .pInternalSidList = &AC_InternalSID_QUP_2I2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764e98 HYP_RW */
static ACRegion  AC_REGION_QUP_2I3[1] = {
  { .uMemoryStart = 0xc2c000, .uMemorySize = 0x4000 }
};

/* 0x85764ea8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I3[1] = { 3 };

/* 0x85764eb0 HYP_RW */
ACDeviceInfo  device_qup_2i3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I3,
  .pInternalSidList = &AC_InternalSID_QUP_2I3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764ee0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I3I[1] = {
  { .uMemoryStart = 0xc13000, .uMemorySize = 0x1000 }
};

/* 0x85764ef0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I3I[1] = { 0x23 };

/* 0x85764ef8 HYP_RW */
ACDeviceInfo  device_qup_2i3i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I3I,
  .pInternalSidList = &AC_InternalSID_QUP_2I3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764f28 HYP_RW */
static ACRegion  AC_REGION_QUP_2I4[1] = {
  { .uMemoryStart = 0xc30000, .uMemorySize = 0x4000 }
};

/* 0x85764f38 HYP_RW */
static uint32  AC_InternalSID_QUP_2I4[1] = { 4 };

/* 0x85764f40 HYP_RW */
ACDeviceInfo  device_qup_2i4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I4,
  .pInternalSidList = &AC_InternalSID_QUP_2I4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764f70 HYP_RW */
static ACRegion  AC_REGION_QUP_2I4I[1] = {
  { .uMemoryStart = 0xc14000, .uMemorySize = 0x1000 }
};

/* 0x85764f80 HYP_RW */
static uint32  AC_InternalSID_QUP_2I4I[1] = { 0x24 };

/* 0x85764f88 HYP_RW */
ACDeviceInfo  device_qup_2i4i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I4I,
  .pInternalSidList = &AC_InternalSID_QUP_2I4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85764fb8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I5[1] = {
  { .uMemoryStart = 0xc34000, .uMemorySize = 0x4000 }
};

/* 0x85764fc8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I5[1] = { 5 };

/* 0x85764fd0 HYP_RW */
ACDeviceInfo  device_qup_2i5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I5,
  .pInternalSidList = &AC_InternalSID_QUP_2I5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765000 HYP_RW */
static ACRegion  AC_REGION_QUP_2I5I[1] = {
  { .uMemoryStart = 0xc15000, .uMemorySize = 0x1000 }
};

/* 0x85765010 HYP_RW */
static uint32  AC_InternalSID_QUP_2I5I[1] = { 0x25 };

/* 0x85765018 HYP_RW */
ACDeviceInfo  device_qup_2i5i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I5I,
  .pInternalSidList = &AC_InternalSID_QUP_2I5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765048 HYP_RW */
static ACRegion  AC_REGION_QUP_2I6[1] = {
  { .uMemoryStart = 0xc38000, .uMemorySize = 0x4000 }
};

/* 0x85765058 HYP_RW */
static uint32  AC_InternalSID_QUP_2I6[1] = { 6 };

/* 0x85765060 HYP_RW */
ACDeviceInfo  device_qup_2i6_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I6,
  .pInternalSidList = &AC_InternalSID_QUP_2I6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765090 HYP_RW */
static ACRegion  AC_REGION_QUP_2I6I[1] = {
  { .uMemoryStart = 0xc16000, .uMemorySize = 0x1000 }
};

/* 0x857650a0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I6I[1] = { 0x26 };

/* 0x857650a8 HYP_RW */
ACDeviceInfo  device_qup_2i6i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I6I,
  .pInternalSidList = &AC_InternalSID_QUP_2I6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857650d8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I7[1] = {
  { .uMemoryStart = 0xc3c000, .uMemorySize = 0x4000 }
};

/* 0x857650e8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I7[1] = { 7 };

/* 0x857650f0 HYP_RW */
ACDeviceInfo  device_qup_2i7_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I7,
  .pInternalSidList = &AC_InternalSID_QUP_2I7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765120 HYP_RW */
static ACRegion  AC_REGION_QUP_2I7I[1] = {
  { .uMemoryStart = 0xc17000, .uMemorySize = 0x1000 }
};

/* 0x85765130 HYP_RW */
static uint32  AC_InternalSID_QUP_2I7I[1] = { 0x27 };

/* 0x85765138 HYP_RW */
ACDeviceInfo  device_qup_2i7i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I7I,
  .pInternalSidList = &AC_InternalSID_QUP_2I7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765168 HYP_RW */
static ACRegion  AC_REGION_QUP_2I8[1] = {
  { .uMemoryStart = 0xc40000, .uMemorySize = 0x4000 }
};

/* 0x85765178 HYP_RW */
static uint32  AC_InternalSID_QUP_2I8[1] = { 8 };

/* 0x85765180 HYP_RW */
ACDeviceInfo  device_qup_2i8_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I8,
  .pInternalSidList = &AC_InternalSID_QUP_2I8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857651b0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I8I[1] = {
  { .uMemoryStart = 0xc18000, .uMemorySize = 0x1000 }
};

/* 0x857651c0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I8I[1] = { 0x28 };

/* 0x857651c8 HYP_RW */
ACDeviceInfo  device_qup_2i8i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I8I,
  .pInternalSidList = &AC_InternalSID_QUP_2I8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857651f8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I9[1] = {
  { .uMemoryStart = 0xc44000, .uMemorySize = 0x4000 }
};

/* 0x85765208 HYP_RW */
static uint32  AC_InternalSID_QUP_2I9[1] = { 9 };

/* 0x85765210 HYP_RW */
ACDeviceInfo  device_qup_2i9_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I9,
  .pInternalSidList = &AC_InternalSID_QUP_2I9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765240 HYP_RW */
static ACRegion  AC_REGION_QUP_2I9I[1] = {
  { .uMemoryStart = 0xc19000, .uMemorySize = 0x1000 }
};

/* 0x85765250 HYP_RW */
static uint32  AC_InternalSID_QUP_2I9I[1] = { 0x29 };

/* 0x85765258 HYP_RW */
ACDeviceInfo  device_qup_2i9i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I9I,
  .pInternalSidList = &AC_InternalSID_QUP_2I9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765288 HYP_RW */
static ACRegion  AC_REGION_QUP_2I10[1] = {
  { .uMemoryStart = 0xc48000, .uMemorySize = 0x4000 }
};

/* 0x85765298 HYP_RW */
static uint32  AC_InternalSID_QUP_2I10[1] = { 0xa };

/* 0x857652a0 HYP_RW */
ACDeviceInfo  device_qup_2i10_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I10,
  .pInternalSidList = &AC_InternalSID_QUP_2I10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857652d0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I10I[1] = {
  { .uMemoryStart = 0xc1a000, .uMemorySize = 0x1000 }
};

/* 0x857652e0 HYP_RW */
static uint32  AC_InternalSID_QUP_2I10I[1] = { 0x2a };

/* 0x857652e8 HYP_RW */
ACDeviceInfo  device_qup_2i10i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I10I,
  .pInternalSidList = &AC_InternalSID_QUP_2I10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765318 HYP_RW */
static ACRegion  AC_REGION_QUP_2I11[1] = {
  { .uMemoryStart = 0xc4c000, .uMemorySize = 0x4000 }
};

/* 0x85765328 HYP_RW */
static uint32  AC_InternalSID_QUP_2I11[1] = { 0xb };

/* 0x85765330 HYP_RW */
ACDeviceInfo  device_qup_2i11_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I11,
  .pInternalSidList = &AC_InternalSID_QUP_2I11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765360 HYP_RW */
static ACRegion  AC_REGION_QUP_2I11I[1] = {
  { .uMemoryStart = 0xc1b000, .uMemorySize = 0x1000 }
};

/* 0x85765370 HYP_RW */
static uint32  AC_InternalSID_QUP_2I11I[1] = { 0x2b };

/* 0x85765378 HYP_RW */
ACDeviceInfo  device_qup_2i11i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I11I,
  .pInternalSidList = &AC_InternalSID_QUP_2I11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857653a8 HYP_RW */
static ACRegion  AC_REGION_QUP_2I12[1] = {
  { .uMemoryStart = 0xc50000, .uMemorySize = 0x4000 }
};

/* 0x857653b8 HYP_RW */
static uint32  AC_InternalSID_QUP_2I12[1] = { 0xc };

/* 0x857653c0 HYP_RW */
ACDeviceInfo  device_qup_2i12_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I12,
  .pInternalSidList = &AC_InternalSID_QUP_2I12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857653f0 HYP_RW */
static ACRegion  AC_REGION_QUP_2I12I[1] = {
  { .uMemoryStart = 0xc1c000, .uMemorySize = 0x1000 }
};

/* 0x85765400 HYP_RW */
static uint32  AC_InternalSID_QUP_2I12I[1] = { 0x2c };

/* 0x85765408 HYP_RW */
ACDeviceInfo  device_qup_2i12i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2I12I,
  .pInternalSidList = &AC_InternalSID_QUP_2I12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765438 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0[2] = {
  { .uMemoryStart = 0xc80000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc81000, .uMemorySize = 0x1000 }
};

/* 0x85765458 HYP_RW */
static uint32  AC_InternalSID_QUP_2S0[1] = { 0x10 };

/* 0x85765460 HYP_RW */
ACDeviceInfo  device_qup_2s0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S0,
  .pInternalSidList = &AC_InternalSID_QUP_2S0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85765490 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0S[1] = {
  { .uMemoryStart = 0xc82000, .uMemorySize = 0x1000 }
};

/* 0x857654a0 HYP_RW */
ACDeviceInfo  device_qup_2s0s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0S,
  .uNumMappings    = 1
};

/* 0x857654d0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0G0[2] = {
  { .uMemoryStart = 0x3d37000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d38000, .uMemorySize = 0x1000 }
};

/* 0x857654f0 HYP_RW */
ACDeviceInfo  device_qup_2s0g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0G0,
  .uNumMappings    = 2
};

/* 0x85765520 HYP_RW */
static ACRegion  AC_REGION_QUP_2S0G2[2] = {
  { .uMemoryStart = 0x3d39000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d3a000, .uMemorySize = 0x1000 }
};

/* 0x85765540 HYP_RW */
ACDeviceInfo  device_qup_2s0g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S0G2,
  .uNumMappings    = 2
};

/* 0x85765570 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1[2] = {
  { .uMemoryStart = 0xc84000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc85000, .uMemorySize = 0x1000 }
};

/* 0x85765590 HYP_RW */
static uint32  AC_InternalSID_QUP_2S1[1] = { 0x11 };

/* 0x85765598 HYP_RW */
ACDeviceInfo  device_qup_2s1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S1,
  .pInternalSidList = &AC_InternalSID_QUP_2S1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857655c8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1S[1] = {
  { .uMemoryStart = 0xc86000, .uMemorySize = 0x1000 }
};

/* 0x857655d8 HYP_RW */
ACDeviceInfo  device_qup_2s1s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1S,
  .uNumMappings    = 1
};

/* 0x85765608 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1G0[2] = {
  { .uMemoryStart = 0x3517000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3518000, .uMemorySize = 0x1000 }
};

/* 0x85765628 HYP_RW */
ACDeviceInfo  device_qup_2s1g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1G0,
  .uNumMappings    = 2
};

/* 0x85765658 HYP_RW */
static ACRegion  AC_REGION_QUP_2S1G2[2] = {
  { .uMemoryStart = 0x3519000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351a000, .uMemorySize = 0x1000 }
};

/* 0x85765678 HYP_RW */
ACDeviceInfo  device_qup_2s1g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S1G2,
  .uNumMappings    = 2
};

/* 0x857656a8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2[2] = {
  { .uMemoryStart = 0xc88000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc89000, .uMemorySize = 0x1000 }
};

/* 0x857656c8 HYP_RW */
static uint32  AC_InternalSID_QUP_2S2[1] = { 0x12 };

/* 0x857656d0 HYP_RW */
ACDeviceInfo  device_qup_2s2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S2,
  .pInternalSidList = &AC_InternalSID_QUP_2S2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85765700 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2S[1] = {
  { .uMemoryStart = 0xc8a000, .uMemorySize = 0x1000 }
};

/* 0x85765710 HYP_RW */
ACDeviceInfo  device_qup_2s2s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2S,
  .uNumMappings    = 1
};

/* 0x85765740 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2G0[2] = {
  { .uMemoryStart = 0x3d39000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d3a000, .uMemorySize = 0x1000 }
};

/* 0x85765760 HYP_RW */
ACDeviceInfo  device_qup_2s2g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2G0,
  .uNumMappings    = 2
};

/* 0x85765790 HYP_RW */
static ACRegion  AC_REGION_QUP_2S2G2[2] = {
  { .uMemoryStart = 0x3d37000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3d38000, .uMemorySize = 0x1000 }
};

/* 0x857657b0 HYP_RW */
ACDeviceInfo  device_qup_2s2g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S2G2,
  .uNumMappings    = 2
};

/* 0x857657e0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3[2] = {
  { .uMemoryStart = 0xc8c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc8d000, .uMemorySize = 0x1000 }
};

/* 0x85765800 HYP_RW */
static uint32  AC_InternalSID_QUP_2S3[1] = { 0x13 };

/* 0x85765808 HYP_RW */
ACDeviceInfo  device_qup_2s3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S3,
  .pInternalSidList = &AC_InternalSID_QUP_2S3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85765838 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3S[1] = {
  { .uMemoryStart = 0xc8e000, .uMemorySize = 0x1000 }
};

/* 0x85765848 HYP_RW */
ACDeviceInfo  device_qup_2s3s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3S,
  .uNumMappings    = 1
};

/* 0x85765878 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3G0[2] = {
  { .uMemoryStart = 0x352b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x352c000, .uMemorySize = 0x1000 }
};

/* 0x85765898 HYP_RW */
ACDeviceInfo  device_qup_2s3g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3G0,
  .uNumMappings    = 2
};

/* 0x857658c8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S3G2[2] = {
  { .uMemoryStart = 0x352d000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x352e000, .uMemorySize = 0x1000 }
};

/* 0x857658e8 HYP_RW */
ACDeviceInfo  device_qup_2s3g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S3G2,
  .uNumMappings    = 2
};

/* 0x85765918 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4[2] = {
  { .uMemoryStart = 0xc90000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc91000, .uMemorySize = 0x1000 }
};

/* 0x85765938 HYP_RW */
static uint32  AC_InternalSID_QUP_2S4[1] = { 0x14 };

/* 0x85765940 HYP_RW */
ACDeviceInfo  device_qup_2s4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S4,
  .pInternalSidList = &AC_InternalSID_QUP_2S4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85765970 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4S[1] = {
  { .uMemoryStart = 0xc92000, .uMemorySize = 0x1000 }
};

/* 0x85765980 HYP_RW */
ACDeviceInfo  device_qup_2s4s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4S,
  .uNumMappings    = 1
};

/* 0x857659b0 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4G0[2] = {
  { .uMemoryStart = 0x352f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3530000, .uMemorySize = 0x1000 }
};

/* 0x857659d0 HYP_RW */
ACDeviceInfo  device_qup_2s4g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4G0,
  .uNumMappings    = 2
};

/* 0x85765a00 HYP_RW */
static ACRegion  AC_REGION_QUP_2S4G2[2] = {
  { .uMemoryStart = 0x3531000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3532000, .uMemorySize = 0x1000 }
};

/* 0x85765a20 HYP_RW */
ACDeviceInfo  device_qup_2s4g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S4G2,
  .uNumMappings    = 2
};

/* 0x85765a50 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5[2] = {
  { .uMemoryStart = 0xc94000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc95000, .uMemorySize = 0x1000 }
};

/* 0x85765a70 HYP_RW */
static uint32  AC_InternalSID_QUP_2S5[1] = { 0x15 };

/* 0x85765a78 HYP_RW */
ACDeviceInfo  device_qup_2s5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_BAM_BLSP3_DMA,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_2S5,
  .pInternalSidList = &AC_InternalSID_QUP_2S5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85765aa8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5S[1] = {
  { .uMemoryStart = 0xc96000, .uMemorySize = 0x1000 }
};

/* 0x85765ab8 HYP_RW */
ACDeviceInfo  device_qup_2s5s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5S,
  .uNumMappings    = 1
};

/* 0x85765ae8 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5G0[2] = {
  { .uMemoryStart = 0x351b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351c000, .uMemorySize = 0x1000 }
};

/* 0x85765b08 HYP_RW */
ACDeviceInfo  device_qup_2s5g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5G0,
  .uNumMappings    = 2
};

/* 0x85765b38 HYP_RW */
static ACRegion  AC_REGION_QUP_2S5G2[2] = {
  { .uMemoryStart = 0x351d000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x351e000, .uMemorySize = 0x1000 }
};

/* 0x85765b58 HYP_RW */
ACDeviceInfo  device_qup_2s5g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2S5G2,
  .uNumMappings    = 2
};

/* 0x85765b88 HYP_RW */
static ACRegion  AC_REGION_QUP_2C[4] = {
  { .uMemoryStart = 0xc04000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xc05000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0xc07000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0xcc0000, .uMemorySize = 0x1000 }
};

/* 0x85765bc8 HYP_RW */
ACDeviceInfo  device_qup_2c_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2C,
  .uNumMappings    = 4
};

/* 0x85765bf8 HYP_RW */
static ACRegion  AC_REGION_QUP_2CS[2] = {
  { .uMemoryStart = 0xc0f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0xcc1000, .uMemorySize = 0x1000 }
};

/* 0x85765c18 HYP_RW */
ACDeviceInfo  device_qup_2cs_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_2CS,
  .uNumMappings    = 2
};

/* 0x85765c48 HYP_RW */
static ACRegion  AC_REGION_QUP_SI0[1] = {
  { .uMemoryStart = 0x2620000, .uMemorySize = 0x4000 }
};

/* 0x85765c58 HYP_RW */
ACDeviceInfo  device_qup_si0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI0,
  .pInternalSidList = &AC_InternalSID_QUP_SI0,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765c88 HYP_RW */
static ACRegion  AC_REGION_QUP_SI0I[1] = {
  { .uMemoryStart = 0x2610000, .uMemorySize = 0x1000 }
};

/* 0x85765c98 HYP_RW */
static uint32  AC_InternalSID_QUP_SI0I[1] = { 0x20 };

/* 0x85765ca0 HYP_RW */
ACDeviceInfo  device_qup_si0i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI0I,
  .pInternalSidList = &AC_InternalSID_QUP_SI0I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765cd0 HYP_RW */
static ACRegion  AC_REGION_QUP_SI1[1] = {
  { .uMemoryStart = 0x2624000, .uMemorySize = 0x4000 }
};

/* 0x85765ce0 HYP_RW */
static uint32  AC_InternalSID_QUP_SI1[1] = { 1 };

/* 0x85765ce8 HYP_RW */
ACDeviceInfo  device_qup_si1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI1,
  .pInternalSidList = &AC_InternalSID_QUP_SI1,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765d18 HYP_RW */
static ACRegion  AC_REGION_QUP_SI10[1] = {
  { .uMemoryStart = 0x2648000, .uMemorySize = 0x4000 }
};

/* 0x85765d28 HYP_RW */
static uint32  AC_InternalSID_QUP_SI10[1] = { 0xa };

/* 0x85765d30 HYP_RW */
ACDeviceInfo  device_qup_si10_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI10,
  .pInternalSidList = &AC_InternalSID_QUP_SI10,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765d60 HYP_RW */
static ACRegion  AC_REGION_QUP_SI10I[1] = {
  { .uMemoryStart = 0x261a000, .uMemorySize = 0x1000 }
};

/* 0x85765d70 HYP_RW */
static uint32  AC_InternalSID_QUP_SI10I[1] = { 0x2a };

/* 0x85765d78 HYP_RW */
ACDeviceInfo  device_qup_si10i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI10I,
  .pInternalSidList = &AC_InternalSID_QUP_SI10I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765da8 HYP_RW */
static ACRegion  AC_REGION_QUP_SI11[1] = {
  { .uMemoryStart = 0x264c000, .uMemorySize = 0x4000 }
};

/* 0x85765db8 HYP_RW */
static uint32  AC_InternalSID_QUP_SI11[1] = { 0xb };

/* 0x85765dc0 HYP_RW */
ACDeviceInfo  device_qup_si11_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI11,
  .pInternalSidList = &AC_InternalSID_QUP_SI11,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765df0 HYP_RW */
static ACRegion  AC_REGION_QUP_SI11I[1] = {
  { .uMemoryStart = 0x261b000, .uMemorySize = 0x1000 }
};

/* 0x85765e00 HYP_RW */
static uint32  AC_InternalSID_QUP_SI11I[1] = { 0x2b };

/* 0x85765e08 HYP_RW */
ACDeviceInfo  device_qup_si11i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI11I,
  .pInternalSidList = &AC_InternalSID_QUP_SI11I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765e38 HYP_RW */
static ACRegion  AC_REGION_QUP_SI12[1] = {
  { .uMemoryStart = 0x2650000, .uMemorySize = 0x4000 }
};

/* 0x85765e48 HYP_RW */
static uint32  AC_InternalSID_QUP_SI12[1] = { 0xc };

/* 0x85765e50 HYP_RW */
ACDeviceInfo  device_qup_si12_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI12,
  .pInternalSidList = &AC_InternalSID_QUP_SI12,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765e80 HYP_RW */
static ACRegion  AC_REGION_QUP_SI12I[1] = {
  { .uMemoryStart = 0x261c000, .uMemorySize = 0x1000 }
};

/* 0x85765e90 HYP_RW */
static uint32  AC_InternalSID_QUP_SI12I[1] = { 0x2c };

/* 0x85765e98 HYP_RW */
ACDeviceInfo  device_qup_si12i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI12I,
  .pInternalSidList = &AC_InternalSID_QUP_SI12I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765ec8 HYP_RW */
static ACRegion  AC_REGION_QUP_SI1I[1] = {
  { .uMemoryStart = 0x2611000, .uMemorySize = 0x1000 }
};

/* 0x85765ed8 HYP_RW */
static uint32  AC_InternalSID_QUP_SI1I[1] = { 0x21 };

/* 0x85765ee0 HYP_RW */
ACDeviceInfo  device_qup_si1i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI1I,
  .pInternalSidList = &AC_InternalSID_QUP_SI1I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765f10 HYP_RW */
static ACRegion  AC_REGION_QUP_SI2[1] = {
  { .uMemoryStart = 0x2628000, .uMemorySize = 0x4000 }
};

/* 0x85765f20 HYP_RW */
static uint32  AC_InternalSID_QUP_SI2[1] = { 2 };

/* 0x85765f28 HYP_RW */
ACDeviceInfo  device_qup_si2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI2,
  .pInternalSidList = &AC_InternalSID_QUP_SI2,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765f58 HYP_RW */
static ACRegion  AC_REGION_QUP_SI2I[1] = {
  { .uMemoryStart = 0x2612000, .uMemorySize = 0x1000 }
};

/* 0x85765f68 HYP_RW */
static uint32  AC_InternalSID_QUP_SI2I[1] = { 0x22 };

/* 0x85765f70 HYP_RW */
ACDeviceInfo  device_qup_si2i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI2I,
  .pInternalSidList = &AC_InternalSID_QUP_SI2I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765fa0 HYP_RW */
static ACRegion  AC_REGION_QUP_SI3[1] = {
  { .uMemoryStart = 0x262c000, .uMemorySize = 0x4000 }
};

/* 0x85765fb0 HYP_RW */
static uint32  AC_InternalSID_QUP_SI3[1] = { 3 };

/* 0x85765fb8 HYP_RW */
ACDeviceInfo  device_qup_si3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI3,
  .pInternalSidList = &AC_InternalSID_QUP_SI3,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85765fe8 HYP_RW */
static ACRegion  AC_REGION_QUP_SI3I[1] = {
  { .uMemoryStart = 0x2613000, .uMemorySize = 0x1000 }
};

/* 0x85765ff8 HYP_RW */
static uint32  AC_InternalSID_QUP_SI3I[1] = { 0x23 };

/* 0x85766000 HYP_RW */
ACDeviceInfo  device_qup_si3i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI3I,
  .pInternalSidList = &AC_InternalSID_QUP_SI3I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766030 HYP_RW */
static ACRegion  AC_REGION_QUP_SI4[1] = {
  { .uMemoryStart = 0x2630000, .uMemorySize = 0x4000 }
};

/* 0x85766040 HYP_RW */
static uint32  AC_InternalSID_QUP_SI4[1] = { 4 };

/* 0x85766048 HYP_RW */
ACDeviceInfo  device_qup_si4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI4,
  .pInternalSidList = &AC_InternalSID_QUP_SI4,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766078 HYP_RW */
static ACRegion  AC_REGION_QUP_SI4I[1] = {
  { .uMemoryStart = 0x2614000, .uMemorySize = 0x1000 }
};

/* 0x85766088 HYP_RW */
static uint32  AC_InternalSID_QUP_SI4I[1] = { 0x24 };

/* 0x85766090 HYP_RW */
ACDeviceInfo  device_qup_si4i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI4I,
  .pInternalSidList = &AC_InternalSID_QUP_SI4I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857660c0 HYP_RW */
static ACRegion  AC_REGION_QUP_SI5[1] = {
  { .uMemoryStart = 0x2634000, .uMemorySize = 0x4000 }
};

/* 0x857660d0 HYP_RW */
static uint32  AC_InternalSID_QUP_SI5[1] = { 5 };

/* 0x857660d8 HYP_RW */
ACDeviceInfo  device_qup_si5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI5,
  .pInternalSidList = &AC_InternalSID_QUP_SI5,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766108 HYP_RW */
static ACRegion  AC_REGION_QUP_SI5I[1] = {
  { .uMemoryStart = 0x2615000, .uMemorySize = 0x1000 }
};

/* 0x85766118 HYP_RW */
static uint32  AC_InternalSID_QUP_SI5I[1] = { 0x25 };

/* 0x85766120 HYP_RW */
ACDeviceInfo  device_qup_si5i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI5I,
  .pInternalSidList = &AC_InternalSID_QUP_SI5I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766150 HYP_RW */
static ACRegion  AC_REGION_QUP_SI6[1] = {
  { .uMemoryStart = 0x2638000, .uMemorySize = 0x4000 }
};

/* 0x85766160 HYP_RW */
static uint32  AC_InternalSID_QUP_SI6[1] = { 6 };

/* 0x85766168 HYP_RW */
ACDeviceInfo  device_qup_si6_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI6,
  .pInternalSidList = &AC_InternalSID_QUP_SI6,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766198 HYP_RW */
static ACRegion  AC_REGION_QUP_SI6I[1] = {
  { .uMemoryStart = 0x2616000, .uMemorySize = 0x1000 }
};

/* 0x857661a8 HYP_RW */
static uint32  AC_InternalSID_QUP_SI6I[1] = { 0x26 };

/* 0x857661b0 HYP_RW */
ACDeviceInfo  device_qup_si6i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI6I,
  .pInternalSidList = &AC_InternalSID_QUP_SI6I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857661e0 HYP_RW */
static ACRegion  AC_REGION_QUP_SI7[1] = {
  { .uMemoryStart = 0x263c000, .uMemorySize = 0x4000 }
};

/* 0x857661f0 HYP_RW */
static uint32  AC_InternalSID_QUP_SI7[1] = { 7 };

/* 0x857661f8 HYP_RW */
ACDeviceInfo  device_qup_si7_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI7,
  .pInternalSidList = &AC_InternalSID_QUP_SI7,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766228 HYP_RW */
static ACRegion  AC_REGION_QUP_SI7I[1] = {
  { .uMemoryStart = 0x2617000, .uMemorySize = 0x1000 }
};

/* 0x85766238 HYP_RW */
static uint32  AC_InternalSID_QUP_SI7I[1] = { 0x27 };

/* 0x85766240 HYP_RW */
ACDeviceInfo  device_qup_si7i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI7I,
  .pInternalSidList = &AC_InternalSID_QUP_SI7I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766270 HYP_RW */
static ACRegion  AC_REGION_QUP_SI8[1] = {
  { .uMemoryStart = 0x2640000, .uMemorySize = 0x4000 }
};

/* 0x85766280 HYP_RW */
static uint32  AC_InternalSID_QUP_SI8[1] = { 8 };

/* 0x85766288 HYP_RW */
ACDeviceInfo  device_qup_si8_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI8,
  .pInternalSidList = &AC_InternalSID_QUP_SI8,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x857662b8 HYP_RW */
static ACRegion  AC_REGION_QUP_SI8I[1] = {
  { .uMemoryStart = 0x2618000, .uMemorySize = 0x1000 }
};

/* 0x857662c8 HYP_RW */
static uint32  AC_InternalSID_QUP_SI8I[1] = { 0x28 };

/* 0x857662d0 HYP_RW */
ACDeviceInfo  device_qup_si8i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI8I,
  .pInternalSidList = &AC_InternalSID_QUP_SI8I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766300 HYP_RW */
static ACRegion  AC_REGION_QUP_SI9[1] = {
  { .uMemoryStart = 0x2644000, .uMemorySize = 0x4000 }
};

/* 0x85766310 HYP_RW */
static uint32  AC_InternalSID_QUP_SI9[1] = { 9 };

/* 0x85766318 HYP_RW */
ACDeviceInfo  device_qup_si9_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI9,
  .pInternalSidList = &AC_InternalSID_QUP_SI9,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766348 HYP_RW */
static ACRegion  AC_REGION_QUP_SI9I[1] = {
  { .uMemoryStart = 0x2619000, .uMemorySize = 0x1000 }
};

/* 0x85766358 HYP_RW */
static uint32  AC_InternalSID_QUP_SI9I[1] = { 0x29 };

/* 0x85766360 HYP_RW */
ACDeviceInfo  device_qup_si9i_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SI9I,
  .pInternalSidList = &AC_InternalSID_QUP_SI9I,
  .uNumMappings     = 1,
  .uNumInternalSids = 1
};

/* 0x85766390 HYP_RW */
static ACRegion  AC_REGION_QUP_SS0[2] = {
  { .uMemoryStart = 0x2680000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2681000, .uMemorySize = 0x1000 }
};

/* 0x857663b0 HYP_RW */
static uint32  AC_InternalSID_QUP_SS0[1] = { 0x10 };

/* 0x857663b8 HYP_RW */
ACDeviceInfo  device_qup_ss0_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS0,
  .pInternalSidList = &AC_InternalSID_QUP_SS0,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857663e8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS0G0[2] = {
  { .uMemoryStart = 0x3941000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3942000, .uMemorySize = 0x1000 }
};

/* 0x85766408 HYP_RW */
ACDeviceInfo  device_qup_ss0g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS0G0,
  .uNumMappings    = 2
};

/* 0x85766438 HYP_RW */
static ACRegion  AC_REGION_QUP_SS0G2[2] = {
  { .uMemoryStart = 0x3943000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3944000, .uMemorySize = 0x1000 }
};

/* 0x85766458 HYP_RW */
ACDeviceInfo  device_qup_ss0g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS0G2,
  .uNumMappings    = 2
};

/* 0x85766488 HYP_RW */
static ACRegion  AC_REGION_QUP_SS0S[1] = {
  { .uMemoryStart = 0x2682000, .uMemorySize = 0x1000 }
};

/* 0x85766498 HYP_RW */
ACDeviceInfo  device_qup_ss0s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS0S,
  .uNumMappings    = 1
};

/* 0x857664c8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS1[2] = {
  { .uMemoryStart = 0x2684000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2685000, .uMemorySize = 0x1000 }
};

/* 0x857664e8 HYP_RW */
static uint32  AC_InternalSID_QUP_SS1[1] = { 0x11 };

/* 0x857664f0 HYP_RW */
ACDeviceInfo  device_qup_ss1_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS1,
  .pInternalSidList = &AC_InternalSID_QUP_SS1,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85766520 HYP_RW */
static ACRegion  AC_REGION_QUP_SS1G0[2] = {
  { .uMemoryStart = 0x3906000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3907000, .uMemorySize = 0x1000 }
};

/* 0x85766540 HYP_RW */
ACDeviceInfo  device_qup_ss1g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS1G0,
  .uNumMappings    = 2
};

/* 0x85766570 HYP_RW */
static ACRegion  AC_REGION_QUP_SS1G2[2] = {
  { .uMemoryStart = 0x3904000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3905000, .uMemorySize = 0x1000 }
};

/* 0x85766590 HYP_RW */
ACDeviceInfo  device_qup_ss1g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS1G2,
  .uNumMappings    = 2
};

/* 0x857665c0 HYP_RW */
static ACRegion  AC_REGION_QUP_SS1S[1] = {
  { .uMemoryStart = 0x2686000, .uMemorySize = 0x1000 }
};

/* 0x857665d0 HYP_RW */
ACDeviceInfo  device_qup_ss1s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS1S,
  .uNumMappings    = 1
};

/* 0x85766600 HYP_RW */
static ACRegion  AC_REGION_QUP_SS2[2] = {
  { .uMemoryStart = 0x2688000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2689000, .uMemorySize = 0x1000 }
};

/* 0x85766620 HYP_RW */
static uint32  AC_InternalSID_QUP_SS2[1] = { 0x12 };

/* 0x85766628 HYP_RW */
ACDeviceInfo  device_qup_ss2_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS2,
  .pInternalSidList = &AC_InternalSID_QUP_SS2,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85766658 HYP_RW */
static ACRegion  AC_REGION_QUP_SS2G0[2] = {
  { .uMemoryStart = 0x3937000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3938000, .uMemorySize = 0x1000 }
};

/* 0x85766678 HYP_RW */
ACDeviceInfo  device_qup_ss2g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS2G0,
  .uNumMappings    = 2
};

/* 0x857666a8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS2G2[2] = {
  { .uMemoryStart = 0x3935000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3936000, .uMemorySize = 0x1000 }
};

/* 0x857666c8 HYP_RW */
ACDeviceInfo  device_qup_ss2g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS2G2,
  .uNumMappings    = 2
};

/* 0x857666f8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS2S[1] = {
  { .uMemoryStart = 0x268a000, .uMemorySize = 0x1000 }
};

/* 0x85766708 HYP_RW */
ACDeviceInfo  device_qup_ss2s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS2S,
  .uNumMappings    = 1
};

/* 0x85766738 HYP_RW */
static ACRegion  AC_REGION_QUP_SS3[2] = {
  { .uMemoryStart = 0x268c000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x268d000, .uMemorySize = 0x1000 }
};

/* 0x85766758 HYP_RW */
static uint32  AC_InternalSID_QUP_SS3[1] = { 0x13 };

/* 0x85766760 HYP_RW */
ACDeviceInfo  device_qup_ss3_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS3,
  .pInternalSidList = &AC_InternalSID_QUP_SS3,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85766790 HYP_RW */
static ACRegion  AC_REGION_QUP_SS3G0[2] = {
  { .uMemoryStart = 0x351f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3520000, .uMemorySize = 0x1000 }
};

/* 0x857667b0 HYP_RW */
ACDeviceInfo  device_qup_ss3g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS3G0,
  .uNumMappings    = 2
};

/* 0x857667e0 HYP_RW */
static ACRegion  AC_REGION_QUP_SS3G2[2] = {
  { .uMemoryStart = 0x3521000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3522000, .uMemorySize = 0x1000 }
};

/* 0x85766800 HYP_RW */
ACDeviceInfo  device_qup_ss3g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS3G2,
  .uNumMappings    = 2
};

/* 0x85766830 HYP_RW */
static ACRegion  AC_REGION_QUP_SS3S[1] = {
  { .uMemoryStart = 0x268e000, .uMemorySize = 0x1000 }
};

/* 0x85766840 HYP_RW */
ACDeviceInfo  device_qup_ss3s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS3S,
  .uNumMappings    = 1
};

/* 0x85766870 HYP_RW */
static ACRegion  AC_REGION_QUP_SS4[2] = {
  { .uMemoryStart = 0x2690000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2691000, .uMemorySize = 0x1000 }
};

/* 0x85766890 HYP_RW */
static uint32  AC_InternalSID_QUP_SS4[1] = { 0x14 };

/* 0x85766898 HYP_RW */
ACDeviceInfo  device_qup_ss4_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS4,
  .pInternalSidList = &AC_InternalSID_QUP_SS4,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x857668c8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS4G0[2] = {
  { .uMemoryStart = 0x3931000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3932000, .uMemorySize = 0x1000 }
};

/* 0x857668e8 HYP_RW */
ACDeviceInfo  device_qup_ss4g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS4G0,
  .uNumMappings    = 2
};

/* 0x85766918 HYP_RW */
static ACRegion  AC_REGION_QUP_SS4G2[2] = {
  { .uMemoryStart = 0x3933000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x3934000, .uMemorySize = 0x1000 }
};

/* 0x85766938 HYP_RW */
ACDeviceInfo  device_qup_ss4g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS4G2,
  .uNumMappings    = 2
};

/* 0x85766968 HYP_RW */
static ACRegion  AC_REGION_QUP_SS4S[1] = {
  { .uMemoryStart = 0x2692000, .uMemorySize = 0x1000 }
};

/* 0x85766978 HYP_RW */
ACDeviceInfo  device_qup_ss4s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS4S,
  .uNumMappings    = 1
};

/* 0x857669a8 HYP_RW */
static ACRegion  AC_REGION_QUP_SS5[2] = {
  { .uMemoryStart = 0x2694000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2695000, .uMemorySize = 0x1000 }
};

/* 0x857669c8 HYP_RW */
static uint32  AC_InternalSID_QUP_SS5[1] = { 0x15 };

/* 0x857669d0 HYP_RW */
ACDeviceInfo  device_qup_ss5_855_hyp = {
  .eVmidmtInstance  = HAL_VMIDMT_SSC_BLSP_BAM,
  .eSmmuInstance    = SMMU_INSTANCE_VIDEO,
  .pMappings        = &AC_REGION_QUP_SS5,
  .pInternalSidList = &AC_InternalSID_QUP_SS5,
  .uNumMappings     = 2,
  .uNumInternalSids = 1
};

/* 0x85766a00 HYP_RW */
static ACRegion  AC_REGION_QUP_SS5G0[2] = {
  { .uMemoryStart = 0x3969000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x396a000, .uMemorySize = 0x1000 }
};

/* 0x85766a20 HYP_RW */
ACDeviceInfo  device_qup_ss5g0_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS5G0,
  .uNumMappings    = 2
};

/* 0x85766a50 HYP_RW */
static ACRegion  AC_REGION_QUP_SS5G2[2] = {
  { .uMemoryStart = 0x396b000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x396c000, .uMemorySize = 0x1000 }
};

/* 0x85766a70 HYP_RW */
ACDeviceInfo  device_qup_ss5g2_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS5G2,
  .uNumMappings    = 2
};

/* 0x85766aa0 HYP_RW */
static ACRegion  AC_REGION_QUP_SS5S[1] = {
  { .uMemoryStart = 0x2696000, .uMemorySize = 0x1000 }
};

/* 0x85766ab0 HYP_RW */
ACDeviceInfo  device_qup_ss5s_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SS5S,
  .uNumMappings    = 1
};

/* 0x85766ae0 HYP_RW */
static ACRegion  AC_REGION_QUP_SC[4] = {
  { .uMemoryStart = 0x2604000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x2605000, .uMemorySize = 0x2000 },
  { .uMemoryStart = 0x2607000, .uMemorySize = 0x8000 },
  { .uMemoryStart = 0x26c0000, .uMemorySize = 0x1000 }
};

/* 0x85766b20 HYP_RW */
ACDeviceInfo  device_qup_sc_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SC,
  .uNumMappings    = 4
};

/* 0x85766b50 HYP_RW */
static ACRegion  AC_REGION_QUP_SCS[2] = {
  { .uMemoryStart = 0x260f000, .uMemorySize = 0x1000 },
  { .uMemoryStart = 0x26c1000, .uMemorySize = 0x1000 }
};

/* 0x85766b70 HYP_RW */
ACDeviceInfo  device_qup_scs_855_hyp = {
  .eVmidmtInstance = HAL_VMIDMT_CRYPTO0_AXI,
  .eSmmuInstance   = SMMU_INSTANCE_VIDEO,
  .pMappings       = &AC_REGION_QUP_SCS,
  .uNumMappings    = 2
};

/* 0x858acbc8 HYP_ZI */
static uint32  AC_InternalSID_QUP_0I0[1];

/* 0x858acbcc HYP_ZI */
static uint32  AC_InternalSID_QUP_1I0[1];

/* 0x858acbd0 HYP_ZI */
static uint32  AC_InternalSID_QUP_2I0[1];

/* 0x858acbd4 HYP_ZI */
static uint32  AC_InternalSID_QUP_SI0[1];
