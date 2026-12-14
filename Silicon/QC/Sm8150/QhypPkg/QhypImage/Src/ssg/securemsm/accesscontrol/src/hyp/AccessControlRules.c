/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlRules.c (SC8180X hyp.elf, TZ.XF.5.7).

  Access control rule lookup: hyp_assign and SHM bridge requests are matched
  against the target rule tables (ACRuleHashTable, ACSHMRuleHashTable), keyed
  by the source and destination VM masks, and every lookup is recorded in a
  small history ring.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
ACSetAssignRulesLogIndex (
  void
  );

static void
ACSetSHMRulesLogIndex (
  void
  );

//
// Local definitions
//

#define AC_RULES_LOG_SIZE         100
#define AC_ASSIGN_RULE_HASH_SIZE  81
#define AC_SHM_RULE_HASH_SIZE     20
#define AC_RULE_KEY_MULTIPLIER    17

//
// ACDestinationInfo.uPermission holds one 2-bit field per access type.
//
#define AC_RULE_PERM_X_MASK  0x03
#define AC_RULE_PERM_W_MASK  0x0C
#define AC_RULE_PERM_R_MASK  0x30
#define AC_RULE_PERM_NONE    0xC0

//
// Data
//

/* 0x85772000 HYP_RW */
int32  uACAssignRulesLogInfoIdx = -1;

/* 0x85772004 HYP_RW */
int32  uACSHMRulesLogInfoIdx = -1;

/* 0x85772080 HYP_RW */
static hyp_mutex_t  gAcAssignRuleLogMutex;

/* 0x85772100 HYP_RW */
static hyp_mutex_t  gAcSHMRuleLogMutex;

/* 0x85777488 HYP_RW */
ACAssignRulesLog  ACAssignRulesLogHistoryInfo[AC_RULES_LOG_SIZE];

/* 0x85777de8 HYP_RW */
ACAssignRulesLog  ACSHMRulesLogHistoryInfo[AC_RULES_LOG_SIZE];

//
// Code
//

/**
  Hash key of an assign rule.

  @return Index into ACRuleHashTable, or -1 if the source mask overflows.

  Original: 0x85734a28. Also inlined into ACHypAssignFindAndValidateRule in stock.
**/
__attribute__ ((always_inline)) int64
ACGetKeyAssign (
  uint64  uSourceVMMask,
  uint64  uDestVMMask
  )
{
  if (AC_RULE_KEY_MULTIPLIER * uSourceVMMask < uSourceVMMask) {
    return -1;
  }

  return ((AC_RULE_KEY_MULTIPLIER * uSourceVMMask) ^ uDestVMMask) % AC_ASSIGN_RULE_HASH_SIZE;
}

/**
  Hash key of an SHM bridge rule.

  @return Index into ACSHMRuleHashTable, or -1 if the mask overflows.

  Original: 0x85734a64. Also inlined into ACSHMFindAndValidateRule in stock.
**/
__attribute__ ((always_inline)) int64
ACGetKeySHM (
  uint64  uDestVMMask
  )
{
  if (AC_RULE_KEY_MULTIPLIER * uDestVMMask < uDestVMMask) {
    return -1;
  }

  return ((AC_RULE_KEY_MULTIPLIER * uDestVMMask) ^ uDestVMMask) % AC_SHM_RULE_HASH_SIZE;
}

