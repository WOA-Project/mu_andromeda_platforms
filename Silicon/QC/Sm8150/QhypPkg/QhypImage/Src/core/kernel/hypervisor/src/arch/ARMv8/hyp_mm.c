/** @file
  QHYP port of core/kernel/hypervisor/src/arch/ARMv8/hyp_mm.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor memory management: EL2 and HLOS stage 2 page table setup, devcfg
  driven memory ranges (DIAG, debug, OEM, uncached and protected ranges), HypX
  registration, secure MOR, and the cold / warm boot MMU initialization
  (hyp_mm_cold_init, hyp_mm_warm_init).

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define HYP_PAGE_MASK  0xFFFu

//
// Hypervisor image carve-out and SMEM.
//
#define HYP_MEM_BASE   0x85700000u
#define HYP_MEM_SIZE   0x600000u
#define HYP_SMEM_BASE  0x86000000u
#define HYP_SMEM_SIZE  0x200000u

#define DAL_SUCCESS  0

//
// hyp_make_smc calling convention.
//
#define HYP_SMC_AVMID_ANY  0x7FFFFFFFu
#define HYP_SMC_AARCH32    0u
#define HYP_SMC_AARCH64    1u
#define HYP_SMC_STD_CALL   0u
#define HYP_SMC_FAST_CALL  1u

//
// Secure state query (hyp_global_consts_init). Bits are active low.
//
#define TZ_INFO_GET_SECURE_STATE_ID        0x02000604u
#define TZ_INFO_GET_SECURE_STATE_PARAM_ID  0x80000000u
#define SECURE_STATE_MASK                  0x7Fu
#define SECURE_STATE_SECBOOT_ENABLED       0x01u
#define SECURE_STATE_DEBUG_DISABLED        0x04u
#define PSCI_VERSION_ID                    0x04000000u
#define PSCI_VERSION_PARAM_ID              0x80000000u

//
// Fusion platform test (hyp_global_consts_init): SDM855 also requires
// platform subtype 1.
//
#if QHYP_SDM855
#define HYP_PLATFORM_IS_FUSION(Plat)  (((Plat).fusion == 1) && ((Plat).subtype == 1))
#else
#define HYP_PLATFORM_IS_FUSION(Plat)  ((Plat).fusion == 1)
#endif

//
// Other fixed EL2 stage-1 mappings.
//
#define HYP_PT_ADDR_BITS       36
#define HYP_ALLOC_REGION_SIZE  0x80000u
#define HYP_SHM_HEAP_SIZE      0x10000u
#define HYP_DEVCFG_BASE        0x85CFD000u
#define HYP_DEVCFG_SIZE        0x3000u
#define HYP_DEVICE_MEM_BASE    0x20000u
#define HYP_DEVICE_MEM_SIZE    0x1CFE0000u

//
// HypX loading (DalConfigChkHypX). bHypXPropHandle holds one of these.
//
#define HYPX_VERSION_1_0         0x10000u
#define HYPX_PROP_HANDLE_OK      0xA11u
#define HYPX_ERR_VERSION         0xFA07u
#define HYPX_ERR_ENTRY_FPT       0xFA08u
#define HYPX_ERR_ENTRY_LEGACY    0xFA09u
#define HYPX_ERR_MAP_DATA        0xFA0Au
#define HYPX_ERR_MAP_CODE        0xFA0Bu
#define HYPX_ERR_INVALID_LAYOUT  0xFA0Cu
#define HYPX_ERR_DATA_ADDR       0xFA0Du
#define HYPX_ERR_SIZE            0xFA0Eu
#define HYPX_ERR_CODE_ADDR       0xFA0Fu
#define HYPX_ERR_PROP_HANDLE     0xFA11u

//
// SMEM usable RAM partition table (SMEM_USABLE_RAM_PARTITION_TABLE).
//
#define RAM_PART_MAGIC1                       0x9DA5E0A8u
#define RAM_PART_MAGIC2                       0xAF9EC4E2u
#define RAM_PART_VERSION_NO_AVAILABLE_LENGTH  1u
#define RAM_NUM_PART_ENTRIES                  32
#define RAM_PARTITION_SDRAM                   14
#define RAM_PARTITION_SYS_MEMORY              1

#if QHYP_SDM855

//
// check_region_overlap results.
//
#define REGION_OVERLAP_NONE    0u
#define REGION_OVERLAP_END     1u
#define REGION_OVERLAP_START   2u
#define REGION_OVERLAP_INSIDE  3u
#define REGION_OVERLAP_COVER   4u

#endif

//
// Dynamic stage-2 page table pool.
//
#define HYP_PT_DEFAULT_ADDR  0x83F00000u
#define HYP_PT_DEFAULT_SIZE  0x1800000u
#define HYP_PT_SPACE_PER_GB  0x800000ULL
#define HYP_PT_SPACE_EXTRA   0x100000ULL

//
// Data
//

/*
  SDM1000: no address (declared in the stock debug info, not placed in the
  image). SDM855: 0x85775cd0 HYP_RW, used by hyp_config_download_mode_backup.
*/
qhee_dload_dump_region_info_type_t  hyp_dump_info;

/* 0x8575a9b8 HYP_RW */
uint32  hyp_psci_version = 0xdeadd00d;

/* 0x8575a9bc HYP_RW */
uint32  hyp_secure_device_state = 0xffffffff;

/* 0x8575a9c0 HYP_RW */
uint32  hyp_enable_dvm = 1;

#if !QHYP_SDM855
/* 0x8575a9c4 HYP_RW */
uint32  hyp_enable_smc_log = 1;
#endif

/* 0x8575a9c8 HYP_RW */
const void  *hyp_log_base = hyp_log_area;

/* 0x8575a9d0 HYP_RW */
const void  *hyp_log_limit = hyp_alloc_region;

/* 0x8575a9d8 HYP_RW */
const void  *hyp_buff_region_base = hyp_alloc_region;

/* 0x8575a9e0 HYP_RW */
qhee_fpt_t  g_qhee_fpt;

/* 0x8575aae0 HYP_RW */
hypx_fpt_t  g_oem_fpt;

/* 0x85774ad0 HYP_RW */
boolean  bHlosRegionMappedinEl2;

#if !QHYP_SDM855

/* 0x85774ad4 HYP_RW */
uint32  hyp_dcc_config_base;

/* 0x85774ad8 HYP_RW */
uint32  hyp_dcc_config_size;

/* 0x85774adc HYP_RW */
uint32  hyp_dcc_sram_base;

/* 0x85774ae0 HYP_RW */
uint32  hyp_dcc_sram_size;

#endif

/* 0x85774ae8 HYP_RW */
uint64  g_hyp_pt_addr;

/* 0x85774af0 HYP_RW */
uint64  g_hyp_pt_space_size;

/* 0x85774af8 HYP_RW */
uint64  hypxSMC;

/* 0x85774b00 HYP_RW */
uint64  hypxdata;

/* 0x85774b08 HYP_RW */
uint64  hypxsz;

/* 0x858a2820 HYP_ZI */
uint32  hyp_secure_device_flag;

/* 0x858a2824 HYP_ZI */
uint32  hyp_debug_disble_fuse_flag;

/* 0x858a2828 HYP_ZI */
_Bool  hyp_is_fusion_device_flag;

/* 0x858a282c HYP_ZI */
uint32  hyp_secure_mor_enabled;

/* 0x858a2830 HYP_ZI */
uint32  hyp_secure_launch_enabled;

/* 0x858a2834 HYP_ZI */
uint32  hyp_mdp_db_start;

/* 0x858a2838 HYP_ZI */
uint32  hyp_mdp_db_len;

#if QHYP_SDM855

/* 0x858a283c HYP_ZI (SDM855) */
uint32  hyp_mpss_efs_start;

/* 0x858a2840 HYP_ZI (SDM855) */
uint32  hyp_mpss_efs_len;

#endif

/* 0x858a2840 HYP_ZI */
uint64  hyp_secure_dcc_enabled;

/* 0x858a2848 HYP_ZI */
uint32  g_hyp_tph_debug_loading;

/* 0x858a284c HYP_ZI */
uint32  hyp_clean_evict_SWA_flag;

/* 0x858a2850 HYP_ZI */
uint32  hyp_num_protected_ranges;

/* 0x858a2854 HYP_ZI */
uint32  hyp_protected_ranges[16][2];

/* 0x858a28d4 HYP_ZI */
uint32  hyp_num_uncached_ranges;

/* 0x858a28d8 HYP_ZI */
uint32  hyp_uncached_ranges[16][2];

#if QHYP_SDM855

/* 0x858a28dc HYP_ZI (SDM855) */
uint32  hyp_PILregion_base_address_phys;

/* 0x858a28e0 HYP_ZI (SDM855) */
uint32  hyp_PILregion_address_space_size;

#else

/* 0x858a2958 HYP_ZI */
uint32  hyp_map_debug_ranges_flag;

/* 0x858a295c HYP_ZI */
uint32  hyp_num_debug_ranges;

/* 0x858a2960 HYP_ZI */
uint32  hyp_debug_ranges[16][2];

#endif

/* 0x858a29e0 HYP_ZI */
uint32  hyp_fusion_plat_types_count;

/* 0x858a29e4 HYP_ZI */
uint32  hyp_fusion_remap_regions_table[4][2];

#if !QHYP_SDM855

/* 0x858a2a04 HYP_ZI */
uint32  hyp_num_sk_map_reserved_ranges;

/* 0x858a2a08 HYP_ZI */
uint32  hyp_sk_map_reserved_ranges[8][2];

/* 0x858a2a48 HYP_ZI */
uint32  hyp_num_socdata_exclude_range;

/* 0x858a2a4c HYP_ZI */
uint32  hyp_socdata_exclude_range[3][2];

#endif

/* 0x858a2a64 HYP_ZI */
uint32  hyp_safe_eco_swa;

/* 0x858a2a68 HYP_ZI */
uint32  hyp_ipa_based_safe_eco_swa;

/* 0x858a2a6c HYP_ZI */
uint32  hyp_tz_reserved_start;

/* 0x858a2a70 HYP_ZI */
uint32  hyp_tz_reserved_len;

/* 0x858a2a78 HYP_ZI */
int64  g_hyp_pt_offset;

/* 0x858a2a80 HYP_ZI */
boolean  bHypColdBootComplete;

/* 0x858a2a88 HYP_ZI */
hypxSMCHandler  hypxcallback;

/* 0x858a2a90 HYP_ZI */
void  *hypxentry;

/* 0x858a2a98 HYP_ZI */
hypxTVMHandler  hypxTrapHandler;

/* 0x858a2aa0 HYP_ZI */
hypxPFHandler  hypx_perm_fault_handler;

/* 0x858a2aa8 HYP_ZI */
uint32  hypx_version;

/* 0x858a2aac HYP_ZI */
static uint32  bHypXPropHandle;

/* 0x858a2ab0 HYP_ZI */
static DevCfgMemAddr  ghPropHypX[2];

/* 0x858a2ac0 HYP_ZI */
static DALSYSPropertyVar  PropVarHypX;

/* 0x858a2ad0 HYP_ZI */
static uint32  ddrpartcount;

/* 0x858a2ad8 HYP_ZI */
static struct ram_part_export_table_entry  ramptable[RAM_NUM_PART_ENTRIES + 1];

#if QHYP_SDM855

/*
  SDM855 0x858a5c10 HYP_ZI: Spectre-BHB (CVE-2022-23960) branch history loop
  count per CPU, 0 until hyp_spectre_bhb_init has run on that CPU. Read by
  the lower EL synchronous exception entries (SPECTRE_BHB_LOOP).
*/
uint8  hyp_spectre_bhb_loop_count[QHYP_MAX_CPUS];

#endif

//
// Data without debug information (types and values recovered from the image)
//

//
// Code
//

