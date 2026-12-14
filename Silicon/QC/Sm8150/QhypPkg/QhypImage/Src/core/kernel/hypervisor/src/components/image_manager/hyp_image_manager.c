/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_image_manager.c (SC8180X hyp.elf, TZ.XF.5.7).

  Secure launch image manager: handles the HYP_IMG_* SMC actions (version,
  authenticate, map memory, launch, cancel) used by HLOS to hand control of
  EL2 over to an authenticated image (for example the Windows hypervisor).

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Interface version reported by HYP_IMG_VERSION.
//
#define HYP_MANAGER_MAJOR_VERSION  1
#define HYP_MANAGER_MINOR_VERSION  0

//
// gHypManagerState bits: which actions have completed successfully.
//
#define HYP_MANAGER_STATE_MAPPED   0x1
#define HYP_MANAGER_STATE_AUTHED   0x2
#define HYP_MANAGER_STATE_VERSION  0x8

//
// Size of the HLOS-owned SMC parameter page mapped into EL2.
//
#define HYP_MANAGER_SMC_PARAMS_SIZE  0x1000

//
// ImgParams.MemoryRegions capacity (descriptors).
//
#define HYP_MANAGER_MAX_MEMORY_REGIONS  64

//
// Region flags passed through IMG_MEMORY_DESCRIPTOR.Flags.
//
#define HYP_MANAGER_REGION_FLAG_DMA     0x1    // SMC_MEMORY_MAPPING.Flags: DMA region
#define HYP_MANAGER_REGION_FLAG_MDP_DB  0x1
#define HYP_MANAGER_REGION_FLAG_HYP     0x2
#define HYP_MANAGER_REGION_FLAG_SK_MAP  0x4
#define HYP_MANAGER_REGION_FLAG_DDR     0x0

//
// First SMC_MEMORY_MAPPING version that carries Flags.
//
#define HYP_MANAGER_MAPPING_VERSION_FLAGS  2

//
// EFI memory descriptor values used for the regions handed to the image.
//
#define HYP_MANAGER_EFI_CONVENTIONAL_MEMORY  7
#define HYP_MANAGER_EFI_MEMORY_WB            8
#define HYP_MANAGER_EFI_PAGE_SHIFT           12
#define HYP_MANAGER_EFI_PAGE_MASK            0xFFF

//
// Hypervisor carveout reported to the image.
//
#define HYP_MANAGER_HYP_REGION_BASE  0x85700000
#define HYP_MANAGER_HYP_REGION_SIZE  0x600000

//
// IMG_ENTRY_PARAMS.ConfigFlags bit: device is non-secure (DCC mapped to HLOS).
//
#define HYP_MANAGER_CONFIG_FLAG_NON_SECURE  0x2

//
// "CSRT" ACPI signature.
//
#define HYP_MANAGER_CSRT_SIGNATURE  0x54525343

//
// hyp_query_tz_busy() result when TZ is busy.
//
#define HYP_MANAGER_TZ_BUSY  (-12)

//
// SMC that transfers the stage 2 fault interrupt to the launched image.
//
#define HYP_MANAGER_TRANSFER_S2FAULT_SMC_ID  0x02001504

#define HYP_MANAGER_NUM_CPUS  8

#define HYP_MANAGER_UINT64_MAX  0xFFFFFFFFFFFFFFFFULL

//
// Data
//

/* 0x858a3740 HYP_ZI */
bool32  bIsNonSecureDevice;

/* 0x858a3748 HYP_ZI */
static IMG_ENTRY_PARAMS  ImgParams;

/* 0x858a3790 HYP_ZI */
static struct hyp_memory_node_t  *hyp_memory_root;

//
// Data without debug information (types and values recovered from the image)
//

/* 0x858a3798 */
char  bDmaMemoryMapped;

/* 0x8575a000 */
uint8  hyp_cpu_boot_state[HYP_MANAGER_NUM_CPUS] = { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u };

//
// Code
//

