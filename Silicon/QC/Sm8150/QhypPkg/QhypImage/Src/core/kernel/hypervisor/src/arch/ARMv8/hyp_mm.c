/** @file
  QHYP port of core/kernel/hypervisor/src/arch/ARMv8/hyp_mm.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static uint32                              bHypXPropHandle;
static DevCfgMemAddr                       ghPropHypX[2];
static DALSYSPropertyVar                   PropVarHypX;
static uint32                              ddrpartcount;
static struct ram_part_export_table_entry  ramptable[33];

/* No address: declared in the stock debug info, not placed in the image. */
qhee_dload_dump_region_info_type_t  hyp_dump_info;

/* 0x8575a9b8 HYP_RW */
uint32  hyp_psci_version = 0xdeadd00d;

/* 0x8575a9bc HYP_RW */
uint32  hyp_secure_device_state = 0xffffffff;

/* 0x8575a9c0 HYP_RW */
uint32  hyp_enable_dvm = 1;

/* 0x8575a9c4 HYP_RW */
uint32  hyp_enable_smc_log = 1;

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

/* 0x85774ad4 HYP_RW */
uint32  hyp_dcc_config_base;

/* 0x85774ad8 HYP_RW */
uint32  hyp_dcc_config_size;

/* 0x85774adc HYP_RW */
uint32  hyp_dcc_sram_base;

/* 0x85774ae0 HYP_RW */
uint32  hyp_dcc_sram_size;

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

/* 0x858a2958 HYP_ZI */
uint32  hyp_map_debug_ranges_flag;

/* 0x858a295c HYP_ZI */
uint32  hyp_num_debug_ranges;

/* 0x858a2960 HYP_ZI */
uint32  hyp_debug_ranges[16][2];

/* 0x858a29e0 HYP_ZI */
uint32  hyp_fusion_plat_types_count;

/* 0x858a29e4 HYP_ZI */
uint32  hyp_fusion_remap_regions_table[4][2];

/* 0x858a2a04 HYP_ZI */
uint32  hyp_num_sk_map_reserved_ranges;

/* 0x858a2a08 HYP_ZI */
uint32  hyp_sk_map_reserved_ranges[8][2];

/* 0x858a2a48 HYP_ZI */
uint32  hyp_num_socdata_exclude_range;

/* 0x858a2a4c HYP_ZI */
uint32  hyp_socdata_exclude_range[3][2];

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
static struct ram_part_export_table_entry  ramptable[33];

//
// Data without debug information (types and values recovered from the image)
//

//
// Code
//

// Original: 0x85712048
int
unmap_Hyp_from_HLOS_S2 (
  void
  )
{
  IxErrnoType  status;

  status = VMUnmap (AC_VM_HLOS, 0x85700000, 0x600000u);
  if (status) {
    hyp_log (4u, "Failed to unmap Hypervisor from HLOS Stage 2");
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
    hyp_log (4u, "Failed to map Hypervisor DIAG to HLOS PT");
  }

  tz_diag_addr = (*(volatile uint32 *)0x146BF720ULL);

  ac_map_attr.uSize          = 0x3000;
  ac_map_attr.uInputAddr     = tz_diag_addr;
  ac_map_attr.uOutputAddr    = tz_diag_addr;
  ac_map_attr.uPermissions   = VM_PERM_R;
  ac_map_attr.eShareability  = AC_MEMORY_SHAREABLE_NONE;
  ac_map_attr.eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  if (ACSmmuMapIoRange (AC_VM_HLOS, &ac_map_attr, 1u)) {
    hyp_log (4u, "Failed to map TZ DIAG region to HLOS PT");
  }

  return 0;
}