/**
  Remove the hypervisor carve-out from the HLOS stage 2.

  Original: 0x85712048
**/
int
unmap_Hyp_from_HLOS_S2 (
  void
  )
{
  IxErrnoType  status;

  status = VMUnmap (AC_VM_HLOS, HYP_MEM_BASE, HYP_MEM_SIZE);
  if (status) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to unmap Hypervisor from HLOS Stage 2");
  }

  return status;
}

/**
  Share the hypervisor and TZ diagnostic log buffers with HLOS.

  The hypervisor log (8 KB at hyp_log_base) is moved from the hypervisor VM to
  HLOS read-only and to the hypervisor read-write, both uncached. The TZ diag
  region (12 KB, address read from IMEM at 0x146BF720) is mapped read-only
  into the HLOS SMMU stage 2.

  Failures are logged and ignored.

  @retval 0  Always.

  Original: 0x8571208c
**/
int
map_DIAG_Regions_to_HLOS_S2 (
  void
  )
{
  ACDestinationVmAndMemAttrType  dest_list[2];
  ACVirtualMachineId             src_list;
  ACMapAddrType                  map_attr;
  ACMapAttributesType            ac_map_attr;
  uint32                         tz_diag_addr;

  src_list = AC_VM_HYP;

  dest_list[0].eDestinationVm = AC_VM_HLOS;
  dest_list[0].uPermissions   = VM_PERM_R;
  dest_list[0].eShareability  = AC_MEMORY_SHAREABLE_NONE;
  dest_list[0].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  dest_list[0].ctx            = 0;
  dest_list[0].uCtxSize       = 0;

  //
  // Fix: the decompiled port only declared dest_list[0] while passing two
  // entries, so the second destination came from whatever followed it on
  // the stack. Stock fills it as below.
  //
  dest_list[1].eDestinationVm = AC_VM_HYP;
  dest_list[1].uPermissions   = VM_PERM_RW;
  dest_list[1].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dest_list[1].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  dest_list[1].ctx            = 0;
  dest_list[1].uCtxSize       = 0;

  map_attr.uInputAddr  = (uint64)hyp_log_base;
  map_attr.uOutputAddr = (uint64)hyp_log_base;
  map_attr.uSize       = 0x2000;
  if (ACMapMemoryRangeExt (dest_list, 2u, &src_list, 1u, &map_attr, 1u)) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map Hypervisor DIAG to HLOS PT");
  }

  tz_diag_addr = (*(volatile uint32 *)0x146BF720ULL);

  ac_map_attr.uSize          = 0x3000;
  ac_map_attr.uInputAddr     = tz_diag_addr;
  ac_map_attr.uOutputAddr    = tz_diag_addr;
  ac_map_attr.uPermissions   = VM_PERM_R;
  ac_map_attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
  ac_map_attr.eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  if (ACSmmuMapIoRange (AC_VM_HLOS, &ac_map_attr, 1u)) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map TZ DIAG region to HLOS PT");
  }

  return 0;
}

/**
  Create the EL2 stage-1 table (AC_VM_HYP), map the hypervisor image, page
  table pool, DIAG log, allocation and SHM bridge regions, devcfg and the
  device range, then enable it.

  Original: 0x85712198
**/
void
initHypPT (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
  VMPageTableAttr_t  pageTableAttr;
  IxErrnoType        ret;
  VMMapAttr_t        vm_map_attr;
  HMM_attr_t         map_attr;

  pageTableAttr.inputBitSize  = HYP_PT_ADDR_BITS;
  pageTableAttr.outputBitSize = HYP_PT_ADDR_BITS;

  ret = VMCreate (AC_VM_HYP, 0, &pageTableAttr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to create AC_VM_HYP VM");
  }

  //
  // Code: from the carve-out base up to the data section.
  //
  map_attr.va   = HYP_MEM_BASE;
  map_attr.pa   = HYP_MEM_BASE;
  map_attr.size = image_data_start_addr - HYP_MEM_BASE;
  map_attr.perm = VM_PERM_RX;
  ret           = HMM_Map (&map_attr, FALSE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map hyp code");
  }

  map_attr.va   = image_data_start_addr;
  map_attr.pa   = image_data_start_addr;
  map_attr.size = image_data_end_addr - image_data_start_addr;
  map_attr.perm = VM_PERM_RW;
  ret           = HMM_Map (&map_attr, FALSE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map hyp data");
  }

  vm_map_attr.inputAddr  = hypPTPhysAddrStartGet ();
  vm_map_attr.outputAddr = hypPTPhysAddrStartGet ();
  vm_map_attr.size       = g_hyp_pt_space_size;
  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
  ret                    = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map page table memory");
  }

  vm_map_attr.inputAddr  = (uint64_t)hyp_log_base;
  vm_map_attr.outputAddr = (uint64_t)hyp_log_base;
  vm_map_attr.size       = (uint64_t)hyp_log_limit - (uint64_t)hyp_log_base;
  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  ret                    = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map DIAG memory range");
  }

  vm_map_attr.inputAddr  = (uint64_t)hyp_buff_region_base;
  vm_map_attr.outputAddr = (uint64_t)hyp_buff_region_base;
  vm_map_attr.size       = HYP_ALLOC_REGION_SIZE;
  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  ret                    = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map hyp allocate region during cold boot");
  }

  vm_map_attr.inputAddr  = (uint64_t)hyp_shm_heap_base;
  vm_map_attr.outputAddr = (uint64_t)hyp_shm_heap_base;
  vm_map_attr.size       = HYP_SHM_HEAP_SIZE;
  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  ret                    = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map hyp shared memory bridge region");
  }

 #if QHYP_SDM855
  //
  // SDM855 enables the table before mapping devcfg and the device range.
  //
  ret = VMSetTranslationStatus (AC_VM_HYP, TRUE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to enable AC_VM_HYP");
  }

 #endif
  map_attr.va   = HYP_DEVCFG_BASE;
  map_attr.pa   = HYP_DEVCFG_BASE;
  map_attr.size = HYP_DEVCFG_SIZE;
  map_attr.perm = VM_PERM_R;
  ret           = HMM_Map (&map_attr, FALSE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map Dev Cfg region");
  }

  vm_map_attr.inputAddr  = HYP_DEVICE_MEM_BASE;
  vm_map_attr.outputAddr = HYP_DEVICE_MEM_BASE;
  vm_map_attr.size       = HYP_DEVICE_MEM_SIZE;
  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_DEVICE_nGnRE;
  ret                    = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map device memory range");
  }

 #if !QHYP_SDM855
  ret = VMSetTranslationStatus (AC_VM_HYP, TRUE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to enable AC_VM_HYP");
  }

 #endif
}

/**
  Map a range into the EL2 stage-1 table, write-back cacheable and inner
  shareable.

  Original: 0x85712454. Also inlined into initHypPT and DalConfigChkHypX in stock.
**/
__attribute__ ((always_inline)) IxErrnoType
HMM_Map (
  const HMM_attr_t  *p_map_attr,
  int               check_disabled
  )
{
  VMMapAttr_t  mapAttr;

  mapAttr.inputAddr  = p_map_attr->va;
  mapAttr.outputAddr = p_map_attr->pa;
  mapAttr.size       = p_map_attr->size;
  mapAttr.perm       = p_map_attr->perm;
  mapAttr.shareAttr  = VM_SHARE_INNER;
  mapAttr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;

  return VMMap (AC_VM_HYP, &mapAttr);
}

/**
  Physical base of the dynamic stage-2 page table pool.

  Original: 0x857124c0. Also inlined into isHypMemory in stock.
**/
__attribute__ ((always_inline)) uint64
hypPTPhysAddrStartGet (
  void
  )
{
  return g_hyp_pt_offset + g_hyp_pt_addr;
}

/**
  HypX 1.0 callback: the secure device state (hyp_secure_device_state).

  Original: 0x857124d8
**/
uint32
hypx_get_secure_state (
  void
  )
{
  return hyp_secure_device_state;
}

/**
  HypX 1.0 callback: map (or unmap) a range in the EL2 stage-1 table as
  read-write, non-cacheable, inner-shareable memory.

  Original: 0x857124e4
**/
int
hypx_map_memory_el2 (
  uint64   ipa,
  uint64   size,
  boolean  map
  )
{
  VMMapAttr_t  mapAttr;

  mapAttr.inputAddr  = ipa;
  mapAttr.outputAddr = ipa;
  mapAttr.size       = size;
  mapAttr.perm       = VM_PERM_RW;
  mapAttr.shareAttr  = VM_SHARE_INNER;
  mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;

  if (map) {
    return VMMap (AC_VM_HYP, &mapAttr);
  } else {
    return VMUnmap (AC_VM_HYP, ipa, size);
  }
}

/**
  Load the OEM HypX extension described by the "HypX" devcfg properties:
  map its code and data at EL2, then call its entry point, through the
  function pointer tables for HypX 1.0 and later or the legacy interface
  otherwise.

  bHypXPropHandle keeps the result: HYPX_PROP_HANDLE_OK once the property
  handle is open, or the HYPX_ERR_* code of the failing step.

  @return 0 on success, 1 on failure.

  Original: 0x85712568
**/
int
DalConfigChkHypX (
  void
  )
{
  HMM_attr_t       map_attr;
  hypxEntryHandle  hypx_entry;
  uint64           hypx_ret;

  if (bHypXPropHandle == 0) {
    if (DALSYS_GetDALPropertyHandleStrEx ("HypX", ghPropHypX, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
      bHypXPropHandle = HYPX_ERR_PROP_HANDLE;
      return 1;
    }

    bHypXPropHandle = HYPX_PROP_HANDLE_OK;
  }

  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXVersion", 0, &PropVarHypX) != DAL_SUCCESS) {
    hypx_version = 0;
  } else {
    hypx_version = PropVarHypX.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXCodeAddr", 0, &PropVarHypX) != DAL_SUCCESS) {
    bHypXPropHandle = HYPX_ERR_CODE_ADDR;
    return 1;
  }

  hypxentry = PropVarHypX.Val.pbVal;

  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXSize", 0, &PropVarHypX) != DAL_SUCCESS) {
    bHypXPropHandle = HYPX_ERR_SIZE;
    return 1;
  }

  hypxsz = (uint64)PropVarHypX.Val.pbVal;

  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXDataAddr", 0, &PropVarHypX) != DAL_SUCCESS) {
    bHypXPropHandle = HYPX_ERR_DATA_ADDR;
    return 1;
  }

  hypxdata = (uint64)PropVarHypX.Val.pbVal;

  if ((hypxdata == 0) || (hypxentry == NULL) || (hypxsz == 0)) {
    bHypXPropHandle = HYPX_ERR_INVALID_LAYOUT;
    return 1;
  }

  //
  // Code runs from the entry point up to the data section.
  //
  map_attr.va   = (uint64_t)hypxentry;
  map_attr.pa   = (uint64_t)hypxentry;
  map_attr.size = hypxdata - (uint64_t)hypxentry;
  map_attr.perm = VM_PERM_RX;
  if (HMM_Map (&map_attr, FALSE) != E_SUCCESS) {
    bHypXPropHandle = HYPX_ERR_MAP_CODE;
    return 1;
  }

  map_attr.va   = hypxdata;
  map_attr.pa   = hypxdata;
  map_attr.size = (uint64_t)hypxentry + hypxsz - hypxdata;
  map_attr.perm = VM_PERM_RW;
  if (HMM_Map (&map_attr, FALSE) != E_SUCCESS) {
    bHypXPropHandle = HYPX_ERR_MAP_DATA;
    return 1;
  }

  if (hypx_version == 0) {
    hypx_entry = (hypxEntryHandle)hypxentry;
    hypx_ret   = hypx_entry (
                   ACHlosMapMemoryRange,
                   Hypx_log_fatal_wrapper,
                   Hypx_read_write_reg,
                   &hypxSMC,
                   &hypxcallback,
                   &hypxTrapHandler
                   );

    if (hypx_ret != 0) {
      hypxSMC         = 0;
      hypxcallback    = NULL;
      bHypXPropHandle = HYPX_ERR_ENTRY_LEGACY;

      return 1;
    }

    if (map_HLOS_for_Hypx () != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_FATAL, "Failed to map HLOS for HypX");
    }
  } else {
    if (hypx_version < HYPX_VERSION_1_0) {
      bHypXPropHandle = HYPX_ERR_VERSION;
      return 1;
    }

    g_qhee_fpt.fpt_v1_0.hypx_el2_map_func       = hypx_map_memory_el2;
    g_qhee_fpt.fpt_v1_0.hypx_lock_region_func   = ACLockRegion;
    g_qhee_fpt.fpt_v1_0.hypx_unlock_region_func = ACUnlockRegion;
    g_qhee_fpt.fpt_v1_0.hypx_log_func           = Hypx_log_func_wrapper;
    g_qhee_fpt.fpt_v1_0.hypx_error_fatal_func   = Hypx_log_fatal_wrapper;
    g_qhee_fpt.fpt_v1_0.hypx_get_secstate_func  = hypx_get_secure_state;

    if (((hypxEntryHandleFPT)hypxentry)(hypx_version, &hypxSMC, &g_qhee_fpt, &g_oem_fpt) != 0) {
      hypxSMC         = 0;
      hypxcallback    = NULL;
      bHypXPropHandle = HYPX_ERR_ENTRY_FPT;

      return 1;
    }

    hypxcallback = g_oem_fpt.fpt_v1_0.hypx_smc_callback;
  }

  HYP_LOGN (HYP_LOG_ERROR, "~~~~~HYPX REGISTRATION SUCCESS~~~~~");
  return 0;
}

