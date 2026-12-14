/** @file
  QHYP port of ssg/securemsm/accesscontrol/cfg/1000/hyp/ACAssignRulesInfo.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  Access control hyp assign rules: the rule hash table that validates memory
  assignment requests.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static ACRulesInfo        AC_RULE_KEY_0[2];
static ACRulesInfo        AC_RULE_KEY_1[2];
static ACRulesInfo        AC_RULE_KEY_2[2];
static ACRulesInfo        AC_RULE_KEY_3[2];
static ACRulesInfo        AC_RULE_KEY_6[2];
static ACRulesInfo        AC_RULE_KEY_8[3];
static ACRulesInfo        AC_RULE_KEY_10[4];
static ACRulesInfo        AC_RULE_KEY_11[1];
static ACRulesInfo        AC_RULE_KEY_12[2];
static ACRulesInfo        AC_RULE_KEY_15[1];
static ACRulesInfo        AC_RULE_KEY_16[2];
static ACRulesInfo        AC_RULE_KEY_18[3];
static ACRulesInfo        AC_RULE_KEY_19[1];
static ACRulesInfo        AC_RULE_KEY_20[2];
static ACRulesInfo        AC_RULE_KEY_21[4];
static ACRulesInfo        AC_RULE_KEY_22[1];
static ACRulesInfo        AC_RULE_KEY_24[1];
static ACRulesInfo        AC_RULE_KEY_25[2];
static ACRulesInfo        AC_RULE_KEY_26[1];
static ACRulesInfo        AC_RULE_KEY_27[1];
static ACRulesInfo        AC_RULE_KEY_28[1];
static ACRulesInfo        AC_RULE_KEY_30[3];
static ACRulesInfo        AC_RULE_KEY_32[2];
static ACRulesInfo        AC_RULE_KEY_33[2];
static ACRulesInfo        AC_RULE_KEY_34[1];
static ACRulesInfo        AC_RULE_KEY_37[1];
static ACRulesInfo        AC_RULE_KEY_39[1];
static ACRulesInfo        AC_RULE_KEY_40[4];
static ACRulesInfo        AC_RULE_KEY_41[2];
static ACRulesInfo        AC_RULE_KEY_42[2];
static ACRulesInfo        AC_RULE_KEY_43[1];
static ACRulesInfo        AC_RULE_KEY_45[2];
static ACRulesInfo        AC_RULE_KEY_46[1];
static ACRulesInfo        AC_RULE_KEY_47[1];
static ACRulesInfo        AC_RULE_KEY_48[1];
static ACRulesInfo        AC_RULE_KEY_49[2];
static ACRulesInfo        AC_RULE_KEY_50[1];
static ACRulesInfo        AC_RULE_KEY_51[2];
static ACRulesInfo        AC_RULE_KEY_52[1];
static ACRulesInfo        AC_RULE_KEY_54[1];
static ACRulesInfo        AC_RULE_KEY_55[1];
static ACRulesInfo        AC_RULE_KEY_58[1];
static ACRulesInfo        AC_RULE_KEY_60[1];
static ACRulesInfo        AC_RULE_KEY_61[1];
static ACRulesInfo        AC_RULE_KEY_62[1];
static ACRulesInfo        AC_RULE_KEY_63[1];
static ACRulesInfo        AC_RULE_KEY_64[1];
static ACRulesInfo        AC_RULE_KEY_66[5];
static ACRulesInfo        AC_RULE_KEY_69[1];
static ACRulesInfo        AC_RULE_KEY_70[3];
static ACRulesInfo        AC_RULE_KEY_71[1];
static ACRulesInfo        AC_RULE_KEY_72[1];
static ACRulesInfo        AC_RULE_KEY_73[3];
static ACRulesInfo        AC_RULE_KEY_74[1];
static ACRulesInfo        AC_RULE_KEY_75[2];
static ACRulesInfo        AC_RULE_KEY_76[1];
static ACRulesInfo        AC_RULE_KEY_77[2];
static ACRulesInfo        AC_RULE_KEY_78[1];
static ACRulesInfo        AC_RULE_KEY_79[5];
static ACRulesInfo        AC_RULE_KEY_80[1];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_4[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_12[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_3_A[2];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_7[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_12_A[3];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_8[1];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_11[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_7[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_14[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_6[3];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_2[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_4[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_12[2];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_4[1];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_1_NAV[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_10[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_SPSS_RULE[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_6_A[2];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_5[2];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_NPU_PIL_RULE1[1];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_3[3];
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_13[1];
static ACDestinationInfo  AC_DEST_PERM_HYP_DIAG[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_13[1];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_3[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_17[1];
static ACDestinationInfo  AC_DEST_PERM_SSC_SHARE_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_AOP_CMD_DB[9];
static ACDestinationInfo  AC_DEST_PERM_IMPROVED_TOUCH[4];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_5[1];
static ACDestinationInfo  AC_DEST_PERM_MSA_SSR[1];
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_3[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_10[2];
static ACDestinationInfo  AC_DEST_PERM_KERNEL_VM_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_14_A[3];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_9[1];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_16[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_15[1];
static ACDestinationInfo  AC_DEST_PERM_MAP_TO_HLOS[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_11[2];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_12[1];
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_4[4];
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_14[2];
static ACDestinationInfo  AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_13_A[3];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_KERNEL_VM_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_7[1];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_11[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_8[1];
static ACDestinationInfo  AC_DEST_PERM_TZ_WLAN_SECCHANNEL_RULE[2];
static ACDestinationInfo  AC_DEST_PERM_HLOS_RO_MAP_RULE[1];
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_2[3];
static ACDestinationInfo  AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_13[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_2_A[2];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_6[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_5[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_5[4];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_ADSP_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_3[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_12[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_5_A[3];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_8[3];
static ACDestinationInfo  AC_DEST_PERM_SMC_BUFFERS_HYP_AND_KP_RULE[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_NPU_PIL_RULE2[1];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_6[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_16[1];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_4[1];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_HYP_NAV[2];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_15[2];
static ACDestinationInfo  AC_DEST_PERM_MSA_SSR_NAV[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_8_A[2];
static ACDestinationInfo  AC_DEST_PERM_MAP_TO_HYP[1];
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_ADSP_RULE_1[1];
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_4[2];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_1[7];
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_HYP[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_3[3];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_16[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_11[1];
static ACDestinationInfo  AC_DEST_PERM_SMC_BUFFERS_HYP_RULE_2[1];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_4[2];
static ACDestinationInfo  AC_DEST_PERM_APP_REGION[1];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_15[1];
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_14[1];
static ACDestinationInfo  AC_DEST_PERM_SSC_SHARE_RULE_1[2];
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_9[1];
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_9[2];
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SECCHANNEL_RULE[2];
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SECCHANNEL_RULE[2];

/* No address: declared in the stock debug info, not placed in the image. */
const uint32  uACRuleHashTableSize;