/**
  Push a node describing an EL2-owned region onto the memory list.
  Inlined into hyp_manager_map in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_add_memory_node (
  hyp_memory_node_t  **root,
  uint64_t           address,
  uint64_t           size
  )
{
  hyp_memory_node_t  *memory;

  memory = (hyp_memory_node_t *)hyp_malloc (sizeof (hyp_memory_node_t));
  if (memory == NULL) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_add_memory_node: Failed to allocate memory for hyp_memory_node");
    return E_NO_MEMORY;
  }

  memory->address = address;
  memory->size    = size;
  memory->next    = *root;
  *root           = memory;

  return E_SUCCESS;
}

/**
  Remove (and free) the node exactly matching address/size from the memory list.
  Inlined into hyp_manager_map in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_remove_memory_node (
  hyp_memory_node_t  **root,
  uint64_t           address,
  uint64_t           size
  )
{
  hyp_memory_node_t  *prev;

  if (*root == NULL) {
    return E_NOT_FOUND;
  }

  prev = *root;
  {
    hyp_memory_node_t  *node;

    for (node = *root; node != NULL; node = node->next) {
      if ((node->address == address) && (node->size == size)) {
        if (node == *root) {
          *root = node->next;
        } else {
          prev->next = node->next;
        }

        hyp_free (node);

        return E_SUCCESS;
      }

      prev = node;
    }
  }

  return E_NOT_FOUND;
}

/**
  Allocate the memory descriptor table handed to the launched image and
  latch whether the device is non-secure.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_init_memory_regions (
  void
  )
{
  ImgParams.MemoryRegionsCount     = 0;
  ImgParams.MemoryRegionsEntrySize = sizeof (IMG_MEMORY_DESCRIPTOR);
  ImgParams.MemoryRegions          = (IMG_MEMORY_DESCRIPTOR *)hyp_malloc (
                                                                HYP_MANAGER_MAX_MEMORY_REGIONS * sizeof (IMG_MEMORY_DESCRIPTOR)
                                                                );
  if (ImgParams.MemoryRegions == NULL) {
    return E_NO_MEMORY;
  }

 #if !QHYP_SDM855
  memset (ImgParams.MemoryRegions, 0, ImgParams.MemoryRegionsEntrySize * HYP_MANAGER_MAX_MEMORY_REGIONS);
 #endif

  if (ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice) != AC_SUCCESS) {
    bIsNonSecureDevice = 0;
  }

  return E_SUCCESS;
}

/**
  Move an identity-mapped region between HLOS and EL2 (hypervisor) stage 2,
  tracking EL2-owned regions in hyp_memory_root.

  Original: 0x85719c30
**/
static int
hyp_manager_map (
  ACVirtualMachineId  dstVmId,
  const VMMapAttr_t   *pMapAttrVar
  )
{
  ACVirtualMachineId  srcVmId;
  int                 status;

  if (pMapAttrVar->inputAddr != pMapAttrVar->outputAddr) {
    return E_BAD_ADDRESS;
  }

  if (dstVmId == AC_VM_HLOS) {
    cache_d_clean_and_inval_region (pMapAttrVar->inputAddr, pMapAttrVar->size);
    srcVmId = AC_VM_HYP;
  } else {
    srcVmId = AC_VM_HLOS;
  }

  status = VMUnmap (srcVmId, pMapAttrVar->inputAddr, pMapAttrVar->size);
  if (status == E_SUCCESS) {
    status = VMMap_NoCommit_Forced (dstVmId, pMapAttrVar);
  }

  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_map: ACMapMemoryRangeExt failed status: 0x%x", status);
    return status;
  }

  if (dstVmId == AC_VM_HYP) {
    status = hyp_manager_add_memory_node (&hyp_memory_root, pMapAttrVar->inputAddr, pMapAttrVar->size);
    cache_d_clean_and_inval_region (pMapAttrVar->inputAddr, pMapAttrVar->size);
  } else {
    status = hyp_manager_remove_memory_node (&hyp_memory_root, pMapAttrVar->inputAddr, pMapAttrVar->size);
  }

  return status;
}

/**
  Take an HLOS region and map it read-only or read-write into EL2.

  Original: 0x85719a48
**/
static int
hyp_manager_map_memory_hlos_to_el2 (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  permission
  )
{
  int          status;
  VMMapAttr_t  vmMemoryAttr;

  //
  // Only VM_PERM_R or VM_PERM_RW are accepted.
  //
  if ((permission | VM_PERM_W) != VM_PERM_RW) {
    hyp_log (HYP_LOG_ERROR, "Invalid permission parameter. Map memory HLOS to EL2 FAILED\n");
    return E_FAILURE;
  }

  vmMemoryAttr.inputAddr  = addr;
  vmMemoryAttr.outputAddr = addr;
  vmMemoryAttr.size       = size;
  vmMemoryAttr.perm       = permission;
  vmMemoryAttr.shareAttr  = VM_SHARE_INNER;
  vmMemoryAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;

  status = hyp_manager_map (AC_VM_HYP, &vmMemoryAttr);
  if (status != E_SUCCESS) {
    hyp_log (
      HYP_LOG_ERROR,
      "hyp_manager_map_memory_hlos_to_el2: inputAddr:0x%lx size:0x%lx status: 0x%x",
      vmMemoryAttr.inputAddr,
      vmMemoryAttr.size,
      status
      );
  }

  return status;
}