// Original: 0x85712198
void
initHypPT (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
  VMMapAttr_t        vm_map_attr;
  VMPageTableAttr_t  pPageTableAttr;
  VMMapAttr_t        pMapAttrvar;

  pPageTableAttr.inputBitSize  = 36;
  pPageTableAttr.outputBitSize = 36;
  if (VMCreate (AC_VM_HYP, 0, &pPageTableAttr)) {
    hyp_log (4u, "Failed to create AC_VM_HYP VM");
  }

  pMapAttrvar.inputAddr         = 2238709760LL;
  pMapAttrvar.outputAddr        = 2238709760LL;
  *(_QWORD *) &pMapAttrvar.perm = 0x300000005LL;
  pMapAttrvar.size              = image_data_start_addr - 2238709760u;
  pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  if (VMMap (AC_VM_HYP, &pMapAttrvar)) {
    hyp_log (4u, "Failed to map hyp code");
  }

  pMapAttrvar.inputAddr         = image_data_start_addr;
  pMapAttrvar.outputAddr        = image_data_start_addr;
  pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  pMapAttrvar.size              = image_data_end_addr - image_data_start_addr;
  *(_QWORD *) &pMapAttrvar.perm = 0x300000006LL;
  if (VMMap (AC_VM_HYP, &pMapAttrvar)) {
    hyp_log (4u, "Failed to map hyp data");
  }

  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
  vm_map_attr.size       = g_hyp_pt_space_size;
  vm_map_attr.inputAddr  = g_hyp_pt_offset + g_hyp_pt_addr;
  vm_map_attr.outputAddr = g_hyp_pt_offset + g_hyp_pt_addr;
  if (VMMap (AC_VM_HYP, &vm_map_attr)) {
    hyp_log (4u, "Failed to map page table memory");
  }

  vm_map_attr.perm       = VM_PERM_RW;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  vm_map_attr.inputAddr  = (uint64_t)hyp_log_base;
  vm_map_attr.outputAddr = (uint64_t)hyp_log_base;
  vm_map_attr.size       = (_BYTE *)hyp_log_limit - (_BYTE *)hyp_log_base;
  if (VMMap (AC_VM_HYP, &vm_map_attr)) {
    hyp_log (4u, "Failed to map DIAG memory range");
  }

  vm_map_attr.cacheAttr         = VM_CACHE_OUTER_NC_INNER_NC;
  vm_map_attr.outputAddr        = (uint64_t)hyp_buff_region_base;
  *(_QWORD *) &vm_map_attr.perm = 0x300000006LL;
  vm_map_attr.size              = 0x80000;
  vm_map_attr.inputAddr         = (uint64_t)hyp_buff_region_base;
  if (VMMap (AC_VM_HYP, &vm_map_attr)) {
    hyp_log (4u, "Failed to map hyp allocate region during cold boot");
  }

  vm_map_attr.cacheAttr         = VM_CACHE_OUTER_NC_INNER_NC;
  vm_map_attr.outputAddr        = (uint64_t)hyp_shm_heap_base;
  *(_QWORD *) &vm_map_attr.perm = 0x300000006LL;
  vm_map_attr.size              = 0x10000;
  vm_map_attr.inputAddr         = (uint64_t)hyp_shm_heap_base;
  if (VMMap (AC_VM_HYP, &vm_map_attr)) {
    hyp_log (4u, "Failed to map hyp shared memory bridge region");
  }

  pMapAttrvar.inputAddr         = 2244988928LL;
  pMapAttrvar.outputAddr        = 2244988928LL;
  pMapAttrvar.size              = 12288;
  *(_QWORD *) &pMapAttrvar.perm = 0x300000004LL;
  pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  if (VMMap (AC_VM_HYP, &pMapAttrvar)) {
    hyp_log (4u, "Failed to map Dev Cfg region");
  }

  vm_map_attr.outputAddr        = 0x20000;
  *(_QWORD *) &vm_map_attr.perm = 0x300000006LL;
  vm_map_attr.size              = 486408192;
  vm_map_attr.inputAddr         = 0x20000;
  vm_map_attr.cacheAttr         = VM_CACHE_DEVICE_nGnRE;
  if (VMMap (AC_VM_HYP, &vm_map_attr)) {
    hyp_log (4u, "Failed to map device memory range");
  }

  if (VMSetTranslationStatus (AC_VM_HYP, 1u)) {
    hyp_log (4u, "Failed to enable AC_VM_HYP");
  }
}

// Original: 0x85712454
IxErrnoType
HMM_Map (
  const HMM_attr_t  *p_map_attr,
  int               check_disabled
  )
{
  uint64_t     pa;
  uint64_t     size;
  VMPerm_t     perm;
  VMMapAttr_t  mapAttr;

  pa                 = p_map_attr->pa;
  size               = p_map_attr->size;
  perm               = p_map_attr->perm;
  mapAttr.inputAddr  = p_map_attr->va;
  mapAttr.outputAddr = pa;
  mapAttr.size       = size;
  mapAttr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
  mapAttr.perm       = perm;
  mapAttr.shareAttr  = VM_SHARE_INNER;
  return VMMap (AC_VM_HYP, &mapAttr);
}

// Original: 0x857124c0
uint64
hypPTPhysAddrStartGet (
  void
  )
{
  return g_hyp_pt_offset + g_hyp_pt_addr;
}

// Original: 0x857124d8
uint32
hypx_get_secure_state (
  void
  )
{
  return hyp_secure_device_state;
}

// Original: 0x857124e4
int
hypx_map_memory_el2 (
  uint64   ipa,
  uint64   size,
  boolean  map
  )
{
  VMMapAttr_t  mapAttr;

  mapAttr.inputAddr         = ipa;
  mapAttr.outputAddr        = ipa;
  mapAttr.size              = size;
  *(_QWORD *) &mapAttr.perm = 0x300000006LL;
  mapAttr.cacheAttr         = VM_CACHE_OUTER_NC_INNER_NC;
  if (map) {
    return VMMap (AC_VM_HYP, &mapAttr);
  } else {
    return VMUnmap (AC_VM_HYP, ipa, size);
  }
}