/* 0x85772680 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_0[2] = {
  {
    .uRuleIndex            = 2,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_4,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x62,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_2,
    .uNumDestinations      = 3
  }
};

/* 0x857726e0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_1[2] = {
  {
    .uRuleIndex            = 0xd,
    .uSourceMask           = 0x400,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_12,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x37,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_3_A,
    .uNumDestinations      = 2
  }
};

/* 0x85772740 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_2[2] = {
  {
    .uRuleIndex            = 6,
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_7,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x44,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_12_A,
    .uNumDestinations      = 3
  }
};

/* 0x857727a0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_3[2] = {
  {
    .uRuleIndex            = 0xa,
    .uSourceMask           = 0x20000,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_8,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x11,
    .uSourceMask           = 0x208,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_11,
    .uNumDestinations      = 1
  }
};

/* 0x85772800 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_6[2] = {
  {
    .uRuleIndex            = 0x3d,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_7,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x47,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_14,
    .uNumDestinations      = 1
  }
};

/* 0x85772860 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_8[3] = {
  {
    .uRuleIndex            = 0x3b,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_6,
    .uNumDestinations      = 3
  },
  {
    .uRuleIndex            = 0x4e,
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_SP_RULE_1,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x61,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_1,
    .uNumDestinations      = 2
  }
};

/* 0x857728f0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_10[4] = {
  {
    .uRuleIndex            = 0x16,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_2,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x38,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_4,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x43,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_12,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x54,
    .uSourceMask           = 0x1000000008ULL,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_SP_RULE_4,
    .uNumDestinations      = 1
  }
};

/* 0x857729b0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_11[1] = {
  {
    .uRuleIndex            = 0x15,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_1_NAV,
    .uNumDestinations      = 2
  }
};

/* 0x857729e0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_12[2] = {
  {
    .uRuleIndex            = 0x24,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_2,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x5c,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_2,
    .uNumDestinations      = 3
  }
};

/* 0x85772a40 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_15[1] = {
  {
    .uRuleIndex            = 0x2c,
    .uSourceMask           = 0x4000,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_10,
    .uNumDestinations      = 1
  }
};

/* 0x85772a70 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_16[2] = {
  {
    .uRuleIndex            = 0x20,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_SPSS_RULE,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x3c,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_6_A,
    .uNumDestinations      = 2
  }
};

/* 0x85772ad0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_18[3] = {
  {
    .uRuleIndex            = 8,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_5,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x14,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_1,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x63,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_NPU_PIL_RULE1,
    .uNumDestinations      = 1
  }
};

/* 0x85772b60 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_19[1] = {
  {
    .uRuleIndex            = 0x50,
    .uSourceMask           = 0x400000000ULL,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_SP_RULE_2,
    .uNumDestinations      = 1
  }
};

/* 0x85772b90 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_20[2] = {
  {
    .uRuleIndex            = 0x1c,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_WLAN_RULE_3,
    .uNumDestinations      = 3
  },
  {
    .uRuleIndex            = 0x5b,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_1,
    .uNumDestinations      = 2
  }
};

/* 0x85772bf0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_21[4] = {
  {
    .uRuleIndex            = 0xf,
    .uSourceMask           = 0x20000000,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_13,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x2f,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_HYP_DIAG,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x46,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_13,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x53,
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_SP_RULE_3,
    .uNumDestinations      = 2
  }
};

/* 0x85772cb0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_22[1] = {
  {
    .uRuleIndex            = 0x4a,
    .uSourceMask           = 0x4000000000ULL,
    .bClear                = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_17,
    .uNumDestinations      = 1
  }
};

/* 0x85772ce0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_24[1] = {
  {
    .uRuleIndex            = 0x1f,
    .uSourceMask           = 0x28,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SSC_SHARE_RULE_2,
    .uNumDestinations      = 1
  }
};

/* 0x85772d10 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_25[2] = {
  {
    .uRuleIndex            = 0x45,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_AOP_CMD_DB,
    .uNumDestinations      = 9
  },
  {
    .uRuleIndex            = 0x4b,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_IMPROVED_TOUCH,
    .uNumDestinations      = 4
  }
};

/* 0x85772d70 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_26[1] = {
  {
    .uRuleIndex            = 3,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_5,
    .uNumDestinations      = 1
  }
};

/* 0x85772da0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_27[1] = {
  {
    .uRuleIndex            = 0x18,
    .uSourceMask           = 0x8000,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_SSR,
    .uNumDestinations      = 1
  }
};

/* 0x85772dd0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_28[1] = {
  {
    .uRuleIndex            = 0x1a,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_WLAN_RULE_1,
    .uNumDestinations      = 2
  }
};

/* 0x85772e00 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_30[3] = {
  {
    .uRuleIndex            = 0x17,
    .uSourceMask           = 0x8008,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_3,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x41,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_10,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x52,
    .uSourceMask           = 0x800000000ULL,
    .pDestinationVmAndPerm = &AC_DEST_PERM_KERNEL_VM_RULE_2,
    .uNumDestinations      = 1
  }
};

/* 0x85772e90 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_32[2] = {
  {
    .uRuleIndex            = 0x5e,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_2,
    .uNumDestinations      = 3
  },
  {
    .uRuleIndex            = 0x68,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_14_A,
    .uNumDestinations      = 3
  }
};

/* 0x85772ef0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_33[2] = {
  {
    .uRuleIndex            = 0xb,
    .uSourceMask           = 0x2000,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_9,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x13,
    .uSourceMask           = 0x808,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_16,
    .uNumDestinations      = 1
  }
};

/* 0x85772f50 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_34[1] = {
  {
    .uRuleIndex               = 0x48,
    .uSourceMask              = 0x40000000,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_15,
    .uNumDestinations         = 1
  }
};

/* 0x85772f80 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_37[1] = {
  {
    .uRuleIndex            = 0x22,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MAP_TO_HLOS,
    .uNumDestinations      = 1
  }
};

/* 0x85772fb0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_39[1] = {
  {
    .uRuleIndex            = 0x42,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_11,
    .uNumDestinations      = 2
  }
};

/* 0x85772fe0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_40[4] = {
  {
    .uRuleIndex            = 0x12,
    .uSourceMask           = 0x408,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_12,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x1d,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_WLAN_RULE_4,
    .uNumDestinations      = 4
  },
  {
    .uRuleIndex            = 0x5d,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_1,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x67,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_14,
    .uNumDestinations      = 2
  }
};

/* 0x857730a0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_41[2] = {
  {
    .uRuleIndex            = 0x60,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_2,
    .uNumDestinations      = 3
  },
  {
    .uRuleIndex            = 0x66,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_13_A,
    .uNumDestinations      = 3
  }
};

/* 0x85773100 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_42[2] = {
  {
    .uRuleIndex            = 0x34,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_2,
    .uNumDestinations      = 3
  },
  {
    .uRuleIndex            = 0x51,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_KERNEL_VM_RULE_1,
    .uNumDestinations      = 1
  }
};

/* 0x85773160 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_43[1] = {
  {
    .uRuleIndex               = 0x29,
    .uSourceMask              = 0x40,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_7,
    .uNumDestinations         = 1
  }
};

/* 0x85773190 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_45[2] = {
  {
    .uRuleIndex            = 0xc,
    .uSourceMask           = 0x200,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_11,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex               = 0x2a,
    .uSourceMask              = 0x400040,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_8,
    .uNumDestinations         = 1
  }
};

/* 0x857731f0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_46[1] = {
  {
    .uRuleIndex            = 0x5a,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_WLAN_SECCHANNEL_RULE,
    .uNumDestinations      = 2
  }
};

/* 0x85773220 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_47[1] = {
  {
    .uRuleIndex            = 0x57,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_HLOS_RO_MAP_RULE,
    .uNumDestinations      = 1
  }
};

/* 0x85773250 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_48[1] = {
  {
    .uRuleIndex            = 0x1b,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_WLAN_RULE_2,
    .uNumDestinations      = 3
  }
};

/* 0x85773280 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_49[2] = {
  {
    .uRuleIndex            = 0x5f,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_1,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x65,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_13,
    .uNumDestinations      = 2
  }
};

/* 0x857732e0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_50[1] = {
  {
    .uRuleIndex            = 0x35,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_2_A,
    .uNumDestinations      = 2
  }
};

/* 0x85773310 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_51[2] = {
  {
    .uRuleIndex            = 5,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_6,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x27,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_5,
    .uNumDestinations      = 1
  }
};

/* 0x85773370 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_52[1] = {
  {
    .uRuleIndex            = 0x39,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_5,
    .uNumDestinations      = 4
  }
};

/* 0x857733a0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_54[1] = {
  {
    .uRuleIndex            = 0x4f,
    .uSourceMask           = 0x200000000ULL,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_ADSP_RULE_2,
    .uNumDestinations      = 1
  }
};

/* 0x857733d0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_55[1] = {
  {
    .uRuleIndex            = 0x25,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_3,
    .uNumDestinations      = 2
  }
};

/* 0x85773400 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_58[1] = {
  {
    .uRuleIndex            = 0x2e,
    .uSourceMask           = 0x4000,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_12,
    .uNumDestinations      = 1
  }
};

/* 0x85773430 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_60[1] = {
  {
    .uRuleIndex            = 0x3a,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_5_A,
    .uNumDestinations      = 3
  }
};

/* 0x85773460 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_61[1] = {
  {
    .uRuleIndex            = 0x23,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_1,
    .uNumDestinations      = 1
  }
};

/* 0x85773490 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_62[1] = {
  {
    .uRuleIndex            = 0x3e,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_8,
    .uNumDestinations      = 3
  }
};

/* 0x857734c0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_63[1] = {
  {
    .uRuleIndex            = 0x30,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMC_BUFFERS_HYP_AND_KP_RULE,
    .uNumDestinations      = 2
  }
};

/* 0x857734f0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_64[1] = {
  {
    .uRuleIndex               = 0x64,
    .uSourceMask              = 0x10000000000ULL,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_NPU_PIL_RULE2,
    .uNumDestinations         = 1
  }
};

/* 0x85773520 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_66[5] = {
  {
    .uRuleIndex            = 1,
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_2,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex               = 0x28,
    .uSourceMask              = 0x20,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_6,
    .uNumDestinations         = 1
  },
  {
    .uRuleIndex            = 0x49,
    .uSourceMask           = 0x4000,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_16,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x4c,
    .uSourceMask           = 0x8008,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_4,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x56,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_HYP_NAV,
    .uNumDestinations      = 2
  }
};

/* 0x85773610 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_69[1] = {
  {
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_1,
    .uNumDestinations      = 1
  }
};

/* 0x85773640 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_70[3] = {
  {
    .uRuleIndex            = 9,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_15,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x19,
    .uSourceMask           = 0x80000008000ULL,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_SSR_NAV,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x3f,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_8_A,
    .uNumDestinations      = 2
  }
};

/* 0x857736d0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_71[1] = {
  {
    .uRuleIndex            = 0x21,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MAP_TO_HYP,
    .uNumDestinations      = 1
  }
};

/* 0x85773700 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_72[1] = {
  {
    .uRuleIndex            = 0x4d,
    .uSourceMask           = 8,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SHARED_VM_ADSP_RULE_1,
    .uNumDestinations      = 1
  }
};

/* 0x85773730 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_73[3] = {
  {
    .uRuleIndex            = 7,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_PT_RULE_4,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x33,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_1,
    .uNumDestinations      = 7
  },
  {
    .uRuleIndex            = 0x55,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_MSA_PIL_RULE_HYP,
    .uNumDestinations      = 1
  }
};

/* 0x857737c0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_74[1] = {
  {
    .uRuleIndex            = 0x36,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_3,
    .uNumDestinations      = 3
  }
};

/* 0x857737f0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_75[2] = {
  {
    .uRuleIndex            = 0xe,
    .uSourceMask           = 0x800,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_16,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex               = 0x2d,
    .uSourceMask              = 0x1000,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_11,
    .uNumDestinations         = 1
  }
};

/* 0x85773850 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_76[1] = {
  {
    .uRuleIndex            = 0x31,
    .uSourceMask           = 0x18,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMC_BUFFERS_HYP_RULE_2,
    .uNumDestinations      = 1
  }
};

/* 0x85773880 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_77[2] = {
  {
    .uRuleIndex            = 0x26,
    .uSourceMask           = 0x10,
    .pDestinationVmAndPerm = &AC_DEST_PERM_INTERNAL_PIL_RULE_4,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x32,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_APP_REGION,
    .uNumDestinations      = 1
  }
};

/* 0x857738e0 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_78[1] = {
  {
    .uRuleIndex            = 4,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_15,
    .uNumDestinations      = 1
  }
};

/* 0x85773910 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_79[5] = {
  {
    .uRuleIndex            = 0x10,
    .uSourceMask           = 0x40000,
    .bClear                = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_CP_RULE_14,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0x1e,
    .uSourceMask           = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SSC_SHARE_RULE_1,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex               = 0x2b,
    .uSourceMask              = 0x4000008,
    .bClear                   = 1,
    .bClearOnlyOnSecureDevice = 1,
    .pDestinationVmAndPerm    = &AC_DEST_PERM_INTERNAL_PIL_RULE_9,
    .uNumDestinations         = 1
  },
  {
    .uRuleIndex            = 0x40,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_SMEM_RULE_9,
    .uNumDestinations      = 2
  },
  {
    .uRuleIndex            = 0x59,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_LPASS_SECCHANNEL_RULE,
    .uNumDestinations      = 2
  }
};

/* 0x85773a00 HYP_RW */
static ACRulesInfo  AC_RULE_KEY_80[1] = {
  {
    .uRuleIndex            = 0x58,
    .uSourceMask           = 8,
    .pDestinationVmAndPerm = &AC_DEST_PERM_TZ_MSS_SECCHANNEL_RULE,
    .uNumDestinations      = 2
  }
};

