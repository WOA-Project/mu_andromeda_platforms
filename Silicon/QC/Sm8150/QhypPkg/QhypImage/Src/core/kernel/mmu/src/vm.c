/** @file
  QHYP port of core/kernel/mmu/src/vm.c (SC8180X hyp.elf, TZ.XF.5.7).

  VM manager: the front end over the LPAE page table code, the CPU MMU
  (CMMU) and the SMMU. Translates VMMapAttr_t requests into LPAE stage 1
  (hypervisor) or stage 2 (guest VM) block attributes.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define VM_PAGE_MASK  0xFFFull

//
// Device (MMIO) space. Hypervisor mappings outside of it are already covered
// by the EL2 mapping of HLOS memory once bHlosRegionMappedinEl2 is set.
//
#define VM_DEVICE_MEM_START  0x00020000ull
#define VM_DEVICE_MEM_END    0x1D000000ull

#define TZ_SAFE_ECO_SWA_ID     0x02001502u
#define TZ_SAFE_ECO_SWA_PARAM  1u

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
// Code
//

/**
  Initializes the LPAE page table allocator (cold boot of the primary CPU
  only), then the SMMU and CMMU managers.

  Original: 0x8571ce84
**/
IxErrnoType
VMManagerInit (
  boolean  primaryCpuColdBoot
  )
{
  int  ret;

  if (primaryCpuColdBoot) {
    ret = LPAE_Init (
            (void *)hypPTAddrStartGet (),
            hypPTSpaceSize (),
            hypPTPhysOffsetGet (),
            clean_dcache_region_wrapper
            );
    if (ret != E_SUCCESS) {
      return ret;
    }
  }

  ret = SMMUDriverInit (primaryCpuColdBoot);
  if (ret != E_SUCCESS) {
    return ret;
  }

  return CMMUManagerInit (primaryCpuColdBoot);
}

/**
  Page table cache maintenance callback for LPAE_Init.

  Original: 0x8571cf00
**/
static void
clean_dcache_region_wrapper (
  void    *addr,
  size_t  length
  )
{
  cache_d_clean_region ((v_addr_t)addr, length);
}

/**
  Creates the stage 2 page table of vmid and attaches it to the CPU MMU and
  the SMMUs. E_NOT_SUPPORTED from either MMU is not an error.

  Original: 0x8571cf04
**/
IxErrnoType
VMCreate (
  ACVirtualMachineId       vmid,
  boolean                  translationEnable,
  const VMPageTableAttr_t  *pPageTableAttr
  )
{
  IxErrnoType  ret;
  IxErrnoType  cmmuRet;

  ret = LPAE_InitPT (vmid, pPageTableAttr, NULL);
  if (ret != E_SUCCESS) {
    return ret;
  }

  cmmuRet = CMMUAttach (vmid, translationEnable);
  if ((cmmuRet != E_SUCCESS) && (cmmuRet != E_NOT_SUPPORTED)) {
    return cmmuRet;
  }

  ret = SMMUAttach (vmid, translationEnable);
  if (ret == E_NOT_SUPPORTED) {
    return cmmuRet;
  }

  return ret;
}

/**
  Enables or disables stage 2 translation of vmid in the CPU MMU and the
  SMMUs. E_NOT_SUPPORTED from either MMU is not an error.

  Original: 0x8571cf7c
**/
IxErrnoType
VMSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             enable
  )
{
  IxErrnoType  cmmuRet;
  IxErrnoType  ret;

  cmmuRet = CMMUSetTranslationStatus (vmid, enable);
  if ((cmmuRet != E_SUCCESS) && (cmmuRet != E_NOT_SUPPORTED)) {
    return cmmuRet;
  }

  ret = SMMUSetTranslationStatus (vmid, enable);
  if (ret == E_NOT_SUPPORTED) {
    return cmmuRet;
  }

  return ret;
}

/**
  Commits pending page table updates of vmid (TLB maintenance).

  Original: 0x8571cfd4. Also inlined into VMCommitMappings_With_Boost,
  VMMap, VMMapExt, VMMapRange, VMUnmapRange and VMUnmap in stock.
**/
__attribute__ ((always_inline))
IxErrnoType
VMCommitMappings (
  ACVirtualMachineId  vmid
  )
{
  return LPAE_Post_Update (vmid);
}

