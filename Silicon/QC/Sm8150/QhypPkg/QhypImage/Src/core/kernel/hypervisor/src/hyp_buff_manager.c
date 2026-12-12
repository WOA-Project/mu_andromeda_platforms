/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_buff_manager.c (SC8180X hyp.elf, TZ.XF.5.7).

  Page allocator for the hypervisor buffer region: a 512 KB region tracked
  by a 128-bit bitmap, one bit per 4 KB page. Allocations take the best
  fitting run of free pages.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define HYP_LOG_ERROR  3u
#define HYP_LOG_FATAL  4u

#define HYP_BUFF_BLOCK_SIZE   0x1000
#define HYP_BUFF_REGION_SIZE  QHYP_BUFF_ALLOC_SIZE

//
// Data
//

/* 0x8575ac48 HYP_RW */
void  *hyp_buffer_region_base = hyp_alloc_region;

/* 0x85775f00 HYP_RW */
hyp_addr_range_info_t  hyp_region_list_arch;

/* 0x858a33f8 HYP_ZI */
uint32  hyp_buff_bit_mask_physical_mem[4];

//
// 0x858e5000 HYP_BUFF_CODE: hyp_alloc_region.
//
// Port: the stock static char[0x80000] array is the fixed
// QHYP_BUFF_ALLOC_BASE carve-out (see QhypLayout.h).
//

//
// Code
//

/**
  Set up the buffer region descriptor.

  Original: 0x85718b2c
**/
void
hyp_buff_region_init (
  void
  )
{
  hyp_region_list_arch.addr_start = (uint64)hyp_buffer_region_base;
  hyp_region_list_arch.size       = HYP_BUFF_REGION_SIZE;
}

/**
  Number of 4 KB blocks needed for size bytes (size > 0).

  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) unsigned int
number_of_blocks (
  unsigned int  size
  )
{
  unsigned int  num_blocks;

  num_blocks = ((size - 1) / HYP_BUFF_BLOCK_SIZE) + 1;

  return num_blocks;
}

/**
  Non-zero when the block at position is allocated.

  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
mask_get (
  uint32        position,
  unsigned int  *bit_mask
  )
{
  uint32  word_index;
  uint32  offset;

  word_index = position / 32;
  offset     = position % 32;

  return bit_mask[word_index] & (1 << offset);
}

/**
  Mark the block at position allocated (value TRUE) or free.

  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
mask_set (
  uint32        position,
  boolean       value,
  unsigned int  *bit_mask
  )
{
  uint32  word_index;
  uint32  offset;

  word_index = position / 32;
  offset     = position % 32;

  if (value) {
    bit_mask[word_index] |= 1 << offset;
  } else {
    bit_mask[word_index] &= ~(1 << offset);
  }
}

/**
  Find the smallest run of free blocks that holds num_blocks blocks.

  @return The first block of the run, or -1 when no run is large enough.

  Inlined into hyp_allocate_pages_aligned in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
find_space_bestfit (
  int           num_blocks,
  unsigned int  region_size,
  unsigned int  *mask
  )
{
  int  ret;
  int  delta;
  int  cnt;
  int  free_cells_count;
  int  free_cells_start;
  int  valid_mask_size;

  ret              = -1;
  delta            = 0x7FFFFFFF;
  free_cells_count = 0;
  free_cells_start = 0;
  valid_mask_size  = number_of_blocks (region_size);

  for (cnt = 0; cnt < valid_mask_size; cnt++) {
    if (!mask_get (cnt, mask)) {
      if (free_cells_count == 0) {
        free_cells_start = cnt;
      }

      free_cells_count++;
    } else {
      if ((free_cells_count >= num_blocks) && ((free_cells_count - num_blocks) < delta)) {
        delta = free_cells_count - num_blocks;
        ret   = free_cells_start;
      }

      free_cells_count = 0;
    }
  }

  //
  // A free run reaching the end of the region.
  //
  if ((free_cells_count >= num_blocks) && ((free_cells_count - num_blocks) < delta)) {
    ret = free_cells_start;
  }

  return ret;
}

/**
  Allocate page aligned memory from the buffer region.

  @param[in] len  Size in bytes (1..512 KB).

  @return The address of the allocation, or 0.

  Original: 0x85718b4c
**/
uint64
hyp_allocate_pages_aligned (
  unsigned int  len
  )
{
  int           index;
  int           num_blocks;
  int           cnt;
  uint64        loading_addr;
  uint64        region_addr;
  unsigned int  *mask_addr;

  if ((len == 0) || (len > HYP_BUFF_REGION_SIZE)) {
    hyp_log (HYP_LOG_ERROR, "invalid size specified in hyp buff allocation");
    return 0;
  }

  region_addr = hyp_region_list_arch.addr_start;
  mask_addr   = hyp_buff_bit_mask_physical_mem;
  num_blocks  = number_of_blocks (len);

  index = find_space_bestfit (num_blocks, hyp_region_list_arch.size, mask_addr);
  if (index < 0) {
    hyp_log (HYP_LOG_ERROR, "No Space left in memory bitmask");
    return 0;
  }

  loading_addr = region_addr + (index * HYP_BUFF_BLOCK_SIZE);

  for (cnt = 0; cnt < num_blocks; cnt++) {
    mask_set (index + cnt, TRUE, mask_addr);
  }

  return loading_addr;
}

/**
  Free memory allocated with hyp_allocate_pages_aligned.

  @param[in] addr  Address of the allocation.
  @param[in] len   Size in bytes.

  @retval E_SUCCESS      Freed.
  @retval E_INVALID_ARG  NULL address, zero length or address overflow.
  @retval E_BAD_ADDRESS  Outside the region, or a block that is not
                         allocated (double free).

  Original: 0x85718c7c
**/
int
hyp_free_pages_aligned (
  uint64        addr,
  unsigned int  len
  )
{
  uint64        index;
  int           num_blocks;
  int           cnt;
  uint64        region_addr;
  unsigned int  region_size;
  unsigned int  *mask_addr;

  if ((addr == 0) || (len == 0) || (len > ~addr)) {
    hyp_log (HYP_LOG_ERROR, "address and/or length params cannot be NULL or length causing integer overflow");
    return E_INVALID_ARG;
  }

  region_addr = hyp_region_list_arch.addr_start;
  region_size = hyp_region_list_arch.size;

  if ((addr < region_addr) || (addr + len > region_addr + region_size)) {
    hyp_log (HYP_LOG_ERROR, "Bad Input params alignment?");
    return E_BAD_ADDRESS;
  }

  index      = (addr - region_addr) / HYP_BUFF_BLOCK_SIZE;
  mask_addr  = hyp_buff_bit_mask_physical_mem;
  num_blocks = number_of_blocks (len);

  for (cnt = 0; cnt < num_blocks; cnt++) {
    if (!mask_get (index + cnt, mask_addr)) {
      hyp_log (HYP_LOG_FATAL, "Attempt to Double Free in hyp_free_pages_aligned!");
      return E_BAD_ADDRESS;
    }

    mask_set (index + cnt, FALSE, mask_addr);
  }

  return E_SUCCESS;
}