// Original: 0x85712568
// Note: hypxentry is a data pointer (HypX code address); decompiler type note only.
int
DalConfigChkHypX (
  void
  )
{
  DALResult    PropertyValue;
  uint32       dwVal;
  uint32       value;
  uint32       value2;
  VMMapAttr_t  mapAttr;

  if (!bHypXPropHandle) {
    if (DALSYS_GetDALPropertyHandleStrEx ("HypX", ghPropHypX, DEVCFG_PROP_INFO_OEM)) {
      value = 64017;
      goto LABEL_19;
    }

    bHypXPropHandle = 2577;
  }

  PropertyValue = DALSYS_GetPropertyValue (ghPropHypX, "HypXVersion", 0, &PropVarHypX);
  dwVal         = PropVarHypX.Val.dwVal;
  if (PropertyValue) {
    dwVal = 0;
  }

  hypx_version = dwVal;
  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXCodeAddr", 0, &PropVarHypX)) {
    value = 64015;
LABEL_19:
    bHypXPropHandle = value;
    return 1;
  }

  hypxentry = PropVarHypX.Val.pbVal;
  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXSize", 0, &PropVarHypX)) {
    value = 64014;
    goto LABEL_19;
  }

  hypxsz = (uint64)PropVarHypX.Val.pbVal;
  if (DALSYS_GetPropertyValue (ghPropHypX, "HypXDataAddr", 0, &PropVarHypX)) {
    value = 64013;
    goto LABEL_19;
  }

  hypxdata = (uint64)PropVarHypX.Val.pbVal;
  if (!PropVarHypX.Val.pbVal || !hypxentry || !hypxsz) {
    value = 64012;
    goto LABEL_19;
  }

  mapAttr.inputAddr         = (uint64_t)hypxentry;
  mapAttr.outputAddr        = (uint64_t)hypxentry;
  mapAttr.size              = PropVarHypX.Val.pbVal - (byte *)hypxentry;
  *(_QWORD *) &mapAttr.perm = 0x300000005LL;
  mapAttr.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  if (VMMap (AC_VM_HYP, &mapAttr)) {
    value = 64011;
    goto LABEL_19;
  }

  mapAttr.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  mapAttr.outputAddr        = hypxdata;
  *(_QWORD *) &mapAttr.perm = 0x300000006LL;
  mapAttr.size              = (uint64_t)hypxentry + hypxsz - hypxdata;
  mapAttr.inputAddr         = hypxdata;
  if (VMMap (AC_VM_HYP, &mapAttr)) {
    value = 64010;
    goto LABEL_19;
  }

  if (hypx_version) {
    if (hypx_version < 0x10000) {
      value = 64007;
      goto LABEL_19;
    }

    g_qhee_fpt.fpt_v1_0.hypx_el2_map_func       = hypx_map_memory_el2;
    g_qhee_fpt.fpt_v1_0.hypx_lock_region_func   = ACLockRegion;
    g_qhee_fpt.fpt_v1_0.hypx_unlock_region_func = ACUnlockRegion;
    g_qhee_fpt.fpt_v1_0.hypx_log_func           = Hypx_log_func_wrapper;
    g_qhee_fpt.fpt_v1_0.hypx_error_fatal_func   = Hypx_log_fatal_wrapper;
    g_qhee_fpt.fpt_v1_0.hypx_get_secstate_func  = hypx_get_secure_state;
    if (((hypxEntryHandleFPT)hypxentry)(hypx_version, &hypxSMC, &g_qhee_fpt, &g_oem_fpt)) {
      value2 = 64008;
LABEL_28:
      hypxSMC         = 0;
      hypxcallback    = 0;
      bHypXPropHandle = value2;
      return 1;
    }

    hypxcallback = g_oem_fpt.fpt_v1_0.hypx_smc_callback;
  } else {
    if (((hypxEntryHandle)hypxentry)(
  ACHlosMapMemoryRange,
  Hypx_log_fatal_wrapper,
  Hypx_read_write_reg,
  &hypxSMC,
  &hypxcallback,
  &hypxTrapHandler
  ))
    {
      value2 = 64009;
      goto LABEL_28;
    }

    if (map_HLOS_for_Hypx ()) {
      hyp_log (4u, "Failed to map HLOS for HypX");
    }
  }

  hyp_log (3u, "~~~~~HYPX REGISTRATION SUCCESS~~~~~");
  return 0;
}

// Original: 0x8571288c
IxErrnoType
map_HLOS_for_Hypx (
  void
  )
{
  IxErrnoType                  HLOS_ddrMap;
  uint32                       value;
  int                          value2;
  int                          value3;
  uint64_t                     length;
  uint64_t                     address;
  VMMapAttr_t                  pMapAttrvar;
  uint32                       ramPartCount;
  ram_part_export_table_entry  ddrMapTable[33];

  memset (ddrMapTable, 0, sizeof (ddrMapTable));
  ramPartCount = 0;
  HLOS_ddrMap  = get_HLOS_ddrMap (ddrMapTable, &ramPartCount, 0x21u);
  if (HLOS_ddrMap) {
    hyp_log (3u, "Failed get_HLOS_ddrMap in map_HLOS_for_Hypx");
    return HLOS_ddrMap;
  }

  value = ramPartCount;
  if (ramPartCount) {
    value2 = 0;
    do {
      value3 = value2;
      length = ddrMapTable[value2].length;
      if (length) {
        pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
        address                       = ddrMapTable[value2].address;
        pMapAttrvar.size              = length;
        pMapAttrvar.inputAddr         = address;
        pMapAttrvar.outputAddr        = address;
        *(_QWORD *) &pMapAttrvar.perm = 0x300000006LL;
        HLOS_ddrMap                   = VMMap (AC_VM_HYP, &pMapAttrvar);
        if (HLOS_ddrMap) {
          hyp_log (3u, "failed to map HLOS partition for HypX");
          return HLOS_ddrMap;
        }

        value = ramPartCount;
      }

      value2 = value3 + 1;
    } while (value3 + 1 < value);
  }

  HLOS_ddrMap            = E_SUCCESS;
  bHlosRegionMappedinEl2 = 1;
  return HLOS_ddrMap;
}

// Original: 0x857129a4
boolean
check_region_within (
  uint64  exclude_region_base,
  uint64  part_base,
  uint64  exclude_region_end,
  uint64  part_end
  )
{
  return exclude_region_base >= part_base && exclude_region_end <= part_end;
}

// Original: 0x857129bc
uint32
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