/**
  VMCommitMappings, then for guest VMs on parts that need the safe ECO
  workaround, asks TZ to apply it for vmid.

  Original: 0x8571cfd8
**/
IxErrnoType
VMCommitMappings_With_Boost (
  ACVirtualMachineId  vmid
  )
{
  IxErrnoType  ret;

  ret = VMCommitMappings (vmid);
  if ((vmid != AC_VM_HYP) && (ret == E_SUCCESS) && hyp_safe_eco_swa) {
    ret = hyp_make_smc (TZ_SAFE_ECO_SWA_ID, TZ_SAFE_ECO_SWA_PARAM, 0x7FFFFFFFu, 1u, 1u, (uint32)vmid);
  }

  return ret;
}

/**
  Maps a page-aligned (rounded out) range into the page table of vmid,
  without committing. The VM flags of the request are ignored.

  Original: 0x8571d038
**/
IxErrnoType
VMMap_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  VMMapAttr_t      pmap;
  VMMapAttr_t      *pMapAttr = &pmap;
  uint64_t         end_addr;
  IxErrnoType      ret;
  LPAE_map_attr_t  map_attr;

  if (pMapAttrvar == NULL) {
    return E_BAD_ADDRESS;
  }

  memcpy (pMapAttr, pMapAttrvar, sizeof (VMMapAttr_t));

  end_addr = pMapAttrvar->inputAddr + pMapAttrvar->size;
  if ((end_addr & VM_PAGE_MASK) != 0) {
    end_addr = (end_addr + VM_PAGE_MASK + 1) & ~VM_PAGE_MASK;
  }

  pMapAttr->inputAddr  &= ~VM_PAGE_MASK;
  map_attr.input_addr   = pMapAttr->inputAddr;
  pMapAttr->outputAddr &= ~VM_PAGE_MASK;
  map_attr.output_addr  = pMapAttr->outputAddr;

  map_attr.size  = end_addr - pMapAttr->inputAddr;
  pMapAttr->size = map_attr.size;

  map_attr.table_attr.raw       = 0;
  map_attr.lower_block_attr.raw = 0;
  map_attr.upper_block_attr.raw = 0;

  pMapAttr->vmParam.vmFlags = VM_FLAGS_NONE;

  if (vmid == AC_VM_HYP) {
    ret = encodeStage1PTAttr (&map_attr, pMapAttr);
    if (ret != E_SUCCESS) {
      return ret;
    }
  } else {
    encodeStage2PTAttr (&map_attr, pMapAttr);
  }

  return LPAE_Map (vmid, &map_attr);
}

/**
  Encodes stage 1 (EL2) block attributes. Only RO and RW mappings exist,
  and writable mappings may not be executable.

  Original: 0x8571d114
**/
static IxErrnoType
encodeStage1PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  )
{
  switch (pInMapAttr->perm & (VM_PERM_R | VM_PERM_W)) {
    case VM_PERM_RW:
      if (pInMapAttr->perm & VM_PERM_X) {
        HYP_LOGN (HYP_LOG_ERROR, "DEP violated");
        return E_NOT_ALLOWED;
      }

      pOutMapAttr->upper_block_attr.S1.XN = 1;
      pOutMapAttr->lower_block_attr.S1.AP = 0; /* EL2 RW */
      break;

    case VM_PERM_R:
      if ((pInMapAttr->perm & VM_PERM_X) == 0) {
        pOutMapAttr->upper_block_attr.S1.XN = 1;
      }

      pOutMapAttr->lower_block_attr.S1.AP = 2; /* EL2 RO */
      break;

    default:
      return E_NOT_ALLOWED;
  }

  //
  // AttrIndx selects the HMAIR attribute set up for each cache type.
  //
  switch (pInMapAttr->cacheAttr) {
    case VM_CACHE_DEVICE_nGnRnE:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 7;
      break;
    case VM_CACHE_DEVICE_nGnRE:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 6;
      break;
    case VM_CACHE_DEVICE_nGRE:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 5;
      break;
    case VM_CACHE_DEVICE_GRE:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 4;
      break;
    case VM_CACHE_OUTER_NC_INNER_NC:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 0;
      break;
    case VM_CACHE_OUTER_NC_INNER_WB:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 2;
      break;
    case VM_CACHE_OUTER_WT_INNER_WT:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 3;
      break;
    case VM_CACHE_OUTER_WB_INNER_WB:
      pOutMapAttr->lower_block_attr.S1.AttrIndx = 1;
      break;
    default:
      return E_NOT_ALLOWED;
  }

  pOutMapAttr->lower_block_attr.S1.SH = pInMapAttr->shareAttr;
  pOutMapAttr->lower_block_attr.S1.AF = 1;

  return E_SUCCESS;
}

