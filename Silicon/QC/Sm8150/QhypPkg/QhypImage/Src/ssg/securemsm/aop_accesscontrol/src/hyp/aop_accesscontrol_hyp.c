/** @file
  QHYP port of ssg/securemsm/aop_accesscontrol/src/hyp/aop_accesscontrol_hyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  Shares the AOP message RAM regions from HLOS with the target VMs.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Maps every AOP region (aop_ipa_info_list) to every destination in
  aop_dest_list.

  Original: 0x857394a0
**/
int
aop_accesscontrol_init (
  void
  )
{
  ACVirtualMachineId             src_list[1]  = { AC_VM_HLOS };
  uint32                         i;
  AC_ERROR_CODE                  eRetVal;
  uint32                         uNumSourceVm = 1;
  ACDestinationVmAndMemAttrType  *pACDestinationVmAndMemAttrList;
  ACMapAddrType                  *pMappings;

  if ((uNumDestinations_aop == 0) || (uNumMappings_aop == 0)) {
    return AC_SUCCESS;
  }

  aop_accesscontrol_tgt_init ();

  pACDestinationVmAndMemAttrList = ACAllocateMemory (uNumDestinations_aop * sizeof (ACDestinationVmAndMemAttrType));
  if (pACDestinationVmAndMemAttrList == NULL) {
    return AC_ERR_NULL_POINTER;
  }

  pMappings = ACAllocateMemory (uNumMappings_aop * sizeof (ACMapAddrType));
  if (pMappings == NULL) {
    eRetVal = AC_ERR_NULL_POINTER;
    goto cleanup;
  }

  //
  // As in stock, ctx and uCtxSize are left as allocated.
  //
  for (i = 0; i < uNumDestinations_aop; i++) {
    pACDestinationVmAndMemAttrList[i].eDestinationVm = aop_dest_list[i].dstVM;
    pACDestinationVmAndMemAttrList[i].uPermissions   = aop_dest_list[i].dstVMperm;
    pACDestinationVmAndMemAttrList[i].eShareability  = AC_MEMORY_SHAREABLE_NONE;
    pACDestinationVmAndMemAttrList[i].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  }

  for (i = 0; i < uNumMappings_aop; i++) {
    pMappings[i].uInputAddr  = aop_ipa_info_list[i].IPAaddr;
    pMappings[i].uOutputAddr = aop_ipa_info_list[i].IPAaddr;
    pMappings[i].uSize       = aop_ipa_info_list[i].IPAsize;
  }

  eRetVal = ACMapMemoryRangeExt (pACDestinationVmAndMemAttrList, uNumDestinations_aop, src_list, uNumSourceVm, pMappings, uNumMappings_aop);

cleanup:
  ACFreeMemory (pACDestinationVmAndMemAttrList, uNumDestinations_aop * sizeof (ACDestinationVmAndMemAttrType));

  if (pMappings != NULL) {
    ACFreeMemory (pMappings, uNumMappings_aop * sizeof (ACMapAddrType));
  }

  return eRetVal;
}

/**
  Returns the AOP regions for the memory-protection query.

  Original: 0x85739698
**/
void
aop_accesscontrol_get_regions (
  hyp_memprot_ipa_info_t  **out_aop_regions,
  uint32                  *out_aop_regions_count
  )
{
  if (uNumMappings_aop != 0) {
    aop_accesscontrol_tgt_init ();
  }

  *out_aop_regions_count = uNumMappings_aop;
  *out_aop_regions       = aop_ipa_info_list;
}