/**
  Check an assign request against one rule: same source and destination VM
  sets, and every requested permission allowed by the rule.

  Original: 0x85734a90
**/
AC_ERROR_CODE
ACAssignCompareWithRule (
  ACRulesInfo                          *pCurrent,
  uint64                               uSourceVMMask,
  uint64                               uDestVMMask,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag
  )
{
  AC_ERROR_CODE  eRetVal              = AC_FAILURE;
  uint64         uRuleDestinationMask = 0;
  uint32         uNumDest;
  uint32         j;
  uint32         i;

  if (pCurrent == NULL) {
    return AC_FAILURE;
  }

  if (bExternalFlag && !pCurrent->bAllowExternalCalls) {
    return AC_FAILURE;
  }

  for (i = 0; i < pCurrent->uNumDestinations; i++) {
    uRuleDestinationMask |= 1ULL << pCurrent->pDestinationVmAndPerm[i].eDestinationVm;
  }

  if ((uRuleDestinationMask != uDestVMMask) || (pCurrent->uSourceMask != uSourceVMMask)) {
    return eRetVal;
  }

  for (i = 0; i < uNumDestVM; i++) {
    for (j = 0; j < pCurrent->uNumDestinations; j++) {
      if (destVMlist[i].dstVM == pCurrent->pDestinationVmAndPerm[j].eDestinationVm) {
        break;
      }
    }

    uNumDest = j;

    if ((destVMlist[i].dstVMperm & VM_PERM_R) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_R_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if ((destVMlist[i].dstVMperm & VM_PERM_W) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_W_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if ((destVMlist[i].dstVMperm & VM_PERM_X) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_X_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if (destVMlist[i].dstVMperm == 0) {
      if (pCurrent->pDestinationVmAndPerm[uNumDest].uPermission != AC_RULE_PERM_NONE) {
        return AC_FAILURE;
      }
    }
  }

  eRetVal = AC_SUCCESS;

  return eRetVal;
}

/**
  Check an SHM bridge request against one rule: same destination VM set, and
  every requested permission allowed by the rule.

  Original: 0x85734bbc
**/
AC_ERROR_CODE
ACSHMCompareWithRule (
  ACRulesInfo                          *pCurrent,
  uint64                               uDestVMMask,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag
  )
{
  AC_ERROR_CODE  eRetVal              = AC_FAILURE;
  uint64         uRuleDestinationMask = 0;
  uint32         uNumDest;
  uint32         j;
  uint32         i;

  if (pCurrent == NULL) {
    return AC_FAILURE;
  }

  if (bExternalFlag && !pCurrent->bAllowExternalCalls) {
    return AC_FAILURE;
  }

  for (i = 0; i < pCurrent->uNumDestinations; i++) {
    uRuleDestinationMask |= 1ULL << pCurrent->pDestinationVmAndPerm[i].eDestinationVm;
  }

  if (uRuleDestinationMask != uDestVMMask) {
    return eRetVal;
  }

  for (i = 0; i < uNumDestVM; i++) {
    for (j = 0; j < pCurrent->uNumDestinations; j++) {
      if (destVMlist[i].dstVM == pCurrent->pDestinationVmAndPerm[j].eDestinationVm) {
        break;
      }
    }

    uNumDest = j;

    if ((destVMlist[i].dstVMperm & VM_PERM_R) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_R_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if ((destVMlist[i].dstVMperm & VM_PERM_W) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_W_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if ((destVMlist[i].dstVMperm & VM_PERM_X) != 0) {
      if ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & AC_RULE_PERM_X_MASK) == 0) {
        return AC_FAILURE;
      }
    }

    if (destVMlist[i].dstVMperm == 0) {
      if (pCurrent->pDestinationVmAndPerm[uNumDest].uPermission != AC_RULE_PERM_NONE) {
        return AC_FAILURE;
      }
    }
  }

  eRetVal = AC_SUCCESS;

  return eRetVal;
}

/**
  Find the assign rule matching a hyp_assign request and log the lookup.

  @return The matching rule, or NULL if none allows the request.

  Original: 0x85734cd4
**/
ACRulesInfo *
ACHypAssignFindAndValidateRule (
  const uint32                         *sourceVMlist,
  uint32                               uNumSourceVM,
  const hyp_memprot_dstVM_perm_info_t  *pDestVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag,
  hyp_memprot_ipa_info_t               *pIPAinfo,
  uint32                               uNumMappings
  )
{
  uint32         i;
  AC_ERROR_CODE  eRetVal       = AC_FAILURE;
  uint64         uDestVMMask   = 0;
  uint64         uSourceVMMask = 0;
  int64          key;
  ACRulesGroup   pCurrent;
  ACRulesInfo    *pRule = NULL;

  for (i = 0; i < uNumSourceVM; i++) {
    uSourceVMMask |= 1ULL << sourceVMlist[i];
  }

  for (i = 0; i < uNumDestVM; i++) {
    uDestVMMask |= 1ULL << pDestVMlist[i].dstVM;
  }

  key = ACGetKeyAssign (uSourceVMMask, uDestVMMask);
  if (key != -1) {
    pCurrent = ACRuleHashTable[key];
    if ((pCurrent.pRule != NULL) && (pCurrent.uNumRules != 0)) {
      for (i = 0; i < pCurrent.uNumRules; i++) {
        pRule   = &pCurrent.pRule[i];
        eRetVal = ACAssignCompareWithRule (pRule, uSourceVMMask, uDestVMMask, pDestVMlist, uNumDestVM, bExternalFlag);
        if (eRetVal == AC_SUCCESS) {
          break;
        }
      }
    }
  }

  ACSetAssignRulesLogIndex ();

  if (eRetVal == AC_SUCCESS) {
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uRuleIdx     = pRule->uRuleIndex;
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uNumMappings = uNumMappings;
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uIpaAddr     = pIPAinfo->IPAaddr;
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uSize        = pIPAinfo->IPAsize;
  } else {
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uRuleIdx = -1;
    HYP_LOGN (HYP_LOG_ERROR, "Invalid rule or no rule found for hyp_assign call");
    HYP_LOGN (HYP_LOG_ERROR, "Source mask is 0x%x", uSourceVMMask);
    HYP_LOGN (HYP_LOG_ERROR, "Dest mask is 0x%x", uDestVMMask);
    HYP_LOGN (HYP_LOG_ERROR, "Calculated key is %d", key);
    pRule = NULL;
  }

  return pRule;
}

/**
  Advance the assign rule history ring and clear the new entry.

  Original: 0x85734f54
**/
static void
ACSetAssignRulesLogIndex (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&gAcAssignRuleLogMutex.lock);

  if (uACAssignRulesLogInfoIdx >= AC_RULES_LOG_SIZE - 1) {
    uACAssignRulesLogInfoIdx = 0;
  } else {
    uACAssignRulesLogInfoIdx++;
  }

  secure_memset_dword (&ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx], 0, sizeof (ACAssignRulesLog));
  hyp_mutex_unlock ((uint32 *)&gAcAssignRuleLogMutex.lock);
}

/**
  Find the SHM bridge rule matching a request and log the lookup.

  @return The matching rule, or NULL if none allows the request.

  Original: 0x85734fb0
**/
ACRulesInfo *
ACSHMFindAndValidateRule (
  const hyp_memprot_dstVM_perm_info_t  *pDestVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag,
  hyp_memprot_ipa_info_t               *pIPAinfo,
  uint32                               uNumMappings
  )
{
  uint32         i;
  AC_ERROR_CODE  eRetVal     = AC_FAILURE;
  uint64         uDestVMMask = 0;
  int64          key;
  ACRulesGroup   pCurrent;
  ACRulesInfo    *pRule = NULL;

  for (i = 0; i < uNumDestVM; i++) {
    uDestVMMask |= 1ULL << pDestVMlist[i].dstVM;
  }

  key = ACGetKeySHM (uDestVMMask);
  if (key != -1) {
    pCurrent = ACSHMRuleHashTable[key];
    if ((pCurrent.pRule != NULL) && (pCurrent.uNumRules != 0)) {
      for (i = 0; i < pCurrent.uNumRules; i++) {
        pRule   = &pCurrent.pRule[i];
        eRetVal = ACSHMCompareWithRule (pRule, uDestVMMask, pDestVMlist, uNumDestVM, bExternalFlag);
        if (eRetVal == AC_SUCCESS) {
          break;
        }
      }
    }
  }

  ACSetSHMRulesLogIndex ();

  if (eRetVal == AC_SUCCESS) {
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uRuleIdx     = pRule->uRuleIndex;
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uNumMappings = uNumMappings;
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uIpaAddr     = pIPAinfo->IPAaddr;
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uSize        = pIPAinfo->IPAsize;
  } else {
    //
    // As in stock, the SHM path logs the hyp_assign message.
    //
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uRuleIdx = -1;
    HYP_LOGN (HYP_LOG_ERROR, "Invalid rule or no rule found for hyp_assign call");
    HYP_LOGN (HYP_LOG_ERROR, "Dest mask is 0x%x", uDestVMMask);
    HYP_LOGN (HYP_LOG_ERROR, "Calculated key is %d", key);
    pRule = NULL;
  }

  return pRule;
}

/**
  Advance the SHM rule history ring and clear the new entry.

  Original: 0x857351c4
**/
static void
ACSetSHMRulesLogIndex (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&gAcSHMRuleLogMutex.lock);

  if (uACSHMRulesLogInfoIdx >= AC_RULES_LOG_SIZE - 1) {
    uACSHMRulesLogInfoIdx = 0;
  } else {
    uACSHMRulesLogInfoIdx++;
  }

  secure_memset_dword (&ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx], 0, sizeof (ACAssignRulesLog));
  hyp_mutex_unlock ((uint32 *)&gAcSHMRuleLogMutex.lock);
}
