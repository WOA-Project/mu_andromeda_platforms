/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlRules.c (SC8180X hyp.elf, TZ.XF.5.7).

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
// Data
//
static hyp_mutex_t  gAcAssignRuleLogMutex;
static hyp_mutex_t  gAcSHMRuleLogMutex;

/* 0x85772000 HYP_RW */
int32  uACAssignRulesLogInfoIdx = -1;

/* 0x85772004 HYP_RW */
int32  uACSHMRulesLogInfoIdx = -1;

/* 0x85772080 HYP_RW */
static hyp_mutex_t  gAcAssignRuleLogMutex;

/* 0x85772100 HYP_RW */
static hyp_mutex_t  gAcSHMRuleLogMutex;

/* 0x85777488 HYP_RW */
ACAssignRulesLog  ACAssignRulesLogHistoryInfo[100];

/* 0x85777de8 HYP_RW */
ACAssignRulesLog  ACSHMRulesLogHistoryInfo[100];

//
// Code
//

// Original: 0x85734a28
int64
ACGetKeyAssign (
  uint64  uSourceVMMask,
  uint64  uDestVMMask
  )
{
  if (17 * uSourceVMMask < uSourceVMMask) {
    return -1;
  } else {
    return ((17 * uSourceVMMask) ^ uDestVMMask) % 0x51;
  }
}

// Original: 0x85734a64
int64
ACGetKeySHM (
  uint64  uDestVMMask
  )
{
  if (17 * uDestVMMask < uDestVMMask) {
    return -1;
  } else {
    return ((17 * uDestVMMask) ^ uDestVMMask) % 0x14;
  }
}

// Original: 0x85734a90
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
  int64               uNumDestinations;
  ACDestinationInfo   *pDestinationVmAndPerm;
  int64               value;
  int64               value2;
  ACVirtualMachineId  eDestinationVm;
  AC_ERROR_CODE       ret;
  int64               value3;
  uint32              *i;
  uint32              uNumDest;
  ACDestinationInfo   *uRuleDestinationMask;
  uint32              value4;

  if (!pCurrent || bExternalFlag && !pCurrent->bAllowExternalCalls) {
    return AC_FAILURE;
  }

  uNumDestinations = pCurrent->uNumDestinations;
  if ((_DWORD)uNumDestinations) {
    pDestinationVmAndPerm = pCurrent->pDestinationVmAndPerm;
    value                 = 0;
    value2                = 0;
    do {
      eDestinationVm = pDestinationVmAndPerm->eDestinationVm;
      ++pDestinationVmAndPerm;
      ++value;
      value2 |= 1LL << eDestinationVm;
    } while (value != uNumDestinations);
  } else {
    value2 = 0;
  }

  ret = AC_FAILURE;
  if ((value2 == uDestVMMask) && (pCurrent->uSourceMask == uSourceVMMask)) {
    if (uNumDestVM) {
      value3 = 0;
      for (i = &destVMlist->dstVMperm; ; i += 6) {
        uNumDest = pCurrent->uNumDestinations;
        if ((_DWORD)uNumDestinations) {
          uNumDest             = 0;
          uRuleDestinationMask = pCurrent->pDestinationVmAndPerm;
          do {
            if (*(i - 1) == uRuleDestinationMask->eDestinationVm) {
              break;
            }

            ++uNumDest;
            ++uRuleDestinationMask;
          } while (uNumDest < (uint32)uNumDestinations);
        }

        value4 = *i;
        if (((*i & 4) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 0x30) == 0)) {
          break;
        }

        if (  ((value4 & 2) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 0xC) == 0)
           || ((value4 & 1) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 3) == 0)
           || !value4 && (pCurrent->pDestinationVmAndPerm[uNumDest].uPermission != 192))
        {
          break;
        }

        if (++value3 >= (uint64)uNumDestVM) {
          return AC_SUCCESS;
        }
      }

      return AC_FAILURE;
    }

    return AC_SUCCESS;
  }

  return ret;
}