/**
  Encodes stage 2 block attributes (MemAttr takes the VMCache_t value).

  As in stock, nothing is returned: x0 still holds pOutMapAttr, and the
  callers ignore the result.

  Original: 0x8571d230
**/
static IxErrnoType
encodeStage2PTAttr (
  LPAE_map_attr_t    *pOutMapAttr,
  const VMMapAttr_t  *pInMapAttr
  )
{
  if ((pInMapAttr->perm & VM_PERM_X) == 0) {
    pOutMapAttr->upper_block_attr.S2.XN = 1;
  }

  if (pInMapAttr->perm & VM_PERM_W) {
    pOutMapAttr->lower_block_attr.S2.HAP |= 2;
  }

  if (pInMapAttr->perm & VM_PERM_R) {
    pOutMapAttr->lower_block_attr.S2.HAP |= 1;
  }

  pOutMapAttr->lower_block_attr.S2.MemAttr = pInMapAttr->cacheAttr;
  pOutMapAttr->lower_block_attr.S2.SH      = pInMapAttr->shareAttr;
  pOutMapAttr->lower_block_attr.S2.AF      = 1;

  return (IxErrnoType)(uintptr_t)pOutMapAttr;
}

/**
  As VMMap_NoCommit_Forced, keeping the VM flags of the request.

  Original: 0x8571d298
**/
IxErrnoType
VMMapExt_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  VMMapAttr_t      pmap;
  VMMapAttr_t      *pMapAttr = &pmap;
  uint64_t         end_addr;
  IxErrnoType      ret;
  LPAE_map_attr_t  map_attr;

  if (pMapAttrvar == NULL) {
    return E_BAD_ADDRESS;
  }

  memcpy (pMapAttr, pMapAttrvar, sizeof (VMMapAttr_t));

  end_addr = pMapAttrvar->inputAddr + pMapAttrvar->size;
  if ((end_addr & VM_PAGE_MASK) != 0) {
    end_addr = (end_addr + VM_PAGE_MASK + 1) & ~VM_PAGE_MASK;
  }

  pMapAttr->inputAddr  &= ~VM_PAGE_MASK;
  map_attr.input_addr   = pMapAttr->inputAddr;
  pMapAttr->outputAddr &= ~VM_PAGE_MASK;
  map_attr.output_addr  = pMapAttr->outputAddr;

  map_attr.size  = end_addr - pMapAttr->inputAddr;
  pMapAttr->size = map_attr.size;

  map_attr.table_attr.raw       = 0;
  map_attr.lower_block_attr.raw = 0;
  map_attr.upper_block_attr.raw = 0;

  if (vmid == AC_VM_HYP) {
    ret = encodeStage1PTAttr (&map_attr, pMapAttr);
    if (ret != E_SUCCESS) {
      return ret;
    }
  } else {
    encodeStage2PTAttr (&map_attr, pMapAttr);
  }

  return LPAE_Map (vmid, &map_attr);
}

/**
  Returns TRUE when the range starts or ends in device (MMIO) space.

  Inlined into VMMap_NoCommit, VMMapExt_NoCommit and VMUnmap_NoCommit in
  stock (no symbol).
**/
static inline __attribute__ ((always_inline))
boolean
isDeviceMemory (
  uint64_t  baseAddr,
  uint64_t  size
  )
{
  if (((baseAddr >= VM_DEVICE_MEM_START) && (baseAddr < VM_DEVICE_MEM_END)) ||
      (((baseAddr + size) >= VM_DEVICE_MEM_START) && ((baseAddr + size) < VM_DEVICE_MEM_END)))
  {
    return TRUE;
  }

  return FALSE;
}

/**
  Maps a range into the page table of vmid, without committing. Hypervisor
  mappings of memory already covered by the EL2 HLOS mapping only get their
  cache lines cleaned.

  Original: 0x8571d370
**/
IxErrnoType
VMMap_NoCommit (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  if (!isDeviceMemory (pMapAttrvar->inputAddr, pMapAttrvar->size) && (vmid == AC_VM_HYP) && bHlosRegionMappedinEl2) {
    cache_d_clean_and_inval_region (pMapAttrvar->inputAddr, pMapAttrvar->size);
  } else {
    return VMMap_NoCommit_Forced (vmid, pMapAttrvar);
  }

  return E_SUCCESS;
}

