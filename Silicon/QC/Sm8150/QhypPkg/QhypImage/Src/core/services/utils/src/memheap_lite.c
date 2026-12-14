/** @file
  QHYP port of core/services/utils/src/memheap_lite.c (SC8180X hyp.elf, TZ.XF.5.7).

  Lightweight heap: up to MEM_HEAP_SECTIONS_MAX sections of 16-byte chunks,
  each block led by a 16-byte header. Headers carry a guard word (XOR of
  the other header halfwords and a per-heap random magic, different for
  free and used blocks) that is checked on every walk.

  Heaps of MEMHEAP_BINS_MIN_HEAP_SIZE or more keep their free blocks in
  size-class bins (singly linked through relative offsets) and allocate
  best-fit from them. Smaller heaps walk the block list from next_block.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#ifndef UINT32_MAX
#define UINT32_MAX  0xFFFFFFFFU
#endif

#define kMinChunkSize          16
#define MAX_HEAP_INIT          5
#define MEM_HEAP_SECTIONS_MAX  4
#define MEMHEAP_MAX_BINS       16
#define OSAL_SUCCESS           0

//
// legacy_check: free blocks are kept in bins. Set for heaps of at least
// MEMHEAP_BINS_MIN_HEAP_SIZE bytes.
//
#define MEMHEAP_BINS_ENABLED        2
#define MEMHEAP_BINS_MIN_HEAP_SIZE  0x19000

//
// Log a failed check and return 0 (NULL) from the calling function.
//
#define MEMHEAP_ASSERT(xx_exp)                                         \
  do {                                                                 \
    if (!(xx_exp)) {                                                   \
      HYP_LOGN (HYP_LOG_FATAL, "Memheap Assertion " #xx_exp " failed"); \
      return 0;                                                        \
    }                                                                  \
  } while (0)

#define BEGIN_CRITICAL_SECTION(heap)        \
  do {                                      \
    if ((heap)->lock_fnc_ptr != NULL) {     \
      (heap)->lock_fnc_ptr (heap);          \
    }                                       \
  } while (0)

#define END_CRITICAL_SECTION(heap)          \
  do {                                      \
    if ((heap)->free_fnc_ptr != NULL) {     \
      (heap)->free_fnc_ptr (heap);          \
    }                                       \
  } while (0)

//
// Header guard words. block is the header viewed as 8 halfwords: 6 are
// covered on a used block, 8 (with the next free block offset) on a free
// one. The checks are nonzero when the guard is wrong.
//
#define INTEGRITY_CHECK_ON_USED_HEADER(magic_num_used, block) \
  ((uint16)((block)[0] ^ (block)[1] ^ (block)[2] ^ (block)[3] ^ (block)[4] ^ (block)[5]) != (magic_num_used))

#define INTEGRITY_CHECK_ON_FREE_HEADER(magic_num_free, block)                      \
  ((uint16)((block)[0] ^ (block)[1] ^ (block)[2] ^ (block)[3] ^ (block)[4] ^ \
            (block)[5] ^ (block)[6] ^ (block)[7]) != (magic_num_free))

#define ADD_GUARD_BYTES_TO_USED_HEADER(magic_num_used, block) \
  ((block)[0] = (block)[1] ^ (block)[2] ^ (block)[3] ^ (block)[4] ^ (block)[5] ^ (magic_num_used))

#define ADD_GUARD_BYTES_TO_FREE_HEADER(magic_num_free, block)                    \
  ((block)[0] = (block)[1] ^ (block)[2] ^ (block)[3] ^ (block)[4] ^ (block)[5] ^ \
                (block)[6] ^ (block)[7] ^ (magic_num_free))

//
// Section of a block header, and whether the header / the end of its block
// lie inside that section.
//
#define MEMHEAP_SECTION_OF(heap, block) \
  ((heap)->sections[((mem_block_header_type *)(block))->section_index])

#define MEMHEAP_SECTION_END(heap, block) \
  ((char *)MEMHEAP_SECTION_OF (heap, block).start_addr + MEMHEAP_SECTION_OF (heap, block).size)

#define BOUNDARY_CHECK_SECTIONS(block, heap)                                            \
  (((mem_block_header_type *)(block) >= MEMHEAP_SECTION_OF (heap, block).start_addr) && \
   ((char *)(block) < MEMHEAP_SECTION_END (heap, block)))

#define MEMHEAP_BLOCK_END(block) \
  ((char *)(block) + ((mem_block_header_type *)(block))->forw_offset)

#define FRD_OFFSET_CHECK_SECTIONS(block, heap)         \
  ((MEMHEAP_BLOCK_END (block) > (char *)(block)) &&    \
   (MEMHEAP_BLOCK_END (block) <= MEMHEAP_SECTION_END (heap, block)))

//
// Bin list links: the next free block is next_freeBlk_forw_offset bytes
// after the header, or before it when next_freeBlk_offset_sign is set. The
// last node links to itself (offset 0).
//
#define MEMHEAP_NEXT_FREE_BLOCK(block)                      \
  ((mem_block_header_type *)((char *)(block) +              \
    ((block)->next_freeBlk_offset_sign ?                    \
     -(int64)(block)->next_freeBlk_forw_offset :            \
     (int64)(block)->next_freeBlk_forw_offset)))

#define MEMHEAP_SET_NEXT_FREE_BLOCK(block, next)                                              \
  do {                                                                                        \
    if ((char *)(next) >= (char *)(block)) {                                                  \
      (block)->next_freeBlk_forw_offset = (uint32)((char *)(next) - (char *)(block));         \
      (block)->next_freeBlk_offset_sign = 0;                                                  \
    } else {                                                                                  \
      (block)->next_freeBlk_forw_offset = (uint32)((char *)(block) - (char *)(next));         \
      (block)->next_freeBlk_offset_sign = 1;                                                  \
    }                                                                                         \
  } while (0)

//
// Local functions
//
static int
mem_init_block_header (
  mem_block_header_type  *block_ptr,
  uint32                 size,
  mem_heap_type          *heap_ptr
  );

static inline __attribute__ ((always_inline)) mem_block_header_type *
mem_find_free_block (
  mem_heap_type  *heap_ptr,
  uint32         size_needed
  );

//
// Code
//

/**
  Inlined into mem_heap_enter_crit_sect in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
osal_enter_crit_sect (
  hyp_mutex_t  *critical_section
  )
{
  hyp_mutex_lock (critical_section);
  return OSAL_SUCCESS;
}

/**
  Inlined into mem_heap_leave_crit_sect in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
osal_exit_crit_sect (
  hyp_mutex_t  *critical_section
  )
{
  hyp_mutex_unlock (critical_section);
  return OSAL_SUCCESS;
}

/**
  Inlined into mem_init_heap in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
osal_init_crit_sect (
  hyp_mutex_t  *critical_section
  )
{
  return (int)hyp_mutex_init (critical_section);
}

/**
  Inlined into mem_deinit_heap in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
osal_delete_crit_sect (
  hyp_mutex_t  *critical_section
  )
{
  memset (critical_section, 0, sizeof (hyp_mutex_t));
  return OSAL_SUCCESS;
}

/**
  Heap lock hook.

  Original: 0x8572100c
**/
static int
mem_heap_enter_crit_sect (
  void  *ptr
  )
{
  int  ret_value;

  ret_value = osal_enter_crit_sect ((hyp_mutex_t *)((mem_heap_type *)ptr)->memheap_crit_sect);
  (void)ret_value;

  return 1;
}