/**
  Map every HLOS DDR partition into the EL2 stage-1 table for HypX.

  Original: 0x8571288c
**/
IxErrnoType
map_HLOS_for_Hypx (
  void
  )
{
 #if QHYP_SDM855
  ram_part_export_table_entry  ddrMapTable[RAM_NUM_PART_ENTRIES + 1];
  uint32                       ramPartCount;
  IxErrnoType                  result;
  uint32                       part;
  int32                        region;
  uint32                       idx;
  uint32                       vm;
  ACTZSubsysSecChannel         *channel;
  boolean                      hlos_only;
  uint32                       aop_regions_count;
  hyp_memprot_ipa_info_t       *aop_regions;
  hyp_memprot_ipa_info_t       aop_region;
  VMMapAttr_t                  attr;

  //
  // SDM855 has no get_HLOS_ddrMap: each partition is trimmed of the regions
  // HLOS may not reach and then mapped in the same pass. Partitions split by
  // an exclusion are appended and reached later in the loop.
  //
  memset (ddrMapTable, 0, sizeof (ddrMapTable));
  aop_regions       = NULL;
  aop_regions_count = 0;
  ramPartCount      = 0;
  aop_accesscontrol_get_regions (&aop_regions, &aop_regions_count);

  result = hypGetRamPartitionTable (ddrMapTable, ARRAY_SIZE (ddrMapTable), &ramPartCount);
  if (result != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "Failed to get ram partition for hypx");
    return result;
  }

  for (part = 0; part < ramPartCount; part++) {
    result = hypExcludeRegionFromRamPartition (HYP_MEM_BASE, HYP_MEM_SIZE, part, ddrMapTable, ARRAY_SIZE (ddrMapTable), &ramPartCount);
    if (result != E_SUCCESS) {
      return result;
    }

    for (region = (int32)uUnmapRegionsCount - 1; region >= 0; region--) {
      result = hypExcludeRegionFromRamPartition (
                 unmapRegions[region].uMemoryStart,
                 (uint32)unmapRegions[region].uMemorySize,
                 part,
                 ddrMapTable,
                 ARRAY_SIZE (ddrMapTable),
                 &ramPartCount
                 );
      if (result != E_SUCCESS) {
        return result;
      }
    }

    result = hypExcludeRegionFromRamPartition (
               g_hyp_pt_offset + g_hyp_pt_addr,
               g_hyp_pt_space_size,
               part,
               ddrMapTable,
               ARRAY_SIZE (ddrMapTable),
               &ramPartCount
               );
    if (result != E_SUCCESS) {
      return result;
    }

    for (idx = 0; idx < aop_regions_count; idx++) {
      //
      // The AOP list is not guaranteed to be aligned.
      //
      __builtin_memcpy (&aop_region, &aop_regions[idx], sizeof (aop_region));
      result = hypExcludeRegionFromRamPartition (
                 aop_region.IPAaddr,
                 (uint32)aop_region.IPAsize,
                 part,
                 ddrMapTable,
                 ARRAY_SIZE (ddrMapTable),
                 &ramPartCount
                 );
      if (result != E_SUCCESS) {
        return result;
      }
    }

    for (idx = 0; idx < ACTZSecChannelLength; idx++) {
      channel = &ACTZSecChannels[idx];

      //
      // A channel some SMMU VM can write to stays visible to HLOS.
      //
      hlos_only = TRUE;

      for (vm = 0; vm < channel->dstVMCnt; vm++) {
        if (IsACVMTypeSmmu ((ACVirtualMachineId)channel->dstVM[vm]) && (channel->dstVMperm[vm] == VM_PERM_RW)) {
          hlos_only = FALSE;
        }
      }

      if (hlos_only) {
        result = hypExcludeRegionFromRamPartition (
                   channel->IPAaddr,
                   (uint32)channel->IPAsize,
                   part,
                   ddrMapTable,
                   ARRAY_SIZE (ddrMapTable),
                   &ramPartCount
                   );
        if (result != E_SUCCESS) {
          return result;
        }
      }
    }

    if (ddrMapTable[part].length != 0) {
      attr.inputAddr  = ddrMapTable[part].address;
      attr.outputAddr = ddrMapTable[part].address;
      attr.perm       = VM_PERM_RW;
      attr.shareAttr  = VM_SHARE_INNER;
      attr.size       = ddrMapTable[part].length;
      attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;

      result = VMMap (AC_VM_HYP, &attr);
      if (result != E_SUCCESS) {
        HYP_LOGN (HYP_LOG_ERROR, "failed to map HLOS partition for HypX");
        return result;
      }
    }
  }

  bHlosRegionMappedinEl2 = TRUE;

  return E_SUCCESS;
 #else
  ram_part_export_table_entry  ddrMapTable[RAM_NUM_PART_ENTRIES + 1];
  uint32                       ramPartCount;
  IxErrnoType                  result;
  uint32                       i;
  VMMapAttr_t                  attr;

  memset (ddrMapTable, 0, sizeof (ddrMapTable));
  ramPartCount = 0;

  result = get_HLOS_ddrMap (ddrMapTable, &ramPartCount, ARRAY_SIZE (ddrMapTable));
  if (result != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "Failed get_HLOS_ddrMap in map_HLOS_for_Hypx");
    return result;
  }

  for (i = 0; i < ramPartCount; i++) {
    if (ddrMapTable[i].length != 0) {
      attr.inputAddr  = ddrMapTable[i].address;
      attr.outputAddr = ddrMapTable[i].address;
      attr.perm       = VM_PERM_RW;
      attr.shareAttr  = VM_SHARE_INNER;
      attr.size       = ddrMapTable[i].length;
      attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;

      result = VMMap (AC_VM_HYP, &attr);
      if (result != E_SUCCESS) {
        hyp_log (HYP_LOG_ERROR, "failed to map HLOS partition for HypX");
        return result;
      }
    }
  }

  bHlosRegionMappedinEl2 = TRUE;

  return E_SUCCESS;
 #endif
}

/**
  Tell whether [exclude_region_base, exclude_region_end] lies inside
  [part_base, part_end].

  Original: 0x857129a4. Also inlined into hypExcludeRegionFromRamPartition and isHypMemory in stock.
**/
__attribute__ ((always_inline)) boolean
check_region_within (
  uint64  exclude_region_base,
  uint64  part_base,
  uint64  exclude_region_end,
  uint64  part_end
  )
{
  return (exclude_region_base >= part_base) && (exclude_region_end <= part_end);
}

#if QHYP_SDM855

/**
  Classify how [exclude_region_base, exclude_region_end] lies against
  [part_base, part_end].

  @return REGION_OVERLAP_COVER if it covers the whole partition,
          REGION_OVERLAP_END if it overlaps the end, REGION_OVERLAP_START if
          it overlaps the start, REGION_OVERLAP_INSIDE if it lies inside
          (ending before part_end), REGION_OVERLAP_NONE otherwise.

  Original: 0x85712a98. Called, not inlined, by hypExcludeRegionFromRamPartition
  and isHypMemory in stock.
**/
__attribute__ ((noinline)) uint32
check_region_overlap (
  uint64  exclude_region_base,
  uint64  part_base,
  uint64  exclude_region_end,
  uint64  part_end
  )
{
  if ((exclude_region_base <= part_base) && (exclude_region_end >= part_end)) {
    return REGION_OVERLAP_COVER;
  }

  if ((exclude_region_end >= part_end) && (exclude_region_base > part_base) && (exclude_region_base < part_end)) {
    return REGION_OVERLAP_END;
  }

  if ((exclude_region_base < part_base) && (exclude_region_end > part_base) && (exclude_region_end < part_end)) {
    return REGION_OVERLAP_START;
  }

  if ((exclude_region_base >= part_base) && (exclude_region_end < part_end)) {
    return REGION_OVERLAP_INSIDE;
  }

  return REGION_OVERLAP_NONE;
}

/**
  Cut [exclude_region_base, exclude_region_base + exclude_size) out of RAM
  partition index. A region inside the partition splits it, the upper part
  going to the next empty entry (or staying in index when nothing is left
  below the region); a region overlapping one end trims it; a region
  covering the partition empties it.

  Original: 0x85712918
**/
IxErrnoType
hypExcludeRegionFromRamPartition (
  uint64                       exclude_region_base,
  uint32                       exclude_size,
  uint32                       index,
  ram_part_export_table_entry  *ddrMapTable,
  uint32                       ddrMapTableMaxCount,
  uint32                       *emptyPtIndex
  )
{
  uint64  part_base;
  uint64  curr_partition_end;
  uint64  exclude_region_end;
  uint64  lower_size;
  uint64  upper_size;
  uint32  slot;

  //
  // As in stock, a bad index is only logged (at fatal level) before the
  // entry is used.
  //
  if (index > ddrMapTableMaxCount) {
    HYP_LOGN (HYP_LOG_FATAL, "hypExcludeRegionFromRamPartition bad index");
  }

  part_base          = ddrMapTable[index].address;
  curr_partition_end = part_base + ddrMapTable[index].length;
  exclude_region_end = exclude_region_base + exclude_size;

  if ((curr_partition_end < part_base) || (exclude_region_end < exclude_region_base)) {
    HYP_LOGN (HYP_LOG_ERROR, "hypExcludeRegionFromRamPartition bad range!");
    return E_BAD_ADDRESS;
  }

  switch (check_region_overlap (exclude_region_base, part_base, exclude_region_end, curr_partition_end)) {
    case REGION_OVERLAP_END:
      ddrMapTable[index].length = exclude_region_base - part_base;
      break;

    case REGION_OVERLAP_START:
      ddrMapTable[index].address = exclude_region_end;
      ddrMapTable[index].length  = curr_partition_end - exclude_region_end;
      break;

    case REGION_OVERLAP_INSIDE:
      lower_size                = exclude_region_base - part_base;
      upper_size                = curr_partition_end - exclude_region_end;
      ddrMapTable[index].length = lower_size;
      if (upper_size == 0) {
        break;
      }

      if (lower_size == 0) {
        slot = index;
      } else {
        slot = *emptyPtIndex;
        if (slot >= ddrMapTableMaxCount) {
          HYP_LOGN (HYP_LOG_ERROR, "No empty RAM partition entry available!");
          return E_OUT_OF_RANGE;
        }

        *emptyPtIndex = slot + 1;
      }

      ddrMapTable[slot].address = exclude_region_end;
      ddrMapTable[slot].length  = upper_size;
      break;

    case REGION_OVERLAP_COVER:
      ddrMapTable[index].length = 0;
      break;

    default:
      break;
  }

  return E_SUCCESS;
}