/**
  As VMMap_NoCommit, keeping the VM flags of the request.

  Original: 0x8571d3c8
**/
IxErrnoType
VMMapExt_NoCommit (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  if (!isDeviceMemory (pMapAttrvar->inputAddr, pMapAttrvar->size) && (vmid == AC_VM_HYP) && bHlosRegionMappedinEl2) {
    cache_d_clean_and_inval_region (pMapAttrvar->inputAddr, pMapAttrvar->size);
  } else {
    return VMMapExt_NoCommit_Forced (vmid, pMapAttrvar);
  }

  return E_SUCCESS;
}

/**
  Maps a range into the page table of vmid and commits it.

  Original: 0x8571d420
**/
IxErrnoType
VMMap (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  IxErrnoType  ret;

  ret = VMMap_NoCommit (vmid, pMapAttrvar);
  if (ret != E_SUCCESS) {
    HYP_LOGN (
      HYP_LOG_ERROR,
      "VMMap_NoCommit failed inside of VMMap 0x%x 0x%x 0x%x 0x%x",
      ret,
      pMapAttrvar->inputAddr,
      pMapAttrvar->outputAddr,
      pMapAttrvar->size
      );
    VMCommitMappings (vmid);
  } else {
    ret = VMCommitMappings_With_Boost (vmid);
  }

  return ret;
}

/**
  As VMMap, keeping the VM flags of the request.

  Original: 0x8571d490
**/
IxErrnoType
VMMapExt (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   *pMapAttrvar
  )
{
  IxErrnoType  ret;

  ret = VMMapExt_NoCommit (vmid, pMapAttrvar);
  if (ret != E_SUCCESS) {
    HYP_LOGN (
      HYP_LOG_ERROR,
      "VMMapExt_NoCommit failed inside of VMMapExt 0x%x 0x%x 0x%x 0x%x",
      ret,
      pMapAttrvar->inputAddr,
      pMapAttrvar->outputAddr,
      pMapAttrvar->size
      );
    VMCommitMappings (vmid);
  } else {
    ret = VMCommitMappings_With_Boost (vmid);
  }

  return ret;
}

/**
  Maps numMappings ranges into the page table of vmid, then commits.
  Stops at the first failure (what was mapped so far is still committed).

  Original: 0x8571d500
**/
IxErrnoType
VMMapRange (
  ACVirtualMachineId  vmid,
  const VMMapAttr_t   **pMapAttrvar,
  uint32              numMappings
  )
{
  int          i;
  IxErrnoType  ret;

  if (pMapAttrvar == NULL) {
    return E_INVALID_ARG;
  }

  for (i = 0; i < numMappings; i++) {
    ret = VMMap_NoCommit (vmid, pMapAttrvar[i]);
    if (ret != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "VMMap_NoCommit failed inside of VMMapRange");
      VMCommitMappings (vmid);

      return ret;
    }
  }

  return VMCommitMappings (vmid);
}

/**
  Unmaps a page-aligned (rounded out) range from the page table of vmid,
  without committing.

  Original: 0x8571d5a0
**/
IxErrnoType
VMUnmap_NoCommit_Forced (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  uint64_t         end_addr;
  LPAE_map_attr_t  map_attr;
  IxErrnoType      ret;
  uint64_t         inputAddr;
  uint64_t         size;

  inputAddr           = inputAddrvar & ~VM_PAGE_MASK;
  map_attr.input_addr = inputAddr;

  /* As in stock, an overflowing range is only logged. */
  if ((inputAddrvar + sizevar) < inputAddrvar) {
    HYP_LOGN (HYP_LOG_FATAL, "Bad size given to VMUnmap which causes overflow!");
  }

  end_addr = inputAddrvar + sizevar;
  if ((end_addr & VM_PAGE_MASK) != 0) {
    end_addr = (end_addr + VM_PAGE_MASK + 1) & ~VM_PAGE_MASK;
  }

  size = end_addr - inputAddr;

  map_attr.output_addr          = 0;
  map_attr.size                 = size;
  map_attr.table_attr.raw       = 0;
  map_attr.lower_block_attr.raw = 0;
  map_attr.upper_block_attr.raw = 0;

  ret = LPAE_Unmap (vmid, &map_attr);

  return ret;
}