// Original: 0x85712a04
IxErrnoType
hypExcludeRegionFromRamPartition (
  uint64                              exclude_region_base,
  uint32                              exclude_size,
  uint32                              index,
  struct ram_part_export_table_entry  *ddrMapTable,
  uint32                              ddrMapTableMaxCount,
  uint32                              *emptyPtIndex
  )
{
  ram_part_export_table_entry  *part_end;
  uint64                       address;
  uint64                       address2;
  uint64                       *p_length;
  uint64                       value;
  IxErrnoType                  result;
  uint64                       value2;
  int64                        value3;
  ram_part_export_table_entry  *part_base;

  part_end = &ddrMapTable[index];
  address  = part_end->address;
  address2 = exclude_region_base + exclude_size;
  p_length = &part_end->length;
  value    = part_end->length + part_end->address;
  if ((part_end->address <= exclude_region_base) && (value >= address2)) {
    value3    = *emptyPtIndex;
    *p_length = exclude_region_base - address;
    if ((uint32)value3 >= ddrMapTableMaxCount) {
      hyp_log (3u, "No empty RAM partition entry avaliable!");
      return E_OUT_OF_RANGE;
    } else {
      part_base          = &ddrMapTable[value3];
      part_base->address = address2;
      part_base->length  = value - address2;
      *emptyPtIndex      = value3 + 1;
      return E_SUCCESS;
    }
  } else {
    if ((value < address2) && (address <= exclude_region_base) && (value > exclude_region_base)) {
      value2 = exclude_region_base - address;
      goto LABEL_19;
    }

    result = E_SUCCESS;
    if ((address > exclude_region_base) && (address2 > address)) {
      value2 = value - address2;
      if (value >= address2) {
        part_end->address = address2;
LABEL_19:
        result    = E_SUCCESS;
        *p_length = value2;
      }
    }
  }

  return result;
}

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
    hyp_log (3u, "Failed hypGetRamPartitionTable in get_HLOS_ddrMap");
    return status;
  }

  for (part = 0; part < *ramPartCount; part++) {
    status = hypExcludeRegionFromRamPartition (0x85700000, 0x600000u, part, ddrMapTable, ddrMapTableMaxCount, ramPartCount);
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

// Original: 0x85712db0
IxErrnoType
hypGetRamPartitionTable (
  struct ram_part_export_table_entry  *out_rampttable,
  uint32                              rampttable_max_len,
  uint32                              *out_rampttable_count
  )
{
  uint32  ddrpartcount2;
  int64   value;
  uint64  *p_length;
  uint64  *ptr;
  uint64  value2;
  uint64  value3;

  if (!out_rampttable || !out_rampttable_count) {
    hyp_log (3u, "input pointer is NULL!");
    return E_FAILURE;
  }

  ddrpartcount2 = ddrpartcount;
  if (ddrpartcount > rampttable_max_len) {
    hyp_log (3u, "input table size is NOT sufficient!");
    return E_FAILURE;
  }

  value    = 0;
  p_length = &out_rampttable->length;
  ptr      = &ramptable[0].length;
  do {
    value2 = *(ptr - 1);
    value3 = *ptr;
    ++value;
    ptr            += 2;
    *(p_length - 1) = value2;
    *p_length       = value3;
    p_length       += 2;
  } while (value != ddrpartcount2 + 1);

  *out_rampttable_count = ddrpartcount2;
  return E_SUCCESS;
}

// Original: 0x85712e38
IxErrnoType
isHypMemory (
  uint64_t  inputAddr,
  uint64_t  size,
  boolean   *isHyp
  )
{
  uint64_t  value;
  uint64_t  value2;
  uint64    value3;
  uint64    value4;
  uint64    value5;

  if (!isHyp) {
    return E_INVALID_ARG;
  }

  value  = inputAddr & 0xFFFFFFFFFFFFF000LL;
  value2 = (size + 4095) & 0xFFFFFFFFFFFFF000LL;
  value3 = value2 + (inputAddr & 0xFFFFFFFFFFFFF000LL);
  if (__CFADD__ (value2, inputAddr & 0xFFFFFFFFFFFFF000LL)) {
    hyp_log (3u, "Integer Overflow in isHypMemory - addr: %lu size: %lu", value, value2);
    return E_OUT_OF_RANGE;
  } else if (  ((value >> 20 < 0x857) || (value3 >= 0x85D00001))
            && (((value - 2238709760u) >> 21 > 2) || (value3 <= 0x85D00000))
            && ((value >> 20 > 0x856) || (value3 - 2238709761u >= 0x600000))
            && (  (value4 = g_hyp_pt_offset + g_hyp_pt_addr,
                   value5 = g_hyp_pt_offset + g_hyp_pt_addr + g_hyp_pt_space_size,
                   (value < g_hyp_pt_offset + g_hyp_pt_addr))
               || (value3 > value5))
            && ((value3 <= value5) || (value < value4) || (value >= value5))
            && ((value >= value4) || (value3 <= value4) || (value3 > value5)))
  {
    *isHyp = 0;
    return E_SUCCESS;
  } else {
    *isHyp = 1;
    return E_BAD_ADDRESS;
  }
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

// Original: 0x85712f50
IxErrnoType
remap_region (
  ACVirtualMachineId  vmid,
  VMMapAttr_t         *pMapAttr
  )
{
  IxErrnoType  status;

  if (VMUnmap_NoCommit_Forced (vmid, pMapAttr->inputAddr, pMapAttr->size)) {
    hyp_log (4u, "remap_region: Failed to unmap region from EL2 0x%x:0x%x", pMapAttr->inputAddr, pMapAttr->size);
  }

  VMCommitMappings (vmid);
  status = VMMap_NoCommit_Forced (vmid, pMapAttr);
  VMCommitMappings (vmid);
  return status;
}

// Original: 0x85712fb4
void
clean_evict_rw_workaround (
  void
  )
{
  uint32       value;
  uint32       *ptr;
  uint64_t     size2;
  uint64_t     inputAddr2;
  uint32       value2;
  uint32       *ptr2;
  uint64_t     inputAddr3;
  uint64_t     size3;
  bool         flag;
  VMMapAttr_t  mapAttr;

  mapAttr.inputAddr  = 2248146944LL;
  mapAttr.outputAddr = 2248146944LL;
  mapAttr.size       = 0x200000;
  mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
  mapAttr.perm       = VM_PERM_RW;
  if (remap_region (AC_VM_HYP, &mapAttr)) {
    hyp_log (4u, "Failed to remap SMEM from EL2");
  } else {
    hyp_log (3u, "Mapped SMEM as non-cached to EL2");
  }

  if (hyp_num_uncached_ranges) {
    value = 0;
    do {
      ptr                = hyp_uncached_ranges[value];
      mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
      mapAttr.perm       = VM_PERM_RW;
      inputAddr2         = *ptr;
      size2              = ptr[1];
      mapAttr.inputAddr  = inputAddr2;
      mapAttr.outputAddr = inputAddr2;
      mapAttr.size       = size2;
      if (remap_region (AC_VM_HYP, &mapAttr)) {
        hyp_log (4u, "Failed to remap region from EL2 0x%x:0x%x", LODWORD (mapAttr.inputAddr), LODWORD (mapAttr.size));
      } else {
        hyp_log (3u, "Mapped region <%d> as non-cached to EL2", value);
      }

      ++value;
    } while (value < hyp_num_uncached_ranges);
  } else {
    value = 0;
  }

  if (hyp_is_fusion_device_flag && hyp_fusion_plat_types_count) {
    value2 = 0;
    do {
      ptr2              = hyp_fusion_remap_regions_table[value2];
      inputAddr3        = *ptr2;
      size3             = ptr2[1];
      mapAttr.size      = size3;
      mapAttr.inputAddr = inputAddr3;
      if ((_DWORD)inputAddr3) {
        flag = (_DWORD)size3 == 0;
      } else {
        flag = 1;
      }

      if (!flag) {
        mapAttr.outputAddr = inputAddr3;
        mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
        mapAttr.perm       = VM_PERM_RW;
        if (remap_region (AC_VM_HYP, &mapAttr)) {
          hyp_log (4u, "Failed to remap region from EL2 0x%x:0x%x", LODWORD (mapAttr.inputAddr), LODWORD (mapAttr.size));
        } else {
          hyp_log (3u, "Mapped region <%d> as non-cached to EL2", value);
        }
      }

      ++value2;
    } while (value2 < hyp_fusion_plat_types_count);
  }
}

// Original: 0x85713190
void
protect_oem_ranges (
  void
  )
{
  uint32  value;
  uint32  *ptr;

  if (hyp_num_protected_ranges) {
    value = 0;
    do {
      ptr = hyp_protected_ranges[value];
      if (VMUnmap (AC_VM_HLOS, *ptr, ptr[1])) {
        hyp_log (4u, "Failed to protect OEM region from HLOS 0x%x:0x%x", *ptr, ptr[1]);
      } else {
        hyp_log (3u, "Protected OEM region <%d> from HLOS", value);
      }

      ++value;
    } while (value < hyp_num_protected_ranges);
  }
}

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
      hyp_log (4u, "Failed to map debug region for HLOS 0x%x:0x%x", LODWORD (mapAttr.inputAddr), LODWORD (mapAttr.size));
    } else {
      hyp_log (3u, "Mapped debug region <%d> for HLOS", range_count);
    }
  }
}

