/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_tee_client_api.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static uint32                   magic_num[5];
static uint16                   magic_num_index_array[5];
static uint64                   hyp_shm_heap[8192] __attribute__ ((aligned (4096)));
static mem_magic_number_struct  shm_mem_magic_number;
static mem_heap_type            hypShmBridgeHeapDesc;

/* 0x8575ac50 HYP_RW */
void  *hyp_shm_heap_base = &hyp_shm_heap;

/* 0x8575ac58 HYP_RW */
static uint32  magic_num[5] = { 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff };

/* 0x8575ac6c HYP_RW */
static uint16  magic_num_index_array[5] = { 0, 1, 2, 3, 4 };

/* 0x85782000 HYP_ZI
 * Port: page aligned, initHypPT maps it again as a 0x10000 NC region. */
static uint64  hyp_shm_heap[8192] __attribute__ ((aligned (4096)));

/* 0x858a34e0 HYP_ZI */
bool32  hypShmInitDone;

/* 0x858a34e8 HYP_ZI */
static mem_magic_number_struct  shm_mem_magic_number;

/* 0x858a3500 HYP_ZI */
static mem_heap_type  hypShmBridgeHeapDesc;

//
// Code
//

// Original: 0x85718f84
void
hypSharedMemoryBridgeInit (
  void
  )
{
  hyp_memprot_dstVM_perm_info_t  hypDstVMList;
  ACMapAddrType                  pMappings;
  uintnt                         sharedBridgeHandle;

  pMappings.uOutputAddr                      = (uint64)hyp_shm_heap;
  pMappings.uSize                            = 0x10000;
  pMappings.uInputAddr                       = (uint64)hyp_shm_heap;
  shm_mem_magic_number.magic_num_index       = 0;
  *(_QWORD *) &hypDstVMList.dstVM            = 0x600000004LL;
  hypDstVMList.ctx                           = 0;
  *(_QWORD *) &hypDstVMList.ctxsize          = 0;
  shm_mem_magic_number.magic_num             = magic_num;
  shm_mem_magic_number.magic_num_index_array = magic_num_index_array;
  if (mem_init_heap (&hypShmBridgeHeapDesc, &shm_mem_magic_number, hyp_shm_heap, 0x10000u) == 1) {
    hypShmInitDone = 1;
  }

  if (ACCreateSHMBridge (&pMappings, &hypDstVMList, 1u, 4u, 0, &sharedBridgeHandle)) {
    hyp_log (4u, "Failed to create the  hyp shared memory bridge region");
  }
}

// Original: 0x8571906c
teec_result_t
teec_alloc_shared_memory_lane (
  teec_context_t  *context,
  teec_shm_t      *shm
  )
{
  void  *buffer2;

  if (!hypShmInitDone) {
    return E_FAILURE;
  }

  if (!shm) {
    return E_BAD_ADDRESS;
  }

  buffer2     = mem_malloc (&hypShmBridgeHeapDesc, &shm_mem_magic_number, shm->size);
  shm->buffer = buffer2;
  if (buffer2) {
    return E_SUCCESS;
  } else {
    return E_NO_MEMORY;
  }
}

// Original: 0x857190d4
void
teec_free_shared_memory_lane (
  teec_shm_t  *shm_handle
  )
{
  if (shm_handle) {
    if (hypShmInitDone) {
      mem_free (&hypShmBridgeHeapDesc, &shm_mem_magic_number, shm_handle->buffer);
    }
  }
}