#else

/**
  Classify a partial overlap of [exclude_region_base, exclude_region_end]
  with [part_base, part_end].

  @return 1 if it overlaps the end of the partition, 2 if it overlaps the
          start, 0 otherwise.

  Original: 0x857129bc. Also inlined into hypExcludeRegionFromRamPartition and isHypMemory in stock.
**/
__attribute__ ((always_inline)) uint32
check_region_overlap (
  uint64  exclude_region_base,
  uint64  part_base,
  uint64  exclude_region_end,
  uint64  part_end
  )
{
  if ((exclude_region_end > part_end) && (exclude_region_base >= part_base) && (exclude_region_base < part_end)) {
    return 1;
  }

  if ((exclude_region_base >= part_base) || (exclude_region_end <= part_base) || (exclude_region_end > part_end)) {
    return 0;
  }

  return 2;
}

/**
  Cut [exclude_region_base, exclude_region_base + exclude_size) out of RAM
  partition index. A region inside the partition splits it, the upper part
  going to the next empty entry; a region overlapping one end trims it.

  Original: 0x85712a04
**/
IxErrnoType
hypExcludeRegionFromRamPartition (
  uint64                       exclude_region_base,
  uint32                       exclude_size,
  uint32                       index,
  ram_part_export_table_entry  *ddrMapTable,
  uint32                       ddrMapTableMaxCount,
  uint32                       *emptyPtIndex
  )
{
  uint64  exclude_region_end;
  uint64  curr_partition_end;
  uint32  does_overlap;

  curr_partition_end = ddrMapTable[index].address + ddrMapTable[index].length;
  exclude_region_end = exclude_region_base + exclude_size;

  if ((ddrMapTable[index].address <= exclude_region_base) && (curr_partition_end >= exclude_region_end)) {
    ddrMapTable[index].length = exclude_region_base - ddrMapTable[index].address;

    if (*emptyPtIndex >= ddrMapTableMaxCount) {
      HYP_LOGN (HYP_LOG_ERROR, "No empty RAM partition entry avaliable!");
      return E_OUT_OF_RANGE;
    }

    ddrMapTable[*emptyPtIndex].address = exclude_region_end;
    ddrMapTable[*emptyPtIndex].length  = curr_partition_end - exclude_region_end;
    (*emptyPtIndex)++;
  } else {
    does_overlap = check_region_overlap (exclude_region_base, ddrMapTable[index].address, exclude_region_end, curr_partition_end);
    if (does_overlap == 1) {
      ddrMapTable[index].length = exclude_region_base - ddrMapTable[index].address;
    } else if (does_overlap == 2) {
      ddrMapTable[index].address = exclude_region_end;
      ddrMapTable[index].length  = curr_partition_end - exclude_region_end;
    }
  }

  return E_SUCCESS;
}

#endif

#if !QHYP_SDM855

/**
  Build the HLOS view of DDR: the RAM partition table minus every region the
  hypervisor keeps for itself or for secure clients.

  For each partition the following are carved out, in stock order: the
  hypervisor image, the static unmapRegions (last to first), the hypervisor
  page-table pool, the AOP regions and every TZ secure channel that no SMMU
  VM may write to.

  Original: 0x85712ac4
**/
IxErrnoType
get_HLOS_ddrMap (
  struct ram_part_export_table_entry  *ddrMapTable,
  uint32                              *ramPartCount,
  uint32                              ddrMapTableMaxCount
  )
{
  IxErrnoType             status;
  uint32                  part;
  int32                   region;
  uint32                  idx;
  uint32                  vm;
  ACTZSubsysSecChannel    *channel;
  boolean                 hlos_only;
  uint32                  aop_regions_count;
  hyp_memprot_ipa_info_t  *aop_regions;
  hyp_memprot_ipa_info_t  aop_region;

  aop_regions       = NULL;
  aop_regions_count = 0;
  aop_accesscontrol_get_regions (&aop_regions, &aop_regions_count);

  *ramPartCount = 0;
  status        = hypGetRamPartitionTable (ddrMapTable, ddrMapTableMaxCount, ramPartCount);
  if (status) {
    hyp_log (HYP_LOG_ERROR, "Failed hypGetRamPartitionTable in get_HLOS_ddrMap");
    return status;
  }

  for (part = 0; part < *ramPartCount; part++) {
    status = hypExcludeRegionFromRamPartition (HYP_MEM_BASE, HYP_MEM_SIZE, part, ddrMapTable, ddrMapTableMaxCount, ramPartCount);
    if (status) {
      return status;
    }

    for (region = (int32)uUnmapRegionsCount - 1; region >= 0; region--) {
      status = hypExcludeRegionFromRamPartition (
                 unmapRegions[region].uMemoryStart,
                 (uint32)unmapRegions[region].uMemorySize,
                 part,
                 ddrMapTable,
                 ddrMapTableMaxCount,
                 ramPartCount
                 );
      if (status) {
        return status;
      }
    }

    status = hypExcludeRegionFromRamPartition (
               g_hyp_pt_offset + g_hyp_pt_addr,
               g_hyp_pt_space_size,
               part,
               ddrMapTable,
               ddrMapTableMaxCount,
               ramPartCount
               );
    if (status) {
      return status;
    }

    for (idx = 0; idx < aop_regions_count; idx++) {
      //
      // The AOP list is not guaranteed to be aligned.
      //
      __builtin_memcpy (&aop_region, &aop_regions[idx], sizeof (aop_region));
      status = hypExcludeRegionFromRamPartition (
                 aop_region.IPAaddr,
                 (uint32)aop_region.IPAsize,
                 part,
                 ddrMapTable,
                 ddrMapTableMaxCount,
                 ramPartCount
                 );
      if (status) {
        return status;
      }
    }

    for (idx = 0; idx < ACTZSecChannelLength; idx++) {
      channel = &ACTZSecChannels[idx];

      //
      // A channel some SMMU VM can write to stays visible to HLOS.
      //
      hlos_only = TRUE;

      for (vm = 0; vm < channel->dstVMCnt; vm++) {
        if (IsACVMTypeSmmu ((ACVirtualMachineId)channel->dstVM[vm]) && (channel->dstVMperm[vm] == VM_PERM_RW)) {
          hlos_only = FALSE;
        }
      }

      if (hlos_only) {
        status = hypExcludeRegionFromRamPartition (
                   channel->IPAaddr,
                   (uint32)channel->IPAsize,
                   part,
                   ddrMapTable,
                   ddrMapTableMaxCount,
                   ramPartCount
                   );
        if (status) {
          return status;
        }
      }
    }
  }

  return E_SUCCESS;
}

#endif

/**
  Copy the SDRAM partition list built by hypPTAddrStartInit.

  @param[out] out_rampttable        Destination table.
  @param[in]  rampttable_max_len    Capacity of out_rampttable.
  @param[out] out_rampttable_count  Number of partitions.

  Original: 0x85712db0
**/
IxErrnoType
hypGetRamPartitionTable (
  ram_part_export_table_entry  *out_rampttable,
  uint32                       rampttable_max_len,
  uint32                       *out_rampttable_count
  )
{
  int  i;

  if ((out_rampttable == NULL) || (out_rampttable_count == NULL)) {
    HYP_LOGN (HYP_LOG_ERROR, "input pointer is NULL!");
    return E_FAILURE;
  }

  if (ddrpartcount > rampttable_max_len) {
    hyp_log (HYP_LOG_ERROR, "input table size is NOT sufficient!");
    return E_FAILURE;
  }

  //
  // As in stock, the terminator entry is copied too: ddrpartcount + 1
  // entries, one more than the size check above allows for.
  //
  for (i = 0; i <= ddrpartcount; i++) {
    out_rampttable[i] = ramptable[i];
  }

  *out_rampttable_count = ddrpartcount;
  return E_SUCCESS;
}

/**
  Tell whether a range touches hypervisor memory: the image carve-out or the
  dynamic stage-2 page table pool. The range is widened to whole pages.

  Original: 0x85712e38
**/
IxErrnoType
isHypMemory (
  uint64_t  inputAddr,
  uint64_t  size,
  boolean   *isHyp
  )
{
  uint64_t  hyp_mem_end;
  uint64_t  input_mem_end;
  uint64_t  pt_mem_end;

  if (isHyp == NULL) {
    return E_INVALID_ARG;
  }

  inputAddr = inputAddr & ~(uint64_t)HYP_PAGE_MASK;
  size      = (size + HYP_PAGE_MASK) & ~(uint64_t)HYP_PAGE_MASK;

  input_mem_end = inputAddr + size;
  if (input_mem_end < inputAddr) {
    HYP_LOGN (HYP_LOG_ERROR, "Integer Overflow in isHypMemory - addr: %lu size: %lu", inputAddr, size);
    return E_OUT_OF_RANGE;
  }

  hyp_mem_end = HYP_MEM_BASE + HYP_MEM_SIZE;
  pt_mem_end  = hypPTPhysAddrStartGet () + g_hyp_pt_space_size;

  if (  check_region_within (inputAddr, HYP_MEM_BASE, input_mem_end, hyp_mem_end)
     || (check_region_overlap (inputAddr, HYP_MEM_BASE, input_mem_end, hyp_mem_end) != 0)
     || check_region_within (inputAddr, hypPTPhysAddrStartGet (), input_mem_end, pt_mem_end)
     || (check_region_overlap (inputAddr, hypPTPhysAddrStartGet (), input_mem_end, pt_mem_end) != 0))
  {
    *isHyp = TRUE;
    return E_BAD_ADDRESS;
  }

  *isHyp = FALSE;
  return E_SUCCESS;
}

/**
  Maps the ADSP secure table; nothing to do on this target.

  Original: 0x85712f4c
**/
void
map_ADSP_Secure_Table (
  void
  )
{
}

/**
  Replace an existing mapping of a VM with pMapAttr, forcing the unmap and
  the map over any locked state.

  Original: 0x85712f50
**/
IxErrnoType
remap_region (
  ACVirtualMachineId  vmid,
  VMMapAttr_t         *pMapAttr
  )
{
  IxErrnoType  status;

  if (VMUnmap_NoCommit_Forced (vmid, pMapAttr->inputAddr, pMapAttr->size)) {
    HYP_LOGN (HYP_LOG_FATAL, "remap_region: Failed to unmap region from EL2 0x%x:0x%x", pMapAttr->inputAddr, pMapAttr->size);
  }

 #if QHYP_SDM855
  status = VMMap_NoCommit_Forced (vmid, pMapAttr);
 #else
  VMCommitMappings (vmid);
  status = VMMap_NoCommit_Forced (vmid, pMapAttr);
  VMCommitMappings (vmid);
 #endif
  return status;
}

