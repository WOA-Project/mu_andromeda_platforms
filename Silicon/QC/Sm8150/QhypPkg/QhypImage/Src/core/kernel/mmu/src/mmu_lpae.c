/** @file
  QHYP port of core/kernel/mmu/src/mmu_lpae.c (SC8180X hyp.elf, TZ.XF.5.7).

  LPAE (ARMv8 long descriptor, 4 KB granule) page table management for the
  hypervisor's own stage 1 tables and the per-VM stage 2 tables: page table
  memory pool, map/unmap, mapping queries and the walk used to export a VM's
  mappings as access control entries.

  Tables have three levels (1 GB, 2 MB and 4 KB entries). A group of 16
  aligned, physically contiguous entries with identical attributes carries
  the contiguous hint; map_block keeps the hint up to date.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Table geometry.
//
#define LPAE_PT_ENTRIES           512
#define LPAE_PT_INDEX_MASK        0x1FF
#define LPAE_CONTIG_ENTRIES       16
#define LPAE_PAGE_SIZE            0x1000
#define LPAE_PAGE_SHIFT           12
#define LPAE_PAGE_OFFSET_MASK     0xFFF
#define LPAE_SIZE_1GB             0x40000000
#define LPAE_SIZE_2MB             0x200000
#define LPAE_SIZE_4KB             0x1000
#define LPAE_INPUT_BIT_SIZE_MAX   39
#define LPAE_OUTPUT_BIT_SIZE_MAX  40
#define LPAE_START_LEVEL          1
#define LPAE_MAX_MMUS             8

//
// Page table memory pool: one bit per 4 KB table, MSB first.
//
#define LPAE_ALLOC_MASK_WORDS  2056
#define LPAE_ALLOC_MASK_FULL   0xFFFFFFFF
#define LPAE_POOL_SIZE_MAX     (LPAE_ALLOC_MASK_WORDS * 32 * LPAE_PAGE_SIZE)

//
// Descriptor fields.
//
#define LPAE_DESC_TYPE_MASK         0x3
#define LPAE_DESC_INVALID           0x0
#define LPAE_DESC_BLOCK             0x1
#define LPAE_DESC_TABLE             0x3         // a page at the 4 KB level
#define LPAE_DESC_PAGE              0x3
#define LPAE_OA_MASK                0x000000FFFFFFF000ULL
#define LPAE_LOWER_ATTR_SHIFT       2
#define LPAE_LOWER_ATTR_MASK        0x3FF
#define LPAE_UPPER_ATTR_SHIFT       53
#define LPAE_UPPER_ATTR_MASK        0x3
#define LPAE_CONTIG_SHIFT           52
#define LPAE_CONTIG_BIT             (1ULL << LPAE_CONTIG_SHIFT)
#define LPAE_TABLE_ATTR_SHIFT       59
#define LPAE_TABLE_ATTR_CLEAR_MASK  0x07FFFFFFFFFFFFFFULL
#define LPAE_BLOCK_ATTR_MASK        0x0060000000000FFCULL

//
// Entry type tests: a block, or a page at the 4 KB level; a next level table.
//
#define LPAE_IS_BLOCK_OR_PAGE(entry_type, pt_level)  \
  (((entry_type) == LPAE_DESC_BLOCK) || (((pt_level) == PT_LEVEL_4KB) && ((entry_type) == LPAE_DESC_PAGE)))
#define LPAE_IS_TABLE(entry_type, pt_level)  \
  (((pt_level) != PT_LEVEL_4KB) && ((entry_type) == LPAE_DESC_TABLE))

//
// Last address of [addr, addr + size) wraps, is the first one, or does not fit
// in bit_size bits.
//
#define LPAE_RANGE_IS_INVALID(addr, size, bit_size)          \
  ((((addr) + (size) - 1) <= (addr)) ||                      \
   ((((addr) + (size) - 1) & (~0ULL << (bit_size))) != 0))

//
// Output address recorded in the ipa_table for unmapped input ranges.
//
#define LPAE_IPA_TABLE_UNMAPPED_PA  0xFFF

#define LPAE_DSB_SY  0xF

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
  pt_entry_t    *pt_base,
  unsigned int  pt_group_index,
  pt_level_t    pt_level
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

/* 0x85743520 HYP_CODE1 */
static const uint64_t  LPAE_level_size_list[3] = { LPAE_SIZE_1GB, LPAE_SIZE_2MB, LPAE_SIZE_4KB };

/* 0x85743538 HYP_CODE1 */
static const unsigned int  LPAE_level_bitlen_list[3] = { 30, 21, 12 };

/* 0x8575acf8 HYP_RW */
boolean  one_table_entry_supported = 1;

/* 0x858a37c0 HYP_ZI */
static int64_t  pt_mem_phys_offset;

/* 0x858a37c8 HYP_ZI */
static uint32_t  pt_mem_size;

/* 0x858a37cc HYP_ZI */
static uint32_t  pt_mem_alloc_mask[LPAE_ALLOC_MASK_WORDS];

/* 0x858a57f0 HYP_ZI */
static void  *pt_mem_pool;

/* 0x858a57f8 HYP_ZI */
static LPAE_cache_clean_t  env_cache_clean;

/* 0x858a5800 HYP_ZI */
static pt_context_t  pt_context[AC_VM_LAST];

//
// Code
//

/**
  Page table memory: physical to virtual address. Also inlined into its
  callers in stock.

  Original: 0x8571ae40
**/
__attribute__ ((always_inline)) uint64_t
PT_PA2VA (
  uint64_t  paddr
  )
{
  return paddr - pt_mem_phys_offset;
}

/**
  Page table memory: virtual to physical address. Also inlined into its
  callers in stock.

  Original: 0x8571ae50
**/
__attribute__ ((always_inline)) uint64_t
PT_VA2PA (
  uint64_t  vaddr
  )
{
  return vaddr + pt_mem_phys_offset;
}

/**
  Take the first free 4 KB table from the pool. NULL when the pool is
  exhausted. The table is not cleared.

  Original: 0x8571ae60
**/
pt_entry_t *
alloc_pt_memory (
  void
  )
{
  int  i;

  for (i = 0; (i < LPAE_ALLOC_MASK_WORDS) && ((unsigned int)i <= (((pt_mem_size >> LPAE_PAGE_SHIFT) - 1) >> 5)); i++) {
    unsigned int   inv_mask;
    unsigned char  lead_zero_cnt;
    unsigned int   idx;

    inv_mask = ~pt_mem_alloc_mask[i];
    if (inv_mask == 0) {
      continue;
    }

    lead_zero_cnt = __builtin_clz (inv_mask);
    idx           = (i * 32) + lead_zero_cnt;
    if (idx >= (pt_mem_size >> LPAE_PAGE_SHIFT)) {
      return NULL;
    }

    pt_mem_alloc_mask[i] |= 1 << (31 - lead_zero_cnt);

    return (pt_entry_t *)((uint8 *)pt_mem_pool + ((uintnt)idx << LPAE_PAGE_SHIFT));
  }

  return NULL;
}

/**
  Set up the page table memory pool and forget all page tables.

  Original: 0x8571af04
**/
IxErrnoType
LPAE_Init (
  void                *memory,
  uint32_t            mem_size,
  int64_t             mem_phys_offset,
  LPAE_cache_clean_t  cache_clean
  )
{
  if (memory == NULL) {
    return E_BAD_ADDRESS;
  }

  if (mem_size == 0) {
    return E_INVALID_ARG;
  }

  if ((((uintnt)memory & LPAE_PAGE_OFFSET_MASK) != 0) ||
      ((mem_size & LPAE_PAGE_OFFSET_MASK) != 0))
  {
    return E_INVALID_ARG;
  }

  if (mem_size > LPAE_POOL_SIZE_MAX) {
    return E_OUT_OF_RANGE;
  }

  pt_mem_pool        = memory;
  pt_mem_size        = mem_size;
  pt_mem_phys_offset = mem_phys_offset;
  env_cache_clean    = cache_clean;

  memset (pt_context, 0, sizeof (pt_context));

  return E_SUCCESS;
}

