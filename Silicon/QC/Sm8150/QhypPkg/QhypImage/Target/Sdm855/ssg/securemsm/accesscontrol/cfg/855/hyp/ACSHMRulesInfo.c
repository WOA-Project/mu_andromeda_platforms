/** @file
  QHYP port of ssg/securemsm/accesscontrol/cfg/855/hyp/ACSHMRulesInfo.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  Access control SHM bridge rules: the rule hash table that validates shared
  memory bridge requests.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static ACRulesInfo        AC_SHM_RULE_KEY_4[4];
static ACRulesInfo        AC_SHM_RULE_KEY_8[3];
static ACRulesInfo        AC_SHM_RULE_KEY_12[4];
static ACRulesInfo        AC_SHM_RULE_KEY_16[2];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_5[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_7[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_TZ_SPSS_RULE[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_HLOS_UNMAP_TZ[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_8[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_HLOS_TZ[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_TZ_MSA[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_1[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_2[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_4[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_6[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_3[1];
static ACDestinationInfo  AC_SHM_DEST_PERM_HYP_TZ[1];

/* No address: declared in the stock debug info, not placed in the image. */
const uint32  uACSHMRuleHashTableSize;

/* 0x85775710 HYP_RW */
static ACRulesInfo  AC_SHM_RULE_KEY_4[4] = {
  {
    .uRuleIndex            = 4,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_5,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 6,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_7,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 8,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_TZ_SPSS_RULE,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0xb,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_HLOS_UNMAP_TZ,
    .uNumDestinations      = 1
  }
};

/* 0x857757d0 HYP_RW */
static ACRulesInfo  AC_SHM_RULE_KEY_8[3] = {
  {
    .uRuleIndex            = 7,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_8,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 0xa,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_HLOS_TZ,
    .uNumDestinations      = 1
  },
  { .uRuleIndex = 0xc, .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_TZ_MSA, .uNumDestinations = 1 }
};

/* 0x85775860 HYP_RW */
static ACRulesInfo  AC_SHM_RULE_KEY_12[4] = {
  {
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_1,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 1,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_2,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 3,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_4,
    .uNumDestinations      = 1
  },
  {
    .uRuleIndex            = 5,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_6,
    .uNumDestinations      = 1
  }
};

/* 0x85775920 HYP_RW */
static ACRulesInfo  AC_SHM_RULE_KEY_16[2] = {
  {
    .uRuleIndex            = 2,
    .bAllowExternalCalls   = 1,
    .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_CP_RULE_3,
    .uNumDestinations      = 1
  },
  { .uRuleIndex = 9, .pDestinationVmAndPerm = &AC_SHM_DEST_PERM_HYP_TZ, .uNumDestinations = 1 }
};

/* 0x85775980 HYP_RW */
ACRulesGroup  ACSHMRuleHashTable[20] = {
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { .pRule = &AC_SHM_RULE_KEY_4, .uNumRules = 4},
  { 0 },
  { 0 },
  { 0 },
  { .pRule = &AC_SHM_RULE_KEY_8, .uNumRules = 3},
  { 0 },
  { 0 },
  { 0 },
  { .pRule = &AC_SHM_RULE_KEY_12, .uNumRules = 4},
  { 0 },
  { 0 },
  { 0 },
  { .pRule = &AC_SHM_RULE_KEY_16, .uNumRules = 2}
};

/* 0x85775ac0 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_5[1] = {
  { .eDestinationVm = AC_VM_CP_PIXEL, .uPermission = 0xff }
};

/* 0x85775ac8 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_7[1] = {
  { .eDestinationVm = AC_VM_CP_APP, .uPermission = 0xff }
};

/* 0x85775ad0 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_TZ_SPSS_RULE[1] = {
  { .eDestinationVm = AC_VM_SPSS_SP_SHARED, .uPermission = 0xff }
};

/* 0x85775ad8 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_HLOS_UNMAP_TZ[1] = {
  { .eDestinationVm = AC_VM_HLOS_UNMAPPED, .uPermission = 0xff }
};

/* 0x85775ae0 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_8[1] = {
  { .eDestinationVm = AC_VM_CP_NON_PIXEL, .uPermission = 0xff }
};

/* 0x85775ae8 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_HLOS_TZ[1] = {
  { .eDestinationVm = AC_VM_HLOS, .uPermission = 0xff }
};

/* 0x85775af0 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_TZ_MSA[1] = {
  { .eDestinationVm = AC_VM_MSS_MSA, .uPermission = 0xff }
};

/* 0x85775af8 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_1[1] = {
  { .eDestinationVm = AC_VM_CP_SECDISP, .uPermission = 0xd0 }
};

/* 0x85775b00 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_2[1] = {
  { .eDestinationVm = AC_VM_CP_CAMERA, .uPermission = 0xff }
};

/* 0x85775b08 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_4[1] = {
  { .eDestinationVm = AC_VM_CP_BITSTREAM, .uPermission = 0xff }
};

/* 0x85775b10 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_6[1] = {
  { .eDestinationVm = AC_VM_CP_CAMERA_PREVIEW, .uPermission = 0xff }
};

/* 0x85775b18 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_CP_RULE_3[1] = {
  { .eDestinationVm = AC_VM_CP_TOUCH, .uPermission = 0xff }
};

/* 0x85775b20 HYP_RW */
static ACDestinationInfo  AC_SHM_DEST_PERM_HYP_TZ[1] = {
  { .eDestinationVm = AC_VM_HYP, .uPermission = 0xff }
};