/**
  Heap unlock hook.

  Original: 0x85721028
**/
static int
mem_heap_leave_crit_sect (
  void  *ptr
  )
{
  int  ret_value;

  ret_value = osal_exit_crit_sect ((hyp_mutex_t *)((mem_heap_type *)ptr)->memheap_crit_sect);
  (void)ret_value;

  return 1;
}

/**
  Fill random_ptr with random_len random bytes. 1 on success.

  Original: 0x85720cb4
**/
int
mem_heap_get_random_num (
  void  *random_ptr,
  int   random_len
  )
{
  if (hyp_prng_getdata ((uint8 *)random_ptr, random_len) != random_len) {
    MEMHEAP_ASSERT (0);
  }

  return 1;
}

/**
  Block after block_ptr, wrapping from the last block of a section to its
  first one (to the heap's first block when there is a single section).
  The check_next_section argument is unused.

  Original: 0x85722234
**/
static mem_block_header_type *
mem_get_next_block (
  const mem_heap_type          *heap_ptr,
  const mem_block_header_type  *block_ptr,
  const unsigned int           check_next_section
  )
{
  mem_block_header_type  *nextBlkPtr;
  uint16                 *pblk;

  MEMHEAP_ASSERT (block_ptr != NULL);
  MEMHEAP_ASSERT (heap_ptr != NULL);
  MEMHEAP_ASSERT (block_ptr->forw_offset != 0);
  // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
  MEMHEAP_ASSERT (FRD_OFFSET_CHECK_SECTIONS(block_ptr, heap_ptr));
  // END_UNCRUSTIFY_DISABLE
  MEMHEAP_ASSERT (!((block_ptr->forw_offset)%kMinChunkSize));

  if (heap_ptr->number_of_sections > 1) {
    if (block_ptr->last_flag) {
      nextBlkPtr = heap_ptr->sections[block_ptr->section_index].start_addr;
    } else {
      nextBlkPtr = (mem_block_header_type *)((char *)block_ptr + block_ptr->forw_offset);
    }
  } else {
    if (block_ptr->last_flag) {
      nextBlkPtr = heap_ptr->first_block;
    } else {
      nextBlkPtr = (mem_block_header_type *)((char *)block_ptr + block_ptr->forw_offset);
    }
  }

  pblk = (uint16 *)nextBlkPtr;

  if (nextBlkPtr->free_flag) {
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk));
    // END_UNCRUSTIFY_DISABLE
  } else {
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk));
    // END_UNCRUSTIFY_DISABLE
  }

  return nextBlkPtr;
}

/**
  Store the size of mem_block in the header of the following block (unless
  mem_block is the last of its section) and re-guard that header.

  Original: 0x85721e04
**/
static void *
memheap_copy_InBlk_frd_offset_in_nextBlk (
  mem_block_header_type  *mem_block,
  mem_heap_type          *heap_ptr
  )
{
  mem_block_header_type  *temp;
  uint16                 *pblk;

  if (!mem_block->last_flag) {
    temp                         = (mem_block_header_type *)((char *)mem_block + mem_block->forw_offset);
    temp->prev_block_forw_offset = mem_block->forw_offset;
    pblk                         = (uint16 *)temp;

    if (!temp->free_flag) {
      ADD_GUARD_BYTES_TO_USED_HEADER (heap_ptr->magic_num_used, pblk);
    } else {
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
    }
  }

  return mem_block;
}

/**
  Size class (bin) of a block of value bytes.

  Original: 0x85722884
**/
static uint32
memheap_find_bin (
  uint32  value
  )
{
  uint32  bin;

  if (value <= 768) {
    if (value <= 96) {
      if (value <= 32) {
        if (value <= 16) {
          bin = 0;
        } else {
          bin = 1;
        }
      } else {
        if (value <= 64) {
          bin = 2;
        } else {
          bin = 3;
        }
      }
    } else {
      if (value <= 256) {
        if (value <= 192) {
          bin = 4;
        } else {
          bin = 5;
        }
      } else {
        if (value <= 336) {
          bin = 6;
        } else {
          bin = 7;
        }
      }
    }
  } else {
    if (value <= 16384) {
      if (value <= 3072) {
        if (value <= 1536) {
          bin = 8;
        } else {
          bin = 9;
        }
      } else {
        if (value <= 8192) {
          bin = 10;
        } else {
          bin = 11;
        }
      }
    } else {
      if (value <= 65536) {
        if (value <= 32768) {
          bin = 12;
        } else {
          bin = 13;
        }
      } else {
        if (value <= 131072) {
          bin = 14;
        } else {
          bin = 15;
        }
      }
    }
  }

  return bin;
}