/**
  Create the (empty) page table of a VM.

  Original: 0x8571af90
**/
IxErrnoType
LPAE_InitPT (
  ACVirtualMachineId       pt_name,
  const VMPageTableAttr_t  *p_pt_attr,
  hyp_mutex_t              *pt_mutex
  )
{
  void  *pt_base;

  if (pt_name >= AC_VM_LAST) {
    return E_NOT_SUPPORTED;
  }

  if (p_pt_attr->inputBitSize > LPAE_INPUT_BIT_SIZE_MAX) {
    return E_OUT_OF_RANGE;
  }

  if (p_pt_attr->outputBitSize > LPAE_OUTPUT_BIT_SIZE_MAX) {
    return E_OUT_OF_RANGE;
  }

  pt_base = alloc_pt_memory ();
  if (pt_base == NULL) {
    return E_NO_MEMORY;
  }

  memset (pt_base, 0, LPAE_PAGE_SIZE);

  pt_context[pt_name].attr.pt_base         = pt_base;
  pt_context[pt_name].attr.input_bit_size  = p_pt_attr->inputBitSize;
  pt_context[pt_name].attr.output_bit_size = p_pt_attr->outputBitSize;
  pt_context[pt_name].attr.start_level     = LPAE_START_LEVEL;
  pt_context[pt_name].attr.granule_size    = 0;
  pt_context[pt_name].mutex                = pt_mutex;

  return E_SUCCESS;
}

