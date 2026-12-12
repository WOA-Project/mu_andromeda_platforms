/** @file
  QHYP port of core/kernel/mmu/src/vm.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
clean_dcache_region_wrapper (
  void    *addr,
  size_t  length
  );

static IxErrnoType
encodeStage1PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  );

static IxErrnoType
encodeStage2PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  );

//
// Data without debug information (types and values recovered from the image)
//
/* 0x857437c0 */
int64  qword_857437C0[15] =
{
  1LL,
  17179869188LL,
  17179869190LL,
  12884901891LL,
  17179869187LL,
  25769803780LL,
  25769803781LL,
  25769803780LL,
  25769803782LL,
  25769803782LL,
  17179869190LL,
  25769803780LL,
  25769803782LL,
  17179869190LL,
  17179869188LL
};

//
// Code
//

// Original: 0x8571ce84
IxErrnoType
VMManagerInit (
  boolean  primaryCpuColdBoot
  )
{
  void         *hypPTAddrStartGet2;
  uint32_t     ret;
  int64        hypPTPhysOffsetGet2;
  IxErrnoType  result;

  if (  !primaryCpuColdBoot
     || (hypPTAddrStartGet2 = (void *)hypPTAddrStartGet (),
         ret = hypPTSpaceSize (),
         hypPTPhysOffsetGet2 = hypPTPhysOffsetGet (),
         ((result = LPAE_Init (hypPTAddrStartGet2, ret, hypPTPhysOffsetGet2, clean_dcache_region_wrapper)) == E_SUCCESS)))
  {
    result = SMMUDriverInit (primaryCpuColdBoot);
    if (result == E_SUCCESS) {
      return CMMUManagerInit (primaryCpuColdBoot);
    }
  }

  return result;
}

// Original: 0x8571cf04
IxErrnoType
VMCreate (
  ACVirtualMachineId       vmid,
  boolean                  translationEnable,
  const VMPageTableAttr_t  *pPageTableAttr
  )
{
  IxErrnoType  inited;
  IxErrnoType  status;

  inited = LPAE_InitPT (vmid, pPageTableAttr, 0);
  if (inited == E_SUCCESS) {
    inited = CMMUAttach (vmid, translationEnable);
    if ((inited | 4) == 4) {
      status = SMMUAttach (vmid, translationEnable);
      if (status != E_NOT_SUPPORTED) {
        return status;
      }
    }
  }

  return inited;
}

// Original: 0x8571cf7c
IxErrnoType
VMSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             enable
  )
{
  IxErrnoType  status;
  IxErrnoType  status2;

  status = CMMUSetTranslationStatus (vmid, enable);
  if ((status | 4) == 4) {
    status2 = SMMUSetTranslationStatus (vmid, enable);
    if (status2 != E_NOT_SUPPORTED) {
      return status2;
    }
  }

  return status;
}

// Original: 0x8571cfd8
IxErrnoType
VMCommitMappings_With_Boost (
  ACVirtualMachineId  vmid
  )
{
  IxErrnoType  result;

  result = LPAE_Post_Update (vmid);
  if ((vmid != AC_VM_HYP) && (result == E_SUCCESS)) {
    if (hyp_safe_eco_swa) {
      return hyp_make_smc (0x2001502u, 1u, 0x7FFFFFFFu, 1u, 1u, (uint32)vmid);
    }
  }

  return result;
}

// Original: 0x8571d038
IxErrnoType
VMMap_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  uint64           value;
  uint64_t         inputAddr2;
  uint64_t         end_addr;
  IxErrnoType      result;
  VMMapAttr_t      pInMapAttr;
  LPAE_map_attr_t  pOutMapAttr;

  if (!pMapAttrvar) {
    return E_BAD_ADDRESS;
  }

  memcpy ((int64)&pInMapAttr, (int64)pMapAttrvar, sizeof (pInMapAttr));
  value                            = pMapAttrvar->size + pMapAttrvar->inputAddr;
  pOutMapAttr.table_attr.raw       = 0;
  inputAddr2                       = pInMapAttr.inputAddr & 0xFFFFFFFFFFFFF000LL;
  pOutMapAttr.lower_block_attr.raw = 0;
  end_addr                         = pInMapAttr.outputAddr & 0xFFFFFFFFFFFFF000LL;
  pOutMapAttr.upper_block_attr.raw = 0;
  pInMapAttr.vmParam.vmFlags       = VM_FLAGS_NONE;
  pInMapAttr.inputAddr            &= 0xFFFFFFFFFFFFF000LL;
  pInMapAttr.outputAddr           &= 0xFFFFFFFFFFFFF000LL;
  if ((value & 0xFFF) != 0) {
    value = (value + 4096) & 0xFFFFFFFFFFFFF000LL;
  }

  pOutMapAttr.input_addr  = inputAddr2;
  pOutMapAttr.output_addr = end_addr;
  pOutMapAttr.size        = value - inputAddr2;
  pInMapAttr.size         = value - inputAddr2;
  if (vmid == AC_VM_HYP) {
    result = encodeStage1PTAttr (&pOutMapAttr, &pInMapAttr);
    if (result) {
      return result;
    }
  } else {
    encodeStage2PTAttr (&pOutMapAttr, &pInMapAttr);
  }

  return LPAE_Map (vmid, &pOutMapAttr);
}

