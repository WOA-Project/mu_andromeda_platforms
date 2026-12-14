/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_memheap.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor heap (hyp_malloc/hyp_free, backed by memheap_lite) and the TZ
  PRNG wrapper.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define TZ_PRNG_GETDATA_ID     0x02000A02u
#define TZ_PRNG_GETDATA_PARAM  0x22u
#define HYP_HEAP_SIZE          0x100000u

//
// Data
//
static uint32                   magic_num[5];
static uint16                   magic_num_index_array[5];
static uint64                   hyp_heap[131072];
static int                      heapHasInit;
static mem_magic_number_struct  mem_magic_number;
static mem_heap_type            hypHeapDesc;

/* 0x8575ac00 HYP_RW */
static uint32  magic_num[5] = { 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff };

/* 0x8575ac14 HYP_RW */
static uint16  magic_num_index_array[5] = { 0, 1, 2, 3, 4 };

/* 0x857a2800 HYP_ZI */
static uint64  hyp_heap[131072];

/* 0x858a3190 HYP_ZI */
static int  heapHasInit;

/* 0x858a3198 HYP_ZI */
static mem_magic_number_struct  mem_magic_number;

/* 0x858a31b0 HYP_ZI */
static mem_heap_type  hypHeapDesc;

//
// Code
//

/**
  Fills out with out_len random bytes from the TZ PRNG.

  Original: 0x85718590
**/
uint32
hyp_prng_getdata (
  uint8   *out,
  uint32  out_len
  )
{
  cache_d_clean_and_inval_region ((v_addr_t)out, out_len);

  if (hyp_make_smc (TZ_PRNG_GETDATA_ID, TZ_PRNG_GETDATA_PARAM, 0x7FFFFFFFu, 1u, 1u, out, out_len) != 0) {
    HYP_LOGN (HYP_LOG_FATAL, "TZ was unable to generate a random number for Hypervisor in hyp_prng_get_data");
  }

  cache_d_clean_and_inval_region ((v_addr_t)out, out_len);

  return out_len;
}

/**
  Allocates dwSize bytes from the hypervisor heap, initializing the heap on
  first use.

  Original: 0x8571860c
**/
void *
hyp_malloc (
#if QHYP_SDM855
  uint32  dwSize
#else
  size_t  dwSize
#endif
  )
{
 #if !QHYP_SDM855
  if (dwSize > 0xFFFFFFFFu) {
    hyp_log (HYP_LOG_ERROR, "size requested more than 32 bits");
    return NULL;
  }

 #endif
  if (!heapHasInit) {
    mem_magic_number.magic_num             = magic_num;
    mem_magic_number.magic_num_index_array = magic_num_index_array;
    mem_magic_number.magic_num_index       = 0;

    if (mem_init_heap (&hypHeapDesc, &mem_magic_number, hyp_heap, HYP_HEAP_SIZE) != 1) {
      return NULL;
    }

    heapHasInit = 1;
  }

  return mem_malloc (&hypHeapDesc, &mem_magic_number, (uint32)dwSize);
}

/**
  Returns a block to the hypervisor heap.

  Original: 0x857186bc
**/
void
hyp_free (
  void  *pmem
  )
{
  mem_free (&hypHeapDesc, &mem_magic_number, pmem);
}