/**
  Give an EL2 region back to HLOS (RWX, write-back). On SDM1000 regions EL2
  held writable are scrubbed first.

  Original: 0x85719b48
**/
static int
hyp_manager_map_memory_el2_to_hlos (
  uint64_t  addr,
  uint64_t  size
  )
{
  int  status;

 #if !QHYP_SDM855
  VMMapPermInfo_t  uVMInfo = { 0 };
 #endif
  VMMapAttr_t  vmMemoryAttr;

 #if !QHYP_SDM855
  status = VMIsMappedExt (AC_VM_HYP, addr, size, &uVMInfo);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "VMIsMappedExt Failed");
    return status;
  }

 #endif

  //
  // As in stock, vmParam is left unset.
  //
  vmMemoryAttr.inputAddr  = addr;
  vmMemoryAttr.outputAddr = addr;
  vmMemoryAttr.size       = size;
  vmMemoryAttr.perm       = VM_PERM_RWX;
  vmMemoryAttr.shareAttr  = VM_SHARE_NONE;
  vmMemoryAttr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;

 #if !QHYP_SDM855
  if ((uVMInfo.perm & VM_PERM_W) != 0) {
    memset ((void *)addr, 0, size);
  }

 #endif
  status = hyp_manager_map (AC_VM_HLOS, &vmMemoryAttr);
  if (status != E_SUCCESS) {
    hyp_log (
      HYP_LOG_ERROR,
      "hyp_manager_map_memory_el2_to_hlos: inputAddr:0x%lx size:0x%lx status: 0x%x",
      vmMemoryAttr.inputAddr,
      vmMemoryAttr.size,
      status
      );
  }

  return status;
}