/**
  Unmaps numMappings ranges of sizevar bytes from the page table of vmid,
  then commits. Stops at the first failure.

  Original: 0x8571d650
**/
IxErrnoType
VMUnmapRange (
  ACVirtualMachineId  vmid,
  uint64_t            *inputAddrvar,
  uint64_t            sizevar,
  uint32              numMappings
  )
{
  int          i;
  IxErrnoType  ret;

  for (i = 0; i < numMappings; i++) {
    ret = VMUnmap_NoCommit (vmid, inputAddrvar[i], sizevar);
    if (ret != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "VMUnmap_NoCommit failed inside of VMUnmapRange");
      VMCommitMappings (vmid);

      return ret;
    }
  }

  return VMCommitMappings (vmid);
}

/**
  Unmaps a range from the page table of vmid, without committing. As for
  VMMap_NoCommit, hypervisor ranges covered by the EL2 HLOS mapping stay
  mapped and only get their cache lines cleaned.

  Original: 0x8571d6ec
**/
IxErrnoType
VMUnmap_NoCommit (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  if (!isDeviceMemory (inputAddrvar, sizevar) && (vmid == AC_VM_HYP) && bHlosRegionMappedinEl2) {
    cache_d_clean_and_inval_region (inputAddrvar, sizevar);
  } else {
    return VMUnmap_NoCommit_Forced (vmid, inputAddrvar, sizevar);
  }

  return E_SUCCESS;
}

/**
  Unmaps a range from the page table of vmid and commits it.

  Original: 0x8571d744
**/
IxErrnoType
VMUnmap (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddrvar,
  uint64_t            sizevar
  )
{
  IxErrnoType  ret;

  ret = VMUnmap_NoCommit (vmid, inputAddrvar, sizevar);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "VMUnmap_NoCommit failed inside of VMUnmap");
    VMCommitMappings (vmid);
  } else {
    ret = VMCommitMappings_With_Boost (vmid);
  }

  return ret;
}

/**
  Reports whether a page-aligned (rounded out) range is mapped for vmid.

  Original: 0x8571d798
**/
IxErrnoType
VMIsMapped (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddr,
  uint64_t            size,
  VMMapStatus_t       *pMapStatus
  )
{
  inputAddr &= ~VM_PAGE_MASK;
  size       = (size + VM_PAGE_MASK) & ~VM_PAGE_MASK;

  return LPAE_IsMapped (vmid, inputAddr, size, pMapStatus);
}

#if !QHYP_SDM855

/**
  As VMIsMapped, also returning the permissions of the mapping.

  Original: 0x8571d7a8
**/
IxErrnoType
VMIsMappedExt (
  ACVirtualMachineId  vmid,
  uint64_t            inputAddr,
  uint64_t            size,
  VMMapPermInfo_t     *pMapPermInfo
  )
{
  inputAddr &= ~VM_PAGE_MASK;
  size       = (size + VM_PAGE_MASK) & ~VM_PAGE_MASK;

  return LPAE_IsMappedExt (vmid, inputAddr, size, pMapPermInfo);
}

#endif

/**
  Classifies an AC VM by how the hypervisor translates it.

  Original: 0x8571d7b8
**/
ac_vmid_classifier_t
vm_classify_ac_vmid (
  ACVirtualMachineId  acvm
  )
{
  switch (acvm) {
    case AC_VM_HYP:
      return VMTYPE_EL2_TREGIME;

    case AC_VM_HLOS:
      return VMTYPE_NORMAL_NESTED;

    case AC_VM_CP_BITSTREAM:
    case AC_VM_CP_PIXEL:
    case AC_VM_CP_NON_PIXEL:
      return VMTYPE_HEADLESS_NESTED;

    case AC_VM_SSC_Q6_ELF:
    case AC_VM_ADSP_Q6_ELF:
    case AC_VM_CP_TOUCH:
    case AC_VM_VIDEO_FW:
    case AC_VM_CP_CAMERA:
    case AC_VM_CP_SECDISP:
    case AC_VM_WLAN:
    case AC_VM_WLAN_COPYENG:
    case AC_VM_CDSP_Q6_ELF:
    case AC_VM_CVP_FW:
    case AC_VM_HLOS_GSI:
      return VMTYPE_HEADLESS_S2ONLY;

    case AC_VM_MSS_MSA:
      return VMTYPE_MSMPU;

    default:
      return VMTYPE_OTHER;
  }
}