/**
  Bin binNo got its first node: it serves allocations for itself and for
  the empty bins below it.
  Inlined into memheap_addNodeToBin in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
bin_active (
  mem_heap_type  *heap_ptr,
  uint32         binNo
  )
{
  int  i;

  i = binNo;

  do {
    heap_ptr->BIN[i].binToUseForMalloc = binNo;
    i--;
  } while ((i >= 0) && (heap_ptr->BIN[i].firstNode == NULL));
}

/**
  Bin binNo became empty: the bins it served take the bin serving binNo + 1.
  Inlined into memheap_remove_block in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
bin_deactive (
  mem_heap_type  *heap_ptr,
  uint32         binNo
  )
{
  int  i;

  if ((binNo + 1) < MEMHEAP_MAX_BINS) {
    for (i = binNo; (i >= 0) && (heap_ptr->BIN[i].binToUseForMalloc == binNo); i--) {
      heap_ptr->BIN[i].binToUseForMalloc = heap_ptr->BIN[binNo + 1].binToUseForMalloc;
    }
  }
}

/**
  Point the bin of mem_block and every bin below it at that bin.
  Inlined into mem_init_heap in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
init_binToUseForMalloc (
  mem_heap_type          *heap_ptr,
  mem_block_header_type  *mem_block
  )
{
  int     i;
  uint32  bin;

  bin = memheap_find_bin (mem_block->forw_offset);
  for (i = bin; i >= 0; i--) {
    heap_ptr->BIN[i].binToUseForMalloc = bin;
  }
}

/**
  Add a free block to the bin of its size. Bins are kept in ascending size
  order; as in stock, a block whose place is in the middle of a bin is
  linked after the first larger node rather than before it. The caller
  guards the header of freeBlock.

  Original: 0x8572109c
**/
static int
memheap_addNodeToBin (
  mem_heap_type  *heap_ptr,
  void           *freeBlock
  )
{
  uint32     freeBlock_size;
  uint32     binNo;
  binStruct  *binToUpdate;
  uint16     *pblk;

  freeBlock_size = ((mem_block_header_type *)freeBlock)->forw_offset;
  binNo          = memheap_find_bin (freeBlock_size);
  binToUpdate    = &heap_ptr->BIN[binNo];

  if (binToUpdate->firstNode != NULL) {
    mem_block_header_type  *temp;
    mem_block_header_type  *tempPrev;

    temp     = binToUpdate->firstNode;
    tempPrev = NULL;

    while (temp->forw_offset < freeBlock_size) {
      mem_block_header_type  *tempNext;

      tempNext = MEMHEAP_NEXT_FREE_BLOCK (temp);
      if (tempNext == temp) {
        break;
      }

      // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
      MEMHEAP_ASSERT (BOUNDARY_CHECK_SECTIONS((mem_block_header_type*)(temp), heap_ptr));
      // END_UNCRUSTIFY_DISABLE
      tempPrev = temp;
      temp     = tempNext;
    }

    pblk = (uint16 *)temp;
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)));
    // END_UNCRUSTIFY_DISABLE

    if (temp == binToUpdate->firstNode) {
      if (freeBlock_size <= temp->forw_offset) {
        //
        // New first node.
        //
        binToUpdate->firstNode = freeBlock;
        MEMHEAP_SET_NEXT_FREE_BLOCK ((mem_block_header_type *)freeBlock, temp);
      } else {
        mem_block_header_type  *tempNext;

        tempNext = MEMHEAP_NEXT_FREE_BLOCK (temp);
        if (temp == tempNext) {
          //
          // Append after the only node.
          //
          MEMHEAP_SET_NEXT_FREE_BLOCK (temp, (mem_block_header_type *)freeBlock);
          binToUpdate->lastNode                                          = freeBlock;
          ((mem_block_header_type *)freeBlock)->next_freeBlk_forw_offset = 0;
          ((mem_block_header_type *)freeBlock)->next_freeBlk_offset_sign = 0;
          ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
        } else {
          MEMHEAP_SET_NEXT_FREE_BLOCK ((mem_block_header_type *)freeBlock, tempNext);
          MEMHEAP_SET_NEXT_FREE_BLOCK (temp, (mem_block_header_type *)freeBlock);
          ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
        }
      }
    } else {
      if (temp->next_freeBlk_forw_offset == 0) {
        if (temp->forw_offset < freeBlock_size) {
          //
          // New last node.
          //
          binToUpdate->lastNode                                          = freeBlock;
          ((mem_block_header_type *)freeBlock)->next_freeBlk_forw_offset = 0;
          ((mem_block_header_type *)freeBlock)->next_freeBlk_offset_sign = 0;
          MEMHEAP_SET_NEXT_FREE_BLOCK (temp, (mem_block_header_type *)freeBlock);
          ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
        } else {
          //
          // Insert before the last node.
          //
          if (tempPrev != NULL) {
            MEMHEAP_SET_NEXT_FREE_BLOCK (tempPrev, (mem_block_header_type *)freeBlock);
            MEMHEAP_SET_NEXT_FREE_BLOCK ((mem_block_header_type *)freeBlock, temp);
            pblk = (uint16 *)tempPrev;
            ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
          } else {
            MEMHEAP_ASSERT (0);
          }
        }
      } else {
        mem_block_header_type  *tempNext;

        tempNext = MEMHEAP_NEXT_FREE_BLOCK (temp);
        MEMHEAP_SET_NEXT_FREE_BLOCK ((mem_block_header_type *)freeBlock, tempNext);
        MEMHEAP_SET_NEXT_FREE_BLOCK (temp, (mem_block_header_type *)freeBlock);
        ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
      }
    }

    binToUpdate->totalNodes++;
  } else {
    binToUpdate->firstNode                                         = freeBlock;
    binToUpdate->lastNode                                          = freeBlock;
    ((mem_block_header_type *)freeBlock)->next_freeBlk_forw_offset = 0;
    ((mem_block_header_type *)freeBlock)->next_freeBlk_offset_sign = 0;
    binToUpdate->totalNodes                                        = 1;
    bin_active (heap_ptr, binNo);
  }

  return 1;
}