/**
  Copy out the page table attributes of a VM.

  Original: 0x8571b03c
**/
IxErrnoType
LPAE_GetPTAttr (
  ACVirtualMachineId  pt_name,
  LPAE_PT_attr_t      *p_pt_attr
  )
{
  if (pt_name >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  *p_pt_attr = pt_context[pt_name].attr;
  return E_SUCCESS;
}

/**
  Attach an MMU (CPU stage 2 or SMMU context) to the page table of a VM: its
  callbacks run on every table update.

  Original: 0x8571b07c
**/
IxErrnoType
LPAE_RegisterMMU (
  ACVirtualMachineId     pt_name,
  const LPAE_MMU_attr_t  *p_mmu_attr
  )
{
  pt_context_t  *p_context;

  if (pt_name >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  p_context = &pt_context[pt_name];

  if (p_context->mmu_num >= LPAE_MAX_MMUS) {
    return E_NO_MEMORY;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  memcpy (&p_context->mmu_attr[p_context->mmu_num], p_mmu_attr, sizeof (LPAE_MMU_attr_t));
  p_context->mmu_num++;

  if (p_mmu_attr->uncached) {
    p_context->uncached = TRUE;
  }

  if (p_mmu_attr->tlb_inval != NULL) {
    p_context->tlb_inval_required = TRUE;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return E_SUCCESS;
}

/**
  TLB maintenance after the page table of a VM changed, by VM class.

  Original: 0x8571b168
**/
IxErrnoType
LPAE_Post_Update (
  ACVirtualMachineId  avmid
  )
{
  ac_vmid_classifier_t  c;

  c = vm_classify_ac_vmid (avmid);

  if (hyp_enable_dvm) {
    if (c == VMTYPE_EL2_TREGIME) {
      CMMUTLBIALLE2IS ();
    } else if ((c == VMTYPE_NORMAL_NESTED) || (c == VMTYPE_NORMAL_S2ONLY)) {
      CMMUTLBIVMALLE1IS ();
    } else if ((c == VMTYPE_HEADLESS_NESTED) || (c == VMTYPE_HEADLESS_S2ONLY)) {
      HEADAGNOSTICTLBIALLE1ISByVMID (avmid);
    }
  } else {
    if (c == VMTYPE_EL2_TREGIME) {
      CMMUTLBIALLE2IS ();
    } else if ((c == VMTYPE_NORMAL_NESTED) || (c == VMTYPE_HEADLESS_NESTED)) {
      if (c == VMTYPE_NORMAL_NESTED) {
        CMMUTLBIVMALLE1IS ();
      }

      if (hyp_safe_eco_swa) {
        SMMU_PostUpdateCallbackEco (avmid);
      } else {
        post_update (&pt_context[avmid]);
      }
    }
  }

  return E_SUCCESS;
}

/**
  Run the post_update callback of every MMU attached to the table.

  Original: 0x8571b214
**/
static void
post_update (
  pt_context_t  *p_context
  )
{
  unsigned int  mmu_idx;

  for (mmu_idx = 0; mmu_idx < p_context->mmu_num; mmu_idx++) {
    LPAE_pt_update_t  update;

    update = p_context->mmu_attr[mmu_idx].post_update;
    if (update != NULL) {
      update (p_context->mmu_attr[mmu_idx].mmu_ctxt);
    }
  }
}

/**
  Map [input_addr, input_addr + size) to output_addr in the page table of a
  VM, using the largest blocks (2 MB at most) and contiguous groups the
  alignment allows.

  Original: 0x8571b278
**/
IxErrnoType
LPAE_Map (
  ACVirtualMachineId     pt_name,
  const LPAE_map_attr_t  *p_attr
  )
{
  int              ret;
  pt_context_t     *p_context;
  LPAE_map_attr_t  mem_attr;

  memcpy (&mem_attr, p_attr, sizeof (mem_attr));

  if (pt_name >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  if (((mem_attr.input_addr & LPAE_PAGE_OFFSET_MASK) != 0) ||
      ((mem_attr.output_addr & LPAE_PAGE_OFFSET_MASK) != 0))
  {
    return E_BAD_ADDRESS;
  }

  p_context = &pt_context[pt_name];

  if (LPAE_RANGE_IS_INVALID (p_attr->output_addr, p_attr->size, p_context->attr.output_bit_size)) {
    return E_OUT_OF_RANGE;
  }

  if (LPAE_RANGE_IS_INVALID (p_attr->input_addr, p_attr->size, p_context->attr.input_bit_size)) {
    return E_OUT_OF_RANGE;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  pre_update (p_context);

  ret = E_SUCCESS;

  while (mem_attr.size != 0) {
    pt_level_t  req_pt_level;
    uint64_t    blk_inc;

    //
    // As in stock, a 1 GB aligned range is mapped with 2 MB blocks.
    //
    if ((mem_attr.size >= LPAE_SIZE_1GB) &&
        (((mem_attr.input_addr | mem_attr.output_addr) & (LPAE_SIZE_1GB - 1)) == 0))
    {
      req_pt_level = PT_LEVEL_2MB;
    } else if ((mem_attr.size >= LPAE_SIZE_2MB) &&
               (((mem_attr.input_addr | mem_attr.output_addr) & (LPAE_SIZE_2MB - 1)) == 0))
    {
      req_pt_level = PT_LEVEL_2MB;
    } else {
      req_pt_level = PT_LEVEL_4KB;
    }

    //
    // As in stock, ret carries the block type into map_block.
    //
    blk_inc = LPAE_level_size_list[req_pt_level];
    if ((mem_attr.size >= (blk_inc * LPAE_CONTIG_ENTRIES)) &&
        (((mem_attr.input_addr >> 4) & (blk_inc - 1)) == 0) &&
        (((mem_attr.output_addr >> 4) & (blk_inc - 1)) == 0))
    {
      ret      = PT_BLOCK_TYPE_CONTIGUOUS;
      blk_inc *= LPAE_CONTIG_ENTRIES;
    } else {
      ret = PT_BLOCK_TYPE_SINGLE;
    }

    ret = map_block (p_context, &mem_attr, req_pt_level, (pt_block_type_t)ret);
    if (ret != E_SUCCESS) {
      break;
    }

    mem_attr.size = (mem_attr.size > blk_inc) ?
                    (mem_attr.size - blk_inc) : 0;
    mem_attr.output_addr += blk_inc;
    mem_attr.input_addr  += blk_inc;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return ret;
}

/**
  Run the pre_update callback of every MMU attached to the table.

  Original: 0x8571b468
**/
static void
pre_update (
  pt_context_t  *p_context
  )
{
  unsigned int  mmu_idx;

  for (mmu_idx = 0; mmu_idx < p_context->mmu_num; mmu_idx++) {
    LPAE_pt_update_t  update;

    update = p_context->mmu_attr[mmu_idx].pre_update;
    if (update != NULL) {
      update (p_context->mmu_attr[mmu_idx].mmu_ctxt);
    }
  }
}

/**
  TRUE if no entry of the table is valid.
  Inlined into map_block in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
table_is_empty (
  pt_entry_t  *pt_base
  )
{
  unsigned int  idx;

  for (idx = 0; idx < LPAE_PT_ENTRIES; idx++) {
    unsigned int  entry_type;

    entry_type = pt_base[idx] & LPAE_DESC_TYPE_MASK;
    if (entry_type != LPAE_DESC_INVALID) {
      return 0;
    }
  }

  return 1;
}

/**
  Set the contiguous hint on the group of 16 entries at pt_group_index if they
  are blocks (pages) mapping one aligned, physically contiguous range with the
  same attributes. TRUE if the hint was set.
  Inlined into map_block in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
set_contig (
  pt_entry_t    *pt_base,
  unsigned int  pt_group_index,
  pt_level_t    pt_level
  )
{
  pt_entry_t    ref_addr;
  unsigned int  idx;
  unsigned int  entry_type;
  pt_entry_t    ref_block_attr;

  entry_type = pt_base[pt_group_index] & LPAE_DESC_TYPE_MASK;

  if ((entry_type == LPAE_DESC_INVALID) ||
      LPAE_IS_TABLE (entry_type, pt_level))
  {
    return 0;
  }

  ref_addr = pt_base[pt_group_index] & LPAE_OA_MASK;
  if ((ref_addr & ((LPAE_level_size_list[pt_level] * LPAE_CONTIG_ENTRIES) - 1)) != 0) {
    return 0;
  }

  ref_block_attr = pt_base[pt_group_index] & LPAE_BLOCK_ATTR_MASK;

  for (idx = pt_group_index + 1; idx < (pt_group_index + LPAE_CONTIG_ENTRIES); idx++) {
    pt_entry_t  addr;
    pt_entry_t  block_attr;

    entry_type = pt_base[idx] & LPAE_DESC_TYPE_MASK;
    if ((entry_type == LPAE_DESC_INVALID) ||
        LPAE_IS_TABLE (entry_type, pt_level))
    {
      return 0;
    }

    addr       = pt_base[idx] & LPAE_OA_MASK;
    block_attr = pt_base[idx] & LPAE_BLOCK_ATTR_MASK;
    ref_addr  += LPAE_level_size_list[pt_level];

    if ((addr != ref_addr) || (block_attr != ref_block_attr)) {
      return 0;
    }
  }

  for (idx = pt_group_index; idx < (pt_group_index + LPAE_CONTIG_ENTRIES); idx++) {
    pt_base[idx] |= LPAE_CONTIG_BIT;
  }

  return 1;
}

/**
  TRUE if the block (page) entry already maps output_addr with the
  attributes of p_attr.
  Inlined into map_block in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
entry_is_equivalent (
  pt_entry_t             pt_entry,
  uint64_t               output_addr,
  const LPAE_map_attr_t  *p_attr
  )
{
  pt_entry_t  new_entry;
  pt_entry_t  current_entry;

  new_entry = output_addr |
              ((pt_entry_t)(p_attr->upper_block_attr.raw & LPAE_UPPER_ATTR_MASK) << LPAE_UPPER_ATTR_SHIFT) |
              ((pt_entry_t)(p_attr->lower_block_attr.raw & LPAE_LOWER_ATTR_MASK) << LPAE_LOWER_ATTR_SHIFT);

  current_entry = pt_entry & (LPAE_OA_MASK | LPAE_BLOCK_ATTR_MASK);

  return new_entry == current_entry;
}

/**
  Write a block (page at the 4 KB level) entry.
  Inlined into map_block in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
set_entry (
  pt_entry_t             *p_entry,
  uint64_t               output_addr,
  const LPAE_map_attr_t  *p_attr,
  unsigned int           contiguous,
  pt_level_t             pt_level
  )
{
  pt_entry_t  new_entry;

  new_entry = output_addr |
              ((pt_entry_t)(p_attr->upper_block_attr.raw & LPAE_UPPER_ATTR_MASK) << LPAE_UPPER_ATTR_SHIFT) |
              ((pt_entry_t)contiguous << LPAE_CONTIG_SHIFT) |
              ((pt_entry_t)(p_attr->lower_block_attr.raw & LPAE_LOWER_ATTR_MASK) << LPAE_LOWER_ATTR_SHIFT);

  new_entry |= (pt_level == PT_LEVEL_4KB) ? LPAE_DESC_PAGE : LPAE_DESC_BLOCK;

  *p_entry = new_entry;
}

/**
  Map (or, for PT_BLOCK_TYPE_INVALID, unmap) one block, page or contiguous
  group at req_pt_level: walk down the table, creating next level tables and
  splitting blocks on the way, then write the entry and do the cache and TLB
  maintenance. Unmapping the last page of a 4 KB table frees the table.

  Original: 0x8571b4cc
**/
static IxErrnoType
map_block (
  pt_context_t           *p_context,
  const LPAE_map_attr_t  *p_attr,
  pt_level_t             req_pt_level,
  pt_block_type_t        block_type
  )
{
  pt_level_t          pt_level;
  LPAE_cache_clean_t  cache_clean;
  pt_entry_t          *pt_base;

  if (req_pt_level > PT_LEVEL_4KB) {
    return E_FAILURE;
  }

  cache_clean = (p_context->uncached != 0) ? env_cache_clean : NULL;

  pt_base  = (pt_entry_t *)p_context->attr.pt_base;
  pt_level = PT_LEVEL_1GB;

  do {
    unsigned int  pt_group_index;
    pt_entry_t    *p_entry;
    uint64_t      output_addr;
    uint64_t      input_addr;
    unsigned int  pt_index;

    pt_index       = (p_attr->input_addr >> LPAE_level_bitlen_list[pt_level]) & LPAE_PT_INDEX_MASK;
    pt_group_index = pt_index & ~(LPAE_CONTIG_ENTRIES - 1);
    p_entry        = &pt_base[pt_index];
    output_addr    = (p_attr->output_addr >> LPAE_level_bitlen_list[pt_level]) << LPAE_level_bitlen_list[pt_level];
    input_addr     = (p_attr->input_addr >> LPAE_level_bitlen_list[pt_level]) << LPAE_level_bitlen_list[pt_level];

    if (pt_level == req_pt_level) {
      int  contiguous;

      contiguous = (block_type == PT_BLOCK_TYPE_CONTIGUOUS);
      if (!contiguous) {
        pt_entry_t    replaced_entry;
        unsigned int  entry_type;
        int           group_update;

        replaced_entry = *p_entry;
        entry_type     = replaced_entry & LPAE_DESC_TYPE_MASK;

        if (block_type == PT_BLOCK_TYPE_INVALID) {
          if (entry_type == LPAE_DESC_INVALID) {
            return E_SUCCESS;
          }

          group_update = get_and_clear_contig (pt_base, pt_group_index, pt_level);
          *p_entry     = 0;
        } else {
          int  prev_contig;

          if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level) && entry_is_equivalent (replaced_entry, output_addr, p_attr)) {
            return E_SUCCESS;
          }

          prev_contig = get_and_clear_contig (pt_base, pt_group_index, pt_level);
          set_entry (p_entry, output_addr, p_attr, contiguous, pt_level);
          group_update = (prev_contig != 0) || set_contig (pt_base, pt_group_index, pt_level);
        }

        if (group_update) {
          if (cache_clean != NULL) {
            cache_clean (&pt_base[pt_group_index], LPAE_CONTIG_ENTRIES * sizeof (pt_entry_t));
          }

          tlb_flush_group (p_context, input_addr, pt_level);
        } else {
          if (cache_clean != NULL) {
            cache_clean (p_entry, sizeof (pt_entry_t));
          }

          if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level)) {
            if (p_context->tlb_inval_required) {
              tlb_inval_by_addr (p_context, input_addr);
            }
          } else {
            //
            // Nothing was cached for the entry: only make the write visible.
            //
            __dsb (LPAE_DSB_SY);
          }
        }

        if (LPAE_IS_TABLE (entry_type, pt_level)) {
          free_pt_tree (p_context, replaced_entry, pt_level, input_addr);
        }
      } else {
        uint64_t  i;

        for (i = 0; i < LPAE_CONTIG_ENTRIES; i++) {
          pt_entry_t    replaced_entry;
          unsigned int  entry_type;

          replaced_entry = p_entry[i];
          entry_type     = replaced_entry & LPAE_DESC_TYPE_MASK;

          set_entry (&p_entry[i], output_addr + (i << LPAE_level_bitlen_list[pt_level]), p_attr, contiguous, pt_level);

          if (cache_clean != NULL) {
            cache_clean (&p_entry[i], sizeof (pt_entry_t));
          }

          if (LPAE_IS_TABLE (entry_type, pt_level)) {
            free_pt_tree (p_context, replaced_entry, pt_level, input_addr + (i << LPAE_level_bitlen_list[pt_level]));
          } else if (entry_type != LPAE_DESC_INVALID) {
            if (p_context->tlb_inval_required) {
              tlb_inval_by_addr (p_context, input_addr + (i << LPAE_level_bitlen_list[pt_level]));
            }
          }
        }
      }

      //
      // A 4 KB table left empty by an unmap is freed by unmapping its 2 MB
      // table entry.
      //
      if ((block_type == PT_BLOCK_TYPE_INVALID) && (pt_level == PT_LEVEL_4KB) && table_is_empty (pt_base)) {
        return map_block (p_context, p_attr, pt_level - 1, block_type);
      }

      return E_SUCCESS;
    } else if (pt_level < req_pt_level) {
      int           ret;
      unsigned int  entry_type;

      entry_type = *p_entry & LPAE_DESC_TYPE_MASK;
      switch (entry_type) {
        case LPAE_DESC_BLOCK:
        {
          int  prev_contig;

          //
          // The block already maps the range with the same attributes.
          //
          if ((block_type != PT_BLOCK_TYPE_INVALID) &&
              (((p_attr->input_addr ^ p_attr->output_addr) & (LPAE_level_size_list[pt_level] - 1)) == 0) &&
              entry_is_equivalent (*p_entry, output_addr, p_attr))
          {
            return E_SUCCESS;
          }

          //
          // Split the block into a next level table with the same mapping.
          //
          prev_contig = get_and_clear_contig (pt_base, pt_group_index, pt_level);
          ret         = alloc_pt (p_entry, TRUE, pt_level, cache_clean);
          if (ret != 0) {
            return ret;
          }

          *p_entry &= LPAE_TABLE_ATTR_CLEAR_MASK;
          *p_entry |= (pt_entry_t)p_attr->table_attr.raw << LPAE_TABLE_ATTR_SHIFT;

          if (prev_contig) {
            if (cache_clean != NULL) {
              cache_clean (&pt_base[pt_group_index], LPAE_CONTIG_ENTRIES * sizeof (pt_entry_t));
            }

            tlb_flush_group (p_context, input_addr, pt_level);
          } else {
            if (cache_clean != NULL) {
              cache_clean (p_entry, sizeof (pt_entry_t));
            }

            if (p_context->tlb_inval_required) {
              tlb_inval_by_addr (p_context, input_addr);
            }
          }

          break;
        }

        case LPAE_DESC_INVALID:
          if (block_type == PT_BLOCK_TYPE_INVALID) {
            return E_SUCCESS;
          }

          ret = alloc_pt (p_entry, FALSE, pt_level, cache_clean);
          if (ret != 0) {
            return ret;
          }

          *p_entry &= LPAE_TABLE_ATTR_CLEAR_MASK;
          *p_entry |= (pt_entry_t)p_attr->table_attr.raw << LPAE_TABLE_ATTR_SHIFT;

          if (cache_clean != NULL) {
            cache_clean (p_entry, sizeof (pt_entry_t));
          }

          break;

        case LPAE_DESC_TABLE:
        {
          pt_entry_t  new_entry;

          new_entry = (*p_entry & LPAE_TABLE_ATTR_CLEAR_MASK) |
                      ((pt_entry_t)p_attr->table_attr.raw << LPAE_TABLE_ATTR_SHIFT);
          if (new_entry != *p_entry) {
            *p_entry = new_entry;
            if (cache_clean != NULL) {
              cache_clean (p_entry, sizeof (pt_entry_t));
            }
          }

          break;
        }

        default:
          break;
      }

      pt_base = (pt_entry_t *)PT_PA2VA (*p_entry & LPAE_OA_MASK);
    } else {
      return E_FAILURE;
    }

    pt_level++;
  } while (pt_level < PT_LEVEL_NUM);

  return E_FAILURE;
}

/**
  Unmap [input_addr, input_addr + size) from the page table of a VM.

  Original: 0x8571ba84
**/
IxErrnoType
LPAE_Unmap (
  ACVirtualMachineId     pt_name,
  const LPAE_map_attr_t  *p_attr
  )
{
  int              ret;
  pt_context_t     *p_context;
  LPAE_map_attr_t  mem_attr;

  memcpy (&mem_attr, p_attr, sizeof (mem_attr));

  if (pt_name >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  if ((mem_attr.input_addr & LPAE_PAGE_OFFSET_MASK) != 0) {
    return E_BAD_ADDRESS;
  }

  p_context = &pt_context[pt_name];

  if (LPAE_RANGE_IS_INVALID (p_attr->input_addr, p_attr->size, p_context->attr.input_bit_size)) {
    return E_OUT_OF_RANGE;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  pre_update (p_context);

  ret = E_SUCCESS;

  while (mem_attr.size != 0) {
    pt_level_t  req_pt_level;

    if ((mem_attr.size >= LPAE_SIZE_1GB) &&
        ((mem_attr.input_addr & (LPAE_SIZE_1GB - 1)) == 0))
    {
      req_pt_level = PT_LEVEL_1GB;
    } else if ((mem_attr.size >= LPAE_SIZE_2MB) &&
               ((mem_attr.input_addr & (LPAE_SIZE_2MB - 1)) == 0))
    {
      req_pt_level = PT_LEVEL_2MB;
    } else {
      req_pt_level = PT_LEVEL_4KB;
    }

    ret = map_block (p_context, &mem_attr, req_pt_level, PT_BLOCK_TYPE_INVALID);
    if (ret != E_SUCCESS) {
      break;
    }

    mem_attr.size = (mem_attr.size > LPAE_level_size_list[req_pt_level]) ?
                    (mem_attr.size - LPAE_level_size_list[req_pt_level]) : 0;
    mem_attr.output_addr += LPAE_level_size_list[req_pt_level];
    mem_attr.input_addr  += LPAE_level_size_list[req_pt_level];
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return ret;
}

/**
  Report whether [input_addr, input_addr + size) is mapped, unmapped or
  partially mapped in the page table of a VM.

  Original: 0x8571bc18
**/
IxErrnoType
LPAE_IsMapped (
  ACVirtualMachineId  vmid,
  uint64_t            input_addr,
  uint64_t            size,
  VMMapStatus_t       *p_map_status
  )
{
  IxErrnoType   ret;
  pt_context_t  *p_context;

  if (vmid >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  if ((input_addr & LPAE_PAGE_OFFSET_MASK) != 0) {
    return E_BAD_ADDRESS;
  }

  p_context = &pt_context[vmid];

  if (LPAE_RANGE_IS_INVALID (input_addr, size, p_context->attr.input_bit_size)) {
    return E_OUT_OF_RANGE;
  }

  *p_map_status = VM_INVALID_MAP_STATUS;

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  ret = get_map_status (input_addr, input_addr + size, (pt_entry_t *)p_context->attr.pt_base, PT_LEVEL_1GB, p_map_status);

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return ret;
}

/**
  Fold one entry into the running map status of a range.
  Inlined into get_map_status and get_map_status_ext in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
update_map_status (
  VMMapStatus_t  *p_map_status,
  boolean        mapped
  )
{
  if (*p_map_status == VM_INVALID_MAP_STATUS) {
    *p_map_status = mapped ? VM_MAPPED : VM_UNMAPPED;
  } else if ((*p_map_status == VM_UNMAPPED) && mapped) {
    *p_map_status = VM_PARTIAL_MAPPED;
  } else if ((*p_map_status == VM_MAPPED) && !mapped) {
    *p_map_status = VM_PARTIAL_MAPPED;
  }
}

/**
  Accumulate the map status of [start_addr, end_addr) over one table level,
  recursing into next level tables. Stops early once the range is known to
  be partially mapped.

  Original: 0x8571bd00
**/
static IxErrnoType
get_map_status (
  uint64_t       start_addr,
  uint64_t       end_addr,
  pt_entry_t     *pt_base,
  pt_level_t     pt_level,
  VMMapStatus_t  *p_map_status
  )
{
  unsigned int  pt_index;
  uint64_t      next_entry_start_addr;

  pt_index              = (start_addr >> LPAE_level_bitlen_list[pt_level]) & LPAE_PT_INDEX_MASK;
  next_entry_start_addr = ((start_addr >> LPAE_level_bitlen_list[pt_level]) + 1) << LPAE_level_bitlen_list[pt_level];

  do {
    pt_entry_t    *p_entry;
    unsigned int  entry_type;

    p_entry    = &pt_base[pt_index];
    entry_type = *p_entry & LPAE_DESC_TYPE_MASK;
    if (entry_type == LPAE_DESC_INVALID) {
      update_map_status (p_map_status, FALSE);
    } else if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level)) {
      update_map_status (p_map_status, TRUE);
    } else if (LPAE_IS_TABLE (entry_type, pt_level)) {
      uint64_t     new_end_addr;
      pt_entry_t   *new_pt_base;
      IxErrnoType  ret;

      new_end_addr = (next_entry_start_addr < end_addr) ? next_entry_start_addr : end_addr;
      new_pt_base  = (pt_entry_t *)PT_PA2VA (*p_entry & LPAE_OA_MASK);
      ret          = get_map_status (start_addr, new_end_addr, new_pt_base, pt_level + 1, p_map_status);
      if (ret != E_SUCCESS) {
        return ret;
      }
    } else {
      return E_FAILURE;
    }

    if (*p_map_status == VM_PARTIAL_MAPPED) {
      return E_SUCCESS;
    }

    start_addr             = next_entry_start_addr;
    next_entry_start_addr += LPAE_level_size_list[pt_level];
    pt_index++;
  } while (start_addr < (end_addr - 1));

  return E_SUCCESS;
}

#if !QHYP_SDM855

/**
  Like LPAE_IsMapped, and also report the union of the permissions and the
  common cacheability and shareability of the mapped part.

  Original: 0x8571be68
**/
IxErrnoType
LPAE_IsMappedExt (
  ACVirtualMachineId  vmid,
  uint64_t            input_addr,
  uint64_t            size,
  VMMapPermInfo_t     *p_map_perm_info
  )
{
  IxErrnoType   ret;
  pt_context_t  *p_context;

  if (vmid >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  if ((input_addr & LPAE_PAGE_OFFSET_MASK) != 0) {
    return E_BAD_ADDRESS;
  }

  p_context = &pt_context[vmid];

  if (LPAE_RANGE_IS_INVALID (input_addr, size, p_context->attr.input_bit_size)) {
    return E_OUT_OF_RANGE;
  }

  p_map_perm_info->mapStatus = VM_INVALID_MAP_STATUS;
  p_map_perm_info->perm      = 0;
  p_map_perm_info->shareAttr = VM_SHARE_FORCE_ENUM_32_BIT;
  p_map_perm_info->cacheAttr = VM_CACHE_FORCE_ENUM_32_BIT;

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  ret = get_map_status_ext (
          input_addr,
          input_addr + size,
          (pt_entry_t *)p_context->attr.pt_base,
          PT_LEVEL_1GB,
          p_map_perm_info,
          vmid
          );

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return ret;
}

#endif

/**
  Decode the permissions, cacheability and shareability of a hypervisor
  (stage 1, EL2) block entry. As in stock, the execute permission is only
  ever set (never cleared), and an AP encoding with EL0 access leaves the
  result untouched.
  Inlined into get_map_status_ext in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
decodeStage1PTAttr (
  VMMapAttr_t            *pOutMapAttr,
  const LPAE_map_attr_t  *pInMapAttr
  )
{
  if (pInMapAttr->upper_block_attr.S1.XN == 0) {
    pOutMapAttr->perm = VM_PERM_X;
  }

  switch (pInMapAttr->lower_block_attr.S1.AP) {
    case 0:
      pOutMapAttr->perm |= VM_PERM_RW;
      break;

    case 2:
      pOutMapAttr->perm |= VM_PERM_R;
      break;

    default:
      return E_NOT_SUPPORTED;
  }

  //
  // AttrIndx selects the hypervisor MAIR attribute.
  //
  switch (pInMapAttr->lower_block_attr.S1.AttrIndx) {
    case 0:
      pOutMapAttr->cacheAttr = VM_CACHE_OUTER_NC_INNER_NC;
      break;

    case 1:
      pOutMapAttr->cacheAttr = VM_CACHE_OUTER_WB_INNER_WB;
      break;

    case 2:
      pOutMapAttr->cacheAttr = VM_CACHE_OUTER_NC_INNER_WB;
      break;

    case 3:
      pOutMapAttr->cacheAttr = VM_CACHE_OUTER_WT_INNER_WT;
      break;

    case 4:
      pOutMapAttr->cacheAttr = VM_CACHE_DEVICE_GRE;
      break;

    case 5:
      pOutMapAttr->cacheAttr = VM_CACHE_DEVICE_nGRE;
      break;

    case 6:
      pOutMapAttr->cacheAttr = VM_CACHE_DEVICE_nGnRE;
      break;

    case 7:
      pOutMapAttr->cacheAttr = VM_CACHE_DEVICE_nGnRnE;
      break;
  }

  pOutMapAttr->shareAttr = pInMapAttr->lower_block_attr.S1.SH;

  return E_SUCCESS;
}

/**
  Decode the permissions, cacheability and shareability of a stage 2 block
  entry.
  Inlined into get_map_status_ext in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
decodeStage2PTAttr (
  VMMapAttr_t            *pOutMapAttr,
  const LPAE_map_attr_t  *pInMapAttr
  )
{
  uint32_t  perm;

  perm = (pInMapAttr->upper_block_attr.S2.XN == 0) ? VM_PERM_X : 0;

  if (pInMapAttr->lower_block_attr.S2.HAP == 1) {
    perm |= VM_PERM_R;
  }

  if (pInMapAttr->lower_block_attr.S2.HAP == 2) {
    perm |= VM_PERM_W;
  }

  if (pInMapAttr->lower_block_attr.S2.HAP == 3) {
    perm |= VM_PERM_RW;
  }

  pOutMapAttr->perm      = perm;
  pOutMapAttr->cacheAttr = pInMapAttr->lower_block_attr.S2.MemAttr;
  pOutMapAttr->shareAttr = pInMapAttr->lower_block_attr.S2.SH;

  return E_SUCCESS;
}

#if !QHYP_SDM855

/**
  Accumulate the map status, permissions, cacheability and shareability of
  [start_addr, end_addr) over one table level, recursing into next level
  tables.

  Original: 0x8571bf68
**/
static IxErrnoType
get_map_status_ext (
  uint64_t            start_addr,
  uint64_t            end_addr,
  pt_entry_t          *pt_base,
  pt_level_t          pt_level,
  VMMapPermInfo_t     *p_map_perm_info,
  ACVirtualMachineId  vmid
  )
{
  unsigned int             pt_index;
  uint64_t                 next_entry_start_addr;
  LPAE_lower_block_attr_t  lower_block_attr;
  LPAE_upper_block_attr_t  upper_block_attr;
  VMMapAttr_t              OutMapAttr;
  LPAE_map_attr_t          InMapAttr;

  //
  // As in stock, OutMapAttr carries over from one entry to the next (the
  // stage 1 decoder does not always set every field). Stock starts from
  // whatever its registers held; it starts from zero here.
  //
  OutMapAttr.perm      = 0;
  OutMapAttr.shareAttr = VM_SHARE_NONE;
  OutMapAttr.cacheAttr = VM_CACHE_DEVICE_nGnRnE;

  pt_index              = (start_addr >> LPAE_level_bitlen_list[pt_level]) & LPAE_PT_INDEX_MASK;
  next_entry_start_addr = ((start_addr >> LPAE_level_bitlen_list[pt_level]) + 1) << LPAE_level_bitlen_list[pt_level];

  do {
    pt_entry_t    *p_entry;
    unsigned int  entry_type;

    p_entry    = &pt_base[pt_index];
    entry_type = *p_entry & LPAE_DESC_TYPE_MASK;
    if (entry_type == LPAE_DESC_INVALID) {
      update_map_status (&p_map_perm_info->mapStatus, FALSE);
    } else if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level)) {
      update_map_status (&p_map_perm_info->mapStatus, TRUE);

      lower_block_attr.raw       = (*p_entry >> LPAE_LOWER_ATTR_SHIFT) & LPAE_LOWER_ATTR_MASK;
      upper_block_attr.raw       = (*p_entry >> LPAE_UPPER_ATTR_SHIFT) & LPAE_UPPER_ATTR_MASK;
      InMapAttr.lower_block_attr = lower_block_attr;
      InMapAttr.upper_block_attr = upper_block_attr;

      if (vmid == AC_VM_HYP) {
        decodeStage1PTAttr (&OutMapAttr, &InMapAttr);
      } else {
        decodeStage2PTAttr (&OutMapAttr, &InMapAttr);
      }

      p_map_perm_info->perm |= OutMapAttr.perm;

      if (p_map_perm_info->cacheAttr == VM_CACHE_FORCE_ENUM_32_BIT) {
        p_map_perm_info->cacheAttr = OutMapAttr.cacheAttr;
      } else if (p_map_perm_info->cacheAttr != OutMapAttr.cacheAttr) {
        p_map_perm_info->cacheAttr = VM_CACHE_PARTIAL;
      }

      if (p_map_perm_info->shareAttr == VM_SHARE_FORCE_ENUM_32_BIT) {
        p_map_perm_info->shareAttr = OutMapAttr.shareAttr;
      } else if (p_map_perm_info->shareAttr != OutMapAttr.shareAttr) {
        p_map_perm_info->shareAttr = VM_SHARE_PARTIAL;
      }
    } else if (LPAE_IS_TABLE (entry_type, pt_level)) {
      uint64_t     new_end_addr;
      pt_entry_t   *new_pt_base;
      IxErrnoType  ret;

      new_end_addr = (next_entry_start_addr < end_addr) ? next_entry_start_addr : end_addr;
      new_pt_base  = (pt_entry_t *)PT_PA2VA (*p_entry & LPAE_OA_MASK);
      ret          = get_map_status_ext (start_addr, new_end_addr, new_pt_base, pt_level + 1, p_map_perm_info, vmid);
      if (ret != E_SUCCESS) {
        return ret;
      }
    } else {
      return E_FAILURE;
    }

    start_addr             = next_entry_start_addr;
    next_entry_start_addr += LPAE_level_size_list[pt_level];
    pt_index++;
  } while (start_addr < (end_addr - 1));

  return E_SUCCESS;
}

#endif

/**
  Fold one ipa_table entry into the overall status of VM_Get_Output_Addr:
  mapped (identity), mapped non-identity, unmapped, or partial.

  Original: 0x8571c1cc
**/
void
update_vm_map_status (
  VMMapStatus_t  *map_status,
  boolean        is_idempotent,
  boolean        is_unmapped_pte
  )
{
  switch (*map_status) {
    case VM_UNMAPPED:
      if (!is_idempotent) {
        *map_status = is_unmapped_pte ? VM_UNMAPPED : VM_MAPPED_NON_IDEM;
      } else {
        *map_status = VM_MAPPED;
      }

      break;

    case VM_MAPPED:
      if (!is_idempotent) {
        *map_status = is_unmapped_pte ? VM_PARTIAL_MAPPED : VM_MAPPED_NON_IDEM;
      }

      break;

    case VM_MAPPED_NON_IDEM:
      if (is_unmapped_pte) {
        *map_status = VM_PARTIAL_MAPPED_NON_IDEM;
      }

      break;

    case VM_PARTIAL_MAPPED:
      if (!is_idempotent && !is_unmapped_pte) {
        *map_status = VM_PARTIAL_MAPPED_NON_IDEM;
      }

      break;

    default:
      break;
  }
}

/**
  Start a new ipa_table entry. With one_table_entry_supported there is room
  for one entry only: the status becomes VM_TABLE_OUT_OF_MEM and, as in
  stock, the current entry is overwritten.

  Original: 0x8571c248
**/
void
populate_new_pte (
  ipa_table      **output_table,
  VMMapStatus_t  *map_status,
  uint64_t       physical_addr,
  uint64_t       start_ipa_addr,
  uint32         contig_size
  )
{
  boolean  is_unmapped_pte;
  boolean  is_idempotent;

  is_idempotent   = (start_ipa_addr == physical_addr);
  is_unmapped_pte = (physical_addr == LPAE_IPA_TABLE_UNMAPPED_PA);

  if (*map_status != VM_UNMAPPED) {
    if (!one_table_entry_supported) {
      (*output_table)++;
    } else {
      *map_status = VM_TABLE_OUT_OF_MEM;
    }
  }

  update_vm_map_status (map_status, is_idempotent, is_unmapped_pte);

  (*output_table)->ipa_start = start_ipa_addr;
  (*output_table)->pa_start  = physical_addr;
  (*output_table)->size      = contig_size;
}

/**
  Describe [start_ipa_addr, end_addr) over one table level as runs of
  contiguous output addresses in the ipa_table, recursing into next level
  tables. As in stock, the output address of a block is truncated to 32 bits.

  Original: 0x8571c360
**/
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
  uint32        contig_size;
  uint64_t      physical_addr;
  unsigned int  pt_index;
  uint64_t      next_entry_start_addr;

  pt_index              = (start_ipa_addr >> LPAE_level_bitlen_list[pt_level]) & LPAE_PT_INDEX_MASK;
  contig_size           = LPAE_level_size_list[pt_level];
  next_entry_start_addr = ((start_ipa_addr >> LPAE_level_bitlen_list[pt_level]) + 1) << LPAE_level_bitlen_list[pt_level];

  do {
    pt_entry_t    *p_entry;
    unsigned int  entry_type;

    p_entry    = &pt_base[pt_index];
    entry_type = *p_entry & LPAE_DESC_TYPE_MASK;
    if (entry_type == LPAE_DESC_INVALID) {
      if ((*output_table)->pa_start != LPAE_IPA_TABLE_UNMAPPED_PA) {
        physical_addr = LPAE_IPA_TABLE_UNMAPPED_PA;
        populate_new_pte (output_table, map_status, physical_addr, start_ipa_addr, contig_size);
      } else {
        (*output_table)->size += contig_size;
      }
    } else if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level)) {
      physical_addr = *p_entry & ~(contig_size - 1);

      if ((*map_status != VM_UNMAPPED) &&
          (physical_addr == ((*output_table)->pa_start + (*output_table)->size)))
      {
        (*output_table)->size += contig_size;
      } else {
        populate_new_pte (output_table, map_status, physical_addr, start_ipa_addr, contig_size);
      }
    } else if (LPAE_IS_TABLE (entry_type, pt_level)) {
      uint64_t     new_end_addr;
      pt_entry_t   *new_pt_base;
      IxErrnoType  ret;

      new_end_addr = (next_entry_start_addr < end_addr) ? next_entry_start_addr : end_addr;
      new_pt_base  = (pt_entry_t *)PT_PA2VA (*p_entry & LPAE_OA_MASK);
      ret          = get_output_addr (start_ipa_addr, new_end_addr, new_pt_base, pt_level + 1, output_table, map_status);
      if (ret != E_SUCCESS) {
        return ret;
      }
    } else {
      return E_FAILURE;
    }

    if (*map_status == VM_TABLE_OUT_OF_MEM) {
      break;
    }

    pt_index++;
    start_ipa_addr         = next_entry_start_addr;
    next_entry_start_addr += LPAE_level_size_list[pt_level];
  } while (start_ipa_addr < (end_addr - 1));

  return E_SUCCESS;
}

/**
  Describe the output addresses of [start_ipa_addr, start_ipa_addr + size) in
  the page table of a VM as an ipa_table in table_buff, and return the overall
  map status.

  Original: 0x8571c5d0
**/
VMMapStatus_t
VM_Get_Output_Addr (
  ACVirtualMachineId  vmid,
  uint64_t            start_ipa_addr,
  uint64_t            size,
  uint64              *table_buff
  )
{
  VMMapStatus_t  map_status;
  ipa_table      *output_table;
  IxErrnoType    ret;
  pt_context_t   *p_context;

  map_status = VM_UNMAPPED;

  if (((start_ipa_addr & LPAE_PAGE_OFFSET_MASK) != 0) ||
      (vmid >= AC_VM_LAST) ||
      (table_buff == NULL))
  {
    return VM_INVALID_MAP_STATUS;
  }

  output_table = (ipa_table *)table_buff;
  p_context    = &pt_context[vmid];

  if (LPAE_RANGE_IS_INVALID (start_ipa_addr, size, p_context->attr.input_bit_size)) {
    return VM_INVALID_MAP_STATUS;
  }

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  ret = get_output_addr (
          start_ipa_addr,
          start_ipa_addr + size,
          (pt_entry_t *)p_context->attr.pt_base,
          PT_LEVEL_1GB,
          &output_table,
          &map_status
          );

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  if (ret != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failure encountered when looking up output address in VM_Get_Output_Addr");
  }

  return map_status;
}

/**
  Fill an access control entry from a stage 2 block (page) entry. Also
  inlined into IterateThroughPageTableEntries in stock.

  Original: 0x8571c6f4
**/
__attribute__ ((always_inline)) IxErrnoType
LPAE_ReadAttributesfromStage2PTE (
  AC_NODE_ENTRY  *pCurrentACEntry,
  pt_entry_t     pte,
  uint64_t       u64BlockSize,
  uint64_t       u64InputAddress
  )
{
  IxErrnoType  ret;

  if (pCurrentACEntry == NULL) {
    return E_INVALID_ARG;
  }

  if ((u64BlockSize != LPAE_SIZE_4KB) &&
      (u64BlockSize != LPAE_SIZE_1GB) &&
      (u64BlockSize != LPAE_SIZE_2MB))
  {
    return E_INVALID_ARG;
  }

  pCurrentACEntry->lpae_attrib.lower_block_attr.raw = (pte >> LPAE_LOWER_ATTR_SHIFT) & LPAE_LOWER_ATTR_MASK;
  pCurrentACEntry->lpae_attrib.upper_block_attr.raw = (pte >> LPAE_UPPER_ATTR_SHIFT) & LPAE_UPPER_ATTR_MASK;
  pCurrentACEntry->lpae_attrib.table_attr.raw       = pte >> LPAE_TABLE_ATTR_SHIFT;
  pCurrentACEntry->lpae_attrib.output_addr          = pte & LPAE_OA_MASK;
  pCurrentACEntry->lpae_attrib.size                 = u64BlockSize;
  pCurrentACEntry->lpae_attrib.input_addr           = u64InputAddress;
  ret                                               = E_SUCCESS;

  return ret;
}

/**
  Append pCurrentACEntry to pCoalescedEntry if it continues it (same
  attributes, contiguous input and output). E_NOT_ALLOWED if it does not.

  Original: 0x8571c74c
**/
IxErrnoType
LPAE_CoalesceACEntries (
  AC_NODE_ENTRY  *pCurrentACEntry,
  AC_NODE_ENTRY  *pCoalescedEntry
  )
{
  IxErrnoType  ret;

  ret = E_INVALID_ARG;

  if ((pCurrentACEntry != NULL) && (pCoalescedEntry != NULL)) {
    ret = E_NOT_ALLOWED;

    if (((pCoalescedEntry->lpae_attrib.output_addr + pCoalescedEntry->lpae_attrib.size) == pCurrentACEntry->lpae_attrib.output_addr) &&
        ((pCoalescedEntry->lpae_attrib.input_addr + pCoalescedEntry->lpae_attrib.size) == pCurrentACEntry->lpae_attrib.input_addr) &&
        (pCurrentACEntry->lpae_attrib.lower_block_attr.raw == pCoalescedEntry->lpae_attrib.lower_block_attr.raw) &&
        (pCurrentACEntry->lpae_attrib.upper_block_attr.raw == pCoalescedEntry->lpae_attrib.upper_block_attr.raw))
    {
      pCoalescedEntry->lpae_attrib.size += pCurrentACEntry->lpae_attrib.size;
      ret                                = E_SUCCESS;
    }
  }

  return ret;
}

/**
  Walk the table level at pt_base and report every run of coalesced block
  (page) entries to pfnACEntry. Called with PT_LEVEL_1GB for the whole table;
  the run being built is kept across the recursion.

  Original: 0x8571c7c0
**/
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
  /* 0x858a9d00 HYP_ZI */
  static AC_NODE_ENTRY  StaticCoalescedACEntry;
  /* 0x858a9d30 HYP_ZI */
  static boolean  bStaticCoalesced;
  uint64_t        u64InputAddress;
  uint64_t        u64BlockSize;
  IxErrnoType     ret;
  uint64_t        PageTable_Idx;
  unsigned int    entry_type;

  if (pt_base == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "IterateThroughPageTableEntries() Error Invalid Arg  pt_base = NULL");
    return E_INVALID_ARG;
  }

  if (pt_level >= PT_LEVEL_NUM) {
    HYP_LOGN (HYP_LOG_ERROR, "IterateThroughPageTableEntries() Error Invalid Arg  pt_level(%u) >= PT_LEVEL_NUM(%u)", pt_level, PT_LEVEL_NUM);
    return E_INVALID_ARG;
  }

  if (pt_level == PT_LEVEL_1GB) {
    bStaticCoalesced = FALSE;
    __builtin_memset (&StaticCoalescedACEntry, 0, sizeof (StaticCoalescedACEntry));
  }

  u64BlockSize    = LPAE_level_size_list[pt_level];
  u64InputAddress = u64BaseInputAddress;
  ret             = E_FAILURE;

  for (PageTable_Idx = 0; PageTable_Idx < LPAE_PT_ENTRIES; PageTable_Idx++) {
    entry_type = pt_base[PageTable_Idx] & LPAE_DESC_TYPE_MASK;

    if (entry_type == LPAE_DESC_INVALID) {
      //
      // A hole ends the run.
      //
      if (bStaticCoalesced == TRUE) {
        if (pfnACEntry != NULL) {
          pfnACEntry (pContext, &StaticCoalescedACEntry);
        }

        bStaticCoalesced = FALSE;
      }
    } else {
      uint64_t  u64IntPhysicalAddressCurLevel;

      if (LPAE_IS_BLOCK_OR_PAGE (entry_type, pt_level)) {
        AC_NODE_ENTRY  CurrentACEntry;

        __builtin_memset (&CurrentACEntry, 0, sizeof (CurrentACEntry));
        ret = LPAE_ReadAttributesfromStage2PTE (&CurrentACEntry, pt_base[PageTable_Idx], u64BlockSize, u64InputAddress);
        if (ret != E_SUCCESS) {
          HYP_LOGN (HYP_LOG_FATAL, "LPAE_ReadAttributesfromStage2PTE returning (%d) failure", ret);
        }

        if (bStaticCoalesced == TRUE) {
          ret = LPAE_CoalesceACEntries (&CurrentACEntry, &StaticCoalescedACEntry);
          if (ret != E_SUCCESS) {
            if (ret == E_NOT_ALLOWED) {
              //
              // The entry does not continue the run: report the run and
              // start a new one.
              //
              if (pfnACEntry != NULL) {
                pfnACEntry (pContext, &StaticCoalescedACEntry);
              }

              memcpy (&StaticCoalescedACEntry, &CurrentACEntry, sizeof (StaticCoalescedACEntry));
            } else {
              HYP_LOGN (HYP_LOG_FATAL, "LPAE_CoalesceACEntries returning (%d) failure other than E_NOT_ALLOWED ", ret);
            }
          }
        } else {
          memcpy (&StaticCoalescedACEntry, &CurrentACEntry, sizeof (StaticCoalescedACEntry));
          bStaticCoalesced = TRUE;
        }
      } else if (entry_type == LPAE_DESC_TABLE) {
        pt_entry_t  *pt_next_level_base;

        u64IntPhysicalAddressCurLevel = pt_base[PageTable_Idx] & LPAE_OA_MASK;
        pt_next_level_base            = (pt_entry_t *)PT_PA2VA (u64IntPhysicalAddressCurLevel);
        ret                           = IterateThroughPageTableEntries (pt_level + 1, pt_next_level_base, u64InputAddress, VmId, pfnACEntry, pContext);
      }
    }

    u64InputAddress += u64BlockSize;
  }

  //
  // Report the last run at the end of the walk.
  //
  if ((pt_level == PT_LEVEL_1GB) && (bStaticCoalesced != FALSE)) {
    if (pfnACEntry != NULL) {
      pfnACEntry (pContext, &StaticCoalescedACEntry);
    }

    bStaticCoalesced = FALSE;
  }

  return ret;
}