//
// Shared IMEM cookie that receives the address of g_hyp_el1_spInfo, with the
// save-area format in its low bits.
//
#define HYP_EL1_SP_TABLE_IMEM_ADDR  0x146BFB20ULL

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

// Original: 0x8571335c
void
hyp_global_consts_init (
  void
  )
{
  int                              smc;
  DALResult                        PlatformInfo;
  DalPlatformInfoPlatformInfoType  plat;
  hyp_smc_rsp_t                    rsp;
  uint32                           secure_state;

  *(_QWORD *) &plat.platform = 0;
  *(_QWORD *) &plat.subtype  = 0;

  //
  // Fuse-derived secure state. A clear bit means the feature is enabled.
  //
  if (!hyp_make_smc (0x2000604u, 0x80000000u, 0x7FFFFFFFu, 1u, 0, &rsp)) {
    secure_state            = (uint32)rsp.data[0];
    hyp_secure_device_state = ~secure_state & 0x7F;
    if ((secure_state & 1) == 0) {
      hyp_secure_device_flag = 1;
    }

    if ((secure_state & 4) == 0) {
      hyp_debug_disble_fuse_flag = 1;
    }
  }

  //
  // PSCI_VERSION. Stock sets bit 31 (response wanted) but passes no response
  // pointer, so hyp_make_smc picks up x5 as left by the previous SMC. That
  // SMC entered TZ with x5 = 0 (an unused parameter) and TZ preserves x4-x7,
  // so the pointer is NULL and the result store is skipped. Pass NULL.
  //
  smc = hyp_make_smc (0x4000000u, 0x80000000u, 0x7FFFFFFFu, 0, 1u, (hyp_smc_rsp_t *)NULL);
  if (smc == -1) {
    hyp_log (3u, "hyp_global_init: PSCI call failed", -1);
  } else {
    hyp_psci_version = smc;
    hyp_log (3u, "hyp_global_consts_init: psci version:%08x", smc);
  }

  if (!PlatformInfo_Init ()) {
    PlatformInfo = PlatformInfo_GetPlatformInfo (&plat);
    if (PlatformInfo) {
      hyp_log (3u, "hyp_global_init: PlatformInfo_GetPlatformInfo failed: %x", PlatformInfo);
    } else if (plat.fusion == 1) {
      hyp_is_fusion_device_flag = 1;
    }
  }
}