/* 0x85773a30 HYP_RW */
ACRulesGroup  ACRuleHashTable[81] = {
  { .pRule = &AC_RULE_KEY_0,  .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_1,  .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_2,  .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_3,  .uNumRules = 2 },
  { 0 },
  { 0 },
  { .pRule = &AC_RULE_KEY_6,  .uNumRules = 2 },
  { 0 },
  { .pRule = &AC_RULE_KEY_8,  .uNumRules = 3 },
  { 0 },
  { .pRule = &AC_RULE_KEY_10, .uNumRules = 4 },
  { .pRule = &AC_RULE_KEY_11, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_12, .uNumRules = 2 },
  { 0 },
  { 0 },
  { .pRule = &AC_RULE_KEY_15, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_16, .uNumRules = 2 },
  { 0 },
  { .pRule = &AC_RULE_KEY_18, .uNumRules = 3 },
  { .pRule = &AC_RULE_KEY_19, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_20, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_21, .uNumRules = 4 },
  { .pRule = &AC_RULE_KEY_22, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_24, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_25, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_26, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_27, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_28, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_30, .uNumRules = 3 },
  { 0 },
  { .pRule = &AC_RULE_KEY_32, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_33, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_34, .uNumRules = 1 },
  { 0 },
  { 0 },
  { .pRule = &AC_RULE_KEY_37, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_39, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_40, .uNumRules = 4 },
  { .pRule = &AC_RULE_KEY_41, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_42, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_43, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_45, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_46, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_47, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_48, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_49, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_50, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_51, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_52, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_54, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_55, .uNumRules = 1 },
  { 0 },
  { 0 },
  { .pRule = &AC_RULE_KEY_58, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_60, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_61, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_62, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_63, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_64, .uNumRules = 1 },
  { 0 },
  { .pRule = &AC_RULE_KEY_66, .uNumRules = 5 },
  { 0 },
  { 0 },
  { .pRule = &AC_RULE_KEY_69, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_70, .uNumRules = 3 },
  { .pRule = &AC_RULE_KEY_71, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_72, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_73, .uNumRules = 3 },
  { .pRule = &AC_RULE_KEY_74, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_75, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_76, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_77, .uNumRules = 2 },
  { .pRule = &AC_RULE_KEY_78, .uNumRules = 1 },
  { .pRule = &AC_RULE_KEY_79, .uNumRules = 5 },
  { .pRule = &AC_RULE_KEY_80, .uNumRules = 1 }
};