// Original: 0x8571d114
IxErrnoType
encodeStage1PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  )
{
  VMPerm_t     perm;
  uint16_t     raw2;
  IxErrnoType  ret;
  uint16_t     raw3;

  perm = pInMapAttr->perm;
  if ((perm & 6) == 4) {
    if ((perm & 1) == 0) {
      pOutMapAttr->upper_block_attr.raw |= 2u;
    }

    raw2 = pOutMapAttr->lower_block_attr.raw & 0xFFCF | 0x20;
  } else {
    if ((perm & 6) != 6) {
      return E_NOT_ALLOWED;
    }

    if ((perm & 1) != 0) {
      hyp_log (3u, "DEP violated");
      return E_NOT_ALLOWED;
    }

    raw2                               = pOutMapAttr->lower_block_attr.raw & 0xFFCF;
    pOutMapAttr->upper_block_attr.raw |= 2u;
  }

  pOutMapAttr->lower_block_attr.raw = raw2;
  ret                               = E_NOT_ALLOWED;
  switch (pInMapAttr->cacheAttr) {
    case VM_CACHE_DEVICE_nGnRnE:
      raw3 = raw2 | 7;
      goto LABEL_19;
    case VM_CACHE_DEVICE_nGnRE:
      raw3 = raw2 & 0xFFF8 | 6;
      goto LABEL_19;
    case VM_CACHE_DEVICE_nGRE:
      raw3 = raw2 & 0xFFF8 | 5;
      goto LABEL_19;
    case VM_CACHE_DEVICE_GRE:
      raw3 = raw2 & 0xFFF8 | 4;
      goto LABEL_19;
    case VM_CACHE_OUTER_NC_INNER_NC:
      raw3 = raw2 & 0xFFF8;
      goto LABEL_19;
    case VM_CACHE_OUTER_NC_INNER_WB:
      raw3 = raw2 & 0xFFF8 | 2;
      goto LABEL_19;
    case VM_CACHE_OUTER_WT_INNER_WT:
      raw3 = raw2 & 0xFFF8 | 3;
      goto LABEL_19;
    case VM_CACHE_OUTER_WB_INNER_WB:
      raw3 = raw2 & 0xFFF8 | 1;
LABEL_19:
      pOutMapAttr->lower_block_attr.raw = raw3;
      ret                               = E_SUCCESS;
      pOutMapAttr->lower_block_attr.raw = raw3 & 0xFE3F | ((pInMapAttr->shareAttr & 3) << 6) | 0x100;
      break;
    default:
      return ret;
  }

  return ret;
}

// Original: 0x8571d230
IxErrnoType
encodeStage2PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  )
{
  VMPerm_t  perm;
  uint16_t  raw;
  uint16_t  raw2;

  perm = pInMapAttr->perm;
  if ((perm & 1) == 0) {
    pOutMapAttr->upper_block_attr.raw |= 2u;
    perm                               = pInMapAttr->perm;
  }

  if ((perm & 2) != 0) {
    pOutMapAttr->lower_block_attr.raw |= 0x20u;
    perm                               = pInMapAttr->perm;
  }

  raw = pOutMapAttr->lower_block_attr.raw;
  if ((perm & 4) != 0) {
    raw                              |= 0x10u;
    pOutMapAttr->lower_block_attr.raw = raw;
  }

  raw2                              = raw & 0xFFF0 | pInMapAttr->cacheAttr & 0xF;
  pOutMapAttr->lower_block_attr.raw = raw2;
  pOutMapAttr->lower_block_attr.raw = raw2 & 0xFE3F | ((pInMapAttr->shareAttr & 3) << 6) | 0x100;
  return pOutMapAttr;
}

