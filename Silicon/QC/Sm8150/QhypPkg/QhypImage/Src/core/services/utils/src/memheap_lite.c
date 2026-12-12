/** @file
  QHYP port of core/services/utils/src/memheap_lite.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
mem_heap_enter_crit_sect (
  void  *ptr
  );

static int
mem_heap_leave_crit_sect (
  void  *ptr
  );

static int
mem_init_block_header (
  mem_block_header_type  *block_ptr,
  uint32                 size,
  mem_heap_type          *heap_ptr
  );

static int
memheap_addNodeToBin (
  mem_heap_type  *heap_ptr,
  void           *freeBlock
  );

static mem_block_header_type *
findNRemoveFreeBlockInBINs (
  mem_heap_type  *heap_ptr,
  void           *mem_ptr,
  size_t         size_needed
  );

static void *
memheap_copy_InBlk_frd_offset_in_nextBlk (
  mem_block_header_type  *mem_block,
  mem_heap_type          *heap_ptr
  );

static mem_block_header_type *
mem_get_next_block (
  const mem_heap_type          *heap_ptr,
  const mem_block_header_type  *block_ptr,
  const uint32                 check_next_section
  );

static uint32
memheap_find_bin (
  uint32  value
  );

static void
memheap_remove_block (
  mem_heap_type          *heap_ptr,
  mem_block_header_type  *temp,
  mem_block_header_type  *prevTemp,
  uint32                 bin
  );

//
// Code
//

// Original: 0x85720cb4
int
mem_heap_get_random_num (
  void  *random_ptr,
  int   random_len
  )
{
  if (hyp_prng_getdata ((uint8 *)random_ptr, random_len) == random_len) {
    return 1;
  }

  hyp_log (4u, "Memheap Assertion 0 failed");
  return 0;
}

// Original: 0x85720cf8
int
mem_init_heap (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  void                     *heap_mem_ptr,
  uint32                   heap_mem_size
  )
{
  char                   *str;
  char                   *str2;
  mem_block_header_type  *next_block2;
  uint32                 *magic_num;
  int64                  value;
  int64                  number_of_sections;
  int64                  value2;
  mem_heap_section       *sections;
  uint32                 *memory_start_ptr;
  uint32                 legacy_check2;
  uint32                 size2;
  int64                  magic_num_index2;
  uint32                 magic_num2;
  mem_block_header_type  *first_block;
  mem_heap_type          *mem_heap;
  mem_block_header_type  *first_block2;
  int64                  number_of_sections2;
  int64                  number_of_sections3;
  int64                  value3;
  mem_block_header_type  *first_block3;
  signed int             bin;
  int64                  value4;
  uint16                 *p_binToUseForMalloc;
  mem_block_header_type  *mem_block;

  if (!heap_ptr) {
    hyp_log (4u, "Memheap Assertion heap_ptr failed");
    return 0;
  }

  if (!mem_magic_number) {
    hyp_log (4u, "Memheap Assertion mem_magic_number failed");
    return 0;
  }

  if (!mem_magic_number->magic_num) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num failed");
    return 0;
  }

  if (!mem_magic_number->magic_num_index_array) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num_index_array failed");
    return 0;
  }

  if (mem_magic_number->magic_num_index >= 5u) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num_index < MAX_HEAP_INIT failed");
    return 0;
  }

  if (heap_ptr->magic_num && (heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index])) {
    return 1;
  }

  memset (heap_ptr, 0, sizeof (mem_heap_type));
  if (!heap_mem_ptr) {
    hyp_log (4u, "Memheap Assertion heap_mem_ptr failed");
    return 0;
  }

  if (!heap_mem_size) {
    hyp_log (4u, "Memheap Assertion heap_mem_size failed");
    return 0;
  }

  if (heap_mem_size <= 0x1E) {
    hyp_log (4u, "Memheap Assertion heap_mem_size >= (2*kMinChunkSize-1) failed");
    return 0;
  }

  str = (char *)heap_mem_ptr;
  while ((uint64)((uint8)str++ & 0xF)) {
  }

  heap_ptr->memheap_crit_sect = str - 1;
  if ((uint32)hyp_mutex_init (str - 1)) {
    hyp_log (4u, "Memheap Assertion ret_value == OSAL_SUCCESS failed");
    return 0;
  }

  str2                   = (char *)heap_mem_ptr + heap_mem_size;
  next_block2            = (mem_block_header_type *)(str + 126);
  heap_ptr->lock_fnc_ptr = mem_heap_enter_crit_sect;
  heap_ptr->free_fnc_ptr = mem_heap_leave_crit_sect;
  do {
    next_block2 = (mem_block_header_type *)((char *)next_block2 + 1);
  } while (((uint8)next_block2 & 0xF) != 0);

  magic_num             = mem_magic_number->magic_num;
  value                 = str2 - (char *)next_block2;
  number_of_sections    = heap_ptr->number_of_sections;
  value2                = mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index];
  sections              = heap_ptr->sections;
  heap_ptr->first_block = next_block2;
  heap_ptr->next_block  = next_block2;
  if (value < 0) {
    LODWORD (value) = value + 15;
  }

  memory_start_ptr = &magic_num[value2];
  if (heap_mem_size >= 0x19000) {
    legacy_check2 = 2;
  } else {
    legacy_check2 = 0;
  }

  size2                                   = value & 0xFFFFFFF0;
  sections[number_of_sections].last_block = next_block2;
  heap_ptr->legacy_check                  = legacy_check2;
  mem_heap_get_random_num (memory_start_ptr, 4);
  magic_num_index2          = mem_magic_number->magic_num_index_array[mem_magic_number->magic_num_index];
  magic_num2                = mem_magic_number->magic_num[magic_num_index2];
  heap_ptr->magic_num_index = magic_num_index2;
  heap_ptr->magic_num       = magic_num2;
  mem_heap_get_random_num (&heap_ptr->magic_num_free, 2);
  mem_heap_get_random_num (&heap_ptr->magic_num_used, 2);
  first_block = heap_ptr->first_block;
  ++mem_magic_number->magic_num_index;
  mem_init_block_header (first_block, size2, heap_ptr);
  *((_BYTE *)heap_ptr->first_block + 3) |= 0x80u;
  *((_BYTE *)heap_ptr->first_block + 3) |= 0x10u;
  first_block2                           = heap_ptr->first_block;
  *((_BYTE *)first_block2 + 3)          &= ~0x40u;
  number_of_sections2                    = heap_ptr->number_of_sections;
  first_block2->next_freeBlk_forw_offset = 0;
  heap_ptr->used_bytes                   = 0;
  heap_ptr->max_used                     = 0;
  heap_ptr->max_request                  = 0;
  heap_ptr->total_blocks                 = 1;
  heap_ptr->total_bytes                  = size2;
  sections[number_of_sections2].size     = size2;
  number_of_sections3                    = heap_ptr->number_of_sections;
  first_block2->prev_block_forw_offset   = 0;
  value3                                 = number_of_sections3;
  LOBYTE (number_of_sections3)           = heap_ptr->legacy_check;
  sections[value3].start_addr            = next_block2;
  if ((number_of_sections3 & 2) != 0) {
    first_block3 = heap_ptr->first_block;
    bin          = memheap_find_bin (first_block3->forw_offset);
    if ((bin & 0x80000000) == 0) {
      value4              = bin + 1LL;
      p_binToUseForMalloc = &heap_ptr->BIN[bin].binToUseForMalloc;
      do {
        --value4;
        *p_binToUseForMalloc = bin;
        p_binToUseForMalloc -= 12;
      } while (value4 > 0);

      first_block3 = heap_ptr->first_block;
    }

    memheap_addNodeToBin (heap_ptr, first_block3);
  }

  *((_BYTE *)next_block2 + 3) = *((_BYTE *)next_block2 + 3) & 0xF0 | heap_ptr->number_of_sections & 0xF;
  mem_block                   = heap_ptr->first_block;
  ++heap_ptr->number_of_sections;
  mem_block->header_guard = LOWORD (mem_block->forw_offset)
                            ^ *(_WORD *)&mem_block->extra
                            ^ HIWORD (mem_block->forw_offset)
                            ^ LOWORD (mem_block->prev_block_forw_offset)
                            ^ HIWORD (mem_block->prev_block_forw_offset)
                            ^ LOWORD (mem_block->next_freeBlk_forw_offset)
                            ^ HIWORD (mem_block->caller_ptr)
                            ^ heap_ptr->magic_num_free;
  return 1;
}

// Original: 0x8572100c
int
mem_heap_enter_crit_sect (
  void  *ptr
  )
{
  hyp_mutex_lock (*((uint32 **)ptr + 57));
  return 1;
}

// Original: 0x85721028
int
mem_heap_leave_crit_sect (
  void  *ptr
  )
{
  hyp_mutex_unlock (*((uint32 **)ptr + 57));
  return 1;
}

// Original: 0x85721044
int
mem_init_block_header (
  mem_block_header_type  *block_ptr,
  uint32                 size,
  mem_heap_type          *heap_ptr
  )
{
  if (block_ptr) {
    memset (block_ptr, 0, sizeof (mem_block_header_type));
    block_ptr->forw_offset    = size;
    *((_BYTE *)block_ptr + 3) = 32;
    return 1;
  }

  hyp_log (4u, "Memheap Assertion block_ptr failed");
  return 0;
}

// Original: 0x8572109c
int
memheap_addNodeToBin (
  mem_heap_type  *heap_ptr,
  void           *freeBlockPtr
  )
{
  uint32                 *freeBlock = (uint32 *)freeBlockPtr; // mem_block_header_type viewed as 4 dwords
  uint32                 value;
  uint32                 bin;
  char                   *str;
  uint64                 value2;
  _QWORD                 *ptr;
  uint64                 value3;
  uint64                 value4;
  uint64                 value5;
  char                   byteValue;
  int64                  value6;
  int64                  value7;
  uint64                 value8;
  uint32                 value9;
  int64                  value10;
  mem_block_header_type  *start_addr;
  int64                  size;
  bool                   flag;
  const char             *fmt;
  char                   *str2;
  int64                  value11;
  char                   byteValue2;
  char                   byteValue3;
  uint32                 *ptr2;
  int64                  value12;
  uint64                 value13;
  int                    value14;
  char                   byteValue4;
  int                    value15;
  char                   byteValue5;
  char                   byteValue6;
  char                   byteValue7;
  uint32                 value16;
  char                   byteValue8;
  char                   byteValue9;
  int                    value17;
  int                    value18;
  int                    value19;
  int                    value20;
  int                    value21;
  int                    value22;
  char                   byteValue10;
  char                   byteValue11;
  int                    value23;
  char                   byteValue12;
  char                   byteValue13;
  int                    value24;
  char                   byteValue14;
  int                    value25;
  char                   byteValue15;
  short                  value26;
  short                  value27;
  uint16                 magic_num_free;
  short                  value28;

  value  = freeBlock[1];
  bin    = memheap_find_bin (value);
  str    = (char *)heap_ptr + 24 * bin;
  value3 = *((_QWORD *)str + 8);
  ptr    = str + 64;
  value2 = value3;
  if (value3) {
    value4 = 0;
    value5 = value2;
    while (1) {
      byteValue = *(_BYTE *)(value5 + 3);
      value6    = *(uint32 *)(value5 + 12);
      if ((byteValue & 0x40) != 0) {
        value7 = -value6;
      } else {
        value7 = *(uint32 *)(value5 + 12);
      }

      value8 = value5 + value7;
      if (!value7) {
        LOWORD (value9) = *(_WORD *)(value5 + 4);
        value13         = value5;
        goto LABEL_18;
      }

      value9 = *(_DWORD *)(value5 + 4);
      if (value9 >= value) {
        break;
      }

      value10    = byteValue & 0xF;
      start_addr = heap_ptr->sections[value10].start_addr;
      if (value5 >= (uint64)start_addr) {
        size   = heap_ptr->sections[value10].size;
        value4 = value5;
        flag   = value5 >= (uint64)start_addr + size;
        value5 = value8;
        if (!flag) {
          continue;
        }
      }

      fmt = "Memheap Assertion BOUNDARY_CHECK_SECTIONS((mem_block_header_type*)(temp), heap_ptr) failed";
LABEL_24:
      hyp_log (4u, fmt);
      return 0;
    }

    value13 = value8;
LABEL_18:
    if ((uint16)(*(_WORD *)(value5 + 2)
                 ^ *(_WORD *)value5
                 ^ value9
                 ^ *(_WORD *)(value5 + 6)
                 ^ *(_WORD *)(value5 + 8)
                 ^ *(_WORD *)(value5 + 10)
                 ^ value6
                 ^ *(_WORD *)(value5 + 14)) != heap_ptr->magic_num_free)
    {
      fmt = "Memheap Assertion !(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)) failed";
      goto LABEL_24;
    }

    if (value5 == value2) {
      if (value <= *(_DWORD *)(value2 + 4)) {
        *ptr = freeBlock;
        if (value5 >= (uint64)freeBlock) {
          value22     = value2 - (_DWORD)freeBlock;
          byteValue10 = *((_BYTE *)freeBlock + 3) & 0xBF;
        } else {
          value22     = (_DWORD)freeBlock - value2;
          byteValue10 = *((_BYTE *)freeBlock + 3) | 0x40;
        }

        freeBlock[3]              = value22;
        *((_BYTE *)freeBlock + 3) = byteValue10;
        goto LABEL_59;
      }

      if (value2 == value13) {
        if (value5 <= (uint64)freeBlock) {
          value25     = (_DWORD)freeBlock - value2;
          byteValue15 = byteValue & 0xBF;
        } else {
          value25     = value2 - (_DWORD)freeBlock;
          byteValue15 = byteValue | 0x40;
        }

        *(_DWORD *)(value5 + 12)    = value25;
        *(_BYTE *)(value5 + 3)      = byteValue15;
        heap_ptr->BIN[bin].lastNode = (mem_block_header_type *)freeBlock;
        *((_BYTE *)freeBlock + 3)  &= ~0x40u;
        value26                     = *(_WORD *)(value5 + 12);
        value27                     = *(_WORD *)(value5 + 14);
        magic_num_free              = heap_ptr->magic_num_free;
        value28                     = *(_WORD *)(value5 + 4)
                                      ^ *(_WORD *)(value5 + 2)
                                      ^ *(_WORD *)(value5 + 6)
                                      ^ *(_WORD *)(value5 + 8)
                                      ^ *(_WORD *)(value5 + 10);
        freeBlock[3]     = 0;
        LOWORD (value21) = value28 ^ value26 ^ value27 ^ magic_num_free;
        goto LABEL_38;
      }

      if (value8 >= (uint64)freeBlock) {
        value15    = value8 - (_DWORD)freeBlock;
        byteValue5 = *((_BYTE *)freeBlock + 3) & 0xBF;
      } else {
        value15    = (_DWORD)freeBlock - value8;
        byteValue5 = *((_BYTE *)freeBlock + 3) | 0x40;
      }

      freeBlock[3]              = value15;
      *((_BYTE *)freeBlock + 3) = byteValue5;
      if (value5 > (uint64)freeBlock) {
        byteValue9 = *(_BYTE *)(value5 + 3);
        value16    = value2 - (_DWORD)freeBlock;
        goto LABEL_36;
      }

      byteValue7 = *(_BYTE *)(value5 + 3);
      value16    = (_DWORD)freeBlock - value2;
    } else {
      if ((_DWORD)value6) {
        if (value8 >= (uint64)freeBlock) {
          value14    = value8 - (_DWORD)freeBlock;
          byteValue4 = *((_BYTE *)freeBlock + 3) & 0xBF;
        } else {
          value14    = (_DWORD)freeBlock - value8;
          byteValue4 = *((_BYTE *)freeBlock + 3) | 0x40;
        }

        freeBlock[3]              = value14;
        *((_BYTE *)freeBlock + 3) = byteValue4;
        if (value5 > (uint64)freeBlock) {
LABEL_35:
          byteValue9 = *(_BYTE *)(value5 + 3);
          value16    = value5 - (_DWORD)freeBlock;
LABEL_36:
          byteValue8 = byteValue9 | 0x40;
          goto LABEL_37;
        }
      } else {
        if (*(_DWORD *)(value5 + 4) >= value) {
          if (!value4) {
            fmt = "Memheap Assertion 0 failed";
            goto LABEL_24;
          }

          byteValue11 = *(_BYTE *)(value4 + 3);
          value23     = value4 - (_DWORD)freeBlock;
          if (value4 <= (uint64)freeBlock) {
            value23 = (_DWORD)freeBlock - value4;
          }

          byteValue12 = byteValue11 & 0xBF;
          byteValue13 = byteValue11 | 0x40;
          if (value4 > (uint64)freeBlock) {
            byteValue12 = byteValue13;
          }

          *(_DWORD *)(value4 + 12) = value23;
          *(_BYTE *)(value4 + 3)   = byteValue12;
          if (value5 >= (uint64)freeBlock) {
            value24     = value5 - (_DWORD)freeBlock;
            byteValue14 = *((_BYTE *)freeBlock + 3) & 0xBF;
          } else {
            value24     = (_DWORD)freeBlock - value5;
            byteValue14 = *((_BYTE *)freeBlock + 3) | 0x40;
          }

          freeBlock[3]              = value24;
          *((_BYTE *)freeBlock + 3) = byteValue14;
          *(_WORD *)value4          = *(_WORD *)(value4 + 4)
                                      ^ *(_WORD *)(value4 + 2)
                                      ^ *(_WORD *)(value4 + 6)
                                      ^ *(_WORD *)(value4 + 8)
                                      ^ *(_WORD *)(value4 + 10)
                                      ^ *(_WORD *)(value4 + 12)
                                      ^ *(_WORD *)(value4 + 14)
                                      ^ heap_ptr->magic_num_free;
          goto LABEL_59;
        }

        heap_ptr->BIN[bin].lastNode = (mem_block_header_type *)freeBlock;
        byteValue6                  = *((_BYTE *)freeBlock + 3);
        freeBlock[3]                = 0;
        *((_BYTE *)freeBlock + 3)   = byteValue6 & 0xBF;
        if (value5 > (uint64)freeBlock) {
          goto LABEL_35;
        }
      }

      byteValue7 = *(_BYTE *)(value5 + 3);
      value16    = (_DWORD)freeBlock - value5;
    }

    byteValue8 = byteValue7 & 0xBF;
LABEL_37:
    *(_BYTE *)(value5 + 3)   = byteValue8;
    value17                  = *(uint16 *)(value5 + 6);
    value18                  = *(uint16 *)(value5 + 8);
    value19                  = *(uint16 *)(value5 + 10);
    value20                  = *(uint16 *)(value5 + 4) ^ *(uint16 *)(value5 + 2);
    *(_DWORD *)(value5 + 12) = value16;
    value21                  = value20 ^ value17 ^ value18 ^ value19 ^ value16 ^ HIWORD (value16) ^ heap_ptr->magic_num_free;
LABEL_38:
    *(_WORD *)value5 = value21;
LABEL_59:
    ++heap_ptr->BIN[bin].totalNodes;
    return 0;
  }

  str2                      = (char *)heap_ptr + 24 * bin;
  *ptr                      = freeBlock;
  *((_QWORD *)str2 + 9)     = freeBlock;
  value11                   = (int)bin + 1LL;
  byteValue2                = *((_BYTE *)freeBlock + 3);
  freeBlock[3]              = 0;
  byteValue3                = byteValue2 & 0xBF;
  ptr2                      = &heap_ptr->max_request + 6 * (int)bin;
  *((_BYTE *)freeBlock + 3) = byteValue3;
  *((_DWORD *)str2 + 21)    = 1;
  do {
    --value11;
    *((_WORD *)ptr2 + 20) = bin;
    if (value11 < 1) {
      break;
    }

    value12 = *(_QWORD *)ptr2;
    ptr2   -= 6;
  } while (!value12);

  return 0;
}

// Original: 0x857214d8
int
mem_deinit_heap (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number
  )
{
  uint16  *magic_num_index_array;
  uint32  ret_value;

  if (!mem_magic_number) {
    hyp_log (4u, "Memheap Assertion mem_magic_number failed");
    return 0;
  }

  if (!mem_magic_number->magic_num) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num failed");
    return 0;
  }

  magic_num_index_array = mem_magic_number->magic_num_index_array;
  if (!magic_num_index_array) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num_index_array failed");
    return 0;
  }

  ret_value = --mem_magic_number->magic_num_index;
  if (ret_value <= 4) {
    magic_num_index_array[(uint16)ret_value] = heap_ptr->magic_num_index;
  }

  if (heap_ptr->used_bytes) {
    hyp_log (4u, "Memheap Assertion heap_ptr->used_bytes == 0 failed");
    return 0;
  }

  memset ((_BYTE *)heap_ptr->memheap_crit_sect, 0, 0x80u);
  memset (heap_ptr, 0, sizeof (mem_heap_type));
  return 1;
}

// Original: 0x85721590
// Verified against disassembly: x20 (section_size) is reused as the block
// pointer only on the merge-with-next-section path, which never reads
// section_size afterwards (exits through 0x85721b3c).
int
mem_heap_add_section (
  mem_heap_type  *heap_ptr,
  void           *section_start,
  uint32         section_size
  )
{
  char                   *section_end_ptr;
  int64                  number_of_sections;
  mem_lock_fnc_type      lock_fnc_ptr;
  uint64                 value;
  int64                  value2;
  uint32                 *p_size;
  uint16                 value3;
  uint16                 value4;
  uint64                 value5;
  char                   *str;
  char                   *str2;
  int64                  mem_block;
  _QWORD                 *memory_end_ptr;
  char                   byte_value;
  short                  value6;
  short                  value7;
  short                  value8;
  short                  value9;
  uint32                 total_blocks2;
  char                   *str3;
  mem_block_header_type  *theBlock;
  char                   *str4;
  mem_block_header_type  **mem_block_header;
  int64                  value10;
  int64                  value11;
  short                  value12;
  short                  value13;
  uint16                 magic_num_free;
  short                  value14;
  short                  value15;
  short                  value16;
  short                  value17;
  short                  value18;
  char                   *str5;
  mem_heap_section       *mem_heap_section2;
  mem_block_header_type  *memory_start_ptr;
  int64                  value19;
  bool                   flag;
  uint64                 value20;
  uint32                 size2;
  uint32                 total_blocks;
  uint32                 total_bytes;
  char                   byte_value2;
  uint32                 total_bytes2;
  int64           value21;
  mem_heap_type          *mem_heap;
  char                   *str6;
  uint32                 total_bytes3;
  mem_free_fnc_type      free_fnc_ptr;

  section_end_ptr = (char *)section_start;
  if (!heap_ptr) {
    hyp_log (4u, "Memheap Assertion heap_ptr failed");
    return 0;
  }

  number_of_sections = heap_ptr->number_of_sections;
  if ((uint32)number_of_sections >= 4) {
    hyp_log (4u, "Memheap Assertion heap_ptr->number_of_sections < MEM_HEAP_SECTIONS_MAX failed");
    return 0;
  }

  if (~(_DWORD)section_start < section_size) {
    hyp_log (4u, "Memheap Assertion (UINT32_MAX - (uint32)memory_start_ptr) >= section_size failed");
    return 0;
  }

  lock_fnc_ptr = heap_ptr->lock_fnc_ptr;
  if (lock_fnc_ptr) {
    lock_fnc_ptr (heap_ptr);
    number_of_sections = heap_ptr->number_of_sections;
  }

  value = (uint64)&section_end_ptr[section_size];
  if (!(_DWORD)number_of_sections) {
    goto LABEL_31;
  }

  value2 = 0;
  p_size = &heap_ptr->sections[0].size;
  value3 = -1;
  value4 = -1;
  do {
    value5 = *((_QWORD *)p_size - 1);
    str    = (char *)(value5 + *p_size);
    if (str == section_end_ptr) {
      value4 = value2;
    } else if (((uint64)str > value) && (value5 - 16 < value) && (value5 >= value)) {
      value3 = value2;
    }

    ++value2;
    p_size += 6;
  } while (value2 < number_of_sections);

  if (value4 > 3u) {
    if (value3 <= 3u) {
      do {
        str3 = section_end_ptr;
      } while ((uint64)((uint8)section_end_ptr++ & 0xF));

      theBlock         = (mem_block_header_type *)(section_end_ptr - 1);
      str4             = (char *)heap_ptr + 24 * value3;
      mem_block_header = (mem_block_header_type **)(str4 + 472);
      value10          = *((_QWORD *)str4 + 59);
      if ((*(_BYTE *)(value10 + 3) & 0x20) != 0) {
        findNRemoveFreeBlockInBINs (heap_ptr, *((void **)str4 + 59), 0);
        value21 = value - (_QWORD)str3;
        value11 = (int64)(value - (_QWORD)str3) / 16;
        mem_init_block_header (theBlock, *(_DWORD *)(value10 + 4) + 16 * (value21 / 16), heap_ptr);
        str3[3] = str3[3] & 0xE0 | value3 & 0xF | 0x10;
        memheap_addNodeToBin (heap_ptr, theBlock);
        *(_WORD *)str3 = *((_WORD *)str3 + 2)
                         ^ *((_WORD *)str3 + 1)
                         ^ *((_WORD *)str3 + 3)
                         ^ *((_WORD *)str3 + 4)
                         ^ *((_WORD *)str3 + 5)
                         ^ *((_WORD *)str3 + 6)
                         ^ *((_WORD *)str3 + 7)
                         ^ heap_ptr->magic_num_free;
        memheap_copy_InBlk_frd_offset_in_nextBlk (theBlock, heap_ptr);
        str6 = (char *)heap_ptr + 24 * value3;
        if (*mem_block_header == *((mem_block_header_type **)str6 + 61)) {
          *((_QWORD *)str6 + 61) = theBlock;
        }

        *mem_block_header        = theBlock;
        *(_DWORD *)value10       = 0;
        *(_DWORD *)(value10 + 4) = 0;
      } else {
        value11 = (value10 - (int64)str3) / 16;
        mem_init_block_header (theBlock, 16 * value11, heap_ptr);
        str3[3] = str3[3] & 0xE0 | value3 & 0xF | 0x10;
        memheap_addNodeToBin (heap_ptr, theBlock);
        value12        = *((_WORD *)str3 + 6);
        value13        = *((_WORD *)str3 + 7);
        magic_num_free = heap_ptr->magic_num_free;
        value14        = *((_WORD *)str3 + 2)
                         ^ *((_WORD *)str3 + 1)
                         ^ *((_WORD *)str3 + 3)
                         ^ *((_WORD *)str3 + 4)
                         ^ *((_WORD *)str3 + 5);
        *mem_block_header        = theBlock;
        *(_WORD *)str3           = value14 ^ value12 ^ value13 ^ magic_num_free;
        value15                  = *(_WORD *)(value10 + 6);
        value16                  = *(_WORD *)(value10 + 8);
        value17                  = *(_WORD *)(value10 + 10);
        value18                  = *(_WORD *)(value10 + 4);
        *(_BYTE *)(value10 + 3) &= ~0x10u;
        *(_WORD *)value10        = value18 ^ *(_WORD *)(value10 + 2) ^ value15 ^ value16 ^ value17 ^ heap_ptr->magic_num_used;
        memheap_copy_InBlk_frd_offset_in_nextBlk (theBlock, heap_ptr);
        ++heap_ptr->total_blocks;
      }

      if (heap_ptr->first_block > theBlock) {
        heap_ptr->first_block = theBlock;
      }

      total_bytes3                     = heap_ptr->total_bytes + 16 * value11;
      heap_ptr->sections[value3].size += section_size;
      heap_ptr->total_bytes            = total_bytes3;
      goto LABEL_49;
    }

    do {
LABEL_31:
      str5 = section_end_ptr;
    } while ((uint64)((uint8)section_end_ptr++ & 0xF));

    mem_heap_section2 = &heap_ptr->sections[1];
    memory_start_ptr  = (mem_block_header_type *)(section_end_ptr - 1);
    value19           = 1;
    while (mem_heap_section2->start_addr) {
      flag = value19 < 2;
      ++mem_heap_section2;
      ++value19;
      if (!flag) {
        goto LABEL_39;
      }
    }

    if (!(_WORD)value19) {
LABEL_39:
      hyp_log (4u, "Memheap Assertion sect_index failed");
      return 0;
    }

    value20 = value - (_QWORD)str5 + ((int64)(value - (_QWORD)str5) < 0 ? 0xFuLL : 0);
    size2   = value20 & 0xFFFFFFF0;
    if ((value20 & 0xFFFFFFFFFFFFFFF0LL) > 0x1E) {
      total_blocks                  = heap_ptr->total_blocks;
      total_bytes                   = heap_ptr->total_bytes;
      mem_heap_section2->size       = size2;
      mem_heap_section2->start_addr = memory_start_ptr;
      heap_ptr->total_blocks        = total_blocks + 1;
      heap_ptr->total_bytes         = size2 + total_bytes;
      mem_init_block_header ((mem_block_header_type *)(section_end_ptr - 1), size2, heap_ptr);
      byte_value2                       = section_end_ptr[2];
      *(_DWORD *)(section_end_ptr + 7)  = 0;
      *(_DWORD *)(section_end_ptr + 11) = 0;
      section_end_ptr[2]                = byte_value2 & 0x20 | value19 & 0xF | 0x90;
      mem_heap_section2->last_block     = memory_start_ptr;
      memheap_addNodeToBin (heap_ptr, section_end_ptr - 1);
      *(_WORD *)(section_end_ptr - 1) = *(_WORD *)(section_end_ptr + 3)
                                        ^ *(_WORD *)(section_end_ptr + 1)
                                        ^ *(_WORD *)(section_end_ptr + 5)
                                        ^ *(_WORD *)(section_end_ptr + 7)
                                        ^ *(_WORD *)(section_end_ptr + 9)
                                        ^ *(_WORD *)(section_end_ptr + 11)
                                        ^ *(_WORD *)(section_end_ptr + 13)
                                        ^ heap_ptr->magic_num_free;
      ++heap_ptr->number_of_sections;
      goto LABEL_49;
    }

    hyp_log (4u, "Memheap Assertion (chunks*kMinChunkSize) >= (2*kMinChunkSize-1) failed");
    return 0;
  }

  str2      = (char *)heap_ptr + 24 * value4;
  mem_block = *((_QWORD *)str2 + 61);
  if ((*(_BYTE *)(mem_block + 3) & 0x20) != 0) {
    findNRemoveFreeBlockInBINs (heap_ptr, *((void **)str2 + 61), 0);
    *(_DWORD *)(mem_block + 4) += section_size & 0xFFFFFFF0;
    memheap_addNodeToBin (heap_ptr, (_DWORD *)mem_block);
    *(_WORD *)mem_block = *(_WORD *)(mem_block + 4)
                          ^ *(_WORD *)(mem_block + 2)
                          ^ *(_WORD *)(mem_block + 6)
                          ^ *(_WORD *)(mem_block + 8)
                          ^ *(_WORD *)(mem_block + 10)
                          ^ *(_WORD *)(mem_block + 12)
                          ^ *(_WORD *)(mem_block + 14)
                          ^ heap_ptr->magic_num_free;
  } else {
    memory_end_ptr = str2 + 488;
    mem_init_block_header ((mem_block_header_type *)section_end_ptr, section_size & 0xFFFFFFF0, heap_ptr);
    byte_value                       = section_end_ptr[3];
    *((_DWORD *)section_end_ptr + 3) = 0;
    section_end_ptr[3]               = byte_value | 0x80;
    value6                           = *(_WORD *)(mem_block + 4);
    value7                           = *(_WORD *)(mem_block + 6);
    value8                           = *(_WORD *)(mem_block + 8);
    value9                           = *(_WORD *)(mem_block + 10);
    *(_BYTE *)(mem_block + 3)       &= ~0x80u;
    *(_WORD *)mem_block              = value6 ^ *(_WORD *)(mem_block + 2) ^ value7 ^ value8 ^ value9 ^ heap_ptr->magic_num_used;
    section_end_ptr[3]               = section_end_ptr[3] & 0xF0 | value4 & 0xF;
    memheap_addNodeToBin (heap_ptr, section_end_ptr);
    *memory_end_ptr = section_end_ptr;
    memheap_copy_InBlk_frd_offset_in_nextBlk ((_BYTE *)mem_block, heap_ptr);
    total_blocks2             = heap_ptr->total_blocks + 1;
    *(_WORD *)section_end_ptr = *((_WORD *)section_end_ptr + 2)
                                ^ *((_WORD *)section_end_ptr + 1)
                                ^ *((_WORD *)section_end_ptr + 3)
                                ^ *((_WORD *)section_end_ptr + 4)
                                ^ *((_WORD *)section_end_ptr + 5)
                                ^ *((_WORD *)section_end_ptr + 6)
                                ^ *((_WORD *)section_end_ptr + 7)
                                ^ heap_ptr->magic_num_free;
    heap_ptr->total_blocks = total_blocks2;
  }

  total_bytes2                     = heap_ptr->total_bytes + (section_size & 0xFFFFFFF0);
  heap_ptr->sections[value4].size += section_size & 0xFFFFFFF0;
  heap_ptr->total_bytes            = total_bytes2;
LABEL_49:
  free_fnc_ptr = heap_ptr->free_fnc_ptr;
  if (free_fnc_ptr) {
    free_fnc_ptr (heap_ptr);
  }

  return 1;
}

// Original: 0x85721b54
mem_block_header_type *
findNRemoveFreeBlockInBINs (
  mem_heap_type  *heap_ptr,
  void           *mem_ptr,
  size_t         size_needed
  )
{
  mem_block_header_type  *ret;
  mem_block_header_type  *prev_temp = 0; // only logged on assertion paths
  int64                  binToUseForMalloc;
  mem_block_header_type  *firstNode;
  mem_block_header_type  *lastNode;
  uint16                 value;
  int64                  next_freeBlk_forw_offset;
  size_t                 forw_offset;
  int64                  value2;
  bool                   flag;
  int64                  value3;
  mem_block_header_type  *start_addr;
  uint32                 value4;
  int64                  bin;
  mem_block_header_type  *mem_block_header;
  char                   byte_value;
  int64                  next_free_blk_forw_offset;
  mem_block_header_type  *mem_block_header2;
  int64                  value5;
  mem_block_header_type  *mem_block_header3;
  mem_heap_type          *heap_ptr2;
  mem_block_header_type  *temp;

  ret = (mem_block_header_type *)mem_ptr;
  if (size_needed) {
    binToUseForMalloc = heap_ptr->BIN[memheap_find_bin (size_needed)].binToUseForMalloc;
    firstNode         = heap_ptr->BIN[binToUseForMalloc].firstNode;
    if (firstNode) {
      lastNode = heap_ptr->BIN[binToUseForMalloc].lastNode;
      value    = *(_WORD *)&lastNode->extra
                 ^ lastNode->header_guard
                 ^ LOWORD (lastNode->forw_offset)
                 ^ HIWORD (lastNode->forw_offset)
                 ^ LOWORD (lastNode->prev_block_forw_offset)
                 ^ HIWORD (lastNode->prev_block_forw_offset)
                 ^ LOWORD (lastNode->next_freeBlk_forw_offset)
                 ^ HIWORD (lastNode->caller_ptr);
      if (value == heap_ptr->magic_num_free) {
        if (((uint32)binToUseForMalloc <= 0xE) && (lastNode->forw_offset < size_needed)) {
          binToUseForMalloc = heap_ptr->BIN[binToUseForMalloc + 1].binToUseForMalloc;
          firstNode         = heap_ptr->BIN[binToUseForMalloc].firstNode;
          if (!firstNode) {
            return 0;
          }
        }

        prev_temp = 0;
        while (1) {
          ret                      = firstNode;
          next_freeBlk_forw_offset = firstNode->next_freeBlk_forw_offset;
          forw_offset              = firstNode->forw_offset;
          value2                   = (*((_BYTE *)firstNode + 3) & 0x40) != 0
              ? -next_freeBlk_forw_offset
              : firstNode->next_freeBlk_forw_offset;
          firstNode = (mem_block_header_type *)((char *)firstNode + value2);
          flag      = ret == firstNode || forw_offset >= size_needed;
          if (flag) {
            break;
          }

          value3     = *((_BYTE *)firstNode + 3) & 0xF;
          start_addr = heap_ptr->sections[value3].start_addr;
          if (start_addr <= firstNode) {
            prev_temp = ret;
            if (firstNode < (mem_block_header_type *)((char *)start_addr + heap_ptr->sections[value3].size)) {
              continue;
            }
          }

          goto LABEL_28;
        }

        if (forw_offset < size_needed) {
          return 0;
        }

        if ((uint16)(*(_WORD *)&ret->extra
                     ^ ret->header_guard
                     ^ forw_offset
                     ^ HIWORD (ret->forw_offset)
                     ^ LOWORD (ret->prev_block_forw_offset)
                     ^ HIWORD (ret->prev_block_forw_offset)
                     ^ next_freeBlk_forw_offset
                     ^ HIWORD (ret->caller_ptr)) == value)
        {
          heap_ptr2 = heap_ptr;
          temp      = ret;
LABEL_36:
          memheap_remove_block (heap_ptr2, temp, prev_temp, binToUseForMalloc);
          ret->next_freeBlk_forw_offset = 0;
          return ret;
        }
      }

      goto LABEL_37;
    }

    return 0;
  }

  if (mem_ptr) {
    value4           = *((_DWORD *)mem_ptr + 1);
    bin              = memheap_find_bin (value4);
    mem_block_header = heap_ptr->BIN[bin].firstNode;
    if (mem_block_header) {
      prev_temp = 0;
      while (1) {
        byte_value                = *((_BYTE *)mem_block_header + 3);
        next_free_blk_forw_offset = mem_block_header->next_freeBlk_forw_offset;
        if ((byte_value & 0x40) != 0) {
          next_free_blk_forw_offset = -next_free_blk_forw_offset;
        }

        if (mem_block_header == ret) {
          break;
        }

        mem_block_header2 = (mem_block_header_type *)((char *)mem_block_header + next_free_blk_forw_offset);
        if (mem_block_header == mem_block_header2) {
          break;
        }

        value5            = byte_value & 0xF;
        mem_block_header3 = heap_ptr->sections[value5].start_addr;
        if (mem_block_header >= mem_block_header3) {
          prev_temp        = mem_block_header;
          flag             = mem_block_header >= (mem_block_header_type *)((char *)mem_block_header3 + heap_ptr->sections[value5].size);
          mem_block_header = mem_block_header2;
          if (!flag) {
            continue;
          }
        }

LABEL_28:
        hyp_log (4u, "Memheap Assertion BOUNDARY_CHECK_SECTIONS((mem_block_header_type*)(temp), heap_ptr) failed", prev_temp);
        return 0;
      }

      if (mem_block_header == ret) {
        if ((uint16)(*(_WORD *)&ret->extra
                     ^ ret->header_guard
                     ^ value4
                     ^ HIWORD (ret->forw_offset)
                     ^ LOWORD (ret->prev_block_forw_offset)
                     ^ HIWORD (ret->prev_block_forw_offset)
                     ^ LOWORD (ret->next_freeBlk_forw_offset)
                     ^ HIWORD (ret->caller_ptr)) == heap_ptr->magic_num_free)
        {
          heap_ptr2                   = heap_ptr;
          temp                        = ret;
          LODWORD (binToUseForMalloc) = bin;
          goto LABEL_36;
        }

LABEL_37:
        hyp_log (4u, "Memheap Assertion !(INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk)) failed", prev_temp);
        return 0;
      }
    }

    hyp_log (4u, "Memheap Assertion 0 failed", prev_temp);
    return 0;
  }

  return ret;
}

// Original: 0x85721e04
void *
memheap_copy_InBlk_frd_offset_in_nextBlk (
  mem_block_header_type  *mem_blockPtr,
  mem_heap_type          *heap_ptr
  )
{
  uint8  *mem_block = (uint8 *)mem_blockPtr; // header viewed as bytes
  int64  temp;
  _WORD  *pblk;
  int    value;
  int    value2;
  int    value3;
  int    value4;
  short  value5;

  if (((char)mem_block[3] & 0x80000000) == 0) {
    temp                            = *((uint32 *)mem_block + 1);
    pblk                            = &mem_block[temp];
    value                           = *(uint16 *)&mem_block[temp + 2];
    value2                          = *(uint16 *)&mem_block[temp + 4];
    value3                          = *(uint16 *)&mem_block[temp + 6];
    *(_DWORD *)&mem_block[temp + 8] = temp;
    value4                          = value2 ^ value ^ value3 ^ temp ^ WORD1 (temp);
    if ((mem_block[temp + 3] & 0x20) != 0) {
      value5 = pblk[6] ^ value4 ^ pblk[7] ^ heap_ptr->magic_num_free;
    } else {
      value5 = heap_ptr->magic_num_used ^ value4;
    }

    *pblk = value5;
  }

  return mem_block;
}

// Original: 0x85721e68
// Verified against disassembly: size lives in w20 for the whole function; the
// only x2 overlap was the ignored third argument of mem_get_next_block.
void *
mem_malloc (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  uint32                   size
  )
{
  uint32                 *magic_num;
  mem_block_header_type  *ret;
  mem_lock_fnc_type      lock_fnc_ptr;
  uint32                 size_needed;
  mem_block_header_type  *next_block;
  mem_block_header_type  *NRemoveFreeBlockInBINs;
  mem_heap_type          *mem_heap;
  mem_block_header_type  *followingBlock;
  uint32                 forw_offset;
  int64                  total_blocks;
  mem_block_header_type  *freeBlock;
  int64                  value;
  mem_block_header_type  *newBlock;
  char                   bonusBytes;
  int                    value2;
  char                   legacy_check;
  uint32                 legacy_check2;
  uint32                 total_bytes;
  uint32                 max_used2;
  mem_free_fnc_type      free_fnc_ptr;

  if (!heap_ptr) {
    hyp_log (4u, "Memheap Assertion heap_ptr != NULL failed");
    return 0;
  }

  if (!mem_magic_number) {
    hyp_log (4u, "Memheap Assertion mem_magic_number failed");
    return 0;
  }

  magic_num = mem_magic_number->magic_num;
  if (!mem_magic_number->magic_num) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num failed");
    return 0;
  }

  if (!mem_magic_number->magic_num_index_array) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num_index_array failed");
    return 0;
  }

  if (!size) {
    return 0;
  }

  ret = 0;
  if ((size > 0xFFFFFFDFuLL) || (heap_ptr->total_bytes < size)) {
    return ret;
  }

  lock_fnc_ptr = heap_ptr->lock_fnc_ptr;
  if (lock_fnc_ptr) {
    lock_fnc_ptr (heap_ptr);
    magic_num = mem_magic_number->magic_num;
  }

  if (heap_ptr->magic_num != magic_num[heap_ptr->magic_num_index]) {
    hyp_log (
      4u,
      "Memheap Assertion heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index] failed"
      );
    return 0;
  }

  size_needed = (size + 31) & 0xFFFFFFF0;
  if ((heap_ptr->legacy_check & 2) != 0) {
    NRemoveFreeBlockInBINs = findNRemoveFreeBlockInBINs (heap_ptr, 0, size_needed);
    followingBlock         = NRemoveFreeBlockInBINs;
    if (!NRemoveFreeBlockInBINs) {
      goto LABEL_55;
    }

    forw_offset = NRemoveFreeBlockInBINs->forw_offset;
    if (forw_offset) {
LABEL_39:
      if (forw_offset > size_needed) {
        newBlock = (mem_block_header_type *)((char *)followingBlock + size_needed);
        mem_init_block_header (newBlock, forw_offset - size_needed, heap_ptr);
        bonusBytes                       = *((_BYTE *)newBlock + 3) & 0xF0 | *((_BYTE *)followingBlock + 3) & 0xF;
        *((_BYTE *)newBlock + 3)         = bonusBytes;
        *((_BYTE *)newBlock + 3)         = *((_BYTE *)followingBlock + 3) & 0x80 | bonusBytes & 0x7F;
        value2                           = *((char *)followingBlock + 3);
        newBlock->prev_block_forw_offset = size_needed;
        followingBlock->forw_offset      = size_needed;
        if (value2 < 0) {
          heap_ptr->sections[*((_BYTE *)newBlock + 3) & 0xF].last_block = newBlock;
          LOBYTE (value2)                                               = *((_BYTE *)followingBlock + 3);
        }

        *((_BYTE *)followingBlock + 3) = value2 & 0x7F;
        legacy_check                   = heap_ptr->legacy_check;
        ++heap_ptr->total_blocks;
        if ((legacy_check & 2) != 0) {
          memheap_addNodeToBin (heap_ptr, (uint16 *)((char *)&followingBlock->header_guard + size_needed));
        }

        memheap_copy_InBlk_frd_offset_in_nextBlk ((_BYTE *)followingBlock + size_needed, heap_ptr);
        newBlock->header_guard = LOWORD (newBlock->forw_offset)
                                 ^ *(_WORD *)&newBlock->extra
                                 ^ HIWORD (newBlock->forw_offset)
                                 ^ LOWORD (newBlock->prev_block_forw_offset)
                                 ^ HIWORD (newBlock->prev_block_forw_offset)
                                 ^ LOWORD (newBlock->next_freeBlk_forw_offset)
                                 ^ HIWORD (newBlock->caller_ptr)
                                 ^ heap_ptr->magic_num_free;
      }

      *((_BYTE *)followingBlock + 3) &= ~0x20u;
      legacy_check2                   = heap_ptr->legacy_check;
      followingBlock->extra           = -16 - size + size_needed;
      if (legacy_check2 != 2) {
        heap_ptr->next_block = mem_get_next_block (heap_ptr, followingBlock, 0); // check_next_section is only logged
      }

      total_bytes          = heap_ptr->total_bytes;
      max_used2            = heap_ptr->used_bytes + size;
      heap_ptr->used_bytes = max_used2;
      if (total_bytes >= max_used2) {
        if (max_used2 > heap_ptr->max_used) {
          heap_ptr->max_used = max_used2;
        }

        if (heap_ptr->max_request < size) {
          heap_ptr->max_request = size;
        }

        ret                          = followingBlock + 1;
        followingBlock->header_guard = LOWORD (followingBlock->forw_offset)
                                       ^ *(_WORD *)&followingBlock->extra
                                       ^ HIWORD (followingBlock->forw_offset)
                                       ^ LOWORD (followingBlock->prev_block_forw_offset)
                                       ^ HIWORD (followingBlock->prev_block_forw_offset)
                                       ^ heap_ptr->magic_num_used;
        goto LABEL_56;
      }

      hyp_log (4u, "Memheap Assertion heap_ptr->total_bytes >= heap_ptr->used_bytes failed");
    } else {
      hyp_log (4u, "Memheap Assertion freeBlock->forw_offset > 0 failed");
    }

    return 0;
  }

  if (!heap_ptr->first_block) {
    hyp_log (4u, "Memheap Assertion heap_ptr->first_block failed");
    goto LABEL_55;
  }

  next_block = heap_ptr->next_block;
  if ((*((_BYTE *)next_block + 3) & 0x20) != 0) {
    if ((uint16)(LOWORD (next_block->next_freeBlk_forw_offset)
                 ^ *(_WORD *)&next_block->extra
                 ^ next_block->header_guard
                 ^ LOWORD (next_block->forw_offset)
                 ^ HIWORD (next_block->forw_offset)
                 ^ LOWORD (next_block->prev_block_forw_offset)
                 ^ HIWORD (next_block->prev_block_forw_offset)
                 ^ HIWORD (next_block->caller_ptr)) != heap_ptr->magic_num_free)
    {
      hyp_log (4u, "Memheap Assertion !INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk) failed");
      goto LABEL_55;
    }

LABEL_28:
    total_blocks = heap_ptr->total_blocks;
    freeBlock    = mem_get_next_block (heap_ptr, next_block, 0); // stock passes stale x2 (size); check_next_section is only logged
    if ((_DWORD)total_blocks) {
      value = total_blocks + 1;
      while (1) {
        followingBlock = heap_ptr->next_block;
        forw_offset    = followingBlock->forw_offset;
        if (!forw_offset) {
          hyp_log (4u, "Memheap Assertion heap_ptr->next_block->forw_offset > 0 failed");
          goto LABEL_55;
        }

        if (!freeBlock->forw_offset) {
          break;
        }

        if ((forw_offset >= size_needed) && ((*((_BYTE *)followingBlock + 3) & 0x20) != 0)) {
          goto LABEL_39;
        }

        heap_ptr->next_block = freeBlock;
        freeBlock            = mem_get_next_block (heap_ptr, freeBlock, 0);
        ret                  = 0;
        if (--value <= 1) {
          goto LABEL_56;
        }
      }

      hyp_log (4u, "Memheap Assertion followingBlock->forw_offset > 0 failed");
    }

    goto LABEL_55;
  }

  if ((uint16)(*(_WORD *)&next_block->extra
               ^ next_block->header_guard
               ^ LOWORD (next_block->forw_offset)
               ^ HIWORD (next_block->forw_offset)
               ^ LOWORD (next_block->prev_block_forw_offset)
               ^ HIWORD (next_block->prev_block_forw_offset)) == heap_ptr->magic_num_used)
  {
    goto LABEL_28;
  }

  hyp_log (4u, "Memheap Assertion !INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk) failed");
LABEL_55:
  ret = 0;
LABEL_56:
  free_fnc_ptr = heap_ptr->free_fnc_ptr;
  if (free_fnc_ptr) {
    free_fnc_ptr (heap_ptr);
  }

  return ret;
}

// Original: 0x85722234
mem_block_header_type *
mem_get_next_block (
  const mem_heap_type          *heap_ptr,
  const mem_block_header_type  *block_ptr,
  const uint32                 check_next_section
  )
{
  int64                  forw_offset;
  mem_block_header_type  *result;
  uint32                 value;
  char                   *str;
  uint32                 value2;

  if (!block_ptr) {
    hyp_log (4u, "Memheap Assertion block_ptr != NULL failed", check_next_section);
    return 0;
  }

  if (!heap_ptr) {
    hyp_log (4u, "Memheap Assertion heap_ptr != NULL failed", check_next_section);
    return 0;
  }

  forw_offset = block_ptr->forw_offset;
  if (!(_DWORD)forw_offset) {
    hyp_log (4u, "Memheap Assertion block_ptr->forw_offset != 0 failed", check_next_section);
    return 0;
  }

  result = (mem_block_header_type *)((char *)block_ptr + forw_offset);
  if (  ((const mem_block_header_type *)((char *)block_ptr + forw_offset) <= block_ptr)
     || (value = *((uint8 *)block_ptr + 3),
         str = (char *)heap_ptr + 24 * (value & 0xF),
         ((uint64)result > *((_QWORD *)str + 59) + (uint64)*((uint32 *)str + 120))))
  {
    hyp_log (4u, "Memheap Assertion FRD_OFFSET_CHECK_SECTIONS(block_ptr, heap_ptr) failed", check_next_section);
    return 0;
  }

  if ((forw_offset & 0xF) != 0) {
    hyp_log (4u, "Memheap Assertion !((block_ptr->forw_offset)%kMinChunkSize) failed", check_next_section);
    return 0;
  }

  value2 = value >> 7;
  if (heap_ptr->number_of_sections < 2u) {
    if (value2) {
      result = heap_ptr->first_block;
    }
  } else if (value2) {
    result = (mem_block_header_type *)*((_QWORD *)str + 59);
  }

  if ((*((_BYTE *)result + 3) & 0x20) != 0) {
    if ((uint16)(LOWORD (result->next_freeBlk_forw_offset)
                 ^ *(_WORD *)&result->extra
                 ^ result->header_guard
                 ^ LOWORD (result->forw_offset)
                 ^ HIWORD (result->forw_offset)
                 ^ LOWORD (result->prev_block_forw_offset)
                 ^ HIWORD (result->prev_block_forw_offset)
                 ^ HIWORD (result->caller_ptr)) != heap_ptr->magic_num_free)
    {
      hyp_log (
        4u,
        "Memheap Assertion !INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk) failed",
        check_next_section
        );
      return 0;
    }
  } else if ((uint16)(*(_WORD *)&result->extra
                      ^ result->header_guard
                      ^ LOWORD (result->forw_offset)
                      ^ HIWORD (result->forw_offset)
                      ^ LOWORD (result->prev_block_forw_offset)
                      ^ HIWORD (result->prev_block_forw_offset)) != heap_ptr->magic_num_used)
  {
    hyp_log (
      4u,
      "Memheap Assertion !INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk) failed",
      check_next_section
      );
    return 0;
  }

  return result;
}

// Original: 0x85722374
int
mem_free (
  mem_heap_type            *heap_ptr,
  mem_magic_number_struct  *mem_magic_number,
  void                     *ptr
  )
{
  mem_lock_fnc_type      lock_fnc_ptr;
  mem_block_header_type  *theBlock;
  char                   byte_value;
  mem_block_header_type  *start_addr;
  mem_block_header_type  *mem_block_header;
  int64                  value;
  uint32                 value2;
  uint32                 used_bytes;
  uint32                 value3;
  bool                   flag;
  uint32                 used_bytes2;
  uint32                 total_bytes;
  char                   byte_value2;
  char                   *mem_ptr;
  char                   byte_value3;
  int64                  value4;
  mem_block_header_type  *nextFreeBlock;
  char                   *str;
  int64                  value5;
  uint32                 total_blocks;
  char                   byte_value4;
  int                    value6;
  int64                  value7;
  char                   *str2;
  int64                  value8;
  mem_block_header_type  *preFreeBlock;
  char                   *str3;
  int64                  value9;
  mem_free_fnc_type      free_fnc_ptr;
  char                   *freeBlock;

  if (!heap_ptr) {
    hyp_log (4u, "Memheap Assertion heap_ptr != NULL failed");
    return 0;
  }

  if (!mem_magic_number) {
    hyp_log (4u, "Memheap Assertion mem_magic_number failed");
    return 0;
  }

  if (!mem_magic_number->magic_num) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num failed");
    return 0;
  }

  if (!mem_magic_number->magic_num_index_array) {
    hyp_log (4u, "Memheap Assertion mem_magic_number->magic_num_index_array failed");
    return 0;
  }

  if (heap_ptr->magic_num != mem_magic_number->magic_num[heap_ptr->magic_num_index]) {
    hyp_log (
      4u,
      "Memheap Assertion heap_ptr->magic_num == mem_magic_number->magic_num[heap_ptr->magic_num_index] failed"
      );
    return 0;
  }

  if (ptr) {
    if (!heap_ptr->first_block) {
      hyp_log (4u, "Memheap Assertion heap_ptr->first_block failed");
      return 0;
    }

    lock_fnc_ptr = heap_ptr->lock_fnc_ptr;
    if (lock_fnc_ptr) {
      lock_fnc_ptr (heap_ptr);
    }

    theBlock = (mem_block_header_type *)((char *)ptr - 16);
    if ((((int64)ptr - 16) & 0xF) != 0) {
      hyp_log (4u, "Memheap Assertion (((uint32)theBlock)%kMinChunkSize) == 0 failed");
      return 0;
    }

    byte_value = *((char *)ptr - 13);
    start_addr = heap_ptr->sections[byte_value & 0xF].start_addr;
    if (  (start_addr > theBlock)
       || (mem_block_header = (mem_block_header_type *)((char *)start_addr + heap_ptr->sections[byte_value & 0xF].size), (theBlock >= mem_block_header)))
    {
      hyp_log (4u, "Memheap Assertion BOUNDARY_CHECK_SECTIONS(theBlock, heap_ptr) failed");
      return 0;
    }

    if ((*((char *)ptr - 13) & 0x20) != 0) {
      hyp_log (4u, "Memheap Assertion !theBlock->free_flag failed");
      return 0;
    }

    value = *((uint32 *)ptr - 3);
    if ((uint32)value <= 0xF) {
      hyp_log (4u, "Memheap Assertion theBlock->forw_offset >= sizeBlockHeader failed");
      return 0;
    }

    value2 = (uint8)*((char *)ptr - 14);
    if (value2 >= 0x10) {
      hyp_log (4u, "Memheap Assertion theBlock->extra < kMinChunkSize failed");
      return 0;
    }

    if ((mem_block_header_type *)((char *)theBlock + value) > mem_block_header) {
      hyp_log (4u, "Memheap Assertion FRD_OFFSET_CHECK_SECTIONS(theBlock, heap_ptr) failed");
      return 0;
    }

    if ((uint16)(*((_WORD *)ptr - 7)
                 ^ *((_WORD *)ptr - 8)
                 ^ value
                 ^ *((_WORD *)ptr - 5)
                 ^ *((_WORD *)ptr - 4)
                 ^ *((_WORD *)ptr - 3)) == heap_ptr->magic_num_used)
    {
      freeBlock   = (char *)ptr - 16;
      used_bytes  = heap_ptr->used_bytes;
      value3      = value - 16 - value2;
      flag        = used_bytes >= value3;
      used_bytes2 = used_bytes - value3;
      if (!flag) {
        hyp_log (
          4u,
          "Memheap Assertion (theBlock->forw_offset - sizeBlockHeader - theBlock->extra) <= heap_ptr->used_bytes failed"
          );
        return 0;
      }

      total_bytes          = heap_ptr->total_bytes;
      heap_ptr->used_bytes = used_bytes2;
      if (total_bytes < used_bytes2) {
        hyp_log (4u, "Memheap Assertion heap_ptr->total_bytes >= heap_ptr->used_bytes failed");
        return 0;
      }

      byte_value2         = *((char *)ptr - 13);
      *((char *)ptr - 13) = byte_value2 | 0x20;
      if ((byte_value2 & 0x10) == 0) {
        mem_ptr     = &freeBlock[-*((uint32 *)ptr - 2)];
        byte_value3 = mem_ptr[3];
        if ((byte_value3 & 0x20) != 0) {
          value4        = byte_value3 & 0xF;
          nextFreeBlock = heap_ptr->sections[value4].start_addr;
          if (nextFreeBlock <= (mem_block_header_type *)mem_ptr) {
            str = (char *)nextFreeBlock + heap_ptr->sections[value4].size;
            if (mem_ptr < str) {
              value5 = *((uint32 *)mem_ptr + 1);
              if ((_DWORD)value5) {
                if (  (&mem_ptr[value5] <= str)
                   && ((_DWORD)value4 == (byte_value2 & 0xF))
                   && ((uint16)(*((_WORD *)mem_ptr + 1)
                                ^ *(_WORD *)mem_ptr
                                ^ value5
                                ^ *((_WORD *)mem_ptr + 3)
                                ^ *((_WORD *)mem_ptr + 4)
                                ^ *((_WORD *)mem_ptr + 5)
                                ^ *((_WORD *)mem_ptr + 6)
                                ^ *((_WORD *)mem_ptr + 7)) == heap_ptr->magic_num_free))
                {
                  if ((heap_ptr->legacy_check & 2) != 0) {
                    findNRemoveFreeBlockInBINs (heap_ptr, mem_ptr, 0);
                    LODWORD (value)  = *((_DWORD *)ptr - 3);
                    LODWORD (value5) = *((_DWORD *)mem_ptr + 1);
                  }

                  total_blocks             = heap_ptr->total_blocks;
                  *((_DWORD *)mem_ptr + 1) = value5 + value;
                  heap_ptr->total_blocks   = total_blocks - 1;
                  byte_value4              = mem_ptr[3];
                  mem_ptr[3]               = *((char *)ptr - 13) & 0x80 | byte_value4 & 0x7F;
                  if (*((char *)ptr - 13) < 0) {
                    heap_ptr->sections[byte_value4 & 0xF].last_block = (mem_block_header_type *)mem_ptr;
                  }

                  freeBlock            = mem_ptr;
                  *((_DWORD *)ptr - 4) = 0;
                  *((_DWORD *)ptr - 3) = 0;
                }
              }
            }
          }
        }
      }

      value6 = freeBlock[3];
      if (value6 < 0) {
        goto LABEL_51;
      }

      value7 = *((uint32 *)freeBlock + 1);
      str2   = &freeBlock[value7];
      if ((freeBlock[value7 + 3] & 0x20) != 0) {
        if ((uint16)(*((_WORD *)str2 + 6)
                     ^ *(_WORD *)&freeBlock[value7 + 2]
                     ^ *(_WORD *)&freeBlock[value7]
                     ^ *(_WORD *)&freeBlock[value7 + 4]
                     ^ *(_WORD *)&freeBlock[value7 + 6]
                     ^ *(_WORD *)&freeBlock[value7 + 8]
                     ^ *(_WORD *)&freeBlock[value7 + 10]
                     ^ *((_WORD *)str2 + 7)) != heap_ptr->magic_num_free)
        {
          hyp_log (4u, "Memheap Assertion !INTEGRITY_CHECK_ON_FREE_HEADER(heap_ptr->magic_num_free, pblk) failed");
          return 0;
        }

        value8       = freeBlock[value7 + 3] & 0xF;
        preFreeBlock = heap_ptr->sections[value8].start_addr;
        if ((preFreeBlock > (mem_block_header_type *)str2) || (str3 = (char *)preFreeBlock + heap_ptr->sections[value8].size, (str2 >= str3))) {
          hyp_log (4u, "Memheap Assertion BOUNDARY_CHECK_SECTIONS(nextFreeBlock, heap_ptr) failed");
          return 0;
        }

        value9 = *((uint32 *)str2 + 1);
        if (!(_DWORD)value9 || (&str2[value9] > str3)) {
          hyp_log (4u, "Memheap Assertion FRD_OFFSET_CHECK_SECTIONS(pblk,heap_ptr) failed");
          return 0;
        }

        if ((heap_ptr->legacy_check & 2) != 0) {
          findNRemoveFreeBlockInBINs (heap_ptr, &freeBlock[value7], 0);
          LODWORD (value9) = *((_DWORD *)str2 + 1);
          LODWORD (value7) = *((_DWORD *)freeBlock + 1);
          LOBYTE (value6)  = freeBlock[3];
        }

        *((_DWORD *)freeBlock + 1) = value7 + value9;
        freeBlock[3]               = str2[3] & 0x80 | value6 & 0x7F;
        if (str2[3] < 0) {
          heap_ptr->sections[value6 & 0xF].last_block = (mem_block_header_type *)freeBlock;
        }

        *(_DWORD *)str2       = 0;
        *((_DWORD *)str2 + 1) = 0;
        *((_DWORD *)str2 + 2) = 0;
        --heap_ptr->total_blocks;
        goto LABEL_51;
      }

      if ((uint16)(*(_WORD *)&freeBlock[value7 + 2]
                   ^ *(_WORD *)&freeBlock[value7]
                   ^ *(_WORD *)&freeBlock[value7 + 4]
                   ^ *(_WORD *)&freeBlock[value7 + 6]
                   ^ *(_WORD *)&freeBlock[value7 + 8]
                   ^ *(_WORD *)&freeBlock[value7 + 10]) == heap_ptr->magic_num_used)
      {
LABEL_51:
        if ((heap_ptr->legacy_check & 2) != 0) {
          memheap_addNodeToBin (heap_ptr, freeBlock);
        } else {
          heap_ptr->next_block = (mem_block_header_type *)freeBlock;
        }

        *(_WORD *)freeBlock = *((_WORD *)freeBlock + 2)
                              ^ *((_WORD *)freeBlock + 1)
                              ^ *((_WORD *)freeBlock + 3)
                              ^ *((_WORD *)freeBlock + 4)
                              ^ *((_WORD *)freeBlock + 5)
                              ^ *((_WORD *)freeBlock + 6)
                              ^ *((_WORD *)freeBlock + 7)
                              ^ heap_ptr->magic_num_free;
        memheap_copy_InBlk_frd_offset_in_nextBlk (freeBlock, heap_ptr);
        if (!heap_ptr->used_bytes) {
          heap_ptr->next_block = heap_ptr->first_block;
        }

        free_fnc_ptr = heap_ptr->free_fnc_ptr;
        if (free_fnc_ptr) {
          free_fnc_ptr (heap_ptr);
        }

        return 1;
      }
    }

    hyp_log (4u, "Memheap Assertion !INTEGRITY_CHECK_ON_USED_HEADER(heap_ptr->magic_num_used, pblk) failed");
    return 0;
  }

  return 1;
}

// Original: 0x85722874
uint32
mem_get_buffer_size (
  void  *ptr
  )
{
  if (ptr) {
    LODWORD (ptr) = *((_DWORD *)ptr - 3) - 16;
  }

  return (uint32)ptr;
}

// Original: 0x85722884
uint32
memheap_find_bin (
  uint32  value
  )
{
  uint32  ret;
  int     value2;
  int     value3;
  uint32  ret2;
  int     value4;
  int     value5;
  int     value6;

  if (value < 0x41) {
    ret = 2;
  } else {
    ret = 3;
  }

  if (value < 0x21) {
    ret = value > 0x10;
  }

  if (value < 0xC1) {
    value2 = 4;
  } else {
    value2 = 5;
  }

  if (value < 0x151) {
    value3 = 6;
  } else {
    value3 = 7;
  }

  if (value >= 0x101) {
    value2 = value3;
  }

  if (value >= 0x61) {
    ret = value2;
  }

  if (value < 0x601) {
    ret2 = 8;
  } else {
    ret2 = 9;
  }

  if (value <= 0x2000) {
    value4 = 10;
  } else {
    value4 = 11;
  }

  if (value >= 0xC01) {
    ret2 = value4;
  }

  if (value <= 0x8000) {
    value5 = 12;
  } else {
    value5 = 13;
  }

  if (value < 0x20001) {
    value6 = 14;
  } else {
    value6 = 15;
  }

  if (value > 0x10000) {
    value5 = value6;
  }

  if (value > 0x4000) {
    ret2 = value5;
  }

  if (value >= 0x301) {
    return ret2;
  } else {
    return ret;
  }
}

// Original: 0x85722924
void
memheap_remove_block (
  mem_heap_type          *heap_ptr,
  mem_block_header_type  *temp,
  mem_block_header_type  *prevTemp,
  uint32                 bin
  )
{
  char                   *str;
  _QWORD                 *ptr;
  mem_block_header_type  *memBlockHeader;
  int64                  nextFreeBlkForwOffset;
  char                   byteValue;
  char                   *str2;
  uint32                 nextFreeBlkForwOffset2;
  bool                   flag;
  uint32                 value;
  char                   byteValue2;
  char                   byteValue3;
  int64                  next_freeBlk_forw_offset;
  char                   *str3;
  int                    value2;
  int64                  value3;
  uint16                 *p_binToUseForMalloc;

  str            = (char *)heap_ptr + 24 * bin;
  memBlockHeader = (mem_block_header_type *)*((_QWORD *)str + 8);
  ptr            = str + 64;
  if (memBlockHeader == temp) {
    if (heap_ptr->BIN[bin].lastNode == temp) {
      *ptr   = 0;
      ptr[1] = 0;
    } else {
      if ((*((_BYTE *)temp + 3) & 0x40) != 0) {
        next_freeBlk_forw_offset = -(int64)temp->next_freeBlk_forw_offset;
      } else {
        next_freeBlk_forw_offset = temp->next_freeBlk_forw_offset;
      }

      *ptr = (char *)temp + next_freeBlk_forw_offset;
    }
  } else {
    nextFreeBlkForwOffset = temp->next_freeBlk_forw_offset;
    if ((_DWORD)nextFreeBlkForwOffset) {
      byteValue = *((_BYTE *)prevTemp + 3);
      if ((*((_BYTE *)temp + 3) & 0x40) != 0) {
        nextFreeBlkForwOffset = -nextFreeBlkForwOffset;
      }

      str2                   = (char *)temp + nextFreeBlkForwOffset;
      nextFreeBlkForwOffset2 = (_DWORD)prevTemp - (_DWORD)str2;
      flag                   = str2 >= (char *)prevTemp;
      value                  = (_DWORD)str2 - (_DWORD)prevTemp;
      if (flag) {
        nextFreeBlkForwOffset2 = value;
      }

      byteValue2                         = byteValue & 0xBF;
      byteValue3                         = byteValue | 0x40;
      prevTemp->next_freeBlk_forw_offset = nextFreeBlkForwOffset2;
      if (flag) {
        byteValue3 = byteValue2;
      }

      LODWORD (nextFreeBlkForwOffset) = HIWORD (nextFreeBlkForwOffset2);
    } else {
      prevTemp->next_freeBlk_forw_offset = 0;
      heap_ptr->BIN[bin].lastNode        = prevTemp;
      byteValue3                         = *((_BYTE *)prevTemp + 3) & 0xBF;
      LOWORD (nextFreeBlkForwOffset2) = 0;
    }

    *((_BYTE *)prevTemp + 3) = byteValue3;
    prevTemp->header_guard   = LOWORD (prevTemp->forw_offset)
                               ^ *(_WORD *)&prevTemp->extra
                               ^ HIWORD (prevTemp->forw_offset)
                               ^ LOWORD (prevTemp->prev_block_forw_offset)
                               ^ HIWORD (prevTemp->prev_block_forw_offset)
                               ^ nextFreeBlkForwOffset2
                               ^ nextFreeBlkForwOffset
                               ^ heap_ptr->magic_num_free;
  }

  str3                   = (char *)heap_ptr + 24 * bin;
  value2                 = *((_DWORD *)str3 + 21) - 1;
  *((_DWORD *)str3 + 21) = value2;
  if (!value2 && ((bin & 0x80000000) == 0) && (bin + 1 <= 0xF)) {
    value3              = (int)bin + 1LL;
    p_binToUseForMalloc = &heap_ptr->BIN[bin].binToUseForMalloc;
    do {
      if (*p_binToUseForMalloc != bin) {
        break;
      }

      --value3;
      *p_binToUseForMalloc = heap_ptr->BIN[bin + 1].binToUseForMalloc;
      p_binToUseForMalloc -= 12;
    } while (value3 > 0);
  }
}