// Original: 0x85734bbc
AC_ERROR_CODE
ACSHMCompareWithRule (
  ACRulesInfo                          *pCurrent,
  uint64                               uDestVMMask,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag
  )
{
  int64               uNumDestinations;
  ACDestinationInfo   *pDestinationVmAndPerm;
  int64               value;
  int64               value2;
  ACVirtualMachineId  eDestinationVm;
  int64               value3;
  uint32              *i;
  uint32              uNumDest;
  ACDestinationInfo   *uRuleDestinationMask;
  uint32              value4;

  if (pCurrent && (!bExternalFlag || pCurrent->bAllowExternalCalls)) {
    uNumDestinations = pCurrent->uNumDestinations;
    if ((_DWORD)uNumDestinations) {
      pDestinationVmAndPerm = pCurrent->pDestinationVmAndPerm;
      value                 = 0;
      value2                = 0;
      do {
        eDestinationVm = pDestinationVmAndPerm->eDestinationVm;
        ++pDestinationVmAndPerm;
        ++value;
        value2 |= 1LL << eDestinationVm;
      } while (value != uNumDestinations);
    } else {
      value2 = 0;
    }

    if (value2 == uDestVMMask) {
      if (!uNumDestVM) {
        return AC_SUCCESS;
      }

      value3 = 0;
      for (i = &destVMlist->dstVMperm; ; i += 6) {
        uNumDest = pCurrent->uNumDestinations;
        if ((_DWORD)uNumDestinations) {
          uNumDest             = 0;
          uRuleDestinationMask = pCurrent->pDestinationVmAndPerm;
          do {
            if (*(i - 1) == uRuleDestinationMask->eDestinationVm) {
              break;
            }

            ++uNumDest;
            ++uRuleDestinationMask;
          } while (uNumDest < (uint32)uNumDestinations);
        }

        value4 = *i;
        if (((*i & 4) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 0x30) == 0)) {
          break;
        }

        if (  ((value4 & 2) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 0xC) == 0)
           || ((value4 & 1) != 0) && ((pCurrent->pDestinationVmAndPerm[uNumDest].uPermission & 3) == 0)
           || !value4 && (pCurrent->pDestinationVmAndPerm[uNumDest].uPermission != 192))
        {
          break;
        }

        if (++value3 >= (uint64)uNumDestVM) {
          return AC_SUCCESS;
        }
      }
    }
  }

  return AC_FAILURE;
}