/**
  Report the mappings of a VM as coalesced access control entries.

  Original: 0x8571ca70
**/
IxErrnoType
PopulatePageTableEntriesIntoAcpiForVM (
  ACVirtualMachineId     VMId,
  PFN_Stage2ACNodeEntry  pfnACEntry,
  void                   *pContext
  )
{
  IxErrnoType   ret;
  pt_context_t  *p_context;

  if (VMId >= AC_VM_LAST) {
    return E_INVALID_ARG;
  }

  p_context = &pt_context[VMId];

  if (p_context->attr.pt_base == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "PopulatePageTableEntriesIntoAcpiForVM() No pagetables for VMId=0x%x", VMId);
    return E_SUCCESS;
  }

  HYP_LOGN (HYP_LOG_ERROR, "PopulatePageTableEntriesIntoAcpiForVM() VMId=0x%x", VMId);

  if (p_context->mutex != NULL) {
    hyp_mutex_lock (p_context->mutex);
  }

  ret = IterateThroughPageTableEntries (PT_LEVEL_1GB, (pt_entry_t *)p_context->attr.pt_base, 0, VMId, pfnACEntry, pContext);

  if (p_context->mutex != NULL) {
    hyp_mutex_unlock (p_context->mutex);
  }

  return ret;
}