/**
  HYP_IMG_VERSION: report the interface version in the parameter header.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_get_version (
  SMC_PARAMETERS  *params
  )
{
  params->Header.MajorVersion = HYP_MANAGER_MAJOR_VERSION;
  params->Header.MinorVersion = HYP_MANAGER_MINOR_VERSION;

  return E_SUCCESS;
}

/**
  HYP_IMG_MAP_MEMORY: record DMA regions for the image and map the other
  requested regions into EL2 (non-secure devices only).
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_handle_map_memory (
  SMC_PARAMETERS_MAP_MEMORY  *memmap
  )
{
  int       status;
  uint64_t  el2_map_size;

  if ((HYP_MANAGER_UINT64_MAX / memmap->MemoryMappingSize) < memmap->MemoryMappingCount) {
    return E_OUT_OF_RANGE;
  }

  //
  // As in stock, the size is the 32-bit product.
  //
  el2_map_size = memmap->MemoryMappingSize * memmap->MemoryMappingCount;

  status = hyp_manager_map_memory_hlos_to_el2 ((uint64_t)memmap->MemoryMappings, el2_map_size, VM_PERM_R);
 #if !QHYP_SDM855
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_map_memory: hyp_manager_map_memory_hlos_to_el2 failed\n");
    return status;
  }

 #endif

  {
    UINT32  i;

    for (i = 0; i < memmap->MemoryMappingCount; i++) {
      VMMapAttr_t         vmAttrPtr;
      SMC_MEMORY_MAPPING  *mapping;

      mapping = (SMC_MEMORY_MAPPING *)((uint8 *)memmap->MemoryMappings + (uint64)memmap->MemoryMappingSize * i);

      if (  (memmap->MemoryMappingVersion >= HYP_MANAGER_MAPPING_VERSION_FLAGS)
         && ((mapping->Flags & HYP_MANAGER_REGION_FLAG_DMA) != 0))
      {
        UINT32                 count;
        IMG_MEMORY_DESCRIPTOR  *region;

        count            = ImgParams.MemoryRegionsCount;
        bDmaMemoryMapped = 1;

        if (count >= HYP_MANAGER_MAX_MEMORY_REGIONS) {
          return E_NO_MEMORY;
        }

        region                          = &ImgParams.MemoryRegions[count];
        region->EfiMemory.PhysicalStart = mapping->PhysicalAddress;
        region->EfiMemory.NumberOfPages = (mapping->Size + HYP_MANAGER_EFI_PAGE_MASK) >> HYP_MANAGER_EFI_PAGE_SHIFT;
        region->Flags                   = mapping->Flags;
        ImgParams.MemoryRegionsCount    = count + 1;
      } else if (bIsNonSecureDevice) {
        //
        // As in stock, vmParam is left unset.
        //
        vmAttrPtr.size       = mapping->Size;
        vmAttrPtr.inputAddr  = mapping->VirtualAddress;
        vmAttrPtr.outputAddr = mapping->PhysicalAddress;
        vmAttrPtr.perm       = mapping->PermAttr;
        vmAttrPtr.shareAttr  = VM_SHARE_NONE;
        vmAttrPtr.cacheAttr  = mapping->CacheAttr;

        status = hyp_manager_map (AC_VM_HYP, &vmAttrPtr);
        if (status != E_SUCCESS) {
          break;
        }
      }
    }
  }

 #if QHYP_SDM855
  //
  // As in stock, the result is ignored: the status of the EL2 mapping (or of
  // the last hyp_manager_map call) is returned.
  //
  hyp_manager_map_memory_el2_to_hlos ((uint64_t)memmap->MemoryMappings, el2_map_size);
 #else
  status = hyp_manager_map_memory_el2_to_hlos ((uint64_t)memmap->MemoryMappings, el2_map_size);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_map_memory: hyp_manager_map_memory_el2_to_hlos failed\n");
  }

 #endif

  return status;
}

/**
  Check the parameter header size and action.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_validate_params (
  SMC_PARAMETERS  *params
  )
{
  if (  (params == NULL)
 #if QHYP_SDM855
     || (params->Header.MajorVersion != HYP_MANAGER_MAJOR_VERSION)
     || (params->Header.MinorVersion != HYP_MANAGER_MINOR_VERSION)
 #endif
     || (params->Header.Size != sizeof (SMC_TABLE_HEADER))
     || (params->Header.Action >= HYP_IMG_INVALID))
  {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_validate_params: Invalid revision or pointer\n");
    return E_INVALID_ARG;
  }

  return E_SUCCESS;
}

/**
  Drop the descriptor table and give every EL2-held region back to HLOS.

  Original: 0x85719af8
**/
static void
hyp_manager_cancel_launch (
  void
  )
{
  if (ImgParams.MemoryRegions != NULL) {
    hyp_free (ImgParams.MemoryRegions);
    ImgParams.MemoryRegions = NULL;
    bDmaMemoryMapped        = 0;
  }

  while (hyp_memory_root != NULL) {
    hyp_manager_map_memory_el2_to_hlos (hyp_memory_root->address, hyp_memory_root->size);
  }
}

/**
  Append a conventional-memory descriptor to the table handed to the image.

  Original: 0x85719e18
**/
static int
hyp_manager_add_region (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  flag
  )
{
  UINT32                 count;
  IMG_MEMORY_DESCRIPTOR  *region;

  count = ImgParams.MemoryRegionsCount;
  if (count >= HYP_MANAGER_MAX_MEMORY_REGIONS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_entry_params: Insufficent memory mapping parameters\n");
    return E_NO_MEMORY;
  }

  region                          = &ImgParams.MemoryRegions[count];
  region->EfiMemory.Type          = HYP_MANAGER_EFI_CONVENTIONAL_MEMORY;
  region->EfiMemory.PhysicalStart = addr;
  region->EfiMemory.VirtualStart  = addr;
  region->Flags                   = flag;
  region->EfiMemory.NumberOfPages = (size + HYP_MANAGER_EFI_PAGE_MASK) >> HYP_MANAGER_EFI_PAGE_SHIFT;
  region->EfiMemory.Attribute     = HYP_MANAGER_EFI_MEMORY_WB;
  ImgParams.MemoryRegionsCount    = count + 1;

  return E_SUCCESS;
}