/**
  Unlink temp (whose predecessor is prevTemp) from bin.

  Original: 0x85722924
**/
static void
memheap_remove_block (
  mem_heap_type          *heap_ptr,
  mem_block_header_type  *temp,
  mem_block_header_type  *prevTemp,
  uint32                 bin
  )
{
  uint16     *pblk;
  binStruct  *binToSearch;

  binToSearch = &heap_ptr->BIN[bin];
  if (binToSearch->firstNode == temp) {
    if (binToSearch->lastNode == temp) {
      binToSearch->firstNode = binToSearch->lastNode = NULL;
    } else {
      binToSearch->firstNode = MEMHEAP_NEXT_FREE_BLOCK (temp);
    }
  } else {
    if (temp->next_freeBlk_forw_offset != 0) {
      temp = MEMHEAP_NEXT_FREE_BLOCK (temp);
      MEMHEAP_SET_NEXT_FREE_BLOCK (prevTemp, temp);
    } else {
      binToSearch->lastNode              = prevTemp;
      prevTemp->next_freeBlk_forw_offset = 0;
      prevTemp->next_freeBlk_offset_sign = 0;
    }

    pblk = (uint16 *)prevTemp;
    ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
  }

  binToSearch->totalNodes--;

  if (binToSearch->totalNodes == 0) {
    bin_deactive (heap_ptr, bin);
  }
}

/**
  With size_needed: take the smallest binned free block of at least
  size_needed bytes (NULL if none). Otherwise take mem_ptr itself out of
  its bin.

  Original: 0x85721b54
**/
static mem_block_header_type *
findNRemoveFreeBlockInBINs (
  mem_heap_type  *heap_ptr,
  void           *mem_ptr,
  size_t         size_needed
  )
{
  uint16                 *pblk;
  mem_block_header_type  *temp;
  mem_block_header_type  *prevTemp;
  mem_block_header_type  *answer;

  prevTemp = NULL;
  answer   = NULL;

  if (size_needed != 0) {
    uint32     bin;
    binStruct  *binToSearch;

    bin         = memheap_find_bin (size_needed);
    bin         = heap_ptr->BIN[bin].binToUseForMalloc;
    binToSearch = &heap_ptr->BIN[bin];
    if (binToSearch->firstNode == NULL) {
      return NULL;
    }

    pblk = (uint16 *)binToSearch->lastNode;
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)));
    // END_UNCRUSTIFY_DISABLE

    //
    // Even the largest node is too small: use the bin serving the next
    // size class.
    //
    if (((bin + 1) < MEMHEAP_MAX_BINS) && (binToSearch->lastNode->forw_offset < size_needed)) {
      bin         = heap_ptr->BIN[bin + 1].binToUseForMalloc;
      binToSearch = &heap_ptr->BIN[bin];
      if (binToSearch->firstNode == NULL) {
        return NULL;
      }
    }

    temp = binToSearch->firstNode;
    while ((temp->forw_offset < size_needed) && (temp != MEMHEAP_NEXT_FREE_BLOCK (temp))) {
      prevTemp = temp;
      temp     = MEMHEAP_NEXT_FREE_BLOCK (temp);
      // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
      MEMHEAP_ASSERT (BOUNDARY_CHECK_SECTIONS((mem_block_header_type*)(temp), heap_ptr));
      // END_UNCRUSTIFY_DISABLE
    }

    if (temp->forw_offset < size_needed) {
      return NULL;
    }

    pblk = (uint16 *)temp;
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)));
    // END_UNCRUSTIFY_DISABLE
    memheap_remove_block (heap_ptr, temp, prevTemp, bin);
    temp->next_freeBlk_forw_offset = 0;
    answer                         = temp;
  } else if (mem_ptr != NULL) {
    uint32                 bin;
    mem_block_header_type  *temp;
    binStruct              *binToSearch;

    bin         = memheap_find_bin (((mem_block_header_type *)mem_ptr)->forw_offset);
    binToSearch = &heap_ptr->BIN[bin];
    temp        = binToSearch->firstNode;
    if (temp != NULL) {
      while ((temp != (mem_block_header_type *)mem_ptr) && (temp != MEMHEAP_NEXT_FREE_BLOCK (temp))) {
        // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
        MEMHEAP_ASSERT (BOUNDARY_CHECK_SECTIONS((mem_block_header_type*)(temp), heap_ptr));
        // END_UNCRUSTIFY_DISABLE
        prevTemp = temp;
        temp     = MEMHEAP_NEXT_FREE_BLOCK (temp);
      }

      if (temp == (mem_block_header_type *)mem_ptr) {
        pblk = (uint16 *)temp;
        // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
        MEMHEAP_ASSERT (!(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)));
        // END_UNCRUSTIFY_DISABLE
        memheap_remove_block (heap_ptr, temp, prevTemp, bin);
        temp->next_freeBlk_forw_offset = 0;
        answer                         = temp;
      } else {
        MEMHEAP_ASSERT (0);
      }
    } else {
      MEMHEAP_ASSERT (0);
    }
  }

  return answer;
}

