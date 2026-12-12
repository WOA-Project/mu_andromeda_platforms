/** @file
  QHYP port of core/kernel/mmu/src/mmu_lpae.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
post_update (
  pt_context_t  *p_context
  );

static void
pre_update (
  pt_context_t  *p_context
  );

static IxErrnoType
map_block (
  pt_context_t           *p_context,
  const LPAE_map_attr_t  *p_attr,
  pt_level_t             req_pt_level,
  pt_block_type_t        block_type
  );

static IxErrnoType
get_map_status (
  uint64_t       start_addr,
  uint64_t       end_addr,
  pt_entry_t     *pt_base,
  pt_level_t     pt_level,
  VMMapStatus_t  *p_map_status
  );

static IxErrnoType
get_map_status_ext (
  uint64_t            start_addr,
  uint64_t            end_addr,
  pt_entry_t          *pt_base,
  pt_level_t          pt_level,
  VMMapPermInfo_t     *p_map_perm_info,
  ACVirtualMachineId  vmid
  );

static int
get_and_clear_contig (
  pt_entry_t  *pt_base,
  uint32      pt_group_index,
  pt_level_t  pt_level
  );

static void
tlb_flush_group (
  pt_context_t  *p_context,
  uint64_t      input_addr,
  pt_level_t    pt_level
  );

static void
tlb_inval_by_addr (
  pt_context_t  *p_context,
  uint64_t      input_addr
  );

static void
free_pt_tree (
  pt_context_t  *p_context,
  pt_entry_t    pt_entry,
  pt_level_t    pt_level,
  uint64_t      input_addr
  );

static int
alloc_pt (
  pt_entry_t          *p_entry,
  int                 save_mapping,
  pt_level_t          pt_level,
  LPAE_cache_clean_t  cache_clean
  );

//
// Data
//
static const uint64_t      LPAE_level_size_list[3];
static const uint32        LPAE_level_bitlen_list[3];
static int64_t             pt_mem_phys_offset;
static uint32_t            pt_mem_size;
static uint32_t            pt_mem_alloc_mask[2056];
static void                *pt_mem_pool;
static LPAE_cache_clean_t  env_cache_clean;
static pt_context_t        pt_context[48];
static AC_NODE_ENTRY       IterateThroughPageTableEntries_StaticCoalescedACEntry;

/* 0x85743520 HYP_CODE1 */
static const uint64_t  LPAE_level_size_list[3] = { 0x40000000, 0x200000, 0x1000 };

/* 0x85743538 HYP_CODE1 */
static const uint32  LPAE_level_bitlen_list[3] = { 0x1e, 0x15, 0xc };

/* 0x8575acf8 HYP_RW */
boolean  one_table_entry_supported = 1;

/* 0x858a37c0 HYP_ZI */
static int64_t  pt_mem_phys_offset;

/* 0x858a37c8 HYP_ZI */
static uint32_t  pt_mem_size;

/* 0x858a37cc HYP_ZI */
static uint32_t  pt_mem_alloc_mask[2056];

/* 0x858a57f0 HYP_ZI */
static void  *pt_mem_pool;

/* 0x858a57f8 HYP_ZI */
static LPAE_cache_clean_t  env_cache_clean;

/* 0x858a5800 HYP_ZI */
static pt_context_t  pt_context[48];

/* 0x858a9d00 HYP_ZI */
static AC_NODE_ENTRY  IterateThroughPageTableEntries_StaticCoalescedACEntry;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858a9d30 */
char  IterateThroughPageTableEntries_bStaticCoalesced;

/* 0x85743720 */
static const uint32  qword_85743720[8] = { 3, 2, 1, 0, 5, 15, 7, 10 };

//
// Code
//

// Original: 0x8571ae40
uint64_t
PT_PA2VA (
  uint64_t  paddr
  )
{
  return paddr - pt_mem_phys_offset;
}

// Original: 0x8571ae50
uint64_t
PT_VA2PA (
  uint64_t  vaddr
  )
{
  return pt_mem_phys_offset + vaddr;
}

// Original: 0x8571ae60
pt_entry_t *
alloc_pt_memory (
  void
  )
{
  int         value;
  int64       value2;
  int64       value3;
  uint32_t    value4;
  pt_entry_t  *result;
  bool        flag;
  uint32      clz;

  value  = 0;
  value2 = 0;
  value3 = 0;
  while (1) {
    value4 = pt_mem_alloc_mask[value3];
    if (value4 != -1) {
      break;
    }

    result = 0;
    if (value3 <= 2054) {
      flag    = value3++ >= (uint64)(((pt_mem_size >> 12) - 1) >> 5);
      value2 += 0x20000;
      value  += 32;
      if (!flag) {
        continue;
      }
    }

    return result;
  }

  clz = __clz (~value4);
  if (clz + value >= pt_mem_size >> 12) {
    return 0;
  }

  result                    = (pt_entry_t *)((char *)pt_mem_pool + 4096 * clz + value2);
  pt_mem_alloc_mask[value3] = (1 << (31 - clz)) | value4;
  return result;
}

// Original: 0x8571af04
IxErrnoType
LPAE_Init (
  void                *memory,
  uint32_t            mem_size,
  int64_t             mem_phys_offset,
  LPAE_cache_clean_t  cache_clean
  )
{
  IxErrnoType  ret;

  if (!memory) {
    return E_BAD_ADDRESS;
  }

  if (!mem_size) {
    return E_INVALID_ARG;
  }

  ret = E_INVALID_ARG;
  if ((((uint16)memory & 0xFFF) == 0) && ((mem_size & 0xFFF) == 0)) {
    if (mem_size <= 0x10100000) {
      pt_mem_pool        = memory;
      pt_mem_size        = mem_size;
      pt_mem_phys_offset = mem_phys_offset;
      env_cache_clean    = cache_clean;
      memset (pt_context, 0, sizeof (pt_context));
      return E_SUCCESS;
    } else {
      return E_OUT_OF_RANGE;
    }
  }

  return ret;
}

// Original: 0x8571af90
IxErrnoType
LPAE_InitPT (
  ACVirtualMachineId       pt_name,
  const VMPageTableAttr_t  *p_pt_attr,
  hyp_mutex_t              *pt_mutex
  )
{
  pt_entry_t    *alloc_pt_memory2;
  pt_entry_t    *pt_base2;
  pt_context_t  *pt_context2;
  uint32_t      inputBitSize;
  uint32_t      outputBitSize;

  if ((uint32)pt_name > AC_VM_AUDIO_MDF) {
    return E_NOT_SUPPORTED;
  }

  if ((p_pt_attr->inputBitSize > 0x27) || (p_pt_attr->outputBitSize > 0x28)) {
    return E_OUT_OF_RANGE;
  }

  alloc_pt_memory2 = alloc_pt_memory ();
  pt_base2         = alloc_pt_memory2;
  if (!alloc_pt_memory2) {
    return E_NO_MEMORY;
  }

  memset (alloc_pt_memory2, 0, 0x1000u);
  pt_context2                                = &pt_context[pt_name];
  inputBitSize                               = p_pt_attr->inputBitSize;
  outputBitSize                              = p_pt_attr->outputBitSize;
  pt_context2->attr.pt_base                  = pt_base2;
  pt_context2->attr.input_bit_size           = inputBitSize;
  pt_context2->attr.output_bit_size          = outputBitSize;
  *(_QWORD *) &pt_context2->attr.start_level = 1;
  pt_context2->mutex                         = pt_mutex;
  return E_SUCCESS;
}

