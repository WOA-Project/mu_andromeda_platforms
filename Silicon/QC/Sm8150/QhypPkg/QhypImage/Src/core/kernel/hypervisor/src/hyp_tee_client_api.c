/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_tee_client_api.c (SC8180X hyp.elf, TZ.XF.5.7).

  Shared memory lane for hypervisor TEE clients: a small heap carved from
  hyp_shm_heap, registered with TZ as a SHM bridge.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define HYP_SHM_HEAP_SIZE  0x10000u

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

/**
  Initializes the shared memory heap and creates its SHM bridge (HYP RW,
  read-only for TZ).

  Original: 0x85718f84
**/
void
hypSharedMemoryBridgeInit (
  void
  )
{
  AC_ERROR_CODE                  ret;
  uintnt                         sharedBridgeHandle;
  hyp_memprot_dstVM_perm_info_t  hypDstVMList = { AC_VM_HYP, VM_PERM_RW, 0, 0 };
  ACMapAddrType                  hypShmAddr   = { HYP_SHM_HEAP_SIZE, (uint64)hyp_shm_heap, (uint64)hyp_shm_heap };

  shm_mem_magic_number.magic_num             = magic_num;
  shm_mem_magic_number.magic_num_index_array = magic_num_index_array;
  shm_mem_magic_number.magic_num_index       = 0;

  if (mem_init_heap (&hypShmBridgeHeapDesc, &shm_mem_magic_number, hyp_shm_heap, HYP_SHM_HEAP_SIZE) == 1) {
    hypShmInitDone = TRUE;
  }

  ret = ACCreateSHMBridge (&hypShmAddr, &hypDstVMList, 1, VM_PERM_R, FALSE, &sharedBridgeHandle);
  // Edit for reload
  if (ret != AC_ERR_OVERLAPPING_MEMORY) {
    if (ret != AC_SUCCESS) {
      HYP_LOGN (HYP_LOG_FATAL, "Failed to create the  hyp shared memory bridge region");
    }
  }
}

/**
  Allocates shm->size bytes of shared memory into shm->buffer.

  Original: 0x8571906c
**/
teec_result_t
teec_alloc_shared_memory_lane (
  teec_context_t  *context,
  teec_shm_t      *shm
  )
{
  IxErrnoType  ret;
  uint32       dwSize;

  if (!hypShmInitDone) {
    return E_FAILURE;
  }

  if (shm == NULL) {
    return E_BAD_ADDRESS;
  }

  dwSize      = shm->size;
  shm->buffer = mem_malloc (&hypShmBridgeHeapDesc, &shm_mem_magic_number, dwSize);
  if (shm->buffer == NULL) {
    ret = E_NO_MEMORY;
  } else {
    ret = E_SUCCESS;
  }

  return ret;
}

/**
  Frees a buffer allocated by teec_alloc_shared_memory_lane.

  Original: 0x857190d4
**/
void
teec_free_shared_memory_lane (
  teec_shm_t  *shm_handle
  )
{
  if ((shm_handle != NULL) && hypShmInitDone) {
    mem_free (&hypShmBridgeHeapDesc, &shm_mem_magic_number, shm_handle->buffer);
  }
}