/**
  Initialise a heap over [heap_mem_ptr, heap_mem_ptr + heap_mem_size): the
  heap mutex first, then one free block over the rest. A heap already
  initialised with its magic number is left alone.

  Original: 0x85720cf8
**/
int
mem_init_heap (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  void                     *heap_mem_ptr,
  uint32                   heap_mem_size
  )
{
  char    *memory_start_ptr;
  uint32  ret_value;
  char    *memory_end_ptr;
  uint16  *pblk;
  uint32  chunks;

  MEMHEAP_ASSERT (heap_ptr);
  MEMHEAP_ASSERT (mem_magic_number);
  MEMHEAP_ASSERT (mem_magic_number->magic_num);
  MEMHEAP_ASSERT (mem_magic_number->magic_num_index_array);
  MEMHEAP_ASSERT (mem_magic_number->magic_num_index < MAX_HEAP_INIT);

  if ((heap_ptr->magic_num != 0) &&
      (heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index]))
  {
    return 1;
  }

  memset (heap_ptr, 0, sizeof (mem_heap_type));

  MEMHEAP_ASSERT (heap_mem_ptr);
  MEMHEAP_ASSERT (heap_mem_size);
  MEMHEAP_ASSERT (heap_mem_size >= (2*kMinChunkSize-1));

  memory_start_ptr = (char *)heap_mem_ptr;
  memory_end_ptr   = memory_start_ptr + heap_mem_size;

  //
  // The heap mutex lives at the first paragraph boundary.
  //
  while (((uintptr_t)memory_start_ptr) & 0xF) {
    ++memory_start_ptr;
  }

  heap_ptr->memheap_crit_sect = memory_start_ptr;
  ret_value                   = osal_init_crit_sect ((hyp_mutex_t *)heap_ptr->memheap_crit_sect);
  MEMHEAP_ASSERT (ret_value == OSAL_SUCCESS);

  memory_start_ptr      += sizeof (hyp_mutex_t);
  heap_ptr->lock_fnc_ptr = mem_heap_enter_crit_sect;
  heap_ptr->free_fnc_ptr = mem_heap_leave_crit_sect;

  while (((uintptr_t)memory_start_ptr) & 0xF) {
    ++memory_start_ptr;
  }

  chunks = (uint32)((memory_end_ptr - memory_start_ptr) / kMinChunkSize);

  heap_ptr->first_block                                       = (mem_block_header_type *)memory_start_ptr;
  heap_ptr->next_block                                        = heap_ptr->first_block;
  heap_ptr->sections[heap_ptr->number_of_sections].last_block = heap_ptr->first_block;

  if (heap_mem_size >= MEMHEAP_BINS_MIN_HEAP_SIZE) {
    heap_ptr->legacy_check = MEMHEAP_BINS_ENABLED;
  } else {
    heap_ptr->legacy_check = 0;
  }

  mem_heap_get_random_num (
    &mem_magic_number->magic_num[mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index]],
    sizeof (uint32)
    );
  heap_ptr->magic_num       = mem_magic_number->magic_num[mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index]];
  heap_ptr->magic_num_index = mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index];
  mem_heap_get_random_num (&heap_ptr->magic_num_free, sizeof (uint16));
  mem_heap_get_random_num (&heap_ptr->magic_num_used, sizeof (uint16));
  mem_magic_number->magic_num_index++;

  mem_init_block_header (heap_ptr->first_block, chunks * kMinChunkSize, heap_ptr);
  heap_ptr->first_block->last_flag                = 1;
  heap_ptr->first_block->start_flag               = 1;
  heap_ptr->first_block->prev_block_forw_offset   = 0;
  heap_ptr->first_block->next_freeBlk_forw_offset = 0;
  heap_ptr->first_block->next_freeBlk_offset_sign = 0;

  heap_ptr->total_blocks = 1;
  heap_ptr->max_used     = 0;
  heap_ptr->max_request  = 0;
  heap_ptr->used_bytes   = 0;
  heap_ptr->total_bytes  = chunks * kMinChunkSize;

  heap_ptr->sections[heap_ptr->number_of_sections].size       = chunks * kMinChunkSize;
  heap_ptr->sections[heap_ptr->number_of_sections].start_addr = (mem_block_header_type *)memory_start_ptr;

  if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
    init_binToUseForMalloc (heap_ptr, heap_ptr->first_block);
    memheap_addNodeToBin (heap_ptr, heap_ptr->first_block);
  }

  ((mem_block_header_type *)memory_start_ptr)->section_index = heap_ptr->number_of_sections;
  heap_ptr->number_of_sections++;

  pblk = (uint16 *)heap_ptr->first_block;
  ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);

  return 1;
}

/**
  Tear down a heap with nothing allocated, releasing its magic number slot.

  Original: 0x857214d8
**/
int
mem_deinit_heap (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number
  )
{
  int  ret_value;

  MEMHEAP_ASSERT (mem_magic_number);
  MEMHEAP_ASSERT (mem_magic_number->magic_num);
  MEMHEAP_ASSERT (mem_magic_number->magic_num_index_array);

  mem_magic_number->magic_num_index--;

  if (mem_magic_number->magic_num_index < MAX_HEAP_INIT) {
    mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index] = heap_ptr->magic_num_index;
  }

  if (heap_ptr->used_bytes == 0) {
    ret_value = osal_delete_crit_sect ((hyp_mutex_t *)heap_ptr->memheap_crit_sect);
    (void)ret_value;
    memset (heap_ptr, 0, sizeof (mem_heap_type));
  } else {
    MEMHEAP_ASSERT (heap_ptr->used_bytes == 0);
  }

  return 1;
}

/**
  Clear a block header and make it a free block of size bytes.

  Original: 0x85721044
**/
static int
mem_init_block_header (
  mem_block_header_type  *block_ptr,
  uint32                 size,
  mem_heap_type          *heap_ptr
  )
{
  MEMHEAP_ASSERT (block_ptr);

  memset (block_ptr, 0, sizeof (mem_block_header_type));
  block_ptr->free_flag   = 1;
  block_ptr->forw_offset = size;

  return 1;
}