/**
  If the entry at pt_group_index is a block (page) with the contiguous hint,
  clear the hint on its whole group. TRUE if it was set.

  Original: 0x8571cb4c
**/
static int
get_and_clear_contig (
  pt_entry_t    *pt_base,
  unsigned int  pt_group_index,
  pt_level_t    pt_level
  )
{
  unsigned int  idx;
  unsigned int  entry_type;

  entry_type = pt_base[pt_group_index] & LPAE_DESC_TYPE_MASK;

  if ((entry_type == LPAE_DESC_INVALID) ||
      LPAE_IS_TABLE (entry_type, pt_level) || ((pt_base[pt_group_index] & LPAE_CONTIG_BIT) == 0))
  {
    return 0;
  }

  for (idx = pt_group_index; idx < (pt_group_index + LPAE_CONTIG_ENTRIES); idx++) {
    pt_base[idx] &= ~LPAE_CONTIG_BIT;
  }

  return 1;
}

/**
  Invalidate the TLB entries of the whole contiguous group containing
  input_addr.

  Original: 0x8571cbc0
**/
static void
tlb_flush_group (
  pt_context_t  *p_context,
  uint64_t      input_addr,
  pt_level_t    pt_level
  )
{
  if (p_context->tlb_inval_required) {
    uint64_t  idx;
    uint64_t  flush_input_addr;

    flush_input_addr = (input_addr >> (LPAE_level_bitlen_list[pt_level] + 4)) << (LPAE_level_bitlen_list[pt_level] + 4);

    for (idx = 0; idx < LPAE_CONTIG_ENTRIES; idx++) {
      tlb_inval_by_addr (
        p_context,
        flush_input_addr + (idx << LPAE_level_bitlen_list[pt_level])
        );
    }
  }
}

