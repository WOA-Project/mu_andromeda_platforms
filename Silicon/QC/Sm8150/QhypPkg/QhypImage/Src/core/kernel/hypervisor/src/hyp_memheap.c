/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_memheap.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static uint32                   magic_num[5];
static uint16                   magic_num_index_array[5];
static uint64                   hyp_heap[131072];
static mem_magic_number_struct  mem_magic_number;
static mem_heap_type            hypHeapDesc;

/* 0x8575ac00 HYP_RW */
static uint32  magic_num[5] = { 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff };

/* 0x8575ac14 HYP_RW */
static uint16  magic_num_index_array[5] = { 0, 1, 2, 3, 4 };

/* 0x857a2800 HYP_ZI */
static uint64  hyp_heap[131072];

/* 0x858a3198 HYP_ZI */
static mem_magic_number_struct  mem_magic_number;

/* 0x858a31b0 HYP_ZI */
static mem_heap_type  hypHeapDesc;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858a3190 */
char  heapHasInit;

//
// Code
//

// Original: 0x85718590
uint32
hyp_prng_getdata (
  uint8   *out,
  uint32  out_len
  )
{
  size_t  len;

  len = out_len;
  cache_d_clean_and_inval_region ((v_addr_t)out, out_len);
  if (hyp_make_smc (0x2000A02u, 0x22u, 0x7FFFFFFFu, 1u, 1u, out, out_len)) {
    hyp_log (4u, "TZ was unable to generate a random number for Hypervisor in hyp_prng_get_data");
  }

  cache_d_clean_and_inval_region ((v_addr_t)out, len);
  return out_len;
}

// Original: 0x8571860c
void *
hyp_malloc (
  size_t  dwSize
  )
{
  uint32  size;

  size = dwSize;
  if (!HIDWORD (dwSize)) {
    if ((heapHasInit & 1) == 0) {
      mem_magic_number.magic_num_index       = 0;
      mem_magic_number.magic_num             = magic_num;
      mem_magic_number.magic_num_index_array = magic_num_index_array;
      if (mem_init_heap (&hypHeapDesc, &mem_magic_number, hyp_heap, 0x100000u) != 1) {
        return 0;
      }

      heapHasInit = 1;
    }

    return mem_malloc (&hypHeapDesc, &mem_magic_number, size);
  }

  hyp_log (3u, "size requested more than 32 bits");
  return 0;
}

// Original: 0x857186bc
void
hyp_free (
  void  *pmem
  )
{
  mem_free (&hypHeapDesc, &mem_magic_number, pmem);
}