/* 0x85773f40 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_4[1] = {
  { .eDestinationVm = AC_VM_CP_BITSTREAM, .uPermission = 0xff }
};

/* 0x85773f48 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_2[3] = {
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,         .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS,       .uPermission = 0xd0 }
};

/* 0x85773f60 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_12[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85773f68 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_3_A[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff }
};

/* 0x85773f78 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_7[1] = {
  { .eDestinationVm = AC_VM_CP_APP, .uPermission = 0xff }
};

/* 0x85773f80 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_12_A[3] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x85773f98 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_8[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85773fa0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_11[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85773fa8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_7[2] = {
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xff }
};

/* 0x85773fb8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_14[1] = {
  { .eDestinationVm = AC_VM_SHARED_GPU_PIL, .uPermission = 0xff }
};

/* 0x85773fc0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_6[3] = {
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xd0 }
};

/* 0x85773fd8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_1[1] = {
  { .eDestinationVm = AC_VM_SPSS_SP_SHARED, .uPermission = 0xff }
};

/* 0x85773fe0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_SSC_SMEM_SECCH_RULE_1[2] = {
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,         .uPermission = 0xd4 }
};

/* 0x85773ff0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_2[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xff }
};

/* 0x85774000 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_4[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xff }
};

/* 0x85774010 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_12[2] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff }
};

/* 0x85774020 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_4[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774028 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_1_NAV[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_NAV, .uPermission = 0xff }
};

/* 0x85774038 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_2[1] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff }
};

/* 0x85774040 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_2[3] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xd0 }
};

/* 0x85774058 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_10[1] = {
  { .eDestinationVm = AC_VM_VIDEO_FW, .uPermission = 0xff }
};

/* 0x85774060 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_SPSS_RULE[2] = {
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff }
};

/* 0x85774070 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_6_A[2] = {
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff }
};

/* 0x85774080 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_5[2] = {
  { .eDestinationVm = AC_VM_CP_PIXEL, .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_HLOS,     .uPermission = 0xd4 }
};

/* 0x85774090 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_1[1] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff }
};

/* 0x85774098 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_NPU_PIL_RULE1[1] = {
  { .eDestinationVm = AC_VM_NPU_FW, .uPermission = 0xff }
};

/* 0x857740a0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857740a8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_3[3] = {
  { .eDestinationVm = AC_VM_WLAN,    .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xd0 }
};

/* 0x857740c0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SMEM_SECCH_RULE_1[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xd4 }
};

/* 0x857740d0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_13[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857740d8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_HYP_DIAG[2] = {
  { .eDestinationVm = AC_VM_HYP,  .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xd0 }
};

/* 0x857740e8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_13[1] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff }
};

/* 0x857740f0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_SP_RULE_3[2] = {
  { .eDestinationVm = AC_VM_SPSS_HLOS_SHARED, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,             .uPermission = 0xff }
};

/* 0x85774100 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_17[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774108 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SSC_SHARE_RULE_2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774110 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_AOP_CMD_DB[9] = {
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF,  .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_SPSS_SP,     .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_RPM,         .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_LPASS,       .uPermission = 0xd0 }
};

/* 0x85774158 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_IMPROVED_TOUCH[4] = {
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xff },
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF,  .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff }
};

/* 0x85774178 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_5[1] = {
  { .eDestinationVm = AC_VM_CP_PIXEL, .uPermission = 0xff }
};

/* 0x85774180 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_SSR[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774188 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_1[2] = {
  { .eDestinationVm = AC_VM_WLAN,    .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff }
};

/* 0x85774198 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_3[1] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff }
};

/* 0x857741a0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_10[2] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xff }
};

/* 0x857741b0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_KERNEL_VM_RULE_2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857741b8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_2[3] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x857741d0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_14_A[3] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x857741e8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_9[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857741f0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_16[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857741f8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_15[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774200 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MAP_TO_HLOS[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774208 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_11[2] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xff }
};

/* 0x85774218 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_12[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774220 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_4[4] = {
  { .eDestinationVm = AC_VM_WLAN,         .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_WLAN_COPYENG, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,         .uPermission = 0xd0 }
};

/* 0x85774240 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SMEM_SECCH_RULE_1[2] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xd4 }
};

/* 0x85774250 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_14[2] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xff }
};

/* 0x85774260 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_2[3] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x85774278 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_13_A[3] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x85774290 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_2[3] = {
  { .eDestinationVm = AC_VM_MSS_MSA,    .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,       .uPermission = 0xd0 }
};

/* 0x857742a8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_KERNEL_VM_RULE_1[1] = {
  { .eDestinationVm = AC_VM_KERNEL_PROTECTION, .uPermission = 0xff }
};

/* 0x857742b0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_7[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857742b8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_11[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857742c0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_8[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857742c8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_WLAN_SECCHANNEL_RULE[2] = {
  { .eDestinationVm = AC_VM_WLAN,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ_STATIC, .uPermission = 0xff }
};

/* 0x857742d8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_HLOS_RO_MAP_RULE[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xd0 }
};

/* 0x857742e0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_WLAN_RULE_2[3] = {
  { .eDestinationVm = AC_VM_WLAN,         .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_MSA,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_WLAN_COPYENG, .uPermission = 0xff }
};

/* 0x857742f8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_CDSP_SMEM_SECCH_RULE_1[2] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xd4 }
};

/* 0x85774308 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_13[2] = {
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,          .uPermission = 0xff }
};

/* 0x85774318 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_2_A[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA,    .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xff }
};

/* 0x85774328 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_6[1] = {
  { .eDestinationVm = AC_VM_CP_CAMERA_PREVIEW, .uPermission = 0xff }
};

/* 0x85774330 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_5[1] = {
  { .eDestinationVm = AC_VM_HLOS_UNMAPPED, .uPermission = 0xff }
};

/* 0x85774338 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_5[4] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xd0 }
};

/* 0x85774358 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_ADSP_RULE_2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774360 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_3[2] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_LPASS,       .uPermission = 0xff }
};

/* 0x85774370 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_12[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774378 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_5_A[3] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ,      .uPermission = 0xff }
};

/* 0x85774390 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_1[1] = {
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xff }
};

/* 0x85774398 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_8[3] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF,  .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x857743b0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMC_BUFFERS_HYP_AND_KP_RULE[2] = {
  { .eDestinationVm = AC_VM_HYP,  .uPermission = 0xd4 },
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857743c0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_NPU_PIL_RULE2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857743c8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_2[1] = {
  { .eDestinationVm = AC_VM_CP_CAMERA, .uPermission = 0xff }
};

/* 0x857743d0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_6[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857743d8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_16[1] = {
  { .eDestinationVm = AC_VM_HYP, .uPermission = 0xff }
};

/* 0x857743e0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_4[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857743e8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_HYP_NAV[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_MSS_NAV, .uPermission = 0xff }
};

/* 0x857743f8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_1[1] = {
  { .eDestinationVm = AC_VM_CP_SECDISP, .uPermission = 0xd0 }
};

/* 0x85774400 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_15[2] = {
  { .eDestinationVm = AC_VM_CP_NON_PIXEL, .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_HLOS,         .uPermission = 0xd4 }
};

/* 0x85774410 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_SSR_NAV[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85774418 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_8_A[2] = {
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF,  .uPermission = 0xff }
};

/* 0x85774428 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MAP_TO_HYP[1] = {
  { .eDestinationVm = AC_VM_HYP, .uPermission = 0xff }
};

/* 0x85774430 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SHARED_VM_ADSP_RULE_1[1] = {
  { .eDestinationVm = AC_VM_ADSP_SHARED, .uPermission = 0xff }
};

/* 0x85774438 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_PT_RULE_4[2] = {
  { .eDestinationVm = AC_VM_CP_BITSTREAM, .uPermission = 0xd0 },
  { .eDestinationVm = AC_VM_HLOS,         .uPermission = 0xd4 }
};

/* 0x85774448 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_1[7] = {
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xff },
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF,  .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SPSS_SP,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_CDSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HYP,         .uPermission = 0xff }
};

/* 0x85774480 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_MSA_PIL_RULE_HYP[1] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff }
};

/* 0x85774488 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_3[3] = {
  { .eDestinationVm = AC_VM_MSS_MSA,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_ADSP_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,        .uPermission = 0xd0 }
};

/* 0x857744a0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_16[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857744a8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_11[1] = {
  { .eDestinationVm = AC_VM_HLOS_UNMAPPED, .uPermission = 0xff }
};

/* 0x857744b0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMC_BUFFERS_HYP_RULE_2[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857744b8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_4[2] = {
  { .eDestinationVm = AC_VM_SPSS_SP, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,    .uPermission = 0xff }
};

/* 0x857744c8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_APP_REGION[1] = {
  { .eDestinationVm = AC_VM_HLOS_UNMAPPED, .uPermission = 0xff }
};

/* 0x857744d0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_15[1] = {
  { .eDestinationVm = AC_VM_CP_NON_PIXEL, .uPermission = 0xff }
};

/* 0x857744d8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_CP_RULE_14[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857744e0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SSC_SHARE_RULE_1[2] = {
  { .eDestinationVm = AC_VM_HLOS,       .uPermission = 0xff },
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xff }
};

/* 0x857744f0 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_INTERNAL_PIL_RULE_9[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x857744f8 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_SMEM_RULE_9[2] = {
  { .eDestinationVm = AC_VM_SSC_Q6_ELF, .uPermission = 0xff },
  { .eDestinationVm = AC_VM_HLOS,       .uPermission = 0xff }
};

/* 0x85774508 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_LPASS_SECCHANNEL_RULE[2] = {
  { .eDestinationVm = AC_VM_LPASS,     .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ_STATIC, .uPermission = 0xff }
};

/* 0x85774518 HYP_RW */
static ACDestinationInfo  AC_DEST_PERM_TZ_MSS_SECCHANNEL_RULE[2] = {
  { .eDestinationVm = AC_VM_MSS_MSA,   .uPermission = 0xff },
  { .eDestinationVm = AC_VM_TZ_STATIC, .uPermission = 0xff }
};