/**
  Run the tlb_inval callback of every MMU attached to the table.

  Original: 0x8571cc24
**/
static void
tlb_inval_by_addr (
  pt_context_t  *p_context,
  uint64_t      input_addr
  )
{
  unsigned int  mmu_idx;

  for (mmu_idx = 0; mmu_idx < p_context->mmu_num; mmu_idx++) {
    LPAE_tlb_inval_by_addr_t  tlb_inval;

    tlb_inval = p_context->mmu_attr[mmu_idx].tlb_inval;
    if (tlb_inval != NULL) {
      tlb_inval (input_addr, p_context->mmu_attr[mmu_idx].mmu_ctxt);
    }
  }
}

/**
  Return a table to the pool.
  Inlined into free_pt_tree in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
free_pt_memory (
  pt_entry_t  *pt_base
  )
{
  uintn_t       addr;
  unsigned int  bmsk_offset;
  unsigned int  bmsk_idx;
  unsigned int  index;

  addr = (uintn_t)pt_base;
  if (addr >= (uintn_t)pt_mem_pool) {
    index                        = (addr - (uintn_t)pt_mem_pool) >> LPAE_PAGE_SHIFT;
    bmsk_idx                     = index >> 5;
    bmsk_offset                  = 31 - (index & 31);
    pt_mem_alloc_mask[bmsk_idx] &= ~(1 << bmsk_offset);
  }
}

/**
  Free a next level table and, recursively, the tables below it,
  invalidating the TLB entries of everything it mapped.

  Original: 0x8571cc90
**/
static void
free_pt_tree (
  pt_context_t  *p_context,
  pt_entry_t    pt_entry,
  pt_level_t    pt_level,
  uint64_t      input_addr
  )
{
  uint64_t    i;
  pt_entry_t  *pt_base;

  pt_base = (pt_entry_t *)PT_PA2VA (pt_entry & LPAE_OA_MASK);
  pt_level++;

  for (i = 0; i < LPAE_PT_ENTRIES; i++) {
    unsigned int  entry_type;
    uint64_t      entry_input_addr;

    entry_type       = pt_base[i] & LPAE_DESC_TYPE_MASK;
    entry_input_addr = input_addr + (i << LPAE_level_bitlen_list[pt_level]);

    if (LPAE_IS_TABLE (entry_type, pt_level)) {
      free_pt_tree (p_context, pt_base[i], pt_level, entry_input_addr);
    } else if (entry_type != LPAE_DESC_INVALID) {
      if (p_context->tlb_inval_required) {
        tlb_inval_by_addr (p_context, entry_input_addr);
      }
    }
  }

  post_update (p_context);
  free_pt_memory (pt_base);
}