/**
  Unmap a DDR range from HLOS stage 2, recursing around any DMA regions.
  When no DMA region overlaps, the range is only unmapped if DMA memory was
  registered or the device is secure.

  Original: 0x85719e90
**/
static int
hyp_manager_unmap_skip_dma (
  uint64_t  addr,
  uint64_t  size
  )
{
  boolean  bDmaOverlap;
  int      status;

  if ((addr + size) < addr) {
    return E_INVALID_ARG;
  }

  bDmaOverlap = FALSE;
  status      = E_SUCCESS;
  {
    UINT32  i;

    for (i = 0; i < ImgParams.MemoryRegionsCount; i++) {
      if ((ImgParams.MemoryRegions[i].Flags & HYP_MANAGER_REGION_FLAG_DMA) != 0) {
        uint64_t  reg_addr;
        uint64_t  reg_size;

        reg_addr = ImgParams.MemoryRegions[i].EfiMemory.PhysicalStart;
        reg_size = ImgParams.MemoryRegions[i].EfiMemory.NumberOfPages << HYP_MANAGER_EFI_PAGE_SHIFT;
        if ((reg_addr + reg_size) < reg_addr) {
          return E_INVALID_ARG;
        }

        if ((reg_addr < (addr + size)) && ((reg_addr + reg_size) > addr)) {
          if (reg_addr > addr) {
            status = hyp_manager_unmap_skip_dma (addr, reg_addr - addr);
          }

          //
          // As in stock, the tail is passed as (start, end) rather than
          // (start, size).
          //
          if ((reg_addr + reg_size) < (addr + size)) {
            status = hyp_manager_unmap_skip_dma (reg_addr + reg_size, addr + size);
          }

          bDmaOverlap = TRUE;
        }
      }
    }
  }

  if (!bDmaOverlap && ((bDmaMemoryMapped & 1) || !bIsNonSecureDevice)) {
    status = VMUnmap_NoCommit (AC_VM_HLOS, addr, size);
  }

  return status;
}