#define DAL_SUCCESS  0    // DALResult success code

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
      hyp_log (3u, "hyp_devcfg_init: Could not find property: " Name);                \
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
    hyp_log (3u, "hyp_devcfg_init: Could not find properties collection");
    return;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_enable_dvm", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_enable_dvm = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_tph_debug_loading", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find oem property");
  } else {
    g_hyp_tph_debug_loading = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_ipa_based_safe_eco_swa", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_ipa_based_safe_eco_swa property");
  } else {
    hyp_ipa_based_safe_eco_swa = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_safe_eco_swa", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_safe_eco_swa property");
  } else {
    hyp_safe_eco_swa = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_sram_base", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_dcc_sram_base property");
  } else {
    hyp_dcc_sram_base = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_sram_size", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_dcc_sram_size property");
  } else {
    hyp_dcc_sram_size = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_config_base", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_dcc_config_base property");
  } else {
    hyp_dcc_config_base = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_dcc_config_size", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_dcc_config_size property");
  } else {
    hyp_dcc_config_size = PropVar.Val.dwVal;
  }

  if (DALSYS_GetDALPropertyHandleStrEx ("/dev/hyp_config_oem", (DALSYSPropertyHandle)hProps_oem, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find oem properties collection");
    return;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_secure_mor_enabled", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find hyp_secure_mor_enabled property");
  } else {
    hyp_secure_mor_enabled = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_secure_launch_enabled", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find oem property");
  } else {
    hyp_secure_launch_enabled = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mdp_db_start", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mdp_db_start = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_mdp_db_len", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_mdp_db_len = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_tz_reserved_start", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_tz_reserved_start = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_tz_reserved_len", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property");
  } else {
    hyp_tz_reserved_len = PropVar.Val.dwVal;
  }

  // Stock reads this one from the base collection, not the OEM one.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_secure_dcc_enable", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find the property hyp_secure_dcc_enable");
  } else {
    hyp_secure_dcc_enabled = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_clean_evict_SWA_flag", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find the hyp_clean_evict_SWA_flag");
  } else {
    hyp_clean_evict_SWA_flag = PropVar.Val.dwVal;
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_map_debug_ranges_flag", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find the hyp_map_debug_ranges_flag");
  } else {
    hyp_map_debug_ranges_flag = PropVar.Val.dwVal;
  }

  // The count property name in the log differs from the property itself in stock.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_protected_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_num_prot_ranges");
  } else {
    hyp_num_protected_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_protected_ranges", hyp_num_protected_ranges, hyp_protected_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_uncached_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_num_uncached_ranges");
  } else {
    hyp_num_uncached_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_uncached_ranges", hyp_num_uncached_ranges, hyp_uncached_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_debug_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_num_debug_ranges");
  } else {
    hyp_num_debug_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_debug_ranges", hyp_num_debug_ranges, hyp_debug_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_sk_map_reserved_ranges", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_num_sk_map_reserved_ranges");
  } else {
    hyp_num_sk_map_reserved_ranges = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_sk_map_reserved_ranges", hyp_num_sk_map_reserved_ranges, hyp_sk_map_reserved_ranges);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_num_socdata_exclude_range", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_num_socdata_exclude_range");
  } else {
    hyp_num_socdata_exclude_range = PropVar.Val.dwVal;
  }

  HYP_DEVCFG_GET_RANGES ((DALSYSPropertyHandle)hProps_oem, "hyp_socdata_exclude_range", hyp_num_socdata_exclude_range, hyp_socdata_exclude_range);

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_fusion_plat_types_count", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_fusion_plat_types_count");
  } else {
    hyp_fusion_plat_types_count = PropVar.Val.dwVal;
  }

  // Unlike the other tables, stock does not write the copied count back here.
  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps, "hyp_fusion_remap_regions_table", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_fusion_remap_regions_table");
  } else {
    for (range_count = 0;
         (range_count < hyp_fusion_plat_types_count)
         && (range_count < sizeof (hyp_fusion_remap_regions_table) / sizeof (hyp_fusion_remap_regions_table[0]))
         && (range_count < PropVar.dwLen / 2);
         range_count++)
    {
      hyp_fusion_remap_regions_table[range_count][0] = PropVar.Val.pdwVal[2 * range_count];
      hyp_fusion_remap_regions_table[range_count][1] = PropVar.Val.pdwVal[2 * range_count + 1];
    }
  }

  if (DALSYS_GetPropertyValue ((DALSYSPropertyHandle)hProps_oem, "hyp_enable_smc_log", 0, &PropVar) != DAL_SUCCESS) {
    hyp_log (3u, "hyp_devcfg_init: Could not find property: hyp_enable_smc_log");
  } else {
    hyp_enable_smc_log = PropVar.Val.dwVal;
  }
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
    hyp_log (3u, "ERROR: memory region not mapped for sec mor: %d\n", result);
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
  IxErrnoType     result;
  uint32          ramPartCount = 0;
  volatile int    debug        = 0;
  int             mor_status;
  hyp_smc_rsp_t   rsp          = { 0 };
  memory_region   *ddrMapTable;

  (void)debug;

  ddrMapTable = (memory_region *)hyp_alloc_buffer_shm_bridge (SECURE_MOR_MAX_REGIONS * sizeof (memory_region));
  if (ddrMapTable == NULL) {
    hyp_log (4u, "ERROR : Failed hyp_alloc_buffer_shm_bridge in secure_mor");
  }

  result = hyp_make_smc (TZ_SEC_HALT_STATUS_ID, TZ_SEC_HALT_STATUS_PARAM_ID, 0x7FFFFFFFu, 1u, 1u, &rsp);
  if (result != E_SUCCESS) {
    hyp_log (4u, "ERROR : Failed to get sec halt status.");
    mor_status = 1;
  } else {
    mor_status = (int)rsp.data[0];
  }

  if (get_HLOS_ddrMap (ddrMapTable, &ramPartCount, SECURE_MOR_MAX_REGIONS) != 0) {
    hyp_log (4u, "Failed get_HLOS_ddrMap in secure_mor");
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
        hyp_log (4u, "Failed hypExcludeRegionFromRamPartition in secure_mor");
      }

      if ((mor_status == 1) && (ddrMapTable[i].length != 0)) {
        secure_mor_zero (ddrMapTable[i].address, ddrMapTable[i].length);
      }
    }
  }

  if (mor_status == 1) {
    pm_app_mor_set_sdam_flag (1u);
    hyp_make_smc (PSCI_SYSTEM_RESET_ID, 0, 0x7FFFFFFFu, 1u, 1u, NULL);
    hyp_log (4u, "ERROR : PSCI Reset Failed");
  }

  cache_d_clean_and_inval_region ((v_addr_t)ddrMapTable, ramPartCount * sizeof (memory_region));
  result = hyp_make_smc (
             TZ_SECURE_MOR_REGIONS_ID,
             TZ_SECURE_MOR_REGIONS_PARAM,
             0x7FFFFFFFu,
             1u,
             0,
             ddrMapTable,
             ramPartCount * sizeof (memory_region),
             0,
             &rsp
             );
  if (result != E_SUCCESS) {
    hyp_log (4u, "ERROR : TZ_SECURE_MOR_REGIONS_ID SMC failed");
  } else if (rsp.data[0] != 0) {
    hyp_log (4u, "ERROR : TZ_SECURE_MOR_REGIONS_ID returned failure");
  }

  if (ddrMapTable != NULL) {
    hyp_free_buffer_shm_bridge ((uint64 *)ddrMapTable, SECURE_MOR_MAX_REGIONS * sizeof (memory_region));
  }
}