/**
  Remap SMEM, the devcfg uncached ranges and, on fusion devices, the fusion
  remap regions as non-cacheable in the EL2 stage-1 table.

  Original: 0x85712fb4
**/
void
clean_evict_rw_workaround (
  void
  )
{
  uint32       platform_type;
  uint32       range_count;
  VMMapAttr_t  mapAttr;
  uint32       result;

  mapAttr.inputAddr  = HYP_SMEM_BASE;
  mapAttr.outputAddr = HYP_SMEM_BASE;
  mapAttr.size       = HYP_SMEM_SIZE;
  mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  mapAttr.perm       = VM_PERM_RW;

  result = remap_region (AC_VM_HYP, &mapAttr);
  if (result != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to remap SMEM from EL2");
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "Mapped SMEM as non-cached to EL2");
  }

  for (range_count = 0; range_count < hyp_num_uncached_ranges; range_count++) {
    mapAttr.inputAddr  = hyp_uncached_ranges[range_count][0];
    mapAttr.outputAddr = hyp_uncached_ranges[range_count][0];
    mapAttr.size       = hyp_uncached_ranges[range_count][1];
    mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
    mapAttr.perm       = VM_PERM_RW;

 #if QHYP_SDM855
    //
    // The first uncached range is the PIL region.
    //
    if (range_count == 0) {
      hyp_PILregion_base_address_phys  = hyp_uncached_ranges[0][0];
      hyp_PILregion_address_space_size = hyp_uncached_ranges[0][1];
    }

 #endif
    result = remap_region (AC_VM_HYP, &mapAttr);
    if (result != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_FATAL, "Failed to remap region from EL2 0x%x:0x%x", mapAttr.inputAddr, mapAttr.size);
    } else {
      HYP_LOGN (HYP_LOG_ERROR, "Mapped region <%d> as non-cached to EL2", range_count);
    }
  }

  if (hyp_is_fusion_device_flag) {
    for (platform_type = 0; platform_type < hyp_fusion_plat_types_count; platform_type++) {
      mapAttr.inputAddr = hyp_fusion_remap_regions_table[platform_type][0];
      mapAttr.size      = hyp_fusion_remap_regions_table[platform_type][1];

      if ((hyp_fusion_remap_regions_table[platform_type][0] != 0) && (hyp_fusion_remap_regions_table[platform_type][1] != 0)) {
        mapAttr.outputAddr = mapAttr.inputAddr;
        mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
        mapAttr.perm       = VM_PERM_RW;

        result = remap_region (AC_VM_HYP, &mapAttr);
        if (result != E_SUCCESS) {
          HYP_LOGN (HYP_LOG_FATAL, "Failed to remap region from EL2 0x%x:0x%x", mapAttr.inputAddr, mapAttr.size);
        } else {
          //
          // As in stock, the message prints range_count, not platform_type.
          //
          HYP_LOGN (HYP_LOG_ERROR, "Mapped region <%d> as non-cached to EL2", range_count);
        }
      }
    }
  }
}

/**
  Unmap the devcfg OEM protected ranges from HLOS.

  Original: 0x85713190
**/
void
protect_oem_ranges (
  void
  )
{
  uint32  range_count;
  uint32  result;

  for (range_count = 0; range_count < hyp_num_protected_ranges; range_count++) {
    result = VMUnmap (AC_VM_HLOS, hyp_protected_ranges[range_count][0], hyp_protected_ranges[range_count][1]);
    if (result != E_SUCCESS) {
      HYP_LOGN (
        HYP_LOG_FATAL,
        "Failed to protect OEM region from HLOS 0x%x:0x%x",
        hyp_protected_ranges[range_count][0],
        hyp_protected_ranges[range_count][1]
        );
    } else {
      HYP_LOGN (HYP_LOG_ERROR, "Protected OEM region <%d> from HLOS", range_count);
    }
  }
}

#if QHYP_SDM855

//
// MIDR_EL1 implementer codes.
//
#define MIDR_IMPLEMENTER_ARM   0x41u
#define MIDR_IMPLEMENTER_QCOM  0x51u

//
// Spectre-BHB loop counts: the stock MIDR tables (Arm cores by part number,
// Qualcomm Kryo cores 0x800..0x805 by lookup). 1 marks an unaffected core.
//
#define BHB_LOOP_NONE  1u

/**
  Compute the Spectre-BHB branch history loop count of a CPU from its MIDR,
  once per CPU. Implementers other than Arm and Qualcomm are left at 0.

  Original: 0x8571472c (no stock symbol)

  @param[in] cpu  Logical CPU number (hyp_current_cpu).
**/
void
hyp_spectre_bhb_init (
  uint32  cpu
  )
{
  //
  // Bytes for Kryo part numbers 0x800..0x805 (stock: the 64-bit constant
  // 0x0000181801080108).
  //
  static const uint64  kryo_loops = 0x0000181801080108ULL;
  uint32               implementer;
  uint16               part;
  uint8                loops;

  if (hyp_spectre_bhb_loop_count[(int32)cpu] != 0) {
    return;
  }

  implementer = hyp_cpu_get_implementer ();
  part        = (uint16)hyp_cpu_get_partnum ();

  if ((uint8)implementer == MIDR_IMPLEMENTER_QCOM) {
    if ((uint16)(part - 0x800) < 6) {
      loops = (uint8)(kryo_loops >> ((uint16)(part - 0x800) * 8));
    } else {
      loops = BHB_LOOP_NONE;
    }
  } else if ((uint8)implementer == MIDR_IMPLEMENTER_ARM) {
    switch (part) {
      case 0xC0F:
      case 0xD07:   // Cortex-A57
      case 0xD08:   // Cortex-A72
      case 0xD09:   // Cortex-A73
      case 0xD0A:   // Cortex-A75
        loops = 8;
        break;

      case 0xD0B:   // Cortex-A76
      case 0xD0C:   // Neoverse-N1
      case 0xD0D:   // Cortex-A77
      case 0xD0E:   // Cortex-A76AE
        loops = 24;
        break;

      case 0xD40:   // Neoverse-V1
      case 0xD41:   // Cortex-A78
      case 0xD42:   // Cortex-A78AE
      case 0xD44:   // Cortex-X1
      case 0xD47:   // Cortex-A710
      case 0xD48:   // Cortex-X2
      case 0xD49:   // Neoverse-N2
      case 0xD4B:   // Cortex-A78C
        loops = 32;
        break;

      case 0xD4D:   // Cortex-A715
        loops = 38;
        break;

      case 0xD4E:   // Cortex-X3
      case 0xD82:
        loops = 132;
        break;

      default:
        loops = BHB_LOOP_NONE;
        break;
    }
  } else {
    return;
  }

  hyp_spectre_bhb_loop_count[(int32)cpu] = loops;
}

/**
  Run hyp_spectre_bhb_init for the calling CPU.

  As in stock, nothing calls it: the boot paths call hyp_spectre_bhb_init
  directly.

  Original: 0x8571306c (no stock symbol)
**/
void
hyp_spectre_bhb_init_current_cpu (
  void
  )
{
  hyp_spectre_bhb_init ((uint32)hyp_current_cpu ());
}

/**
  Tell whether the CPU implements the SB speculation barrier
  (ID_AA64ISAR1_EL1.SB).

  As in stock, nothing calls it.

  Original: 0x85714710 (no stock symbol)
**/
boolean
hyp_cpu_has_sb (
  void
  )
{
  return (hyp_cpu_get_id_aa64isar1 () & 0xF000000000ULL) != 0;
}

#endif

//
// Window treated as device memory by map_oem_debug_ranges (peripheral space
// below DDR).
//
#define HYP_DEVICE_MEM_START  0x00020000ULL
#define HYP_DEVICE_MEM_END    0x1D000000ULL

/**
  Tell whether the start or the end of a range falls in the device-memory window.

  Inlined into map_oem_debug_ranges in stock (no symbol).

  @param[in] baseAddr  Range start.
  @param[in] size      Range length in bytes.

  @return TRUE if the range must be mapped as device memory.
**/
static inline __attribute__ ((always_inline)) boolean
isDeviceMemory (
  uint64_t  baseAddr,
  uint64_t  size
  )
{
  if (  ((baseAddr >= HYP_DEVICE_MEM_START) && (baseAddr < HYP_DEVICE_MEM_END))
     || ((baseAddr + size >= HYP_DEVICE_MEM_START) && (baseAddr + size < HYP_DEVICE_MEM_END)))
  {
    return TRUE;
  }

  return FALSE;
}

#if !QHYP_SDM855

/**
  Map every OEM debug range from devcfg (hyp_debug_ranges) into the HLOS
  stage 2, as device memory or as normal non-cacheable memory.

  Original: 0x8571323c
**/
void
map_oem_debug_ranges (
  void
  )
{
  uint32       range_count;
  VMMapAttr_t  mapAttr;
  uint32       result;

  for (range_count = 0; range_count < hyp_num_debug_ranges; range_count++) {
    mapAttr.inputAddr  = hyp_debug_ranges[range_count][0];
    mapAttr.outputAddr = hyp_debug_ranges[range_count][0];
    mapAttr.size       = hyp_debug_ranges[range_count][1];
    mapAttr.perm       = VM_PERM_RW;
    if (isDeviceMemory (mapAttr.inputAddr, mapAttr.size)) {
      mapAttr.cacheAttr = VM_CACHE_DEVICE_nGnRE;
    } else {
      mapAttr.cacheAttr = VM_CACHE_OUTER_NC_INNER_NC;
    }

    result = VMMap (AC_VM_HLOS, &mapAttr);
    if (result != 0) {
      hyp_log (HYP_LOG_FATAL, "Failed to map debug region for HLOS 0x%x:0x%x", (uint32)mapAttr.inputAddr, (uint32)mapAttr.size);
    } else {
      hyp_log (HYP_LOG_ERROR, "Mapped debug region <%d> for HLOS", range_count);
    }
  }
}

#endif

//
// Shared IMEM cookie that receives the address of g_hyp_el1_spInfo, with the
// save-area format in its low bits.
//
#define HYP_EL1_SP_TABLE_IMEM_ADDR  0x146BFB20ULL

#if !QHYP_SDM855

/**
  Publish the EL1 register save area (g_hyp_el1_spInfo) and its format in
  shared IMEM, for the debug/dump tooling.

  Original: 0x8571333c
**/
extern inline __attribute__ ((always_inline)) void
hyp_config_el1_sp_table_addr (
  el1_register_saving_foramt_version  format
  )
{
  volatile uint64  *addr_p = (volatile uint64 *)HYP_EL1_SP_TABLE_IMEM_ADDR;

  *addr_p = (uint32)format | (uint64)&g_hyp_el1_spInfo;
}

#endif

/**
  Read the fuse-derived secure state and the PSCI version from TZ, and
  detect fusion platforms.

  Original: 0x8571335c
**/
void
hyp_global_consts_init (
  void
  )
{
  hyp_smc_rsp_t                    rsp;
  DALResult                        DALret;
  uint64                           ret;
  DalPlatformInfoPlatformInfoType  plat = { 0 };

  //
  // A clear bit in the secure state means the feature is enabled.
  //
  if (hyp_make_smc (TZ_INFO_GET_SECURE_STATE_ID, TZ_INFO_GET_SECURE_STATE_PARAM_ID, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_STD_CALL, &rsp) == 0) {
    hyp_secure_device_state = ~(uint32)rsp.data[0] & SECURE_STATE_MASK;
    if (hyp_secure_device_state & SECURE_STATE_SECBOOT_ENABLED) {
      hyp_secure_device_flag = 1;
    }

    if (hyp_secure_device_state & SECURE_STATE_DEBUG_DISABLED) {
      hyp_debug_disble_fuse_flag = 1;
    }
  }

  //
  // As in stock, the parameter ID asks for a response but none is passed:
  // hyp_make_smc then reads x5 as left by the previous SMC, which entered TZ
  // with x5 = 0 (TZ preserves x4-x7), so the result store is skipped. NULL
  // is passed here for the same effect.
  //
  ret = hyp_make_smc (PSCI_VERSION_ID, PSCI_VERSION_PARAM_ID, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH32, HYP_SMC_FAST_CALL, (hyp_smc_rsp_t *)NULL);
  if (ret == (uint64)-1) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_global_init: PSCI call failed", ret);
  } else {
    hyp_psci_version = (uint32)ret;
    HYP_LOGN (HYP_LOG_ERROR, "hyp_global_consts_init: psci version:%08x", (uint32)ret);
  }

  if (PlatformInfo_Init () == DAL_SUCCESS) {
    DALret = PlatformInfo_GetPlatformInfo (&plat);
    if (DALret != DAL_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "hyp_global_init: PlatformInfo_GetPlatformInfo failed: %x", DALret);
    } else if (HYP_PLATFORM_IS_FUSION (plat)) {
      hyp_is_fusion_device_flag = 1;
    }
  }
}