// Original: 0x8571b03c
IxErrnoType
LPAE_GetPTAttr (
  ACVirtualMachineId  pt_name,
  LPAE_PT_attr_t      *p_pt_attr
  )
{
  if ((uint32)pt_name > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  *p_pt_attr = pt_context[pt_name].attr;
  return E_SUCCESS;
}

// Original: 0x8571b07c
IxErrnoType
LPAE_RegisterMMU (
  ACVirtualMachineId     pt_name,
  const LPAE_MMU_attr_t  *p_mmu_attr
  )
{
  uint32        *lock2;
  pt_context_t  *pt_context2;
  uint32        mmu_num;
  int64         value;
  uint32        *p_mmu_num;
  pt_context_t  *p_context;
  uint32        *p_lock;
  int           uncached;
  uint32        **p_mutex;

  if ((uint32)pt_name <= AC_VM_AUDIO_MDF) {
    pt_context2 = &pt_context[pt_name];
    mmu_num     = pt_context2->mmu_num;
    if (mmu_num <= 7) {
      value     = (uint32)pt_name;
      p_mmu_num = &pt_context2->mmu_num;
      p_context = &pt_context[pt_name];
      p_lock    = (uint32 *)&p_context->mutex->lock;
      if (p_lock) {
        hyp_mutex_lock (p_lock);
        mmu_num = *p_mmu_num;
      }

      memcpy ((int64)&pt_context[value].mmu_attr[mmu_num], (int64)p_mmu_attr, sizeof (pt_context[value].mmu_attr[mmu_num]));
      uncached = p_mmu_attr->uncached;
      ++*p_mmu_num;
      if (uncached) {
        pt_context[value].uncached = 1;
      }

      p_mutex = (uint32 **)&p_context->mutex;
      if (p_mmu_attr->tlb_inval) {
        pt_context[value].tlb_inval_required = 1;
      }

      lock2 = *p_mutex;
      if (*p_mutex) {
        hyp_mutex_unlock (lock2);
        LODWORD (lock2) = 0;
      }
    } else {
      LODWORD (lock2) = 15;
    }
  } else {
    LODWORD (lock2) = 16;
  }

  return (int)lock2;
}

// Original: 0x8571b168
IxErrnoType
LPAE_Post_Update (
  ACVirtualMachineId  avmid
  )
{
  ac_vmid_classifier_t  c;

  c = vm_classify_ac_vmid (avmid);
  if (hyp_enable_dvm) {
    if (c) {
      if ((uint32)(c - 1) > 1) {
        if ((uint32)(c - 3) <= 1) {
          HEADAGNOSTICTLBIALLE1ISByVMID ((uint32)avmid);
        }
      } else {
        CMMUTLBIVMALLE1IS ();
      }

      return E_SUCCESS;
    }

LABEL_11:
    CMMUTLBIALLE2IS ();
    return E_SUCCESS;
  }

  if (c == VMTYPE_EL2_TREGIME) {
    goto LABEL_11;
  }

  if (c != VMTYPE_HEADLESS_NESTED) {
    if (c != VMTYPE_NORMAL_NESTED) {
      return E_SUCCESS;
    }

    CMMUTLBIVMALLE1IS ();
  }

  if (hyp_safe_eco_swa) {
    SMMU_PostUpdateCallbackEco (avmid);
  } else {
    post_update (&pt_context[avmid]);
  }

  return E_SUCCESS;
}

// Original: 0x8571b214
void
post_update (
  pt_context_t  *p_context
  )
{
  uint32            mmu_num;
  int               value;
  int               value2;
  LPAE_pt_update_t  update;

  mmu_num = p_context->mmu_num;
  if (mmu_num) {
    value = 0;
    do {
      value2 = value;
      update = p_context->mmu_attr[value].post_update;
      if (update) {
        update (p_context->mmu_attr[value].mmu_ctxt);
        mmu_num = p_context->mmu_num;
      }

      value = value2 + 1;
    } while (value2 + 1 < mmu_num);
  }
}

// Original: 0x8571b278
IxErrnoType
LPAE_Map (
  ACVirtualMachineId     pt_name,
  const LPAE_map_attr_t  *p_attr
  )
{
  IxErrnoType      status;
  uint64_t         input_addr;
  uint64_t         output_addr;
  uint64_t         output_addr2;
  uint64_t         size;
  uint64           value;
  int64            value2;
  uint64_t         value3;
  pt_context_t     *p_context;
  pt_context_t     *p_context2;
  uint32           *p_lock;
  uint32           **p_mutex;
  uint64_t         size2;
  bool             flag;
  pt_level_t       req_pt_level;
  uint64_t         value4;
  bool             flag2;
  pt_block_type_t  ret;
  bool             flag3;
  uint64_t         size3;
  LPAE_map_attr_t  mem_attr;

  memcpy ((int64)&mem_attr, (int64)p_attr, sizeof (mem_attr));
  if ((uint32)pt_name > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  input_addr = mem_attr.input_addr;
  if ((mem_attr.input_addr & 0xFFF) != 0) {
    return E_BAD_ADDRESS;
  }

  output_addr = mem_attr.output_addr;
  if ((mem_attr.output_addr & 0xFFF) != 0) {
    return E_BAD_ADDRESS;
  }

  output_addr2 = p_attr->output_addr;
  size         = p_attr->size;
  value        = output_addr2 + size - 1;
  if (value <= output_addr2) {
    return E_OUT_OF_RANGE;
  }

  value2 = (uint32)pt_name;
  if (((-1LL << pt_context[pt_name].attr.output_bit_size) & value) != 0) {
    return E_OUT_OF_RANGE;
  }

  value3 = size + p_attr->input_addr - 1;
  if (value3 <= p_attr->input_addr) {
    return E_OUT_OF_RANGE;
  }

  p_context = &pt_context[pt_name];
  if (((-1LL << p_context->attr.input_bit_size) & value3) != 0) {
    return E_OUT_OF_RANGE;
  }

  p_context2 = &pt_context[value2];
  p_lock     = (uint32 *)&p_context2->mutex->lock;
  if (p_lock) {
    hyp_mutex_lock (p_lock);
  }

  p_mutex = (uint32 **)&p_context2->mutex;
  pre_update (p_context);
  size2 = mem_attr.size;
  if (mem_attr.size) {
    while (1) {
      if (  (!(size2 >> 30) || ((((uint32)input_addr | (uint32)output_addr) & 0x3FFFFFFF) != 0))
         && (((((uint32)input_addr | (uint32)output_addr) & 0x1FFFFF) == 0)
          ? (flag = size2 >> 21 == 0)
          : (flag = 1),
             flag))
      {
        req_pt_level = PT_LEVEL_4KB;
      } else {
        req_pt_level = PT_LEVEL_2MB;
      }

      value4 = LPAE_level_size_list[req_pt_level];
      if (  (size2 >= 16 * value4)
         && ((((value4 - 1) & (input_addr >> 4)) == 0) ? (flag2 = ((value4 - 1) & (output_addr >> 4)) == 0) : (flag2 = 0), flag2))
      {
        ret     = PT_BLOCK_TYPE_CONTIGUOUS;
        value4 *= 16LL;
      } else {
        ret = PT_BLOCK_TYPE_SINGLE;
      }

      status = map_block (p_context, &mem_attr, req_pt_level, ret);
      if (status) {
        break;
      }

      flag3        = size2 > value4;
      size2       -= value4;
      output_addr += value4;
      if (flag3) {
        size3 = size2;
      } else {
        size3 = 0;
      }

      input_addr          += value4;
      mem_attr.output_addr = output_addr;
      mem_attr.size        = size3;
      mem_attr.input_addr  = input_addr;
      if (!size3) {
        goto LABEL_36;
      }
    }
  } else {
LABEL_36:
    status = E_SUCCESS;
  }

  if (*p_mutex) {
    hyp_mutex_unlock (*p_mutex);
  }

  return status;
}

// Original: 0x8571b468
void
pre_update (
  pt_context_t  *p_context
  )
{
  uint32            mmu_num;
  int               value;
  int               value2;
  LPAE_pt_update_t  update;

  mmu_num = p_context->mmu_num;
  if (mmu_num) {
    value = 0;
    do {
      value2 = value;
      update = p_context->mmu_attr[value].pre_update;
      if (update) {
        update (p_context->mmu_attr[value].mmu_ctxt);
        mmu_num = p_context->mmu_num;
      }

      value = value2 + 1;
    } while (value2 + 1 < mmu_num);
  }
}

// Original: 0x8571b4cc
IxErrnoType
map_block (
  pt_context_t           *p_context,
  const LPAE_map_attr_t  *p_attr,
  pt_level_t             req_pt_level,
  pt_block_type_t        block_type
  )
{
  LPAE_cache_clean_t  cache_clean;
  uint64              value;
  pt_entry_t          *pt_base;
  int64               value2;
  uint64              value3;
  pt_entry_t          *pt_entry;
  uint64              pt_level2;
  uint64              pt_level3;
  uint32              value4;
  uint64_t            output_addr;
  uint64_t            value5;
  uint32              pt_group_index;
  pt_entry_t          *p_entry;
  uint64_t            value6;
  uint64_t            input_addr2;
  pt_entry_t          pt_entry2;
  int64               value7;
  int                 and_clear_contig;
  IxErrnoType         result;
  pt_entry_t          pt_entry3;
  pt_entry_t          pt_entry4;
  uint64              value8;
  uint64_t            value9;
  int64               value10;
  int64               value11;
  pt_entry_t          *pt_entry5;
  int64               value12;
  pt_entry_t          current_entry;
  int64               value13;

  void  (*value14)(
    pt_entry_t *,
    int64
    );
  int              and_clear_contig2;
  int64            value15;
  pt_entry_t       new_entry;
  int64            value16;
  uint64_t         value17;
  uint32           value18;
  uint32           value19;
  pt_entry_t       *p_entry2;
  pt_entry_t       pt_entry6;
  int              prev_contig;
  pt_block_type_t  entry_type;
  int64            value20;
  pt_entry_t       replaced_entry;
  pt_context_t     *p_context2;
  pt_level_t       pt_level[2];

  if ((uint32)req_pt_level > PT_LEVEL_4KB) {
    return E_FAILURE;
  }

  p_context2 = p_context;
  if (p_context->uncached) {
    cache_clean = env_cache_clean;
  } else {
    cache_clean = 0;
  }

LABEL_13:
  pt_base             = (pt_entry_t *)p_context->attr.pt_base;
  pt_level2           = 0;
  pt_level3           = (uint32)req_pt_level;
  *(_QWORD *)pt_level = (uint32)req_pt_level;
  while (1) {
    value4         = LPAE_level_bitlen_list[pt_level2];
    output_addr    = p_attr->output_addr;
    value5         = p_attr->input_addr >> value4;
    pt_group_index = value5 & 0x1F0;
    p_entry        = &pt_base[value5 & 0x1FF];
    value6         = output_addr >> value4 << value4;
    input_addr2    = value5 << value4;
    if (pt_level2 == pt_level3) {
      break;
    }

    if (pt_level2 >= pt_level3) {
      return E_FAILURE;
    }

    pt_entry2 = *p_entry;
    value7    = *p_entry & 3;
    if ((_DWORD)value7) {
      if ((_DWORD)value7 == 3) {
        value8 = pt_entry2 & 0x7FFFFFFFFFFFFFFLL | ((uint64)p_attr->table_attr.raw << 59);
        if (pt_entry2 == value8) {
          goto LABEL_39;
        }

        *p_entry = value8;
        if (!cache_clean) {
          goto LABEL_39;
        }

LABEL_33:
        cache_clean (p_entry, 8);
LABEL_38:
        pt_level3 = *(_QWORD *)pt_level;
        goto LABEL_39;
      }

      if ((_DWORD)value7 == 1) {
        if (  block_type
           && (((LPAE_level_size_list[pt_level2] - 1) & (output_addr ^ p_attr->input_addr)) == 0)
           && ((((uint64)(p_attr->upper_block_attr.raw & 3) << 53)
                | value6
                | (4LL * (p_attr->lower_block_attr.raw & 0x3FF))) == (pt_entry2 & 0x6000FFFFFFFFFCLL)))
        {
          return E_SUCCESS;
        }

        and_clear_contig = get_and_clear_contig (pt_base, pt_group_index, (pt_level_t)pt_level2);
        result           = alloc_pt (p_entry, 1, (pt_level_t)pt_level2, cache_clean);
        if (result) {
          return result;
        }

        pt_entry3 = *p_entry;
        *p_entry &= 0x7FFFFFFFFFFFFFFuLL;
        *p_entry  = pt_entry3 & 0x7FFFFFFFFFFFFFFLL | ((uint64)p_attr->table_attr.raw << 59);
        if (and_clear_contig) {
          if (cache_clean) {
            cache_clean (&pt_base[pt_group_index], 128);
          }

          tlb_flush_group (p_context2, input_addr2, (pt_level_t)pt_level2);
        } else {
          if (cache_clean) {
            cache_clean (p_entry, 8);
          }

          pt_level3 = *(_QWORD *)pt_level;
          if (!p_context2->tlb_inval_required) {
            goto LABEL_39;
          }

          tlb_inval_by_addr (p_context2, input_addr2);
        }

        goto LABEL_38;
      }
    } else {
      if (block_type == PT_BLOCK_TYPE_INVALID) {
        return E_SUCCESS;
      }

      result = alloc_pt (p_entry, 0, (pt_level_t)pt_level2, cache_clean);
      if (result) {
        return result;
      }

      pt_entry4 = *p_entry;
      *p_entry &= 0x7FFFFFFFFFFFFFFuLL;
      *p_entry  = pt_entry4 & 0x7FFFFFFFFFFFFFFLL | ((uint64)p_attr->table_attr.raw << 59);
      pt_level3 = *(_QWORD *)pt_level;
      if (cache_clean) {
        goto LABEL_33;
      }
    }

LABEL_39:
    ++pt_level2;
    pt_base = (pt_entry_t *)((*p_entry & 0xFFFFFFF000LL) - pt_mem_phys_offset);
    if (pt_level2 >= 3) {
      return E_FAILURE;
    }
  }

  entry_type = block_type;
  if (block_type == PT_BLOCK_TYPE_CONTIGUOUS) {
    value9  = value5 & 0x1FF;
    value10 = 0x10000000000003LL;
    value11 = 0;
    if ((_DWORD)pt_level3 != 2) {
      value10 = 0x10000000000001LL;
    }

    pt_entry5 = &pt_base[value9];
    value20   = value10;
    while (1) {
      value12       = value11 << value4;
      current_entry = *pt_entry5;
      *pt_entry5    = value20
                      | ((value11 << value4) + value6)
                      | ((uint64)(p_attr->upper_block_attr.raw & 3) << 53)
                      | (4LL * (p_attr->lower_block_attr.raw & 0x3FF));
      if (cache_clean) {
        cache_clean (pt_entry5, 8);
        SLODWORD (pt_level3) = pt_level[0];
      }

      if (((_DWORD)pt_level3 == 2) || ((current_entry & 3) != 3)) {
        if (((current_entry & 3) == 0) || !p_context2->tlb_inval_required) {
          goto LABEL_54;
        }

        tlb_inval_by_addr (p_context2, value12 + input_addr2);
      } else {
        free_pt_tree (p_context2, current_entry, pt_level[0], value12 + input_addr2);
      }

      SLODWORD (pt_level3) = pt_level[0];
LABEL_54:
      ++value11;
      ++pt_entry5;
      if (value11 == 16) {
        goto LABEL_91;
      }
    }
  }

  value13        = *p_entry & 3;
  replaced_entry = *p_entry;
  if (block_type == PT_BLOCK_TYPE_INVALID) {
    value14 = (void (*)(pt_entry_t *, int64)) cache_clean;
    if ((_DWORD)value13) {
      prev_contig = get_and_clear_contig (pt_base, pt_group_index, (pt_level_t)pt_level3);
      *p_entry    = 0;
      if (!prev_contig) {
        goto LABEL_80;
      }

LABEL_77:
      if (value14) {
        value14 (&pt_base[pt_group_index], 128);
      }

      tlb_flush_group (p_context2, input_addr2, pt_level[0]);
      SLODWORD (pt_level3) = pt_level[0];
      goto LABEL_88;
    }

    return E_SUCCESS;
  }

  value14 = (void (*)(pt_entry_t *, int64)) cache_clean;
  if (  (((_DWORD)value13 == 1) || ((_DWORD)pt_level3 == 2) && ((_DWORD)value13 == 3))
     && ((((uint64)(p_attr->upper_block_attr.raw & 3) << 53)
          | value6
          | (4LL * (p_attr->lower_block_attr.raw & 0x3FF))) == (*p_entry & 0x6000FFFFFFFFFCLL)))
  {
    return E_SUCCESS;
  }

  and_clear_contig2 = get_and_clear_contig (pt_base, pt_group_index, pt_level[0]);
  value15           = 3;
  if (pt_level[0] != PT_LEVEL_4KB) {
    value15 = 1;
  }

  *p_entry = value6
             | value15
             | ((uint64)(p_attr->upper_block_attr.raw & 3) << 53)
             | (4LL * (p_attr->lower_block_attr.raw & 0x3FF));
  if (and_clear_contig2) {
    goto LABEL_77;
  }

  new_entry = pt_base[pt_group_index];
  if (((new_entry & 3) != 0) && ((pt_level[0] == PT_LEVEL_4KB) || ((new_entry & 3) != 3))) {
    value16 = new_entry & 0xFFFFFFF000LL;
    value17 = LPAE_level_size_list[*(_QWORD *)pt_level];
    if (((16 * value17 + 0xFFFFFFFFFFLL) & new_entry & 0xFFFFFFF000LL) == 0) {
      value18  = pt_group_index + 16;
      pt_entry = &pt_base[pt_group_index + 1];
      value19  = pt_group_index + 1;
      p_entry2 = pt_entry;
      while (value19 < value18) {
        pt_entry6 = *p_entry2;
        if (((*p_entry2 & 3) != 0) && ((pt_level[0] == PT_LEVEL_4KB) || ((*p_entry2 & 3) != 3))) {
          value16 += value17;
          if ((pt_entry6 & 0xFFFFFFF000LL) == value16) {
            ++p_entry2;
            ++value19;
            if (((pt_entry6 ^ new_entry) & 0x60000000000FFCLL) == 0) {
              continue;
            }
          }
        }

        goto LABEL_80;
      }

      value2                  = new_entry | 0x10000000000000LL;
      value3                  = pt_group_index | 1LL;
      pt_base[pt_group_index] = value2;
      if (value3 < value18) {
        do {
          ++value3;
          *pt_entry++ |= 0x10000000000000uLL;
        } while (value3 != value18);
      }

      goto LABEL_77;
    }
  }

LABEL_80:
  if (value14) {
    value14 (p_entry, 8);
  }

  SLODWORD (pt_level3) = pt_level[0];
  if (((_DWORD)value13 == 1) || (pt_level[0] == PT_LEVEL_4KB) && ((_DWORD)value13 == 3)) {
    if (p_context2->tlb_inval_required) {
      tlb_inval_by_addr (p_context2, input_addr2);
      SLODWORD (pt_level3) = pt_level[0];
    }
  } else {
    __dsb (0xFu);
  }

LABEL_88:
  if (((_DWORD)pt_level3 != 2) && ((_DWORD)value13 == 3)) {
    free_pt_tree (p_context2, replaced_entry, pt_level[0], input_addr2);
    SLODWORD (pt_level3) = pt_level[0];
  }

LABEL_91:
  block_type = entry_type;
  result     = E_SUCCESS;
  if ((entry_type == PT_BLOCK_TYPE_INVALID) && ((uint32)pt_level3 >= 2)) {
    p_context = p_context2;
    value     = 0;
    while ((*(_BYTE *)pt_base & 3) == 0) {
      ++value;
      ++pt_base;
      if (value > 0x1FF) {
        req_pt_level = pt_level3 - 1;
        goto LABEL_13;
      }
    }

    return E_SUCCESS;
  }

  return result;
}

// Original: 0x8571ba84
IxErrnoType
LPAE_Unmap (
  ACVirtualMachineId     pt_name,
  const LPAE_map_attr_t  *p_attr
  )
{
  IxErrnoType      status;
  uint64_t         input_addr;
  uint64_t         value;
  pt_context_t     *p_context;
  pt_context_t     *p_context2;
  uint32           *p_lock;
  uint32           **p_mutex;
  uint64_t         size;
  pt_level_t       req_pt_level;
  uint64_t         value2;
  bool             flag;
  uint64_t         size2;
  LPAE_map_attr_t  mem_attr;

  memcpy ((int64)&mem_attr, (int64)p_attr, sizeof (mem_attr));
  if ((uint32)pt_name > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  input_addr = mem_attr.input_addr;
  if ((mem_attr.input_addr & 0xFFF) != 0) {
    return E_BAD_ADDRESS;
  }

  value = p_attr->input_addr + p_attr->size - 1;
  if (value <= p_attr->input_addr) {
    return E_OUT_OF_RANGE;
  }

  p_context = &pt_context[pt_name];
  if (((-1LL << p_context->attr.input_bit_size) & value) != 0) {
    return E_OUT_OF_RANGE;
  }

  p_context2 = &pt_context[pt_name];
  p_lock     = (uint32 *)&p_context2->mutex->lock;
  if (p_lock) {
    hyp_mutex_lock (p_lock);
  }

  p_mutex = (uint32 **)&p_context2->mutex;
  pre_update (p_context);
  size = mem_attr.size;
  if (mem_attr.size) {
    while (1) {
      if (!(size >> 30) || ((input_addr & 0x3FFFFFFF) != 0)) {
        req_pt_level = size < 0x200000 || (input_addr & 0x1FFFFF) != 0 ? PT_LEVEL_4KB : PT_LEVEL_2MB;
      } else {
        req_pt_level = PT_LEVEL_1GB;
      }

      status = map_block (p_context, &mem_attr, req_pt_level, PT_BLOCK_TYPE_INVALID);
      if (status) {
        break;
      }

      value2 = LPAE_level_size_list[req_pt_level];
      flag   = size > value2;
      size  -= value2;
      if (flag) {
        size2 = size;
      } else {
        size2 = 0;
      }

      input_addr           += value2;
      mem_attr.output_addr += value2;
      mem_attr.size         = size2;
      mem_attr.input_addr   = input_addr;
      if (!size2) {
        goto LABEL_24;
      }
    }
  } else {
LABEL_24:
    status = E_SUCCESS;
  }

  if (*p_mutex) {
    hyp_mutex_unlock (*p_mutex);
  }

  return status;
}

// Original: 0x8571bc18
IxErrnoType
LPAE_IsMapped (
  ACVirtualMachineId  vmid,
  uint64_t            input_addr,
  uint64_t            size,
  VMMapStatus_t       *p_map_status
  )
{
  IxErrnoType  map_status;
  uint64_t     end_addr;
  uint64_t     value;
  int64        value2;
  uint32       **p_mutex;

  if ((uint32)vmid > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  if ((input_addr & 0xFFF) != 0) {
    return E_BAD_ADDRESS;
  }

  end_addr = size + input_addr;
  value    = size + input_addr - 1;
  if (value <= input_addr) {
    return E_OUT_OF_RANGE;
  }

  value2 = (uint32)vmid;
  if (((-1LL << pt_context[vmid].attr.input_bit_size) & value) != 0) {
    return E_OUT_OF_RANGE;
  }

  *p_map_status = VM_INVALID_MAP_STATUS;
  p_mutex       = (uint32 **)&pt_context[vmid].mutex;
  if (*p_mutex) {
    hyp_mutex_lock (*p_mutex);
  }

  map_status = get_map_status (input_addr, end_addr, (pt_entry_t *)pt_context[value2].attr.pt_base, PT_LEVEL_1GB, p_map_status);
  if (*p_mutex) {
    hyp_mutex_unlock (*p_mutex);
  }

  return map_status;
}

// Original: 0x8571bd00
IxErrnoType
get_map_status (
  uint64_t       start_addr,
  uint64_t       end_addr,
  pt_entry_t     *pt_base,
  pt_level_t     pt_level,
  VMMapStatus_t  *p_map_status
  )
{
  char           mapped;
  int64          value;
  pt_level_t     pt_level2;
  uint64_t       value2;
  uint64_t       value3;
  uint64_t       value4;
  pt_entry_t     pt_entry;
  uint64_t       value5;
  IxErrnoType    map_status;
  pt_entry_t     entry_type;
  VMMapStatus_t  vm_map_status;
  int64          value6;
  uint64_t       new_end_addr;

  mapped    = LPAE_level_bitlen_list[pt_level];
  value     = (uint32)pt_level;
  pt_level2 = pt_level + 1;
  value2    = end_addr - 1;
  value3    = (start_addr >> mapped) & 0x1FF;
  value4    = ((start_addr >> mapped) + 1) << mapped;
  while (1) {
    pt_entry = pt_base[(uint32)value3];
    value5   = value4;
    if ((pt_entry & 3) != 1) {
      break;
    }

LABEL_9:
    map_status = *p_map_status;
    if (*p_map_status != VM_INVALID_MAP_STATUS) {
      if (map_status == E_SUCCESS) {
        goto LABEL_26;
      }

LABEL_20:
      if (map_status == E_NOT_ALLOWED) {
        return E_SUCCESS;
      }

      goto LABEL_24;
    }

    vm_map_status = VM_MAPPED;
LABEL_23:
    *p_map_status = vm_map_status;
LABEL_24:
    LODWORD (value3) = value3 + 1;
    start_addr       = value5;
    value4           = LPAE_level_size_list[value] + value5;
    if (value5 >= value2) {
      return E_SUCCESS;
    }
  }

  if ((pt_entry & 3) != 0) {
    entry_type = pt_entry & 3;
    if ((pt_level != PT_LEVEL_4KB) || (entry_type != 3)) {
      map_status = E_FAILURE;
      if ((pt_level == PT_LEVEL_4KB) || (entry_type != 3)) {
        return map_status;
      }

      value6       = pt_entry & 0xFFFFFFF000LL;
      new_end_addr = value5 >= end_addr ? end_addr : value5;
      map_status   = get_map_status (start_addr, new_end_addr, (pt_entry_t *)(value6 - pt_mem_phys_offset), pt_level2, p_map_status);
      if (map_status) {
        return map_status;
      }

      map_status = *p_map_status;
      goto LABEL_20;
    }

    goto LABEL_9;
  }

  map_status = *p_map_status;
  if (*p_map_status == VM_INVALID_MAP_STATUS) {
    vm_map_status = VM_UNMAPPED;
    goto LABEL_23;
  }

  if (map_status != E_FAILURE) {
    goto LABEL_20;
  }

  map_status = E_SUCCESS;
LABEL_26:
  *p_map_status = VM_PARTIAL_MAPPED;
  return map_status;
}

// Original: 0x8571be68
IxErrnoType
LPAE_IsMappedExt (
  ACVirtualMachineId  vmid,
  uint64_t            input_addr,
  uint64_t            size,
  VMMapPermInfo_t     *p_map_perm_info
  )
{
  IxErrnoType  map_status_ext;
  uint64_t     end_addr;
  uint64_t     value;
  uint32       **p_mutex;
  uint32       *lock;

  if ((uint32)vmid > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  if ((input_addr & 0xFFF) != 0) {
    return E_BAD_ADDRESS;
  }

  end_addr = size + input_addr;
  value    = size + input_addr - 1;
  if ((value <= input_addr) || (((-1LL << pt_context[vmid].attr.input_bit_size) & value) != 0)) {
    return E_OUT_OF_RANGE;
  }

  p_mutex                                 = (uint32 **)&pt_context[vmid].mutex;
  lock                                    = *p_mutex;
  *(_QWORD *) &p_map_perm_info->mapStatus = 3;
  p_map_perm_info->shareAttr              = VM_SHARE_FORCE_ENUM_32_BIT;
  p_map_perm_info->cacheAttr              = VM_CACHE_FORCE_ENUM_32_BIT;
  if (lock) {
    hyp_mutex_lock (lock);
  }

  map_status_ext = get_map_status_ext (
                     input_addr,
                     end_addr,
                     (pt_entry_t *)pt_context[vmid].attr.pt_base,
                     PT_LEVEL_1GB,
                     p_map_perm_info,
                     vmid
                     );
  if (*p_mutex) {
    hyp_mutex_unlock (*p_mutex);
  }

  return map_status_ext;
}

// Original: 0x8571bf68
// Note: stock keeps perm/cache/share in callee-saved registers that are carried
// across loop iterations and start out as the caller's register contents; they
// are zero-initialised here (the accumulated result is OR-ed into p_map_perm_info).
IxErrnoType
get_map_status_ext (
  uint64_t            start_addr,
  uint64_t            end_addr,
  pt_entry_t          *pt_base,
  pt_level_t          pt_level,
  VMMapPermInfo_t     *p_map_perm_info,
  ACVirtualMachineId  vmid
  )
{
  VMShare_t      upper_block_attr = 0;
  int64          value            = 0;
  int            value2           = 0;
  uint64_t       value3;
  char           mapped;
  int64          value4;
  uint64_t       value5;
  uint64_t       value6;
  uint64_t       value7;
  pt_entry_t     pt_entry;
  uint64_t       next_entry_start_addr;
  int64          value8;
  pt_entry_t     entry_type;
  VMMapStatus_t  OutMapAttr;
  IxErrnoType    ret;
  int64          value9;
  uint64_t       new_end_addr;
  IxErrnoType    map_status_ext;
  uint32         value10;
  int            value11;
  int64          value12;
  int            value13;
  VMCache_t      cacheAttr;
  VMCache_t      lower_block_attr;
  VMShare_t      shareAttr;
  pt_level_t     pt_level2;
  pt_entry_t     *p_entry;
  pt_level_t     pt_level3;

  p_entry   = pt_base;
  pt_level2 = pt_level;
  value3    = start_addr;
  mapped    = LPAE_level_bitlen_list[pt_level];
  pt_level3 = pt_level + 1;
  value4    = (uint32)pt_level;
  value5    = end_addr - 1;
  value6    = (start_addr >> mapped) & 0x1FF;
  value7    = ((start_addr >> mapped) + 1) << mapped;
  do {
    pt_entry              = pt_base[(uint32)value6];
    next_entry_start_addr = value3;
    value3                = value7;
    value8                = (uint32)value6;
    if ((pt_entry & 3) == 1) {
      goto LABEL_53;
    }

    if ((pt_entry & 3) == 0) {
      if (p_map_perm_info->mapStatus == VM_MAPPED) {
        p_map_perm_info->mapStatus = VM_PARTIAL_MAPPED;
      } else if (p_map_perm_info->mapStatus == VM_INVALID_MAP_STATUS) {
        p_map_perm_info->mapStatus = VM_UNMAPPED;
      }

      goto LABEL_48;
    }

    entry_type = pt_entry & 3;
    if ((pt_level == PT_LEVEL_4KB) && (entry_type == 3)) {
LABEL_53:
      if (p_map_perm_info->mapStatus) {
        if (p_map_perm_info->mapStatus != VM_INVALID_MAP_STATUS) {
          goto LABEL_21;
        }

        OutMapAttr = VM_MAPPED;
      } else {
        OutMapAttr = VM_PARTIAL_MAPPED;
      }

      p_map_perm_info->mapStatus = OutMapAttr;
      pt_entry                   = pt_base[value8];
LABEL_21:
      if (vmid == AC_VM_HYP) {
        if ((pt_entry & 0x40000000000000LL) == 0) {
          value2 = 1;
        }

        value10 = ((((uint32)pt_entry >> 2) & 0x3FF) >> 4) & 3;
        if (value10) {
          if (value10 != 2) {
            goto LABEL_40;
          }

          value11 = 4;
        } else {
          value11 = 6;
        }

        value2         |= value11;
        LODWORD (value) = (qword_85743720[((pt_entry >> 2) & 7 ^ 4)]);
      } else {
        value12 = (pt_entry >> 2) & 0x30;
        if ((_DWORD)value12 == 16) {
          value13 = (((pt_entry >> 54) & 1) == 0) | 4;
        } else {
          value13 = ((pt_entry >> 54) & 1) == 0;
        }

        if ((_DWORD)value12 == 32) {
          value13 |= 2u;
        }

        if ((_DWORD)value12 == 48) {
          value2 = value13 | 6;
        } else {
          value2 = value13;
        }

        value = (pt_entry >> 2) & 0xF;
      }

      upper_block_attr = (uint8)((uint32)pt_entry >> 2) >> 6;
LABEL_40:
      cacheAttr              = p_map_perm_info->cacheAttr;
      lower_block_attr       = (int)value;
      p_map_perm_info->perm |= value2;
      if (cacheAttr != VM_CACHE_FORCE_ENUM_32_BIT) {
        if (cacheAttr == (_DWORD)value) {
          goto LABEL_44;
        }

        lower_block_attr = VM_CACHE_PARTIAL;
      }

      p_map_perm_info->cacheAttr = lower_block_attr;
LABEL_44:
      shareAttr = p_map_perm_info->shareAttr;
      if (shareAttr == VM_SHARE_FORCE_ENUM_32_BIT) {
        p_map_perm_info->shareAttr = upper_block_attr;
      } else if (shareAttr != upper_block_attr) {
        p_map_perm_info->shareAttr = VM_SHARE_PARTIAL;
      }

      goto LABEL_48;
    }

    ret = E_FAILURE;
    if ((pt_level == PT_LEVEL_4KB) || (entry_type != 3)) {
      return ret;
    }

    value9         = pt_entry & 0xFFFFFFF000LL;
    new_end_addr   = value3 >= end_addr ? end_addr : value3;
    map_status_ext = get_map_status_ext (next_entry_start_addr, new_end_addr, (pt_entry_t *)(value9 - pt_mem_phys_offset), pt_level3, p_map_perm_info, vmid);
    pt_base        = p_entry;
    pt_level       = pt_level2;
    ret            = map_status_ext;
    if (map_status_ext) {
      return ret;
    }

LABEL_48:
    LODWORD (value6) = value8 + 1;
    value7           = LPAE_level_size_list[value4] + value3;
  } while (value3 < value5);

  return E_SUCCESS;
}

// Original: 0x8571c1cc
void
update_vm_map_status (
  VMMapStatus_t  *map_status,
  boolean        is_idempotent,
  boolean        is_unmapped_pte
  )
{
  VMMapStatus_t  vm_map_status;

  switch (*map_status) {
    case VM_UNMAPPED:
      if (is_idempotent) {
        vm_map_status = VM_MAPPED;
      } else if (is_unmapped_pte) {
        vm_map_status = VM_UNMAPPED;
      } else {
        vm_map_status = VM_MAPPED_NON_IDEM;
      }

      goto LABEL_15;
    case VM_MAPPED:
      if (is_idempotent) {
        return;
      }

      if (is_unmapped_pte) {
        vm_map_status = VM_PARTIAL_MAPPED;
      } else {
        vm_map_status = VM_MAPPED_NON_IDEM;
      }

      goto LABEL_15;
    case VM_PARTIAL_MAPPED:
      if (is_unmapped_pte | is_idempotent) {
        return;
      }

      goto LABEL_11;
    case VM_MAPPED_NON_IDEM:
      if (!is_unmapped_pte) {
        return;
      }

LABEL_11:
      vm_map_status = VM_PARTIAL_MAPPED_NON_IDEM;
LABEL_15:
      *map_status = vm_map_status;
      return;
    default:
      return;
  }
}

// Original: 0x8571c248
void
populate_new_pte (
  ipa_table      **output_table,
  VMMapStatus_t  *map_status,
  uint64_t       physical_addr,
  uint64_t       start_ipa_addr,
  uint32         contig_size
  )
{
  boolean    is_idempotent;
  boolean    is_unmapped_pte;
  ipa_table  *ipa_table2;
  ipa_table  *ipa_table3;
  char       *str;

  is_idempotent   = start_ipa_addr == physical_addr;
  is_unmapped_pte = physical_addr == 4095;
  if (*map_status) {
    if (one_table_entry_supported) {
      *map_status = VM_TABLE_OUT_OF_MEM;
    } else {
      ++*output_table;
    }
  }

  update_vm_map_status (map_status, is_idempotent, is_unmapped_pte);
  ipa_table2                     = *output_table;
  ipa_table3                     = *output_table;
  BYTE4 (ipa_table3->ipa_start)  = BYTE4 (start_ipa_addr);
  ipa_table3                     = (ipa_table *)((char *)ipa_table3 + 4);
  BYTE3 (ipa_table3->ipa_start)  = HIBYTE (start_ipa_addr);
  BYTE2 (ipa_table3->ipa_start)  = BYTE6 (start_ipa_addr);
  BYTE5 (ipa_table2->ipa_start)  = BYTE5 (start_ipa_addr);
  LOBYTE (ipa_table2->pa_start)  = physical_addr;
  BYTE3 (ipa_table2->ipa_start)  = BYTE3 (start_ipa_addr);
  BYTE2 (ipa_table2->ipa_start)  = BYTE2 (start_ipa_addr);
  BYTE3 (ipa_table2->pa_start)   = BYTE3 (physical_addr);
  BYTE2 (ipa_table2->pa_start)   = BYTE2 (physical_addr);
  BYTE4 (ipa_table2->pa_start)   = BYTE4 (physical_addr);
  str                            = (char *)&ipa_table2->pa_start + 4;
  LOWORD (ipa_table2->ipa_start) = start_ipa_addr;
  BYTE5 (ipa_table2->pa_start)   = BYTE5 (physical_addr);
  BYTE1 (ipa_table2->pa_start)   = BYTE1 (physical_addr);
  LOWORD (ipa_table2->size)      = contig_size;
  ipa_table2                     = (ipa_table *)((char *)ipa_table2 + 16);
  str[3]                         = HIBYTE (physical_addr);
  str[2]                         = BYTE6 (physical_addr);
  BYTE3 (ipa_table2->ipa_start)  = HIBYTE (contig_size);
  BYTE2 (ipa_table2->ipa_start)  = BYTE2 (contig_size);
}

// Original: 0x8571c360
IxErrnoType
get_output_addr (
  uint64_t       start_ipa_addr,
  uint64_t       end_addr,
  pt_entry_t     *pt_base,
  pt_level_t     pt_level,
  ipa_table      **output_table,
  VMMapStatus_t  *map_status
  )
{
  uint32       value;
  uint64_t     next_entry_start_addr;
  uint64_t     next_non_contig_addr;
  uint64_t     value2;
  uint64_t     value3;
  uint64_t     value4;
  pt_entry_t   pt_entry;
  uint64_t     value5;
  ipa_table    *ipa_table2;
  uint32       *ptr;
  uint8        size;
  int          value6;
  pt_entry_t   entry_type;
  uint64_t     physical_addr;
  ipa_table    *ipa_table3;
  int          value7;
  uint32       *p_size;
  IxErrnoType  result;
  int64        value8;
  uint64_t     new_end_addr;

  value                 = LPAE_level_bitlen_list[pt_level];
  next_entry_start_addr = start_ipa_addr;
  next_non_contig_addr  = LPAE_level_size_list[pt_level];
  value2                = (start_ipa_addr >> value) & 0x1FF;
  value3                = end_addr - 1;
  value4                = ((start_ipa_addr >> value) + 1) << value;
  do {
    pt_entry = pt_base[(uint32)value2];
    value5   = value4;
    if ((pt_entry & 3) == 1) {
      goto LABEL_8;
    }

    if ((pt_entry & 3) != 0) {
      entry_type = pt_entry & 3;
      if ((pt_level != PT_LEVEL_4KB) || (entry_type != 3)) {
        result = E_FAILURE;
        if ((pt_level == PT_LEVEL_4KB) || (entry_type != 3)) {
          return result;
        }

        value8       = pt_entry & 0xFFFFFFF000LL;
        new_end_addr = value5 >= end_addr ? end_addr : value5;
        result       = get_output_addr (
                         next_entry_start_addr,
                         new_end_addr,
                         (pt_entry_t *)(value8 - pt_mem_phys_offset),
                         (pt_level_t)(pt_level + 1),
                         output_table,
                         map_status
                         );
        if (result) {
          return result;
        }

        goto LABEL_19;
      }

LABEL_8:
      physical_addr = (uint32)pt_entry & -(int)next_non_contig_addr;
      if (*map_status == VM_UNMAPPED) {
        goto LABEL_12;
      }

      ipa_table3 = *output_table;
      if (physical_addr != (LOBYTE ((*output_table)->pa_start)
                            | (uint16)(BYTE1 ((*output_table)->pa_start) << 8)
                            | ((uint16)(BYTE2 ((*output_table)->pa_start) | (BYTE3 ((*output_table)->pa_start) << 8)) << 16)
                            | ((uint64)((uint16)(BYTE4 ((*output_table)->pa_start)
                                                 | (BYTE5 ((*output_table)->pa_start) << 8))
                                        | ((uint16)(BYTE6 ((*output_table)->pa_start)
                                                    | (HIBYTE ((*output_table)->pa_start) << 8)) << 16)) << 32))
          + (LOBYTE ((*output_table)->size)
             | (uint64)(uint16)(BYTE1 ((*output_table)->size) << 8)
             | ((uint64)(uint16)(BYTE2 ((*output_table)->size)
                                 | (HIBYTE ((*output_table)->size) << 8)) << 16)))
      {
        goto LABEL_12;
      }

      value7 = (LOBYTE ((*output_table)->size)
                | (uint16)(BYTE1 ((*output_table)->size) << 8)
                | ((uint16)(BYTE2 ((*output_table)->size) | (HIBYTE ((*output_table)->size) << 8)) << 16))
               + next_non_contig_addr;
      LOBYTE (ipa_table3->size) = LOBYTE ((*output_table)->size) + next_non_contig_addr;
      p_size                    = &ipa_table3->size;
      *((_BYTE *)p_size + 3)    = HIBYTE (value7);
      *((_BYTE *)p_size + 2)    = BYTE2 (value7);
      *((_BYTE *)p_size + 1)    = BYTE1 (value7);
      goto LABEL_19;
    }

    ipa_table2 = *output_table;
    if ((LOBYTE ((*output_table)->pa_start)
         | (uint16)(BYTE1 ((*output_table)->pa_start) << 8)
         | ((uint16)(BYTE2 ((*output_table)->pa_start) | (BYTE3 ((*output_table)->pa_start) << 8)) << 16)
         | ((uint64)((uint16)(BYTE4 ((*output_table)->pa_start)
                              | (BYTE5 ((*output_table)->pa_start) << 8))
                     | ((uint16)(BYTE6 ((*output_table)->pa_start)
                                 | (HIBYTE ((*output_table)->pa_start) << 8)) << 16)) << 32)) != 0xFFF)
    {
      physical_addr = 4095;
LABEL_12:
      populate_new_pte (output_table, map_status, physical_addr, next_entry_start_addr, next_non_contig_addr);
      goto LABEL_19;
    }

    size   = ipa_table2->size;
    ptr    = &ipa_table2->size;
    value6 = ((uint16)(size | (*((uint8 *)ptr + 1) << 8))
              | ((uint16)(*((uint8 *)ptr + 2) | (*((uint8 *)ptr + 3) << 8)) << 16))
             + next_non_contig_addr;
    *(_BYTE *)ptr       = size + next_non_contig_addr;
    *((_BYTE *)ptr + 1) = BYTE1 (value6);
    *((_BYTE *)ptr + 2) = BYTE2 (value6);
    *((_BYTE *)ptr + 3) = HIBYTE (value6);
LABEL_19:
    if (*map_status == VM_TABLE_OUT_OF_MEM) {
      break;
    }

    LODWORD (value2)      = value2 + 1;
    value4                = value5 + next_non_contig_addr;
    next_entry_start_addr = value5;
  } while (value5 < value3);

  return E_SUCCESS;
}

// Original: 0x8571c5d0
VMMapStatus_t
VM_Get_Output_Addr (
  ACVirtualMachineId  vmid,
  uint64_t            start_ipa_addr,
  uint64_t            size,
  uint64              *table_buff
  )
{
  VMMapStatus_t  result;
  uint64_t       end_addr;
  uint64_t       value;
  int64          value2;
  uint32         **p_mutex;
  IxErrnoType    output_addr;
  VMMapStatus_t  map_status;
  ipa_table      *output_table;

  result     = VM_INVALID_MAP_STATUS;
  map_status = VM_UNMAPPED;
  if (((start_ipa_addr & 0xFFF) == 0) && ((uint32)vmid <= AC_VM_AUDIO_MDF) && table_buff) {
    end_addr     = size + start_ipa_addr;
    output_table = (ipa_table *)table_buff;
    value        = size + start_ipa_addr - 1;
    if (value <= start_ipa_addr) {
      return VM_INVALID_MAP_STATUS;
    }

    value2 = (uint32)vmid;
    if (((-1LL << pt_context[vmid].attr.input_bit_size) & value) != 0) {
      return VM_INVALID_MAP_STATUS;
    } else {
      p_mutex = (uint32 **)&pt_context[vmid].mutex;
      if (*p_mutex) {
        hyp_mutex_lock (*p_mutex);
      }

      output_addr = get_output_addr (
                      start_ipa_addr,
                      end_addr,
                      (pt_entry_t *)pt_context[value2].attr.pt_base,
                      PT_LEVEL_1GB,
                      &output_table,
                      &map_status
                      );
      if (*p_mutex) {
        hyp_mutex_unlock (*p_mutex);
      }

      if (output_addr) {
        hyp_log (4u, "Failure encountered when looking up output address in VM_Get_Output_Addr");
      }

      return map_status;
    }
  }

  return result;
}

// Original: 0x8571c6f4
IxErrnoType
LPAE_ReadAttributesfromStage2PTE (
  AC_NODE_ENTRY  *pCurrentACEntry,
  pt_entry_t     pte,
  uint64_t       u64BlockSize,
  uint64_t       u64InputAddress
  )
{
  IxErrnoType  ret;

  if (!pCurrentACEntry || (u64BlockSize != 4096) && (u64BlockSize != 0x40000000) && (u64BlockSize != 0x200000)) {
    return E_INVALID_ARG;
  }

  pCurrentACEntry->lpae_attrib.size                 = u64BlockSize;
  ret                                               = E_SUCCESS;
  pCurrentACEntry->lpae_attrib.lower_block_attr.raw = ((uint32)pte >> 2) & 0x3FF;
  pCurrentACEntry->lpae_attrib.upper_block_attr.raw = (pte >> 53) & 3;
  pCurrentACEntry->lpae_attrib.table_attr.raw       = pte >> 59;
  pCurrentACEntry->lpae_attrib.input_addr           = u64InputAddress;
  pCurrentACEntry->lpae_attrib.output_addr          = pte & 0xFFFFFFF000LL;
  return ret;
}

// Original: 0x8571c74c
IxErrnoType
LPAE_CoalesceACEntries (
  AC_NODE_ENTRY  *pCurrentACEntry,
  AC_NODE_ENTRY  *pCoalescedEntry
  )
{
  IxErrnoType  ret;
  uint64_t     size;
  uint64_t     size2;

  ret = E_INVALID_ARG;
  if (pCurrentACEntry && pCoalescedEntry) {
    size = pCoalescedEntry->lpae_attrib.size;
    if (  (size + pCoalescedEntry->lpae_attrib.output_addr == pCurrentACEntry->lpae_attrib.output_addr)
       && (pCoalescedEntry->lpae_attrib.input_addr + size == pCurrentACEntry->lpae_attrib.input_addr)
       && (pCurrentACEntry->lpae_attrib.lower_block_attr.raw == pCoalescedEntry->lpae_attrib.lower_block_attr.raw)
       && (pCurrentACEntry->lpae_attrib.upper_block_attr.raw == pCoalescedEntry->lpae_attrib.upper_block_attr.raw))
    {
      size2                             = pCurrentACEntry->lpae_attrib.size + size;
      ret                               = E_SUCCESS;
      pCoalescedEntry->lpae_attrib.size = size2;
    } else {
      return E_NOT_ALLOWED;
    }
  }

  return ret;
}

// Original: 0x8571c7c0
IxErrnoType
IterateThroughPageTableEntries (
  pt_level_t             pt_level,
  pt_entry_t             *pt_base,
  uint64_t               u64BaseInputAddress,
  ACVirtualMachineId     VmId,
  PFN_Stage2ACNodeEntry  pfnACEntry,
  void                   *pContext
  )
{
  pt_entry_t     *pt_next_level_base;
  IxErrnoType    status;
  int64          value;
  uint64_t       u64BlockSize;
  pt_entry_t     pte;
  int64          value2;
  int64          value3;
  AC_NODE_ENTRY  pCurrentACEntry;

  pt_next_level_base = pt_base;
  if (!pt_base) {
    hyp_log (3u, "IterateThroughPageTableEntries() Error Invalid Arg  pt_base = NULL");
    return E_INVALID_ARG;
  }

  if ((uint32)pt_level >= PT_LEVEL_NUM) {
    hyp_log (3u, "IterateThroughPageTableEntries() Error Invalid Arg  pt_level(%u) >= PT_LEVEL_NUM(%u)", pt_level, 3);
    return E_INVALID_ARG;
  }

  if (pt_level == PT_LEVEL_1GB) {
    IterateThroughPageTableEntries_bStaticCoalesced                                                    = 0;
    *(_QWORD *) &IterateThroughPageTableEntries_StaticCoalescedACEntry.lpae_attrib.lower_block_attr.S1 = 0;
    *(_QWORD *) &IterateThroughPageTableEntries_StaticCoalescedACEntry.lpae_attrib.table_attr.S1       = 0;
    IterateThroughPageTableEntries_StaticCoalescedACEntry.lpae_attrib.output_addr                      = 0;
    IterateThroughPageTableEntries_StaticCoalescedACEntry.lpae_attrib.size                             = 0;
    *(_QWORD *) &IterateThroughPageTableEntries_StaticCoalescedACEntry.vm_id                           = 0;
    IterateThroughPageTableEntries_StaticCoalescedACEntry.lpae_attrib.input_addr                       = 0;
  }

  value        = 0;
  u64BlockSize = LPAE_level_size_list[pt_level];
  status       = E_FAILURE;
  do {
    pte    = *pt_next_level_base;
    value2 = *pt_next_level_base & 3;
    if ((_DWORD)value2 == 1) {
      goto LABEL_16;
    }

    if (!(_DWORD)value2) {
      if (IterateThroughPageTableEntries_bStaticCoalesced == 1) {
        if (pfnACEntry) {
          pfnACEntry (pContext, &IterateThroughPageTableEntries_StaticCoalescedACEntry);
        }

        IterateThroughPageTableEntries_bStaticCoalesced = 0;
      }

      goto LABEL_31;
    }

    value3 = *pt_next_level_base & 3;
    if ((pt_level == PT_LEVEL_4KB) && (value3 == 3)) {
LABEL_16:
      __builtin_memset (&pCurrentACEntry, 0, sizeof (pCurrentACEntry));
      if ((u64BlockSize == 4096) || (u64BlockSize == 0x40000000) || (u64BlockSize == 0x200000)) {
        pCurrentACEntry.lpae_attrib.input_addr           = u64BaseInputAddress;
        pCurrentACEntry.lpae_attrib.lower_block_attr.raw = ((uint32)pte >> 2) & 0x3FF;
        pCurrentACEntry.lpae_attrib.upper_block_attr.raw = (pte >> 53) & 3;
        status                                           = E_SUCCESS;
        pCurrentACEntry.lpae_attrib.table_attr.raw       = pte >> 59;
        pCurrentACEntry.lpae_attrib.output_addr          = pte & 0xFFFFFFF000LL;
        pCurrentACEntry.lpae_attrib.size                 = u64BlockSize;
      } else {
        status = E_INVALID_ARG;
        hyp_log (4u, "LPAE_ReadAttributesfromStage2PTE returning (%d) failure", 16);
      }

      if (IterateThroughPageTableEntries_bStaticCoalesced == 1) {
        status = LPAE_CoalesceACEntries (&pCurrentACEntry, &IterateThroughPageTableEntries_StaticCoalescedACEntry);
        if (status) {
          if (status == E_NOT_ALLOWED) {
            if (pfnACEntry) {
              pfnACEntry (pContext, &IterateThroughPageTableEntries_StaticCoalescedACEntry);
            }

            __builtin_memcpy (
              (int64)&IterateThroughPageTableEntries_StaticCoalescedACEntry,
              (int64)&pCurrentACEntry,
              sizeof (IterateThroughPageTableEntries_StaticCoalescedACEntry)
              );
            status = E_NOT_ALLOWED;
          } else {
            hyp_log (4u, "LPAE_CoalesceACEntries returning (%d) failure other than E_NOT_ALLOWED ", status);
          }
        }
      } else {
        __builtin_memcpy (
          (int64)&IterateThroughPageTableEntries_StaticCoalescedACEntry,
          (int64)&pCurrentACEntry,
          sizeof (IterateThroughPageTableEntries_StaticCoalescedACEntry)
          );
        IterateThroughPageTableEntries_bStaticCoalesced = 1;
      }
    } else if (value3 == 3) {
      status = IterateThroughPageTableEntries (
                 (pt_level_t)(pt_level + 1),
                 (pt_entry_t *)((pte & 0xFFFFFFF000LL) - pt_mem_phys_offset),
                 u64BaseInputAddress,
                 VmId,
                 pfnACEntry,
                 pContext
                 );
    }

LABEL_31:
    u64BaseInputAddress += u64BlockSize;
    ++value;
    ++pt_next_level_base;
  } while (value != 512);

  if ((pt_level == PT_LEVEL_1GB) && IterateThroughPageTableEntries_bStaticCoalesced) {
    if (pfnACEntry) {
      pfnACEntry (pContext, &IterateThroughPageTableEntries_StaticCoalescedACEntry);
    }

    IterateThroughPageTableEntries_bStaticCoalesced = 0;
  }

  return status;
}

// Original: 0x8571ca70
IxErrnoType
PopulatePageTableEntriesIntoAcpiForVM (
  ACVirtualMachineId     VMId,
  PFN_Stage2ACNodeEntry  pfnACEntry,
  void                   *pContext
  )
{
  IxErrnoType   status;
  pt_context_t  *p_context;
  pt_entry_t    **p_pt_base;
  void          *pt_base;
  uint32        **p_mutex;

  if ((uint32)VMId > AC_VM_AUDIO_MDF) {
    return E_INVALID_ARG;
  }

  p_context = &pt_context[VMId];
  pt_base   = p_context->attr.pt_base;
  p_pt_base = (pt_entry_t **)&p_context->attr.pt_base;
  if (pt_base) {
    hyp_log (3u, "PopulatePageTableEntriesIntoAcpiForVM() VMId=0x%x", VMId);
    p_mutex = (uint32 **)&pt_context[VMId].mutex;
    if (*p_mutex) {
      hyp_mutex_lock (*p_mutex);
    }

    status = IterateThroughPageTableEntries (PT_LEVEL_1GB, *p_pt_base, 0, VMId, pfnACEntry, pContext);
    if (*p_mutex) {
      hyp_mutex_unlock (*p_mutex);
    }
  } else {
    hyp_log (3u, "PopulatePageTableEntriesIntoAcpiForVM() No pagetables for VMId=0x%x", VMId);
    return E_SUCCESS;
  }

  return status;
}

// Original: 0x8571cb4c
int
get_and_clear_contig (
  pt_entry_t  *pt_base,
  uint32      pt_group_index,
  pt_level_t  pt_level
  )
{
  pt_entry_t  entry_type;
  int         ret;
  uint64      value;
  uint64      value2;
  uint64      value3;

  entry_type = pt_base[pt_group_index];
  ret        = 0;
  if (((entry_type & 3) != 0) && ((entry_type & 0x10000000000000LL) != 0) && ((pt_level == PT_LEVEL_4KB) || ((entry_type & 3) != 3))) {
    if (pt_group_index <= 0xFFFFFFEF) {
      value  = pt_group_index + 16;
      value2 = entry_type & 0xFFEFFFFFFFFFFFFFLL;
      value3 = pt_group_index + 1LL;
      for (pt_base[pt_group_index] = value2; value3 < value; ++value3) {
        pt_base[value3] &= ~0x10000000000000uLL;
      }
    }

    return 1;
  }

  return ret;
}

// Original: 0x8571cbc0
void
tlb_flush_group (
  pt_context_t  *p_context,
  uint64_t      input_addr,
  pt_level_t    pt_level
  )
{
  int64     value;
  uint32    value2;
  uint64_t  value3;

  if (p_context->tlb_inval_required) {
    value  = 0;
    value2 = LPAE_level_bitlen_list[pt_level];
    value3 = input_addr >> ((uint8)value2 + 4) << ((uint8)value2 + 4);
    do {
      tlb_inval_by_addr (p_context, (value++ << value2) + value3);
    } while (value != 16);
  }
}

// Original: 0x8571cc24
void
tlb_inval_by_addr (
  pt_context_t  *p_context,
  uint64_t      input_addr
  )
{
  uint32                    mmu_num;
  int                       value;
  int                       value2;
  LPAE_tlb_inval_by_addr_t  tlb_inval;

  mmu_num = p_context->mmu_num;
  if (mmu_num) {
    value = 0;
    do {
      value2    = value;
      tlb_inval = p_context->mmu_attr[value].tlb_inval;
      if (tlb_inval) {
        tlb_inval (input_addr, p_context->mmu_attr[value].mmu_ctxt);
        mmu_num = p_context->mmu_num;
      }

      value = value2 + 1;
    } while (value2 + 1 < mmu_num);
  }
}

// Original: 0x8571cc90
void
free_pt_tree (
  pt_context_t  *p_context,
  pt_entry_t    pt_entry,
  pt_level_t    pt_level,
  uint64_t      input_addr
  )
{
  pt_level_t  pt_level2;
  int64       value;
  pt_entry_t  entry_type;
  pt_entry_t  *pt_base;
  uint32      value2;
  pt_entry_t  pt_entry2;
  pt_entry_t  pt_entry3;
  int         value3;

  pt_level2  = pt_level + 1;
  value      = 0;
  entry_type = (pt_entry & 0xFFFFFFF000LL) - pt_mem_phys_offset;
  pt_base    = (pt_entry_t *)entry_type;
  value2     = LPAE_level_bitlen_list[pt_level + 1];
  do {
    pt_entry3 = *pt_base++;
    pt_entry2 = pt_entry3;
    value3    = pt_entry3 & 3;
    if ((pt_level2 == PT_LEVEL_4KB) || (value3 != 3)) {
      if (value3 && p_context->tlb_inval_required) {
        tlb_inval_by_addr (p_context, (value << value2) + input_addr);
      }
    } else {
      free_pt_tree (p_context, pt_entry2, pt_level2, (value << value2) + input_addr);
    }

    ++value;
  } while (value != 512);

  post_update (p_context);
  if (entry_type >= (uint64)pt_mem_pool) {
    pt_mem_alloc_mask[((entry_type - (uint64)pt_mem_pool) >> 17) & 0x7FFFFFF] &= ~(1 << (~(uint8)((uint32)(entry_type - (_DWORD)pt_mem_pool) >> 12)
                                                                                         & 0x1F));
  }
}

// Original: 0x8571cd84
int
alloc_pt (
  pt_entry_t          *p_entry,
  int                 save_mapping,
  pt_level_t          pt_level,
  LPAE_cache_clean_t  cache_clean
  )
{
  pt_entry_t  *alloc_pt_memory2;
  pt_entry_t  *pt_entry;
  int64       value;
  int64       value2;
  int64       value3;
  uint64_t    value4;
  pt_entry_t  *pt_entry2;
  int64       value5;

  if ((uint32)pt_level > PT_LEVEL_2MB) {
    return 1;
  }

  alloc_pt_memory2 = alloc_pt_memory ();
  pt_entry         = alloc_pt_memory2;
  if (alloc_pt_memory2) {
    if (save_mapping) {
      value = 0x10000000000001LL;
      if (pt_level == PT_LEVEL_2MB) {
        value = 0x10000000000003LL;
      }

      value2    = 0;
      value3    = 0;
      value4    = LPAE_level_size_list[pt_level + 1];
      pt_entry2 = alloc_pt_memory2;
      do {
        value5 = value2 | value;
        ++value3;
        value2      += value4;
        *pt_entry2++ = value5 | *p_entry & 0xFFEFFFFFFFFFFFFCLL;
      } while (value3 != 512);

      if (!cache_clean) {
        goto LABEL_11;
      }
    } else {
      memset (alloc_pt_memory2, 0, 0x1000u);
      if (!cache_clean) {
        goto LABEL_11;
      }
    }

    cache_clean (pt_entry, 4096);
LABEL_11:
    *p_entry = ((uint64)pt_entry + pt_mem_phys_offset) & 0xFFFFFFF000LL | 3;
    return 0;
  }

  return 15;
}