/**
  Add [section_start, section_start + section_size) to a heap: grow the
  section ending at section_start, or the one starting within a header of
  its end, else open a new section. As in stock, new sections only use
  slots 1 and 2.

  Original: 0x85721590
**/
int
mem_heap_add_section (
  mem_heap_type  *heap_ptr,
  void           *section_start,
  uint32         section_size
  )
{
  char                   *memory_start_ptr;
  uint16                 sect_index;
  uint16                 section_next;
  uint16                 section_prev;
  int                    i;
  char                   *memory_end_ptr;
  char                   *section_end_ptr;
  mem_block_header_type  *theBlock;
  uint16                 *pblk;
  uint64                 chunks;    // unsigned long (LP64) in stock

  memory_start_ptr = (char *)section_start;
  sect_index       = 0;
  section_next     = 0xFFFF;
  section_prev     = 0xFFFF;

  MEMHEAP_ASSERT (heap_ptr);
  MEMHEAP_ASSERT (heap_ptr->number_of_sections < MEM_HEAP_SECTIONS_MAX);
  MEMHEAP_ASSERT ((UINT32_MAX - (uint32)memory_start_ptr) >= section_size);

  memory_end_ptr = memory_start_ptr + section_size;

  BEGIN_CRITICAL_SECTION (heap_ptr);

  for (i = 0; i < heap_ptr->number_of_sections; i++) {
    section_end_ptr = (char *)heap_ptr->sections[i].start_addr + heap_ptr->sections[i].size;
    if (section_end_ptr == memory_start_ptr) {
      section_prev = i;
    } else if ((((char *)heap_ptr->sections[i].start_addr - sizeof (mem_block_header_type)) < memory_end_ptr) &&
               ((char *)heap_ptr->sections[i].start_addr >= memory_end_ptr) &&
               (section_end_ptr > memory_end_ptr))
    {
      section_next = i;
    }
  }

  if (section_prev < MEM_HEAP_SECTIONS_MAX) {
    //
    // Append to the previous section: grow its last block if free, else add
    // a free last block.
    //
    theBlock = heap_ptr->sections[section_prev].last_block;
    if (theBlock->free_flag) {
      findNRemoveFreeBlockInBINs (heap_ptr, theBlock, 0);
      theBlock->forw_offset += (section_size / kMinChunkSize) * kMinChunkSize;
      memheap_addNodeToBin (heap_ptr, theBlock);
      pblk = (uint16 *)theBlock;
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
    } else {
      mem_init_block_header ((mem_block_header_type *)memory_start_ptr, (section_size / kMinChunkSize) * kMinChunkSize, heap_ptr);
      ((mem_block_header_type *)memory_start_ptr)->last_flag                = 1;
      ((mem_block_header_type *)memory_start_ptr)->next_freeBlk_forw_offset = 0;
      theBlock->last_flag                                                   = 0;
      pblk                                                                  = (uint16 *)theBlock;
      ADD_GUARD_BYTES_TO_USED_HEADER (heap_ptr->magic_num_used, pblk);
      ((mem_block_header_type *)memory_start_ptr)->section_index = section_prev;
      memheap_addNodeToBin (heap_ptr, memory_start_ptr);
      heap_ptr->sections[section_prev].last_block = (mem_block_header_type *)memory_start_ptr;
      memheap_copy_InBlk_frd_offset_in_nextBlk (theBlock, heap_ptr);
      pblk = (uint16 *)memory_start_ptr;
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
      heap_ptr->total_blocks++;
    }

    heap_ptr->sections[section_prev].size += (section_size / kMinChunkSize) * kMinChunkSize;
    heap_ptr->total_bytes                 += (section_size / kMinChunkSize) * kMinChunkSize;
  } else if (section_next < MEM_HEAP_SECTIONS_MAX) {
    //
    // Prepend to the next section: merge into its first block if free, else
    // add a free first block. As in stock, the section size grows by the
    // whole section_size.
    //
    while (((uintptr_t)memory_start_ptr) & 0xF) {
      memory_start_ptr++;
    }

    theBlock = heap_ptr->sections[section_next].start_addr;
    if (theBlock->free_flag) {
      findNRemoveFreeBlockInBINs (heap_ptr, theBlock, 0);
      chunks = (memory_end_ptr - memory_start_ptr) / kMinChunkSize;
      mem_init_block_header ((mem_block_header_type *)memory_start_ptr, theBlock->forw_offset + chunks * kMinChunkSize, heap_ptr);
      ((mem_block_header_type *)memory_start_ptr)->section_index = section_next;
      ((mem_block_header_type *)memory_start_ptr)->start_flag    = 1;
      memheap_addNodeToBin (heap_ptr, memory_start_ptr);
      pblk = (uint16 *)memory_start_ptr;
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
      memheap_copy_InBlk_frd_offset_in_nextBlk ((mem_block_header_type *)memory_start_ptr, heap_ptr);

      if (heap_ptr->sections[section_next].start_addr == heap_ptr->sections[section_next].last_block) {
        heap_ptr->sections[section_next].last_block = (mem_block_header_type *)memory_start_ptr;
      }

      heap_ptr->sections[section_next].start_addr = (mem_block_header_type *)memory_start_ptr;
      {
        uint32  *temp;

        temp    = (uint32 *)theBlock;
        temp[0] = 0;
        temp[1] = 0;
      }
    } else {
      chunks = ((char *)theBlock - memory_start_ptr) / kMinChunkSize;
      mem_init_block_header ((mem_block_header_type *)memory_start_ptr, chunks * kMinChunkSize, heap_ptr);
      ((mem_block_header_type *)memory_start_ptr)->section_index = section_next;
      ((mem_block_header_type *)memory_start_ptr)->start_flag    = 1;
      memheap_addNodeToBin (heap_ptr, memory_start_ptr);
      pblk = (uint16 *)memory_start_ptr;
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
      heap_ptr->sections[section_next].start_addr = (mem_block_header_type *)memory_start_ptr;
      theBlock->start_flag                        = 0;
      pblk                                        = (uint16 *)theBlock;
      ADD_GUARD_BYTES_TO_USED_HEADER (heap_ptr->magic_num_used, pblk);
      memheap_copy_InBlk_frd_offset_in_nextBlk ((mem_block_header_type *)memory_start_ptr, heap_ptr);
      heap_ptr->total_blocks++;
    }

    if (heap_ptr->first_block > (mem_block_header_type *)memory_start_ptr) {
      heap_ptr->first_block = (mem_block_header_type *)memory_start_ptr;
    }

    heap_ptr->sections[section_next].size += section_size;
    heap_ptr->total_bytes                 += chunks * kMinChunkSize;
  } else {
    //
    // New section holding a single free block.
    //
    while (((uintptr_t)memory_start_ptr) & 0xF) {
      memory_start_ptr++;
    }

    for (i = 1; i < (MEM_HEAP_SECTIONS_MAX - 1); i++) {
      if (heap_ptr->sections[i].start_addr == NULL) {
        sect_index = i;
        break;
      }
    }

    MEMHEAP_ASSERT (sect_index);

    chunks = (memory_end_ptr - memory_start_ptr) / kMinChunkSize;
    MEMHEAP_ASSERT ((chunks*kMinChunkSize) >= (2*kMinChunkSize-1));

    heap_ptr->sections[sect_index].size       = chunks * kMinChunkSize;
    heap_ptr->sections[sect_index].start_addr = (mem_block_header_type *)memory_start_ptr;
    heap_ptr->total_blocks++;
    heap_ptr->total_bytes += chunks * kMinChunkSize;

    mem_init_block_header ((mem_block_header_type *)memory_start_ptr, chunks * kMinChunkSize, heap_ptr);
    ((mem_block_header_type *)memory_start_ptr)->section_index            = sect_index;
    ((mem_block_header_type *)memory_start_ptr)->start_flag               = 1;
    ((mem_block_header_type *)memory_start_ptr)->last_flag                = 1;
    ((mem_block_header_type *)memory_start_ptr)->prev_block_forw_offset   = 0;
    ((mem_block_header_type *)memory_start_ptr)->next_freeBlk_forw_offset = 0;
    ((mem_block_header_type *)memory_start_ptr)->next_freeBlk_offset_sign = 0;
    heap_ptr->sections[sect_index].last_block                             = (mem_block_header_type *)memory_start_ptr;
    memheap_addNodeToBin (heap_ptr, memory_start_ptr);
    pblk = (uint16 *)memory_start_ptr;
    ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
    heap_ptr->number_of_sections++;
  }

  END_CRITICAL_SECTION (heap_ptr);

  return 1;
}