/**
  Replace *p_entry by a new next level table. With save_mapping the table
  maps the range of the block being split, as contiguous blocks (pages)
  with its attributes; otherwise it is empty.

  Original: 0x8571cd84
**/
static int
alloc_pt (
  pt_entry_t          *p_entry,
  int                 save_mapping,
  pt_level_t          pt_level,
  LPAE_cache_clean_t  cache_clean
  )
{
  pt_entry_t  *pt_base;

  if (pt_level >= PT_LEVEL_4KB) {
    return E_FAILURE;
  }

  pt_base = alloc_pt_memory ();
  if (pt_base == NULL) {
    return E_NO_MEMORY;
  }

  if (save_mapping) {
    uint64_t      addr_offset;
    unsigned int  i;
    uint64_t      attr;

    attr = LPAE_CONTIG_BIT | ((pt_level == PT_LEVEL_2MB) ? LPAE_DESC_PAGE : LPAE_DESC_BLOCK);

    for (i = 0, addr_offset = 0; i < LPAE_PT_ENTRIES; i++, addr_offset += LPAE_level_size_list[pt_level + 1]) {
      pt_base[i] = (*p_entry & ~(LPAE_CONTIG_BIT | LPAE_DESC_TYPE_MASK)) | (addr_offset | attr);
    }
  } else {
    memset (pt_base, 0, LPAE_PAGE_SIZE);
  }

  if (cache_clean != NULL) {
    cache_clean (pt_base, LPAE_PAGE_SIZE);
  }

  *p_entry = (PT_VA2PA ((uint64_t)pt_base) & LPAE_OA_MASK) |
             LPAE_DESC_TABLE;
  return 0;
}