/**
  Build the memory map handed to the image (MDP doorbell, hypervisor, page
  tables, secure-kernel reserved ranges, DDR) and unmap DDR from HLOS.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_prepare_ns_mem (
  void
  )
{
  int            status;
  uint32_t       region_count;
  memory_region  *ddr_region;

  status  = hyp_manager_add_region (hyp_mdp_db_start, hyp_mdp_db_len, HYP_MANAGER_REGION_FLAG_MDP_DB);
  status |= hyp_manager_add_region (HYP_MANAGER_HYP_REGION_BASE, HYP_MANAGER_HYP_REGION_SIZE, HYP_MANAGER_REGION_FLAG_HYP);
  status |= hyp_manager_add_region (g_hyp_pt_addr, g_hyp_pt_space_size, HYP_MANAGER_REGION_FLAG_HYP);
 #if QHYP_SDM855
  status |= hyp_manager_add_region (hyp_PILregion_base_address_phys, hyp_PILregion_address_space_size, HYP_MANAGER_REGION_FLAG_SK_MAP);
  status |= hyp_manager_add_region (hyp_mpss_efs_start, hyp_mpss_efs_len, HYP_MANAGER_REGION_FLAG_SK_MAP);
 #else
  {
    uint32  i;

    for (i = 0; i < hyp_num_sk_map_reserved_ranges; i++) {
      status |= hyp_manager_add_region (
                  hyp_sk_map_reserved_ranges[i][0],
                  hyp_sk_map_reserved_ranges[i][1],
                  HYP_MANAGER_REGION_FLAG_SK_MAP
                  );
    }
  }
 #endif

  region_count = 0;
  ddr_region   = hyp_get_available_regions (&region_count);
  if (ddr_region != NULL) {
    uint32  i;

    for (i = 0; i < region_count; i++) {
      if ((ddr_region[i].address != 0) && (ddr_region[i].length != 0)) {
        int  add_status;

        add_status = hyp_manager_add_region (ddr_region[i].address, ddr_region[i].length, HYP_MANAGER_REGION_FLAG_DDR);
        if (add_status != E_SUCCESS) {
          return status | add_status;
        }

        hyp_manager_unmap_skip_dma (ddr_region[i].address, ddr_region[i].length);
      }
    }
  }

  VMCommitMappings (AC_VM_HLOS);

  return status;
}

/**
  Fill in IMG_ENTRY_PARAMS: version, image data, XSDT, and the CSRT-derived
  access control config, then prepare the non-secure memory map.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_entry_params (
  SMC_PARAMETERS_LAUNCH  *launch
  )
{
  uint32            status;
  uint32            i;
  XSDT_INFORMATION  *xsdt_info;

  ImgParams.MajorVersion                 = launch->Header.MajorVersion;
  ImgParams.MinorVersion                 = launch->Header.MinorVersion;
  ImgParams.TableSize                    = sizeof (IMG_ENTRY_PARAMS);
  ImgParams.NumberOfConfigurationEntries = 1;
  ImgParams.ImgDataSize                  = launch->ImgDataSize;
  ImgParams.ImgDataPtr                   = launch->ImgDataBase;
  ImgParams.ConfigFlags                  = bIsNonSecureDevice ? HYP_MANAGER_CONFIG_FLAG_NON_SECURE : 0;

  status = hyp_get_xsdt_table_info (&xsdt_info);
  if (status != E_SUCCESS) {
    return status;
  }

  ImgParams.ConfigurationTable = (XSDT_ACPI_TABLE *)xsdt_info->BaseAddress;

  for (i = 0; i < xsdt_info->number_of_tables; i++) {
    ACPI_SOCD_CSRT_TABLE  *csrt_info;

    csrt_info = (ACPI_SOCD_CSRT_TABLE *)ImgParams.ConfigurationTable->description_header[i];
    if (csrt_info->CsrtHeader.Signature == HYP_MANAGER_CSRT_SIGNATURE) {
      status = AddToAcpi_ACConfigNodes_CSRT (csrt_info);
      if (status != E_SUCCESS) {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_entry_params: AddToAcpi_ACConfigNodes_CSRT failed: 0x%x\n", status);
      }

      break;
    }
  }

  if (i >= xsdt_info->number_of_tables) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_entry_params: CSRT table not found in XSDT\n");
    return E_NOT_FOUND;
  }

  if (status == E_SUCCESS) {
    status = hyp_manager_prepare_ns_mem ();
    if (status != E_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_entry_params: hyp_manager_prepare_ns_mem failed\n");
    }
  }

  return status;
}

/**
  Ask TZ to route the stage 2 fault interrupt to the launched image.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_transfer_s2fault_interrupt (
  void
  )
{
  return hyp_make_smc (HYP_MANAGER_TRANSFER_S2FAULT_SMC_ID, 0, 0, 1, 1);
}

/**
  TRUE if [base, base + size) lies inside one region already mapped into EL2.

  Original: 0x85719da0
**/
static boolean
hyp_manager_validate_region (
  uint64_t  base,
  uint64_t  size
  )
{
  uint64_t  endaddr;

  if (size > (HYP_MANAGER_UINT64_MAX - base)) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_validate_region: overflow\n");
    return FALSE;
  }

  endaddr = base + size;
  {
    hyp_memory_node_t  *node;

    for (node = hyp_memory_root; node != NULL; node = node->next) {
      if ((node->address <= base) && (endaddr <= (node->address + node->size))) {
        return TRUE;
      }
    }
  }

  hyp_log (HYP_LOG_ERROR, "hyp_manager_validate_region: Failed region not mapped\n");

  return FALSE;
}