/**
  Allocate size bytes. Requests are rounded up to whole chunks including
  the header; the unused tail is kept in the header's extra byte. As in
  stock, a failed magic number or accounting check returns with the heap
  still locked.

  Original: 0x85721e68
**/
void *
mem_malloc (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  unsigned int             size
  )
{
  uint32                 blockHeaderSize;
  uint32                 actualSize;
  void                   *answer;
  mem_block_header_type  *freeBlock;
  uint16                 *pblk;
  uint32                 chunks;
  unsigned char          bonusBytes;

  blockHeaderSize = sizeof (mem_block_header_type);
  answer          = NULL;
  freeBlock       = NULL;

  MEMHEAP_ASSERT (heap_ptr != NULL);
  MEMHEAP_ASSERT (mem_magic_number);
  MEMHEAP_ASSERT (mem_magic_number->magic_num);
  MEMHEAP_ASSERT (mem_magic_number->magic_num_index_array);

  if (size == 0) {
    return NULL;
  }

  if (((uint64)size > (uint64)(UINT32_MAX - (blockHeaderSize + kMinChunkSize))) ||
      (size > heap_ptr->total_bytes))
  {
    return answer;
  }

  chunks     = (size + blockHeaderSize + kMinChunkSize - 1) / kMinChunkSize;
  actualSize = chunks * kMinChunkSize;
  bonusBytes = (unsigned char)(actualSize - size - blockHeaderSize);

  BEGIN_CRITICAL_SECTION (heap_ptr);

  MEMHEAP_ASSERT (heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index]);

  if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
    freeBlock = findNRemoveFreeBlockInBINs (heap_ptr, NULL, actualSize);
  } else {
    freeBlock = mem_find_free_block (heap_ptr, actualSize);
  }

  if (freeBlock != NULL) {
    MEMHEAP_ASSERT (freeBlock->forw_offset > 0);

    //
    // Split off the unused rest as a new free block.
    //
    if (freeBlock->forw_offset > actualSize) {
      mem_block_header_type  *newBlock;

      newBlock = (mem_block_header_type *)((char *)freeBlock + actualSize);
      mem_init_block_header (newBlock, freeBlock->forw_offset - actualSize, heap_ptr);
      newBlock->section_index          = freeBlock->section_index;
      newBlock->last_flag              = freeBlock->last_flag;
      newBlock->prev_block_forw_offset = actualSize;
      freeBlock->forw_offset           = actualSize;
      if (freeBlock->last_flag) {
        heap_ptr->sections[newBlock->section_index].last_block = newBlock;
      }

      freeBlock->last_flag = 0;
      heap_ptr->total_blocks++;

      if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
        memheap_addNodeToBin (heap_ptr, newBlock);
      }

      memheap_copy_InBlk_frd_offset_in_nextBlk (newBlock, heap_ptr);
      pblk = (uint16 *)newBlock;
      ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
    }

    freeBlock->free_flag = 0;
    freeBlock->extra     = bonusBytes;

    if (heap_ptr->legacy_check != MEMHEAP_BINS_ENABLED) {
      heap_ptr->next_block = mem_get_next_block (heap_ptr, freeBlock, 1);
    }

    heap_ptr->used_bytes += size;
    MEMHEAP_ASSERT (heap_ptr->total_bytes >= heap_ptr->used_bytes);

    if (heap_ptr->used_bytes > heap_ptr->max_used) {
      heap_ptr->max_used = heap_ptr->used_bytes;
    }

    if (size > heap_ptr->max_request) {
      heap_ptr->max_request = size;
    }

    pblk = (uint16 *)freeBlock;
    ADD_GUARD_BYTES_TO_USED_HEADER (heap_ptr->magic_num_used, pblk);
    answer = (char *)freeBlock + blockHeaderSize;
  }

  END_CRITICAL_SECTION (heap_ptr);

  return answer;
}