/**
  Copy a devcfg array of (start, length) pairs into a fixed-size table and
  clamp its element count, as hyp_devcfg_init does for every range property.

  @param  Handle  Property handle to read from.
  @param  Name    Property name.
  @param  Count   Global element count; replaced by the number of pairs copied.
  @param  Table   Global uint32 [N][2] table.
**/
#define HYP_DEVCFG_GET_RANGES(Handle, Name, Count, Table)                             \
  do {                                                                                \
    range_count = 0;                                                                  \
    if (DALSYS_GetPropertyValue ((Handle), Name, 0, &PropVar) != DAL_SUCCESS) {       \
      HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: " Name);               \
    } else {                                                                          \
      for (range_count = 0;                                                           \
           (range_count < (Count))                                                    \
           && (range_count < sizeof (Table) / sizeof ((Table)[0]))                    \
           && (range_count < PropVar.dwLen / 2);                                      \
           range_count++)                                                             \
      {                                                                               \
        (Table)[range_count][0] = PropVar.Val.pdwVal[2 * range_count];                \
        (Table)[range_count][1] = PropVar.Val.pdwVal[2 * range_count + 1];            \
      }                                                                               \
    }                                                                                 \
                                                                                      \
    (Count) = range_count;                                                            \
  } while (0)

/**
  Read the hypervisor configuration from devcfg ("/dev/hyp" and the OEM
  "/dev/hyp_config_oem" collection) into the hyp_* globals.

  Inlined into hyp_mm_cold_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
hyp_devcfg_init (
  void
  )
{
  DevCfgMemAddr      hProps[2];
  DevCfgMemAddr      hProps_oem[2];
  uint32             range_count;
  DALSYSPropertyVar  PropVar;

  if (DALSYS_GetDALPropertyHandleStr ("/dev/hyp", (DALSYSPropertyHandle)hProps) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find properties collection");
    return;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_enable_dvm", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_enable_dvm = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_tph_debug_loading", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find oem property");
  } else {
    g_hyp_tph_debug_loading = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_ipa_based_safe_eco_swa", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_ipa_based_safe_eco_swa property");
  } else {
    hyp_ipa_based_safe_eco_swa = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_safe_eco_swa", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_safe_eco_swa property");
  } else {
    hyp_safe_eco_swa = PropVar.Val.dwVal;
  }

 #if !QHYP_SDM855
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_sram_base", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_dcc_sram_base property");
  } else {
    hyp_dcc_sram_base = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_sram_size", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_dcc_sram_size property");
  } else {
    hyp_dcc_sram_size = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_config_base", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_dcc_config_base property");
  } else {
    hyp_dcc_config_base = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_config_size", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_dcc_config_size property");
  } else {
    hyp_dcc_config_size = PropVar.Val.dwVal;
  }

 #endif

  if (DALSYS_GetDALPropertyHandleStrEx ("/dev/hyp_config_oem", (DALSYSPropertyHandle)hProps_oem, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find oem properties collection");
    return;
  }

  /*if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_secure_mor_enabled", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find hyp_secure_mor_enabled property");
  } else {
    hyp_secure_mor_enabled = PropVar.Val.dwVal;
  }*/
  hyp_secure_mor_enabled = 1;

  /*if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_secure_launch_enabled", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find oem property");
  } else {
    hyp_secure_launch_enabled = PropVar.Val.dwVal;
  }*/
  hyp_secure_launch_enabled = 1;

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mdp_db_start", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mdp_db_start = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mdp_db_len", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mdp_db_len = PropVar.Val.dwVal;
  }

 #if QHYP_SDM855
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mpss_efs_start", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mpss_efs_start = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mpss_efs_len", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mpss_efs_len = PropVar.Val.dwVal;
  }

 #endif

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_tz_reserved_start", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_tz_reserved_start = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_tz_reserved_len", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_tz_reserved_len = PropVar.Val.dwVal;
  }

  // Stock reads this one from the base collection, not the OEM one.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_secure_dcc_enable", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find the property hyp_secure_dcc_enable");
  } else {
    hyp_secure_dcc_enabled = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_clean_evict_SWA_flag", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find the hyp_clean_evict_SWA_flag");
  } else {
    hyp_clean_evict_SWA_flag = PropVar.Val.dwVal;
  }

 #if !QHYP_SDM855
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_map_debug_ranges_flag", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find the hyp_map_debug_ranges_flag");
  } else {
    hyp_map_debug_ranges_flag = PropVar.Val.dwVal;
  }

 #endif

  // The count property name in the log differs from the property itself in stock.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_protected_ranges", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_num_prot_ranges");
  } else {
    hyp_num_protected_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_protected_ranges", hyp_num_protected_ranges, hyp_protected_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_uncached_ranges", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_num_uncached_ranges");
  } else {
    hyp_num_uncached_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_uncached_ranges", hyp_num_uncached_ranges, hyp_uncached_ranges);

 #if !QHYP_SDM855

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_debug_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_num_debug_ranges");
  } else {
    hyp_num_debug_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_debug_ranges", hyp_num_debug_ranges, hyp_debug_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_sk_map_reserved_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_num_sk_map_reserved_ranges");
  } else {
    hyp_num_sk_map_reserved_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_sk_map_reserved_ranges", hyp_num_sk_map_reserved_ranges, hyp_sk_map_reserved_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_socdata_exclude_range", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_num_socdata_exclude_range");
  } else {
    hyp_num_socdata_exclude_range = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_socdata_exclude_range", hyp_num_socdata_exclude_range, hyp_socdata_exclude_range);

 #endif

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_fusion_plat_types_count", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_fusion_plat_types_count");
  } else {
    hyp_fusion_plat_types_count = PropVar.Val.dwVal;
  }

  // Unlike the other tables, stock does not write the copied count back here.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_fusion_remap_regions_table", 0, &PropVar) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_fusion_remap_regions_table");
  } else {
    range_count = 0;
    while (  (range_count < hyp_fusion_plat_types_count)
          && (range_count < ARRAY_SIZE (hyp_fusion_remap_regions_table))
          && (range_count < PropVar.dwLen / 2))
    {
      hyp_fusion_remap_regions_table[range_count][0] = PropVar.Val.pdwVal[2 * range_count];
      hyp_fusion_remap_regions_table[range_count][1] = PropVar.Val.pdwVal[2 * range_count + 1];
      range_count++;
    }
  }

 #if !QHYP_SDM855
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_enable_smc_log", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "hyp_devcfg_init: Could not find property: hyp_enable_smc_log");
  } else {
    hyp_enable_smc_log = PropVar.Val.dwVal;
  }

 #endif
}

//
// Secure MOR (memory overwrite request) SMC interface.
//
#define TZ_SEC_HALT_STATUS_ID        0x02000608u  // query the secure-halt (MOR) flag
#define TZ_SEC_HALT_STATUS_PARAM_ID  0x80000000u
#define TZ_SECURE_MOR_REGIONS_ID     0x0200090Bu  // hand the zeroed DDR regions to TZ
#define TZ_SECURE_MOR_REGIONS_PARAM  0x80000013u
#define PSCI_SYSTEM_RESET_ID         0x04000009u
#define SECURE_MOR_MAX_REGIONS       0x22u        // entries in the ddrMapTable buffer

#if QHYP_SDM855

/**
  Zero one DDR region through a hypervisor stage 1 mapping. The hypervisor
  image, its page tables and the TZ reserved range are skipped: a region
  that overlaps one of them is split around it and each side is handled by
  a recursive call.

  Original: 0x857145a4

  @param[in] region_start  Region physical address.
  @param[in] region_size   Region length in bytes.
**/
static void
secure_mor_zero (
  uint64  region_start,
  uint64  region_size
  )
{
  ACMapAddrType  excluded[3];
  uint64         region_end;
  uint64         excl_start;
  uint64         excl_end;
  uint32         i;
  VMMapAttr_t    vm_map_attr;
  IxErrnoType    result;

  excluded[0].uSize       = HYP_MEM_SIZE;
  excluded[0].uInputAddr  = HYP_MEM_BASE;
  excluded[0].uOutputAddr = HYP_MEM_BASE;
  excluded[1].uSize       = g_hyp_pt_space_size;
  excluded[1].uInputAddr  = g_hyp_pt_addr;
  excluded[1].uOutputAddr = g_hyp_pt_addr;
  excluded[2].uSize       = hyp_tz_reserved_len;
  excluded[2].uInputAddr  = hyp_tz_reserved_start;
  excluded[2].uOutputAddr = hyp_tz_reserved_start;

  region_end = region_start + region_size;

  for (i = 0; i < ARRAY_SIZE (excluded); i++) {
    excl_start = excluded[i].uInputAddr;
    excl_end   = excluded[i].uInputAddr + excluded[i].uSize;
    if ((region_start < excl_end) && (excl_start < region_end)) {
      if (excl_start > region_start) {
        secure_mor_zero (region_start, excl_start - region_start);
      }

      if (region_end > excl_end) {
        secure_mor_zero (excl_end, region_end - excl_end);
      }

      return;
    }
  }

  vm_map_attr = (VMMapAttr_t) {
    .size       = region_size,
    .inputAddr  = region_start,
    .outputAddr = region_start,
    .perm       = VM_PERM_RW,
    .shareAttr  = VM_SHARE_DEFAULT,
    .cacheAttr  = VM_CACHE_DEFAULT,
  };

  result = VMMap (AC_VM_HYP, &vm_map_attr);
  if (result != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "ERROR: memory region not mapped for sec mor: %d\n", result);
  } else {
    hyp_memclear_cached_aligned128bytes ((void *)region_start, region_size);
  }
}

/**
  Secure MOR: when TZ reports that a memory overwrite was requested (or the
  query fails), zero every DDR partition of the RAM partition table and
  reset the device.

  Inlined into hyp_mm_cold_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
secure_mor (
  void
  )
{
  hyp_smc_rsp_t  rsp = { 0 };
  uint32         count;
  uint32         i;

  if (hyp_make_smc (TZ_SEC_HALT_STATUS_ID, TZ_SEC_HALT_STATUS_PARAM_ID, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_FAST_CALL, &rsp) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "ERROR : Failed to get sec halt status.");
  } else if ((int)rsp.data[0] != 1) {
    return;
  }

  count = ddrpartcount;

  if ((ramptable[0].address == 0) && (ramptable[0].length == 0)) {
    HYP_LOGN (HYP_LOG_FATAL, "ERROR : device configuration not compatible with sec mor");
  }

  for (i = 0; i < count; i++) {
    secure_mor_zero (ramptable[i].address, ramptable[i].length);
  }

  hyp_make_smc (PSCI_SYSTEM_RESET_ID, 0, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_FAST_CALL, NULL);
  HYP_LOGN (HYP_LOG_FATAL, "ERROR : PSCI Reset Failed");
}

#else

/**
  Map one DDR region into the hypervisor stage 1 and zero it.

  Inlined into hyp_mm_cold_init (through secure_mor) in stock (no symbol).

  @param[in] region_start  Region physical address.
  @param[in] region_size   Region length in bytes.
**/
static inline __attribute__ ((always_inline)) void
secure_mor_zero (
  uint64  region_start,
  uint64  region_size
  )
{
  VMMapAttr_t  vm_map_attr = {
    .size       = region_size,
    .inputAddr  = region_start,
    .outputAddr = region_start,
    .perm       = VM_PERM_RW,
    .shareAttr  = VM_SHARE_DEFAULT,
    .cacheAttr  = VM_CACHE_DEFAULT,
  };
  IxErrnoType  result;

  result = VMMap (AC_VM_HYP, &vm_map_attr);
  if (result != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "ERROR: memory region not mapped for sec mor: %d\n", result);
  } else {
    hyp_memclear_cached_aligned128bytes ((void *)region_start, region_size);
  }
}

