/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_buff_alloc.c (SC8180X hyp.elf, TZ.XF.5.7).

  Aligned buffer allocation on top of the hypervisor heap, and SHM bridge
  buffers: allocations that are also registered with TZ as shared memory.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Allocate size bytes of page-aligned memory from the hypervisor buffer
  region (on SDM855, from the SHM bridge once it is enabled). perm, share
  and cache are unused.

  @return The buffer, or NULL on failure.

  Original: 0x85718958
**/
uint64 *
hyp_alloc_buffer_aligned (
  uint64     size,
  VMPerm_t   perm,
  VMShare_t  share,
  VMCache_t  cache
  )
{
  uint64  *result;

 #if QHYP_SDM855
  teec_shm_t  shm;
 #endif

  if (size) {
 #if QHYP_SDM855
    if (bSHMBridgeHypEnabled) {
      shm.buffer = 0;
      shm.size   = size;
      shm.flags  = 0;
      shm.imp    = 0;
      teec_alloc_shared_memory_lane (0, &shm);
      result = (uint64 *)shm.buffer;
    } else {
      result = (uint64 *)hyp_allocate_pages_aligned (size);
    }

 #else
    result = (uint64 *)hyp_allocate_pages_aligned (size);
 #endif
    if (result) {
      return result;
    }

    HYP_LOGN (HYP_LOG_ERROR, "Unabled to find space for the memory requested");
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "Size parameter cannot be NULL");
  }

  return 0;
}

/**
  hyp_alloc_buffer_aligned with the default attributes.

  As in stock (a single B), x1-x3 are passed through unchanged rather than
  set to explicit perm/share/cache values.

  Original: 0x85718994
**/
uint64 *
hyp_alloc_buffer_aligned_def (
  uint64  size
  )
{
  return ((uint64 *(*)(uint64)) hyp_alloc_buffer_aligned)(size);
}

/**
  Free a buffer from hyp_alloc_buffer_aligned. NULL arguments are fatal.

  Original: 0x85718998
**/
void
hyp_free_buffer_aligned (
  uint64  *buffer,
  uint64  size
  )
{
  uint32  len;

 #if QHYP_SDM855
  teec_shm_t  shm_handle;
 #endif

  len = size;

  if (!buffer || !size) {
    HYP_LOGN (HYP_LOG_FATAL, "buffer and/or size parameter cannot be NULL");
  }

 #if QHYP_SDM855
  if (bSHMBridgeHypEnabled) {
    shm_handle.buffer = buffer;
    shm_handle.size   = size;
    shm_handle.flags  = 0;
    shm_handle.imp    = 0;
    teec_free_shared_memory_lane (&shm_handle);

    return;
  }

 #endif
  if (hyp_free_pages_aligned ((uint64)buffer, len)) {
    HYP_LOGN (HYP_LOG_FATAL, "Unable to clear bits in memory mask");
  }
}

#if !QHYP_SDM855

/**
  Allocate a buffer shared with TZ: from the SHM bridge once it is set up,
  otherwise from the hypervisor buffer region.

  @return The buffer, or NULL on failure.

  Original: 0x857189f8
**/
uint64 *
hyp_alloc_buffer_shm_bridge (
  uint64  size
  )
{
  teec_shm_t  shm;

  if (size) {
    if (hypShmInitDone) {
      shm.buffer = 0;
      shm.size   = size;
      shm.flags  = 0;
      shm.imp    = 0;
      teec_alloc_shared_memory_lane (0, &shm);

      return (uint64 *)shm.buffer;
    } else {
      //
      // perm, share and cache are unused: stock passes whatever x1-x3 hold.
      //
      return hyp_alloc_buffer_aligned (size, 0, 0, 0);
    }
  } else {
    hyp_log (HYP_LOG_ERROR, "Size parameter cannot be NULL");
    return 0;
  }
}

/**
  Free a buffer from hyp_alloc_buffer_shm_bridge. NULL arguments are fatal.

  Original: 0x85718a7c
**/
void
hyp_free_buffer_shm_bridge (
  uint64  *buffer,
  uint64  size
  )
{
  teec_shm_t  shm_handle;

  if (!buffer || !size) {
    HYP_LOGN (HYP_LOG_FATAL, "buffer and/or size parameter cannot be NULL");
  }

  if (hypShmInitDone) {
    shm_handle.size   = size;
    shm_handle.flags  = 0;
    shm_handle.imp    = 0;
    shm_handle.buffer = buffer;
    teec_free_shared_memory_lane (&shm_handle);
  } else {
    hyp_free_buffer_aligned (buffer, size);
  }
}

#endif