// Original: 0x8571d298
IxErrnoType
VMMapExt_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  uint64           value;
  uint64_t         inputAddr2;
  uint64_t         end_addr;
  IxErrnoType      result;
  VMMapAttr_t      pInMapAttr;
  LPAE_map_attr_t  pOutMapAttr;

  if (!pMapAttrvar) {
    return E_BAD_ADDRESS;
  }

  memcpy ((int64)&pInMapAttr, (int64)pMapAttrvar, sizeof (pInMapAttr));
  value                            = pMapAttrvar->size + pMapAttrvar->inputAddr;
  pOutMapAttr.table_attr.raw       = 0;
  inputAddr2                       = pInMapAttr.inputAddr & 0xFFFFFFFFFFFFF000LL;
  pOutMapAttr.lower_block_attr.raw = 0;
  end_addr                         = pInMapAttr.outputAddr & 0xFFFFFFFFFFFFF000LL;
  pOutMapAttr.upper_block_attr.raw = 0;
  pInMapAttr.inputAddr            &= 0xFFFFFFFFFFFFF000LL;
  pInMapAttr.outputAddr           &= 0xFFFFFFFFFFFFF000LL;
  if ((value & 0xFFF) != 0) {
    value = (value + 4096) & 0xFFFFFFFFFFFFF000LL;
  }

  pOutMapAttr.input_addr  = inputAddr2;
  pOutMapAttr.output_addr = end_addr;
  pOutMapAttr.size        = value - inputAddr2;
  pInMapAttr.size         = value - inputAddr2;
  if (vmid == AC_VM_HYP) {
    result = encodeStage1PTAttr (&pOutMapAttr, &pInMapAttr);
    if (result) {
      return result;
    }
  } else {
    encodeStage2PTAttr (&pOutMapAttr, &pInMapAttr);
  }

  return LPAE_Map (vmid, &pOutMapAttr);
}

// Original: 0x8571d370
IxErrnoType
VMMap_NoCommit (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  v_addr_t  inputAddr;
  bool      flag;

  inputAddr = pMapAttrvar->inputAddr;
  flag      = (inputAddr - 0x20000) >> 17 >= 0xE7F && inputAddr - 0x20000 + pMapAttrvar->size >= 0x1CFE0000;
  if (!flag || (vmid != AC_VM_HYP) || !bHlosRegionMappedinEl2) {
    return VMMap_NoCommit_Forced (vmid, pMapAttrvar);
  }

  cache_d_clean_and_inval_region (inputAddr, pMapAttrvar->size);
  return E_SUCCESS;
}

// Original: 0x8571d3c8
IxErrnoType
VMMapExt_NoCommit (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  v_addr_t  inputAddr;
  bool      flag;

  inputAddr = pMapAttrvar->inputAddr;
  flag      = (inputAddr - 0x20000) >> 17 >= 0xE7F && inputAddr - 0x20000 + pMapAttrvar->size >= 0x1CFE0000;
  if (!flag || (vmid != AC_VM_HYP) || !bHlosRegionMappedinEl2) {
    return VMMapExt_NoCommit_Forced (vmid, pMapAttrvar);
  }

  cache_d_clean_and_inval_region (inputAddr, pMapAttrvar->size);
  return E_SUCCESS;
}

// Original: 0x8571d420
IxErrnoType
VMMap (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  IxErrnoType  status;

  status = VMMap_NoCommit (vmid, pMapAttrvar);
  if (status == E_SUCCESS) {
    return VMCommitMappings_With_Boost (vmid);
  }

  hyp_log (
    3u,
    "VMMap_NoCommit failed inside of VMMap 0x%x 0x%x 0x%x 0x%x",
    status,
    pMapAttrvar->inputAddr,
    pMapAttrvar->outputAddr,
    pMapAttrvar->size
    );
  LPAE_Post_Update (vmid);
  return status;
}

// Original: 0x8571d490
IxErrnoType
VMMapExt (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  IxErrnoType  status;

  status = VMMapExt_NoCommit (vmid, pMapAttrvar);
  if (status == E_SUCCESS) {
    return VMCommitMappings_With_Boost (vmid);
  }

  hyp_log (
    3u,
    "VMMapExt_NoCommit failed inside of VMMapExt 0x%x 0x%x 0x%x 0x%x",
    status,
    pMapAttrvar->inputAddr,
    pMapAttrvar->outputAddr,
    pMapAttrvar->size
    );
  LPAE_Post_Update (vmid);
  return status;
}