/**
  Secure MOR: when TZ reports that a memory overwrite was requested, zero all
  HLOS DDR (except the TZ reserved range) and reset the device; then report
  the HLOS DDR regions to TZ.

  Inlined into hyp_mm_cold_init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
secure_mor (
  void
  )
{
  IxErrnoType    result;
  uint32         ramPartCount = 0;
  volatile int   debug        = 0;
  int            mor_status;
  hyp_smc_rsp_t  rsp = { 0 };
  memory_region  *ddrMapTable;

  (void)debug;

  ddrMapTable = (memory_region *)hyp_alloc_buffer_shm_bridge (SECURE_MOR_MAX_REGIONS * sizeof (memory_region));
  if (ddrMapTable == NULL) {
    hyp_log (HYP_LOG_FATAL, "ERROR : Failed hyp_alloc_buffer_shm_bridge in secure_mor");
  }

  result = hyp_make_smc (TZ_SEC_HALT_STATUS_ID, TZ_SEC_HALT_STATUS_PARAM_ID, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_FAST_CALL, &rsp);
  if (result != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "ERROR : Failed to get sec halt status.");
    mor_status = 1;
  } else {
    mor_status = (int)rsp.data[0];
  }

  if (get_HLOS_ddrMap (ddrMapTable, &ramPartCount, SECURE_MOR_MAX_REGIONS) != 0) {
    hyp_log (HYP_LOG_FATAL, "Failed get_HLOS_ddrMap in secure_mor");
  }

  {
    uint32  i;

    for (i = 0; i < ramPartCount; i++) {
      if (hypExcludeRegionFromRamPartition (
            hyp_tz_reserved_start,
            hyp_tz_reserved_len,
            i,
            ddrMapTable,
            SECURE_MOR_MAX_REGIONS,
            &ramPartCount
            ) != 0)
      {
        hyp_log (HYP_LOG_FATAL, "Failed hypExcludeRegionFromRamPartition in secure_mor");
      }

      if ((mor_status == 1) && (ddrMapTable[i].length != 0)) {
        secure_mor_zero (ddrMapTable[i].address, ddrMapTable[i].length);
      }
    }
  }

  if (mor_status == 1) {
    pm_app_mor_set_sdam_flag (1u);
    hyp_make_smc (PSCI_SYSTEM_RESET_ID, 0, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_FAST_CALL, NULL);
    HYP_LOGN (HYP_LOG_FATAL, "ERROR : PSCI Reset Failed");
  }

  cache_d_clean_and_inval_region ((v_addr_t)ddrMapTable, ramPartCount * sizeof (memory_region));
  result = hyp_make_smc (
             TZ_SECURE_MOR_REGIONS_ID,
             TZ_SECURE_MOR_REGIONS_PARAM,
             HYP_SMC_AVMID_ANY,
             HYP_SMC_AARCH64,
             HYP_SMC_STD_CALL,
             ddrMapTable,
             ramPartCount * sizeof (memory_region),
             0,
             &rsp
             );
  if (result != E_SUCCESS) {
    hyp_log (HYP_LOG_FATAL, "ERROR : TZ_SECURE_MOR_REGIONS_ID SMC failed");
  } else if (rsp.data[0] != 0) {
    hyp_log (HYP_LOG_FATAL, "ERROR : TZ_SECURE_MOR_REGIONS_ID returned failure");
  }

  if (ddrMapTable != NULL) {
    hyp_free_buffer_shm_bridge ((uint64 *)ddrMapTable, SECURE_MOR_MAX_REGIONS * sizeof (memory_region));
  }
}

#endif

/**
  Cold-boot memory management init: read devcfg, build the hypervisor page
  tables, set up stage 2 access control and the drivers that depend on it,
  run secure MOR, then publish the EL1 save area.

  Original: 0x85713494
**/
void
hyp_mm_cold_init (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
 #if !QHYP_SDM855
  el1_register_saving_foramt_version  format;
 #endif
  IxErrnoType  ret;

  hyp_devcfg_init ();
  hyp_global_consts_init ();
  hypPTAddrStartInit ();

  ret = VMManagerInit (TRUE);
  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "VMManagerInit failed");
  }

  initHypPT (image_data_start_addr, image_data_end_addr);

 #if QHYP_SDM855
  if (hyp_secure_mor_enabled) {
    secure_mor ();
  }

 #endif
  if (ACStaticConfigInit () != 0) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to setup stage2 PTs");
  }

  if (unmap_Hyp_from_HLOS_S2 () != 0) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to unmap PT area from HLOS VM");
  }

  ChipInfo_Init ();
  PlatformInfo_Init ();
  map_DIAG_Regions_to_HLOS_S2 ();

  if (DalConfigChkHypX () != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "~~~~~HYPX REGISTRATION FAILED~~~~~ Reason: 0x%x", bHypXPropHandle);
    if (kp_register (&hypxTrapHandler, &hypx_perm_fault_handler) == 0) {
      if (map_HLOS_for_Hypx () != E_SUCCESS) {
        HYP_LOGN (HYP_LOG_FATAL, "Failed to map HLOS for HypX");
      }
    }
  }

  if (pm_init () != 0) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to configure PMIC access control");
  }

 #if !QHYP_SDM855
  if (hyp_secure_mor_enabled) {
    secure_mor ();
  }

 #endif
  pil_init ();

  if (hyp_clean_evict_SWA_flag) {
    clean_evict_rw_workaround ();
  }

 #if QHYP_SDM855
  protect_oem_ranges ();
  DCC_HYP_Parser_CheckAndEnable_BlackListing ();
  SMMU_hackVirtualizationImpl ();

  if (hyp_mini_dump_init () != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failed to register hyp diag for Mini dump");
  }

 #else
  if (hyp_map_debug_ranges_flag && !hyp_debug_disble_fuse_flag) {
    map_oem_debug_ranges ();
  }

  protect_oem_ranges ();
  DCC_HYP_Parser_CheckAndEnable_BlackListing ();
  SMMU_hackVirtualizationImpl ();

  format = QHEE;
  hyp_config_el1_sp_table_addr (format);
 #endif
  bHypColdBootComplete = 1;
 #if QHYP_SDM855
  hyp_spectre_bhb_init ((uint32)hyp_current_cpu ());
 #endif
}

#if QHYP_SDM855

/* The page table pool is placed just below this address. */
#define HYP_PT_TOP  0xC0000000ULL

/**
  Size the dynamic stage-2 page table pool from the usable DDR (8 MB per GB,
  rounded up to a whole GB, plus 1 MB) and place it just below 3 GB. The
  SDRAM partition that crosses 3 GB is split there, its upper part added as
  a new partition; otherwise the pool is taken from the top of the last
  partition that starts below 3 GB. Also builds ramptable, the SDRAM
  partition list used by hypGetRamPartitionTable.

  Without a valid SMEM partition table the stock default pool is used.

  Original: 0x85713ee0
**/
void
hypPTAddrStartInit (
  void
  )
{
  uint32                      size;
  uint32                      ramptableSize;
  uint64                      required_PT_space;
  uint64                      available_DDR_length;
  int                         s2_index;
  int                         idx;
  uint64                      addr;
  uint64                      start;
  uint64                      length;
  int                         loop;
  int                         i;
  usable_ram_partition_table  *ptable;
  struct ram_partition_entry  *entry;

  ptable = (usable_ram_partition_table *)smem_get_addr (SMEM_USABLE_RAM_PARTITION_TABLE, &size);
  if (ptable == NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "ptable structure for HYP Dynamic PT base is NULL!");
    return;
  }

  if ((ptable->magic1 != RAM_PART_MAGIC1) || (ptable->magic2 != RAM_PART_MAGIC2)) {
    HYP_LOGN (HYP_LOG_ERROR, "Ram Partition Table Magic error. Use default value(%X).", HYP_PT_DEFAULT_ADDR);
    g_hyp_pt_space_size = HYP_PT_DEFAULT_SIZE;
    g_hyp_pt_addr       = HYP_PT_DEFAULT_ADDR;

    return;
  }

  if (ptable->version <= RAM_PART_VERSION_NO_AVAILABLE_LENGTH) {
    g_hyp_pt_space_size = HYP_PT_DEFAULT_SIZE;
    g_hyp_pt_addr       = HYP_PT_DEFAULT_ADDR;

    return;
  }

  if (ptable->num_partitions > RAM_NUM_PART_ENTRIES) {
    HYP_LOGN (HYP_LOG_FATAL, "ptable structure num_partitions > RAM_NUM_PART_ENTRIES");
    loop = RAM_NUM_PART_ENTRIES;
  } else {
    loop = (int)ptable->num_partitions;
  }

  //
  // Total usable SDRAM, rounded up to a whole GB.
  //
  available_DDR_length = 0;

  for (i = 0; i < loop; i++) {
    if (  (ptable->ram_part_entry[i].partition_category == RAM_PARTITION_SDRAM)
       && (ptable->ram_part_entry[i].partition_type == RAM_PARTITION_SYS_MEMORY))
    {
      available_DDR_length += ptable->ram_part_entry[i].available_length;
    }
  }

  if ((available_DDR_length % SIZE_1GB) != 0) {
    available_DDR_length += SIZE_1GB;
  }

  required_PT_space   = (available_DDR_length / SIZE_1GB) * HYP_PT_SPACE_PER_GB + HYP_PT_SPACE_EXTRA;
  g_hyp_pt_space_size = required_PT_space;

  //
  // Find the partition that crosses HYP_PT_TOP and the last one below it.
  //
  s2_index      = -1;
  idx           = -1;
  ramptableSize = 0;
  ddrpartcount  = 0;

  for (i = 0; i < loop; i++) {
    if (  (ptable->ram_part_entry[i].partition_category == RAM_PARTITION_SDRAM)
       && (ptable->ram_part_entry[i].partition_type == RAM_PARTITION_SYS_MEMORY))
    {
      start  = ptable->ram_part_entry[i].start_address;
      length = ptable->ram_part_entry[i].available_length;

      if (start < HYP_PT_TOP) {
        idx = i;

        if (start + length > HYP_PT_TOP) {
          s2_index = i;
        }
      }

      ramptable[ramptableSize].address = start;
      ramptable[ramptableSize].length  = length;
      ramptableSize++;
      ddrpartcount = ramptableSize;
    }
  }

  if (s2_index >= 0) {
    entry = &ptable->ram_part_entry[s2_index];
    start = entry->start_address;
    if (start + required_PT_space > HYP_PT_TOP) {
      HYP_LOGN (HYP_LOG_FATAL, "Ram Partition Table error.  Fail to initalize Hyp PT table.  Not enough space! s2_idx = %d", s2_index);
      addr = 0;
    } else {
      //
      // Split the partition at HYP_PT_TOP; the pool ends its lower part.
      //
      length                     = entry->available_length;
      entry->length              = HYP_PT_TOP - start;
      addr                       = HYP_PT_TOP - required_PT_space;
      entry->available_length    = addr - start;
      ramptable[s2_index].length = addr - start;

      /*
        As in stock, ramptable is indexed with the partition table index here,
        and only i is checked against the last valid index.
      */
      if ((i >= RAM_NUM_PART_ENTRIES) || (ramptableSize > RAM_NUM_PART_ENTRIES)) {
        HYP_LOGN (HYP_LOG_FATAL, "ramptable structure num_partitions > RAM_NUM_PART_ENTRIES");
      } else {
        memscpy (&ptable->ram_part_entry[i], sizeof (struct ram_partition_entry), entry, sizeof (struct ram_partition_entry));
        ptable->ram_part_entry[i].start_address    = HYP_PT_TOP;
        ptable->ram_part_entry[i].length           = start + length - HYP_PT_TOP;
        ptable->ram_part_entry[i].available_length = start + length - HYP_PT_TOP;
        ptable->num_partitions++;
        ramptable[ddrpartcount].address = HYP_PT_TOP;
        ramptable[ddrpartcount].length  = start + length - HYP_PT_TOP;
        ddrpartcount++;
      }
    }
  } else if (idx < 0) {
    HYP_LOGN (HYP_LOG_FATAL, "Ram Partition Table error.  Fail to initalize Hyp PT table.  No suitible partition found");
    addr = 0;
  } else {
    entry = &ptable->ram_part_entry[idx];
    start = entry->start_address;
    if (start + required_PT_space > HYP_PT_TOP) {
      HYP_LOGN (HYP_LOG_FATAL, "Ram Partition Table error.  Fail to initalize Hyp PT table.  Not enough space! idx = %d", idx);
      addr = 0;
    } else {
      /* As in stock, ramptable is indexed with the partition table index here. */
      entry->available_length -= required_PT_space;
      ramptable[idx].length   -= required_PT_space;
      addr                     = entry->available_length + start;
    }
  }

  if (ddrpartcount > RAM_NUM_PART_ENTRIES) {
    HYP_LOGN (HYP_LOG_FATAL, "Ram Partition Table Warning. Table filled completely.  Fail to Mark End of Partition list.");
  } else {
    ramptable[ddrpartcount].address = (uint64)-1;
    ramptable[ddrpartcount].length  = 0;
  }

  g_hyp_pt_addr = addr;
}