/**
  HYP_IMG_AUTHENTICATE: map the image and TZ app data into EL2 and have the
  TZ app authenticate them.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_handle_auth (
  SMC_PARAMETERS_AUTHENTICATE  *auth
  )
{
  int  status;

  if (  !hyp_manager_validate_region (auth->ImageBase, auth->ImageSize)
     && (hyp_manager_map_memory_hlos_to_el2 (auth->ImageBase, auth->ImageSize, VM_PERM_RW) != E_SUCCESS))
  {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_auth: Launch Image not fully mapped in EL2\n");
    return E_OUT_OF_RANGE;
  }

  if (  !hyp_manager_validate_region (auth->TzAppDataBase, auth->TzAppDataSize)
     && (hyp_manager_map_memory_hlos_to_el2 (auth->TzAppDataBase, auth->TzAppDataSize, VM_PERM_RW) != E_SUCCESS))
  {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_auth: TzAppData not fully mapped in EL2\n");
    return E_OUT_OF_RANGE;
  }

  if (hyp_query_tz_busy () == HYP_MANAGER_TZ_BUSY) {
    return E_BUSY;
  }

  status = hyp_manager_tzapp_send ((SMC_PARAMETERS *)auth, HYP_IMG_AUTHENTICATE, NULL);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_auth: hyp_manager_tzapp_send failed\n");
  }

  return status;
}

#if !QHYP_SDM855

/**
  Map the DCC SRAM and config regions to HLOS (non-secure devices).
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_assign_dcc_to_hlos (
  void
  )
{
  int  status;

  {
    //
    // As in stock, eShareability and eMemAttributes are never set: they hold
    // whatever the stack held before.
    //
    ACMapAttributesType  vmAttribs;

    vmAttribs.uPermissions = VM_PERM_RW;
    vmAttribs.uInputAddr   = hyp_dcc_sram_base;
    vmAttribs.uOutputAddr  = hyp_dcc_sram_base;
    vmAttribs.uSize        = hyp_dcc_sram_size;
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Mapping dcc SRAM region to HLOS.....\n");
    status = ACMapIoRange (AC_VM_HLOS, &vmAttribs, 1u);
    if (status != AC_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Failure mapping DCC SRAM region to HLOS.\n");
      return E_FAILURE;
    }

    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Successfully mapped DCC  SRAM region to HLOS.\n");

    vmAttribs.uPermissions = VM_PERM_RW;
    vmAttribs.uInputAddr   = hyp_dcc_config_base;
    vmAttribs.uOutputAddr  = hyp_dcc_config_base;
    vmAttribs.uSize        = hyp_dcc_config_size;
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Mapping dcc config region to HLOS.....\n");
    status = ACMapIoRange (AC_VM_HLOS, &vmAttribs, 1u);
    if (status != AC_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Failure mapping DCC config region to HLOS.\n");
      return E_FAILURE;
    }

    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Successfully mapped DCC config region to HLOS.\n");
  }

  return E_SUCCESS;
}

#endif

/**
  HYP_IMG_LAUNCH: have the TZ app launch the authenticated image, configure
  the SoC, build the entry parameters and jump to the image at EL2.
  Only returns on failure.
  Inlined into hyp_image_manager in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_manager_handle_launch (
  SMC_PARAMETERS_LAUNCH  *launch
  )
{
  int     status;
  UINT64  entryAddr;
  uint8   *hyp_cpu_boot_state_array;

  entryAddr                = 0;
  hyp_cpu_boot_state_array = hyp_cpu_boot_state;

  if (  !hyp_manager_validate_region (launch->ImageBase, launch->ImageSize)
     && (hyp_manager_map_memory_hlos_to_el2 (launch->ImageBase, launch->ImageSize, VM_PERM_RW) != E_SUCCESS))
  {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: Launch Image not fully mapped in EL2\n");
    return E_OUT_OF_RANGE;
  }

  if (  !hyp_manager_validate_region (launch->ImgDataBase, launch->ImgDataSize)
     && (hyp_manager_map_memory_hlos_to_el2 (launch->ImgDataBase, launch->ImgDataSize, VM_PERM_RW) != E_SUCCESS))
  {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: SecLaunchData not fully mapped in EL2\n");
    return E_OUT_OF_RANGE;
  }

  if (hyp_query_tz_busy () == HYP_MANAGER_TZ_BUSY) {
    return E_BUSY;
  }

  status = hyp_manager_tzapp_send ((SMC_PARAMETERS *)launch, HYP_IMG_LAUNCH, &entryAddr);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: hyp_manager_tzapp_send failed\n");
    return status;
  }

  status = hyp_image_soc_config ();
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: hyp_image_soc_config failed\n");
    return status;
  }

 #if !QHYP_SDM855
  if (bIsNonSecureDevice) {
    status = hyp_manager_assign_dcc_to_hlos ();
    if (status != E_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: dcc assign to HLOS failed.\n");
      return status;
    }
  }

 #endif
  status = hyp_manager_entry_params (launch);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: hyp_manager_entry_params failed\n");
    return status;
  }

  //
  // As in stock, the result is ignored.
  //
  hyp_transfer_s2fault_interrupt ();

  if (!bSHMBridgeHypEnabled) {
    tzbsp_smc_rsp_t  smc_rsp;

    hyp_enable_shm_bridge (&smc_rsp);

    if (!bSHMBridgeHypEnabled) {
      status = E_FAILURE;
      hyp_log (HYP_LOG_ERROR, "hyp_manager_tzapp_send: hyp_enable_shm_bridge status 0x%x\n", status);

      return status;
    }
  }

  {
    int  i;

    for (i = 1; i < HYP_MANAGER_NUM_CPUS; i++) {
      if (hyp_cpu_boot_state_array[i] == 1) {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_launch: cores in addition to 0 active\n");
        return E_FAILURE;
      }
    }
  }

  hyp_log (HYP_LOG_HIGH, "hyp_manager_handle_launch: Jumping to Image:0x%x", entryAddr);
  hyp_log (HYP_LOG_HIGH, "hyp_manager_handle_launch: Address of params:0x%x", (uint32)(uintnt)&ImgParams);
  hyp_int_disable_all ();

  //
  // Stock passes stale x2/x3 (don't-care) as the 2nd/3rd image arguments.
  //
  hyp_execute_image ((uint64)entryAddr, (uint64)&ImgParams, 0, 0);
  HYP_LOGN (HYP_LOG_FATAL, "Secure Launch should never return!");

  return status;
}

/**
  HYP_IMG_* SMC dispatcher. The parameter page is borrowed from HLOS for the
  duration of the call.

  Original: 0x85719100
**/
int
hyp_image_manager (
  SMC_PARAMETERS     *smcParams,
  IMG_LAUNCH_ACTION  action
  )
{
  static uint32_t  gHypManagerState;  /* 0x858a3744 HYP_ZI */
  int              status;

  hyp_log (HYP_LOG_HIGH, "hyp_manager_launch: smcParams:0x%lx action:0x%x", smcParams, action);

  if (hyp_secure_launch_enabled != 1) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_launch: hyp_secure_launch_enabled=0 in devcfg");
    return E_NOT_SUPPORTED;
  }

  status = hyp_manager_map_memory_hlos_to_el2 ((uint64_t)smcParams, HYP_MANAGER_SMC_PARAMS_SIZE, VM_PERM_RW);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_handle_map_memory: Failed to map structure to EL2\n");
    return status;
  }

 #if !QHYP_SDM855
  status = hyp_manager_get_version (smcParams);
 #endif
  if (action == HYP_IMG_VERSION) {
 #if QHYP_SDM855
    status = hyp_manager_get_version (smcParams);
 #endif
    gHypManagerState |= HYP_MANAGER_STATE_VERSION;
    goto Exit;
  }

  status = hyp_manager_validate_params (smcParams);
  if (status != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_manager_launch: hyp_manager_validate_params failed\n");
    goto Exit;
  }

  if (ImgParams.MemoryRegions == NULL) {
    status = hyp_manager_init_memory_regions ();
    if (status != E_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "hyp_manager_launch: hyp_manager_init_memory_regions failed\n");
      goto Exit;
    }
  }

  switch (action) {
    case HYP_IMG_AUTHENTICATE:
      status = hyp_manager_handle_auth (&smcParams->Authenticate);
      if (status == E_SUCCESS) {
        gHypManagerState |= HYP_MANAGER_STATE_AUTHED;
      }

      break;

    case HYP_IMG_MAP_MEMORY:
      status = hyp_manager_handle_map_memory (&smcParams->MapMemory);
      if (status == E_SUCCESS) {
        gHypManagerState |= HYP_MANAGER_STATE_MAPPED;
      }

      break;

    case HYP_IMG_LAUNCH:
      if ((gHypManagerState & HYP_MANAGER_STATE_AUTHED) != 0) {
        status = hyp_manager_handle_launch (&smcParams->Launch);
        if (status != E_SUCCESS) {
          hyp_manager_cancel_launch ();
          gHypManagerState = 0;
        }
      } else {
        hyp_log (HYP_LOG_ERROR, "hyp_manager_launch: invalid request\n");
        status = E_NOT_SUPPORTED;
      }

      break;

    case HYP_IMG_CANCEL:
      hyp_manager_cancel_launch ();
      gHypManagerState = 0;
      status           = E_SUCCESS;
      break;

    default:
      hyp_log (HYP_LOG_ERROR, "hyp_manager_launch: invalid request\n");
      status = E_NOT_SUPPORTED;
      break;
  }

Exit:
  hyp_manager_map_memory_el2_to_hlos ((uint64_t)smcParams, HYP_MANAGER_SMC_PARAMS_SIZE);
  hyp_log (HYP_LOG_HIGH, "hyp_manager_launch: status:0x%x", status);

  return status;
}