/**
  Free a block, merging it with free neighbours in the same section. 1 on
  success (and for NULL). As in stock, a failed check after locking returns
  with the heap still locked.

  Original: 0x85722374
**/
int
mem_free (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  void                     *ptr
  )
{
  uint32                 sizeBlockHeader;
  mem_block_header_type  *theBlock;
  uint16                 *pblk;

  sizeBlockHeader = sizeof (mem_block_header_type);

  MEMHEAP_ASSERT (heap_ptr != NULL);
  MEMHEAP_ASSERT (mem_magic_number);
  MEMHEAP_ASSERT (mem_magic_number->magic_num);
  MEMHEAP_ASSERT (mem_magic_number->magic_num_index_array);
  MEMHEAP_ASSERT (heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index]);

  if (ptr == NULL) {
    return 1;
  }

  MEMHEAP_ASSERT (heap_ptr->first_block);

  BEGIN_CRITICAL_SECTION (heap_ptr);

  theBlock = (mem_block_header_type *)((char *)ptr - sizeBlockHeader);

  MEMHEAP_ASSERT ((((uint32)theBlock)%kMinChunkSize) == 0);
  // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
  MEMHEAP_ASSERT (BOUNDARY_CHECK_SECTIONS(theBlock, heap_ptr));
  // END_UNCRUSTIFY_DISABLE
  MEMHEAP_ASSERT (!theBlock->free_flag);
  MEMHEAP_ASSERT (theBlock->forw_offset >= sizeBlockHeader);
  MEMHEAP_ASSERT (theBlock->extra < kMinChunkSize);
  // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
  MEMHEAP_ASSERT (FRD_OFFSET_CHECK_SECTIONS(theBlock, heap_ptr));
  // END_UNCRUSTIFY_DISABLE

  pblk = (uint16 *)theBlock;
  // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
  MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk));
  // END_UNCRUSTIFY_DISABLE

  MEMHEAP_ASSERT ((theBlock->forw_offset - sizeBlockHeader - theBlock->extra) <= heap_ptr->used_bytes);
  heap_ptr->used_bytes -= theBlock->forw_offset - sizeBlockHeader - theBlock->extra;
  MEMHEAP_ASSERT (heap_ptr->total_bytes >= heap_ptr->used_bytes);

  theBlock->free_flag = 1;

  //
  // Merge into the previous block if it is free and sound.
  //
  if (!theBlock->start_flag) {
    mem_block_header_type  *preFreeBlock;

    preFreeBlock = (mem_block_header_type *)((char *)theBlock - theBlock->prev_block_forw_offset);
    pblk         = (uint16 *)preFreeBlock;

    if (preFreeBlock->free_flag &&
        BOUNDARY_CHECK_SECTIONS (preFreeBlock, heap_ptr) &&
        FRD_OFFSET_CHECK_SECTIONS (preFreeBlock, heap_ptr) &&
        (preFreeBlock->section_index == theBlock->section_index) &&
        !INTEGRITY_CHECK_ON_FREE_HEADER (heap_ptr->magic_num_free, pblk))
    {
      if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
        findNRemoveFreeBlockInBINs (heap_ptr, preFreeBlock, 0);
      }

      heap_ptr->total_blocks--;
      preFreeBlock->forw_offset += theBlock->forw_offset;
      preFreeBlock->last_flag    = theBlock->last_flag;

      if (theBlock->last_flag) {
        heap_ptr->sections[preFreeBlock->section_index].last_block = preFreeBlock;
      }

      {
        uint32  *temp;

        temp    = (uint32 *)theBlock;
        temp[0] = 0;
        temp[1] = 0;
      }

      theBlock = preFreeBlock;
    }
  }

  //
  // Merge the next block in if it is free.
  //
  if (!theBlock->last_flag) {
    mem_block_header_type  *nextFreeBlock;

    nextFreeBlock = (mem_block_header_type *)((char *)theBlock + theBlock->forw_offset);
    pblk          = (uint16 *)nextFreeBlock;

    if (nextFreeBlock->free_flag) {
      // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
      MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk));
      MEMHEAP_ASSERT (BOUNDARY_CHECK_SECTIONS(nextFreeBlock, heap_ptr));
      MEMHEAP_ASSERT (FRD_OFFSET_CHECK_SECTIONS(pblk,heap_ptr));
      // END_UNCRUSTIFY_DISABLE

      if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
        findNRemoveFreeBlockInBINs (heap_ptr, nextFreeBlock, 0);
      }

      theBlock->forw_offset += nextFreeBlock->forw_offset;
      theBlock->last_flag    = nextFreeBlock->last_flag;

      if (nextFreeBlock->last_flag) {
        heap_ptr->sections[theBlock->section_index].last_block = theBlock;
      }

      {
        uint32  *temp;

        temp    = (uint32 *)nextFreeBlock;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
      }

      heap_ptr->total_blocks--;
    } else {
      // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
      MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk));
      // END_UNCRUSTIFY_DISABLE
    }
  }

  if (heap_ptr->legacy_check & MEMHEAP_BINS_ENABLED) {
    memheap_addNodeToBin (heap_ptr, theBlock);
  } else {
    heap_ptr->next_block = theBlock;
  }

  pblk = (uint16 *)theBlock;
  ADD_GUARD_BYTES_TO_FREE_HEADER (heap_ptr->magic_num_free, pblk);
  memheap_copy_InBlk_frd_offset_in_nextBlk (theBlock, heap_ptr);

  if (heap_ptr->used_bytes == 0) {
    heap_ptr->next_block = heap_ptr->first_block;
  }

  END_CRITICAL_SECTION (heap_ptr);

  return 1;
}

/**
  Walk the block list from next_block for the first free block of at least
  size_needed bytes; next_block is left on it.
  Inlined into mem_malloc in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) mem_block_header_type *
mem_find_free_block (
  mem_heap_type  *heap_ptr,
  uint32         size_needed
  )
{
  uint16                 *pblk;
  mem_block_header_type  *followingBlock;
  int64                  searchBlocks;    // long (LP64) in stock

  MEMHEAP_ASSERT (heap_ptr->first_block);

  pblk = (uint16 *)heap_ptr->next_block;

  if (heap_ptr->next_block->free_flag) {
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk));
    // END_UNCRUSTIFY_DISABLE
  } else {
    // BEGIN_UNCRUSTIFY_DISABLE: the condition text is the stock assert string
    MEMHEAP_ASSERT (!INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk));
    // END_UNCRUSTIFY_DISABLE
  }

  searchBlocks = heap_ptr->total_blocks;

  for (followingBlock = mem_get_next_block (heap_ptr, heap_ptr->next_block, 1);
       searchBlocks > 0;
       --searchBlocks,
       heap_ptr->next_block = followingBlock,
       followingBlock = mem_get_next_block (heap_ptr, followingBlock, 1))
  {
    MEMHEAP_ASSERT (heap_ptr->next_block->forw_offset > 0);
    MEMHEAP_ASSERT (followingBlock->forw_offset > 0);

    if (heap_ptr->next_block->free_flag && (heap_ptr->next_block->forw_offset >= size_needed)) {
      return heap_ptr->next_block;
    }
  }

  return NULL;
}

/**
  Usable size of an allocated buffer (0 for NULL).

  Original: 0x85722874
**/
unsigned int
mem_get_buffer_size (
  void  *ptr
  )
{
  unsigned int           buffer_size;
  uint32                 sizeBlockHeader;
  mem_block_header_type  *theBlock;

  buffer_size     = 0;
  sizeBlockHeader = sizeof (mem_block_header_type);

  if (ptr != NULL) {
    theBlock    = (mem_block_header_type *)((char *)ptr - sizeBlockHeader);
    buffer_size = theBlock->forw_offset - sizeBlockHeader;
  }

  return buffer_size;
}