#else

/**
  Size the dynamic stage-2 page table pool from the usable DDR (8 MB per GB,
  rounded up to a whole GB, plus 1 MB) and carve it from the top of the
  SDRAM partition that leaves the highest base. Also builds ramptable, the
  SDRAM partition list used by hypGetRamPartitionTable.

  Without a valid SMEM partition table the stock default pool is used.

  Original: 0x857141b8
**/
void
hypPTAddrStartInit (
  void
  )
{
  uint32                      size;
  uint32                      ramptableSize;
  uint64                      required_PT_space;
  uint64                      available_DDR_length;
  int                         s2_index;
  int                         idx;
  uint64                      addr;
  int                         loop;
  int                         i;
  uint64                      tmp;
  usable_ram_partition_table  *ptable;

  ptable = (usable_ram_partition_table *)smem_get_addr (SMEM_USABLE_RAM_PARTITION_TABLE, &size);
  if (ptable == NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "ptable structure for HYP Dynamic PT base is NULL!");
    return;
  }

  if ((ptable->magic1 != RAM_PART_MAGIC1) || (ptable->magic2 != RAM_PART_MAGIC2)) {
    HYP_LOGN (HYP_LOG_ERROR, "Ram Partition Table Magic error. Use default value(%X).", HYP_PT_DEFAULT_ADDR);
    g_hyp_pt_space_size = HYP_PT_DEFAULT_SIZE;
    g_hyp_pt_addr       = HYP_PT_DEFAULT_ADDR;

    return;
  }

  if (ptable->version <= RAM_PART_VERSION_NO_AVAILABLE_LENGTH) {
    g_hyp_pt_space_size = HYP_PT_DEFAULT_SIZE;
    g_hyp_pt_addr       = HYP_PT_DEFAULT_ADDR;

    return;
  }

  if (ptable->num_partitions > RAM_NUM_PART_ENTRIES) {
    HYP_LOGN (HYP_LOG_FATAL, "ptable structure num_partitions > RAM_NUM_PART_ENTRIES");
    loop = RAM_NUM_PART_ENTRIES;
  } else {
    loop = (int)ptable->num_partitions;
  }

  //
  // Total usable SDRAM, rounded up to a whole GB.
  //
  available_DDR_length = 0;

  for (i = 0; i < loop; i++) {
    if (  (ptable->ram_part_entry[i].partition_category == RAM_PARTITION_SDRAM)
       && (ptable->ram_part_entry[i].partition_type == RAM_PARTITION_SYS_MEMORY))
    {
      available_DDR_length += ptable->ram_part_entry[i].available_length;
    }
  }

  if ((available_DDR_length % SIZE_1GB) != 0) {
    available_DDR_length += SIZE_1GB;
  }

  required_PT_space   = (available_DDR_length / SIZE_1GB) * HYP_PT_SPACE_PER_GB + HYP_PT_SPACE_EXTRA;
  g_hyp_pt_space_size = required_PT_space;

  //
  // Pick the SDRAM partition whose top leaves the highest pool base.
  //
  s2_index      = -1;
  idx           = -1;
  addr          = 0;
  ramptableSize = 0;
  ddrpartcount  = 0;

  for (i = 0; i < loop; i++) {
    if (  (ptable->ram_part_entry[i].partition_category == RAM_PARTITION_SDRAM)
       && (ptable->ram_part_entry[i].partition_type == RAM_PARTITION_SYS_MEMORY))
    {
      if (ptable->ram_part_entry[i].available_length >= required_PT_space) {
        tmp = ptable->ram_part_entry[i].available_length - required_PT_space + ptable->ram_part_entry[i].start_address;
        if (addr < tmp) {
          addr     = tmp;
          s2_index = i;
          idx      = (int)ramptableSize;
        }
      }

      ramptable[ramptableSize].address = ptable->ram_part_entry[i].start_address;
      ramptable[ramptableSize].length  = ptable->ram_part_entry[i].available_length;
      ramptableSize++;
      ddrpartcount = ramptableSize;
    }
  }

  ramptable[ramptableSize].address = (uint64)-1;
  ramptable[ramptableSize].length  = 0;

  g_hyp_pt_addr = addr;

  if ((s2_index < 0) || (idx < 0)) {
    hyp_log (HYP_LOG_FATAL, "Ram Partition Table error.  Fail to initalize Hyp PT table.");
  } else {
    ptable->ram_part_entry[s2_index].available_length -= required_PT_space;
    ramptable[idx].length                             -= required_PT_space;
  }
}

#endif

/**
  Test hook around hyp_mm_cold_init.

  Original: 0x85714414
**/
void
hyp_mm_cold_init_test_wrapper (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
  hyp_mm_cold_init (image_data_start_addr, image_data_end_addr);
}

/**
  Per-CPU warm boot: let the VM manager set up this core's translation
  registers.

  Original: 0x85714418
**/
void
hyp_mm_warm_init (
  void
  )
{
 #if QHYP_SDM855
  hyp_spectre_bhb_init ((uint32)hyp_current_cpu ());
 #endif
  if (VMManagerInit (0)) {
    HYP_LOGN (HYP_LOG_FATAL, "VMManagerInit failed");
  }
}

#if QHYP_SDM855

//
// Download mode backup of the hypervisor carve-out: the descriptor
// (hyp_dump_info) is published in shared IMEM next to its magic, and TZ is
// told to back the region up on a download-mode reset.
//
#define HYP_DLOAD_DUMP_IMEM_ADDR       0x146BFB20ULL
#define HYP_DLOAD_DUMP_MAGIC           0x44554D50u // "PMUD"
#define HYP_DLOAD_DUMP_VERSION         1u
#define HYP_DLOAD_DUMP_SRC             0x85700000ULL
#define HYP_DLOAD_DUMP_DST             0x85A00000ULL
#define HYP_DLOAD_DUMP_MAX_SIZE        0x2FD000ULL
#define TZ_DLOAD_MODE_BACKUP_ID        0x02000310u
#define TZ_DLOAD_MODE_BACKUP_PARAM_ID  0x80000000u

/**
  Describe the hypervisor carve-out (up to src_end) in hyp_dump_info, publish
  it in IMEM and register it with TZ for backup in download mode.
  Called by hyp_main on cold boot (QhypEntrySdm855.S) with hyp_main and the
  end of the buffer-alloc region.

  Original: 0x8571437c

  @return TRUE if TZ accepted the request and returned both response words
          non-zero.
**/
boolean
hyp_config_download_mode_backup (
  uint64_t  src_start,
  uint64_t  src_end
  )
{
  volatile uint32  *magic_p = (volatile uint32 *)HYP_DLOAD_DUMP_IMEM_ADDR;
  volatile uint64  *info_p  = (volatile uint64 *)(HYP_DLOAD_DUMP_IMEM_ADDR + 8);
  hyp_smc_rsp_t    rsp;
  uint64           size;

  *magic_p = HYP_DLOAD_DUMP_MAGIC;
  *info_p  = (uint64)&hyp_dump_info;

  //
  // As in stock, src_start is not used: the source is always the carve-out
  // base and only the size depends on src_end.
  //
  size = src_end - HYP_DLOAD_DUMP_SRC;
  if (size >= HYP_DLOAD_DUMP_MAX_SIZE) {
    size = HYP_DLOAD_DUMP_MAX_SIZE;
  }

  hyp_dump_info.magic_num                             = HYP_DLOAD_DUMP_MAGIC;
  hyp_dump_info.version_num                           = HYP_DLOAD_DUMP_VERSION;
  hyp_dump_info.num_of_entries                        = 1;
  hyp_dump_info.boot_dump_entry[0].region_source      = HYP_DLOAD_DUMP_SRC;
  hyp_dump_info.boot_dump_entry[0].region_destination = HYP_DLOAD_DUMP_DST;
  hyp_dump_info.boot_dump_entry[0].region_size        = size;

  if (hyp_make_smc (TZ_DLOAD_MODE_BACKUP_ID, TZ_DLOAD_MODE_BACKUP_PARAM_ID, HYP_SMC_AVMID_ANY, HYP_SMC_AARCH64, HYP_SMC_FAST_CALL, &rsp) != 0) {
    return FALSE;
  }

  return (rsp.data[0] != 0) && (rsp.data[1] != 0);
}

#endif

/**
  Unmap a range from the EL2 stage-1 table. check_disabled is unused.

  Original: 0x85714448
**/
IxErrnoType
HMM_Unmap (
  uint64_t  va,
  uint64_t  size,
  int       check_disabled
  )
{
  return VMUnmap (AC_VM_HYP, va, size);
}

/**
  Return the usable RAM partition table (ramptable) and its entry count.

  Original: 0x85714460
**/
memory_region *
hyp_get_available_regions (
  uint32_t  *region_count
  )
{
  if (region_count) {
    *region_count = ddrpartcount;
    return ramptable;
  } else {
    HYP_LOGN (HYP_LOG_FATAL, "ERROR : NULL passed in as region_count");
    return 0;
  }
}

/**
  Self-test of hypGetRamPartitionTable against the cached partition count.

  Original: 0x857144a0
**/
void
testGetRamPartTableFunc (
  void
  )
{
  uint32                       out_rampttable_count;
  ram_part_export_table_entry  out_rampttable[RAM_NUM_PART_ENTRIES + 1];

  out_rampttable_count = 0;
  if (hypGetRamPartitionTable (out_rampttable, ARRAY_SIZE (out_rampttable), &out_rampttable_count)) {
    hyp_log (HYP_LOG_ERROR, "ERROR : Failed to fetch Ram Partition Table.");
  } else if (out_rampttable_count == ddrpartcount) {
    hyp_log (HYP_LOG_ERROR, "SUCCESS : Ram Partition Table fetched.");
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "ERROR : Ram partition count mismatch.");
  }
}

/**
  Base of the hypervisor page table pool, before the per-device offset.

  Original: 0x8571453c
**/
uint64
hypPTAddrStartGet (
  void
  )
{
  return g_hyp_pt_addr;
}

/**
  Original: 0x85714548. Also inlined into isHypMemory in stock.
**/
__attribute__ ((always_inline)) int64
hypPTPhysOffsetGet (
  void
  )
{
  return g_hyp_pt_offset;
}

/**
  Size of the hypervisor page table pool.

  Original: 0x85714554
**/
uint64
hypPTSpaceSize (
  void
  )
{
  return g_hyp_pt_space_size;
}

/**
  Full-system data synchronization barrier.

  Original: 0x85714560
**/
void
memory_barrier (
  void
  )
{
  __dsb (0xFu);
}