// Original: 0x85734cd4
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
  int64                                value;
  uint64                               uSourceVMMask;
  int                                  value2;
  int64                                value3;
  uint64                               uDestVMMask;
  const hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo;
  uint32                               dstVM;
  uint64                               value4;
  ACRulesGroup                         *acRulesGroup;
  ACRulesInfo                          *pRule;
  uint64                               uNumRules;
  bool                                 flag;
  uint64                               value5;
  uint8                                bYTE3;
  uint8                                IPAaddr;
  ACAssignRulesLog                     *acAssignRulesLog;
  uint8                                bYTE2;
  uint8                                bYTE1;
  uint8                                *p_IPAsize;
  uint8                                IPAsize;

  if (uNumSourceVM) {
    value         = 0;
    uSourceVMMask = 0;
    do {
      value2 = *sourceVMlist++;
      ++value;
      uSourceVMMask |= 1LL << value2;
    } while (value != uNumSourceVM);
  } else {
    uSourceVMMask = 0;
  }

  if (uNumDestVM) {
    value3                  = 0;
    uDestVMMask             = 0;
    hypMemprotDstVMPermInfo = pDestVMlist;
    do {
      dstVM = hypMemprotDstVMPermInfo->dstVM;
      ++hypMemprotDstVMPermInfo;
      ++value3;
      uDestVMMask |= 1LL << dstVM;
    } while (value3 != uNumDestVM);
  } else {
    uDestVMMask = 0;
  }

  if (17 * uSourceVMMask < uSourceVMMask) {
    value4 = -1;
  } else {
    value4 = (uDestVMMask ^ (17 * uSourceVMMask)) % 0x51;
  }

  if (  (17 * uSourceVMMask < uSourceVMMask)
     || ((acRulesGroup = &ACRuleHashTable[value4], pRule = acRulesGroup->pRule, uNumRules = acRulesGroup->uNumRules, acRulesGroup->pRule)
      ? (flag = (_DWORD)uNumRules == 0)
      : (flag = 1),
         flag))
  {
LABEL_22:
    ACSetAssignRulesLogIndex ();
    ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx].uRuleIdx = -1;
    hyp_log (3u, "Invalid rule or no rule found for hyp_assign call");
    hyp_log (3u, "Source mask is 0x%x", uSourceVMMask);
    hyp_log (3u, "Dest mask is 0x%x", uDestVMMask);
    hyp_log (3u, "Calculated key is %d", value4);
    return 0;
  } else {
    value5 = 0;
    while (ACAssignCompareWithRule (pRule, uSourceVMMask, uDestVMMask, pDestVMlist, uNumDestVM, bExternalFlag)) {
      ++value5;
      ++pRule;
      if (value5 >= uNumRules) {
        goto LABEL_22;
      }
    }

    ACSetAssignRulesLogIndex ();
    bYTE3                          = BYTE3 (pIPAinfo->IPAaddr);
    IPAaddr                        = pIPAinfo->IPAaddr;
    acAssignRulesLog               = &ACAssignRulesLogHistoryInfo[uACAssignRulesLogInfoIdx];
    bYTE2                          = BYTE2 (pIPAinfo->IPAaddr);
    bYTE1                          = BYTE1 (pIPAinfo->IPAaddr);
    acAssignRulesLog->uRuleIdx     = pRule->uRuleIndex;
    acAssignRulesLog->uNumMappings = uNumMappings;
    acAssignRulesLog->uIpaAddr     = IPAaddr
                                     | (uint16)(bYTE1 << 8)
                                     | ((uint16)(bYTE2 | (bYTE3 << 8)) << 16)
                                     | ((uint64)((uint16)(BYTE4 (pIPAinfo->IPAaddr) | (BYTE5 (pIPAinfo->IPAaddr) << 8))
                                                 | ((uint16)(BYTE6 (pIPAinfo->IPAaddr) | (HIBYTE (pIPAinfo->IPAaddr) << 8)) << 16)) << 32);
    IPAsize                 = pIPAinfo->IPAsize;
    p_IPAsize               = (uint8 *)&pIPAinfo->IPAsize;
    acAssignRulesLog->uSize = IPAsize
                              | (uint16)(p_IPAsize[1] << 8)
                              | ((uint16)(p_IPAsize[2] | (p_IPAsize[3] << 8)) << 16)
                              | ((uint64)((uint16)(p_IPAsize[4] | (p_IPAsize[5] << 8))
                                          | ((uint16)(p_IPAsize[6] | (p_IPAsize[7] << 8)) << 16)) << 32);
  }

  return pRule;
}

// Original: 0x85734f54
void
ACSetAssignRulesLogIndex (
  void
  )
{
  int  value;

  hyp_mutex_lock ((uint32 *)&gAcAssignRuleLogMutex.lock);
  if (uACAssignRulesLogInfoIdx <= 98) {
    value = uACAssignRulesLogInfoIdx + 1;
  } else {
    value = 0;
  }

  uACAssignRulesLogInfoIdx = value;
  secure_memset_dword (&ACAssignRulesLogHistoryInfo[value], 0, 0x18u);
  hyp_mutex_unlock ((uint32 *)&gAcAssignRuleLogMutex.lock);
}