/**
  Cold-boot memory management init: read devcfg, build the hypervisor page
  tables, run secure MOR, set up stage 2 access control and the drivers that
  depend on it, then publish the EL1 save area.

  Original: 0x85713494
**/
void
hyp_mm_cold_init (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
  el1_register_saving_foramt_version  format;
  IxErrnoType                         ret;

  hyp_devcfg_init ();
  hyp_global_consts_init ();
  hypPTAddrStartInit ();

  ret = VMManagerInit (TRUE);
  if (ret != E_SUCCESS) {
    hyp_log (4u, "VMManagerInit failed");
  }

  initHypPT (image_data_start_addr, image_data_end_addr);
  if (hyp_secure_mor_enabled) {
    secure_mor ();
  }

  if (ACStaticConfigInit () != 0) {
    hyp_log (4u, "Failed to setup stage2 PTs");
  }

  if (unmap_Hyp_from_HLOS_S2 () != 0) {
    hyp_log (4u, "Failed to unmap PT area from HLOS VM");
  }

  ChipInfo_Init ();
  PlatformInfo_Init ();
  map_DIAG_Regions_to_HLOS_S2 ();
  if (DalConfigChkHypX () != 0) {
    hyp_log (3u, "~~~~~HYPX REGISTRATION FAILED~~~~~ Reason: 0x%x", bHypXPropHandle);
    if (kp_register (&hypxTrapHandler, &hypx_perm_fault_handler) == 0) {
      if (map_HLOS_for_Hypx () != E_SUCCESS) {
        hyp_log (4u, "Failed to map HLOS for HypX");
      }
    }
  }

  if (pm_init () != 0) {
    hyp_log (4u, "Failed to configure PMIC access control");
  }

  pil_init ();
  if (hyp_clean_evict_SWA_flag) {
    clean_evict_rw_workaround ();
  }

  if (hyp_map_debug_ranges_flag && !hyp_debug_disble_fuse_flag) {
    map_oem_debug_ranges ();
  }

  protect_oem_ranges ();
  DCC_HYP_Parser_CheckAndEnable_BlackListing ();
  SMMU_hackVirtualizationImpl ();

  format = QHEE;
  hyp_config_el1_sp_table_addr (format);
  bHypColdBootComplete = 1;
}