// Original: 0x8571d500
IxErrnoType
VMMapRange (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   **pMapAttrvar,
  uint32              numMappings
  )
{
  const VMMapAttr_t  **vmMapAttr;
  int                ret;
  IxErrnoType        status;

  vmMapAttr = pMapAttrvar;
  if (!pMapAttrvar) {
    return E_INVALID_ARG;
  }

  if (!numMappings) {
    return LPAE_Post_Update (vmid);
  }

  ret = 0;
  while (1) {
    status = VMMap_NoCommit (vmid, *vmMapAttr);
    if (status) {
      break;
    }

    ++vmMapAttr;
    if (++ret >= numMappings) {
      return LPAE_Post_Update (vmid);
    }
  }

  hyp_log (3u, "VMMap_NoCommit failed inside of VMMapRange");
  LPAE_Post_Update (vmid);
  return status;
}

// Original: 0x8571d5a0
IxErrnoType
VMUnmap_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  uint64_t         value;
  uint64_t         value2;
  LPAE_map_attr_t  map_attr;

  value               = inputAddrvar & 0xFFFFFFFFFFFFF000LL;
  map_attr.input_addr = inputAddrvar & 0xFFFFFFFFFFFFF000LL;
  if (~inputAddrvar < sizevar) {
    hyp_log (4u, "Bad size given to VMUnmap which causes overflow!");
  }

  value2                        = sizevar + inputAddrvar;
  map_attr.table_attr.raw       = 0;
  map_attr.lower_block_attr.raw = 0;
  map_attr.upper_block_attr.raw = 0;
  if (((sizevar + inputAddrvar) & 0xFFF) != 0) {
    value2 = (sizevar + inputAddrvar + 4096) & 0xFFFFFFFFFFFFF000LL;
  }

  map_attr.output_addr = 0;
  map_attr.size        = value2 - value;
  return LPAE_Unmap (vmid, &map_attr);
}

// Original: 0x8571d650
IxErrnoType
VMUnmapRange (
  ACVirtualMachineId  vmid,
  uint64_t            *inputAddrvar,
  uint64_t            sizevar,
  uint32              numMappings
  )
{
  int          ret;
  IxErrnoType  status;

  if (!numMappings) {
    return LPAE_Post_Update (vmid);
  }

  ret = 0;
  while (1) {
    status = VMUnmap_NoCommit (vmid, *inputAddrvar, sizevar);
    if (status) {
      break;
    }

    ++inputAddrvar;
    if (++ret >= numMappings) {
      return LPAE_Post_Update (vmid);
    }
  }

  hyp_log (3u, "VMUnmap_NoCommit failed inside of VMUnmapRange");
  LPAE_Post_Update (vmid);
  return status;
}

// Original: 0x8571d6ec
IxErrnoType
VMUnmap_NoCommit (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  if (  ((inputAddrvar - 0x20000) >> 17 < 0xE7F)
     || (inputAddrvar - 0x20000 + sizevar < 0x1CFE0000)
     || (vmid != AC_VM_HYP)
     || !bHlosRegionMappedinEl2)
  {
    return VMUnmap_NoCommit_Forced (vmid, inputAddrvar, sizevar);
  }

  cache_d_clean_and_inval_region (inputAddrvar, sizevar);
  return E_SUCCESS;
}

// Original: 0x8571d744
IxErrnoType
VMUnmap (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  IxErrnoType  status;

  status = VMUnmap_NoCommit (vmid, inputAddrvar, sizevar);
  if (status == E_SUCCESS) {
    return VMCommitMappings_With_Boost (vmid);
  }

  hyp_log (3u, "VMUnmap_NoCommit failed inside of VMUnmap");
  LPAE_Post_Update (vmid);
  return status;
}

// Original: 0x8571d798
IxErrnoType
VMIsMapped (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddr,
  uint64_t            size,
  VMMapStatus_t       *pMapStatus
  )
{
  return LPAE_IsMapped (vmid, inputAddr & 0xFFFFFFFFFFFFF000LL, (size + 4095) & 0xFFFFFFFFFFFFF000LL, pMapStatus);
}

// Original: 0x8571d7a8
IxErrnoType
VMIsMappedExt (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddr,
  uint64_t            size,
  VMMapPermInfo_t     *pMapPermInfo
  )
{
  return LPAE_IsMappedExt (vmid, inputAddr & 0xFFFFFFFFFFFFF000LL, (size + 4095) & 0xFFFFFFFFFFFFF000LL, pMapPermInfo);
}

// Original: 0x8571d7b8
ac_vmid_classifier_t
vm_classify_ac_vmid (
  ACVirtualMachineId  acvm
  )
{
  if ((uint32)(acvm - 3) > 0x1D) {
    return VMTYPE_OTHER;
  } else {
    return *((_DWORD *)&qword_857437C0[-1] + acvm - 1);
  }
}

// Original: 0x8571cf00
void
clean_dcache_region_wrapper (
  void    *addr,
  size_t  length
  )
{
  cache_d_clean_region ((v_addr_t)addr, length);
}