// Original: 0x85734fb0
ACRulesInfo *
ACSHMFindAndValidateRule (
  const hyp_memprot_dstVM_perm_info_t  *pDestVMlist,
  uint32                               uNumDestVM,
  bool32                               bExternalFlag,
  hyp_memprot_ipa_info_t               *pIPAinfo,
  uint32                               uNumMappings
  )
{
  int64                                key;
  uint64                               uDestVMMask;
  const hyp_memprot_dstVM_perm_info_t  *hypMemprotDstVMPermInfo;
  uint32                               dstVM;
  uint64                               value;
  ACRulesGroup                         *acRulesGroup;
  ACRulesInfo                          *pRule;
  uint64                               uNumRules;
  bool                                 flag;
  uint64                               value2;
  uint8                                bYTE3;
  uint8                                IPAaddr;
  ACAssignRulesLog                     *acAssignRulesLog;
  uint8                                bYTE2;
  uint8                                bYTE1;
  uint8                                *p_IPAsize;
  uint8                                IPAsize;

  if (uNumDestVM) {
    key                     = 0;
    uDestVMMask             = 0;
    hypMemprotDstVMPermInfo = pDestVMlist;
    do {
      dstVM = hypMemprotDstVMPermInfo->dstVM;
      ++hypMemprotDstVMPermInfo;
      ++key;
      uDestVMMask |= 1LL << dstVM;
    } while (key != uNumDestVM);
  } else {
    uDestVMMask = 0;
  }

  if (17 * uDestVMMask < uDestVMMask) {
    value = -1;
  } else {
    value = ((17 * uDestVMMask) ^ uDestVMMask) % 0x14;
  }

  if (  (17 * uDestVMMask < uDestVMMask)
     || ((acRulesGroup = &ACSHMRuleHashTable[value], pRule = acRulesGroup->pRule, uNumRules = acRulesGroup->uNumRules, acRulesGroup->pRule)
      ? (flag = (_DWORD)uNumRules == 0)
      : (flag = 1),
         flag))
  {
LABEL_17:
    ACSetSHMRulesLogIndex ();
    ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx].uRuleIdx = -1;
    hyp_log (3u, "Invalid rule or no rule found for hyp_assign call");
    hyp_log (3u, "Dest mask is 0x%x", uDestVMMask);
    hyp_log (3u, "Calculated key is %d", value);
    return 0;
  } else {
    value2 = 0;
    while (ACSHMCompareWithRule (pRule, uDestVMMask, pDestVMlist, uNumDestVM, bExternalFlag)) {
      ++value2;
      ++pRule;
      if (value2 >= uNumRules) {
        goto LABEL_17;
      }
    }

    ACSetSHMRulesLogIndex ();
    bYTE3                          = BYTE3 (pIPAinfo->IPAaddr);
    IPAaddr                        = pIPAinfo->IPAaddr;
    acAssignRulesLog               = &ACSHMRulesLogHistoryInfo[uACSHMRulesLogInfoIdx];
    bYTE2                          = BYTE2 (pIPAinfo->IPAaddr);
    bYTE1                          = BYTE1 (pIPAinfo->IPAaddr);
    acAssignRulesLog->uRuleIdx     = pRule->uRuleIndex;
    acAssignRulesLog->uNumMappings = uNumMappings;
    acAssignRulesLog->uIpaAddr     = IPAaddr
                                     | (uint16)(bYTE1 << 8)
                                     | ((uint16)(bYTE2 | (bYTE3 << 8)) << 16)
                                     | ((uint64)((uint16)(BYTE4 (pIPAinfo->IPAaddr) | (BYTE5 (pIPAinfo->IPAaddr) << 8))
                                                 | ((uint16)(BYTE6 (pIPAinfo->IPAaddr) | (HIBYTE (pIPAinfo->IPAaddr) << 8)) << 16)) << 32);
    IPAsize                 = pIPAinfo->IPAsize;
    p_IPAsize               = (uint8 *)&pIPAinfo->IPAsize;
    acAssignRulesLog->uSize = IPAsize
                              | (uint16)(p_IPAsize[1] << 8)
                              | ((uint16)(p_IPAsize[2] | (p_IPAsize[3] << 8)) << 16)
                              | ((uint64)((uint16)(p_IPAsize[4] | (p_IPAsize[5] << 8))
                                          | ((uint16)(p_IPAsize[6] | (p_IPAsize[7] << 8)) << 16)) << 32);
  }

  return pRule;
}

// Original: 0x857351c4
void
ACSetSHMRulesLogIndex (
  void
  )
{
  int  value;

  hyp_mutex_lock ((uint32 *)&gAcSHMRuleLogMutex.lock);
  if (uACSHMRulesLogInfoIdx <= 98) {
    value = uACSHMRulesLogInfoIdx + 1;
  } else {
    value = 0;
  }

  uACSHMRulesLogInfoIdx = value;
  secure_memset_dword (&ACSHMRulesLogHistoryInfo[value], 0, 0x18u);
  hyp_mutex_unlock ((uint32 *)&gAcSHMRuleLogMutex.lock);
}