// Original: 0x857141b8
void
hypPTAddrStartInit (
  void
  )
{
  _DWORD                       *addr;
  _DWORD                       *ptr;
  signed int                   value;
  int64                        value2;
  uint64                       value3;
  _DWORD                       *ptr2;
  int                          value4;
  uint64                       value5;
  uint32                       value6;
  int                          value7;
  int64                        value8;
  uint64                       value9;
  _DWORD                       *ptr3;
  int                          value10;
  uint64                       length2;
  uint64                       address2;
  ram_part_export_table_entry  *ramPartExportTableEntry;
  ram_part_export_table_entry  *ramPartExportTableEntry2;
  ram_part_export_table_entry  *ramPartExportTableEntry3;
  _DWORD                       *ptr4;
  uint64                       value11;
  uint64                       available_DDR_length;
  uint32                       buf_size;

  addr = smem_get_addr (SMEM_USABLE_RAM_PARTITION_TABLE, &buf_size);
  ptr  = addr;
  if (!addr) {
    hyp_log (4u, "ptable structure for HYP Dynamic PT base is NULL!");
    return;
  }

  if ((*addr != -1650073432) || (addr[1] != -1348549406)) {
    hyp_log (3u, "Ram Partition Table Magic error. Use default value(%X).", -2081423360);
    goto LABEL_8;
  }

  if (addr[2] <= 1u) {
LABEL_8:
    g_hyp_pt_space_size = 25165824;
    g_hyp_pt_addr       = 2213543936LL;
    return;
  }

  value = addr[4];
  if ((uint32)value >= 0x21) {
    hyp_log (4u, "ptable structure num_partitions > RAM_NUM_PART_ENTRIES");
    value = 32;
    goto LABEL_11;
  }

  if (value) {
LABEL_11:
    value2 = 0;
    value3 = 0;
    ptr2   = ptr + 15;
    do {
      if ((*ptr2 == 14) && (ptr2[2] == 1)) {
        value3 += *(_QWORD *)(ptr2 + 7);
      }

      ++value2;
      ptr2 += 18;
    } while (value2 < value);

    value4 = 1;
    goto LABEL_17;
  }

  value4 = 0;
  value3 = 0;
LABEL_17:
  if ((value3 & 0x3FFFFFFF) != 0) {
    value3 += 0x40000000LL;
  }

  value5              = (value3 >> 7) & 0x1FFFFFFFF800000LL | 0x100000;
  g_hyp_pt_space_size = value5;
  value6              = 0;
  ddrpartcount        = 0;
  if (value4) {
    value7  = -1;
    value8  = 0;
    value9  = 0;
    ptr3    = ptr + 15;
    value10 = -1;
    do {
      if ((*ptr3 == 14) && (ptr3[2] == 1)) {
        length2  = *(_QWORD *)(ptr3 + 7);
        address2 = *(_QWORD *)(ptr3 - 5);
        if ((length2 >= value5) && (value9 < length2 - value5 + address2)) {
          value9  = length2 - value5 + address2;
          value10 = value8;
          value7  = value6;
        }

        ramPartExportTableEntry          = &ramptable[value6++];
        ramPartExportTableEntry->address = address2;
        ramPartExportTableEntry->length  = length2;
        ddrpartcount                     = value6;
      }

      ++value8;
      ptr3 += 18;
    } while (value8 < value);
  } else {
    value10 = -1;
    value9  = 0;
    value7  = -1;
  }

  ramPartExportTableEntry2          = &ramptable[value6];
  ramPartExportTableEntry2->address = -1;
  ramPartExportTableEntry2->length  = 0;
  g_hyp_pt_addr                     = value9;
  if ((value7 | value10) < 0) {
    hyp_log (4u, "Ram Partition Table error.  Fail to initalize Hyp PT table.");
  } else {
    ramPartExportTableEntry3         = &ramptable[value7];
    ptr4                             = &ptr[18 * value10];
    value11                          = *((_QWORD *)ptr4 + 11) - value5;
    available_DDR_length             = ramPartExportTableEntry3->length - value5;
    *((_QWORD *)ptr4 + 11)           = value11;
    ramPartExportTableEntry3->length = available_DDR_length;
  }
}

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

// Original: 0x85714418
void
hyp_mm_warm_init (
  void
  )
{
  if (VMManagerInit (0)) {
    hyp_log (4u, "VMManagerInit failed");
  }
}

// Original: 0x85714448
IxErrnoType
HMM_Unmap (
  uint64_t  va,
  uint64_t  size,
  int       check_disabled
  )
{
  return VMUnmap (AC_VM_HYP, va, size);
}

// Original: 0x85714460
memory_region *
hyp_get_available_regions (
  uint32_t  *region_count
  )
{
  if (region_count) {
    *region_count = ddrpartcount;
    return ramptable;
  } else {
    hyp_log (4u, "ERROR : NULL passed in as region_count");
    return 0;
  }
}

// Original: 0x857144a0
void
testGetRamPartTableFunc (
  void
  )
{
  uint32                       out_rampttable_count;
  ram_part_export_table_entry  out_rampttable[33];

  //
  // Fix: the decompiled port passed a single entry as a 33-entry buffer.
  //
  out_rampttable_count = 0;
  if (hypGetRamPartitionTable (out_rampttable, ARRAY_SIZE (out_rampttable), &out_rampttable_count)) {
    hyp_log (3u, "ERROR : Failed to fetch Ram Partition Table.");
  } else if (out_rampttable_count == ddrpartcount) {
    hyp_log (3u, "SUCCESS : Ram Partition Table fetched.");
  } else {
    hyp_log (3u, "ERROR : Ram partition count mismatch.");
  }
}

// Original: 0x8571453c
uint64
hypPTAddrStartGet (
  void
  )
{
  return g_hyp_pt_addr;
}

// Original: 0x85714548
int64
hypPTPhysOffsetGet (
  void
  )
{
  return g_hyp_pt_offset;
}

// Original: 0x85714554
uint64
hypPTSpaceSize (
  void
  )
{
  return g_hyp_pt_space_size;
}

// Original: 0x85714560
void
memory_barrier (
  void
  )
{
  __dsb (0xFu);
}
