/** @file
  QHYP port of ssg/securemsm/aop_accesscontrol/src/hyp/aop_accesscontrol_hyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x857394a0
int
aop_accesscontrol_init (
  void
  )
{
  bool                           flag;
  int                            acMapMemoryRangeExt;
  ACDestinationVmAndMemAttrType  *acAllocateMemory;
  ACDestinationVmAndMemAttrType  *pNode;
  ACMapAddrType                  *acAllocateMemory2;
  ACMapAddrType                  *pNode2;
  uint64                         pACDestinationVmAndMemAttrList;
  uint64                         value;
  uint32                         *p_dstVMperm;
  ACMemoryShareabilityType       *p_eShareability;
  int                            value2;
  uint32                         uNumSourceVm;
  uint64                         pMappings;
  uint64                         value3;
  uint64                         *p_IPAsize;
  uint64                         *p_uInputAddr;
  uint8                          byteValue;
  uint8                          byteValue2;
  uint8                          byteValue3;
  uint64                         value4;
  uint8                          byteValue4;
  char                           *str;
  uint8                          byteValue5;
  ACVirtualMachineId             pSourceVmList;

  pSourceVmList = AC_VM_HLOS;
  if (uNumDestinations_aop) {
    flag = uNumMappings_aop == 0;
  } else {
    flag = 1;
  }

  if (flag) {
    return 0;
  }

  aop_accesscontrol_tgt_init ();
  acAllocateMemory = (ACDestinationVmAndMemAttrType *)ACAllocateMemory (32LL * uNumDestinations_aop);
  pNode            = acAllocateMemory;
  if (!acAllocateMemory) {
    return 64;
  }

  acAllocateMemory2 = (ACMapAddrType *)ACAllocateMemory (24LL * uNumMappings_aop);
  pNode2            = acAllocateMemory2;
  if (acAllocateMemory2) {
    pACDestinationVmAndMemAttrList = uNumDestinations_aop;
    if (uNumDestinations_aop) {
      value           = 0;
      p_dstVMperm     = &aop_dest_list[0].dstVMperm;
      p_eShareability = &pNode->eShareability;
      do {
        value2       = *(p_dstVMperm - 1);
        uNumSourceVm = *p_dstVMperm;
        ++value;
        p_dstVMperm                     += 6;
        *((_DWORD *)p_eShareability - 2) = value2;
        *(_QWORD *)(p_eShareability - 1) = uNumSourceVm;
        *((_DWORD *)p_eShareability + 1) = 5;
        p_eShareability                 += 8;
      } while (value < pACDestinationVmAndMemAttrList);
    }

    pMappings = uNumMappings_aop;
    if (uNumMappings_aop) {
      value3       = 0;
      p_IPAsize    = &aop_ipa_info_list[0].IPAsize;
      p_uInputAddr = &acAllocateMemory2->uInputAddr;
      do {
        ++value3;
        byteValue  = *((_BYTE *)p_IPAsize + 3);
        byteValue2 = *((_BYTE *)p_IPAsize + 1);
        byteValue3 = *((_BYTE *)p_IPAsize + 2);
        value4     = *((uint8 *)p_IPAsize - 8)
                     | (uint16)(*((uint8 *)p_IPAsize - 7) << 8)
                     | ((uint16)(*((uint8 *)p_IPAsize - 6) | (*((uint8 *)p_IPAsize - 5) << 8)) << 16)
                     | ((uint64)((uint16)(*((uint8 *)p_IPAsize - 4)
                                          | (*((uint8 *)p_IPAsize - 3) << 8))
                                 | ((uint16)(*((uint8 *)p_IPAsize - 2)
                                             | (*((uint8 *)p_IPAsize - 1) << 8)) << 16)) << 32);
        byteValue4          = *(_BYTE *)p_IPAsize;
        *p_uInputAddr       = value4;
        p_uInputAddr[1]     = value4;
        str                 = (char *)p_IPAsize + 4;
        LOBYTE (value4)     = *((_BYTE *)p_IPAsize + 4);
        byteValue5          = *((_BYTE *)p_IPAsize + 5);
        p_IPAsize          += 2;
        *(p_uInputAddr - 1) = byteValue4
                              | (uint16)(byteValue2 << 8)
                              | ((uint16)(byteValue3 | (byteValue << 8)) << 16)
                              | ((uint64)((uint16)((uint8)value4 | (byteValue5 << 8))
                                          | ((uint16)((uint8)str[2]
                                                      | ((uint8)str[3] << 8)) << 16)) << 32);
        p_uInputAddr += 3;
      } while (value3 < pMappings);
    }

    acMapMemoryRangeExt = ACMapMemoryRangeExt (pNode, pACDestinationVmAndMemAttrList, &pSourceVmList, 1u, acAllocateMemory2, pMappings);
  } else {
    acMapMemoryRangeExt = 64;
  }

  ACFreeMemory (pNode, 32LL * uNumDestinations_aop);
  if (pNode2) {
    ACFreeMemory (pNode2, 24LL * uNumMappings_aop);
  }

  return acMapMemoryRangeExt;
}

// Original: 0x85739698
void
aop_accesscontrol_get_regions (
  hyp_memprot_ipa_info_t  **out_aop_regions,
  uint32                  *out_aop_regions_count
  )
{
  uint32  u_num_mappings_aop;

  u_num_mappings_aop = uNumMappings_aop;
  if (uNumMappings_aop) {
    aop_accesscontrol_tgt_init ();
    u_num_mappings_aop = uNumMappings_aop;
  }

  *out_aop_regions_count = u_num_mappings_aop;
  *out_aop_regions       = aop_ipa_info_list;
}
