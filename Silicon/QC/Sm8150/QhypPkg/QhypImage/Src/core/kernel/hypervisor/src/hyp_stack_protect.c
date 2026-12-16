/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_stack_protect.c (SC8180X hyp.elf, TZ.XF.5.7).

  Stack protector support: the canary (__stack_chk_guard, seeded from the PRNG
  at cold boot) and the failure handler.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x8575ac20 HYP_RW */
// Emitted as __security_cookie (see QhypGlobals.h), the symbol the compiler's
// stack protector reads on this target.
uint64  __stack_chk_guard[1] = { 0xdeadd00dULL };

/* 0x858a33f0 HYP_ZI */
uint64  *save_random_buf;

//
// Code
//

/**
  Fetch a random stack canary seed from the PRNG into a buffer (shared
  bridge on SDM1000, hypervisor buffer region on SDM855).

  __init_stack_chk_guard consumes it later.

  Original: 0x857186d8
**/
void
generate_random_canary (
  void
  )
{
  uint64  *canary_buf;

 #if QHYP_SDM855
  canary_buf = hyp_alloc_buffer_aligned (0x1000u, VM_PERM_RW, VM_SHARE_NONE, VM_CACHE_OUTER_WB_INNER_WB);
 #else
  canary_buf = hyp_alloc_buffer_shm_bridge (0x1000u);
 #endif
  save_random_buf = canary_buf;

  if (!canary_buf) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to allocate buffer for random canary!!!!");
    canary_buf = save_random_buf;
  }

  hyp_prng_getdata ((uint8 *)canary_buf, 8u);
}

/**
  Load __stack_chk_guard from the random seed, then free the seed buffer.

  Called from the cold boot path in assembly with no C frame live, so no
  canary saved under the old value is checked against the new one.

  Original: 0x8571871c
**/
__attribute__ ((no_stack_protector))
void
__init_stack_chk_guard (
  void
  )
{
  if (save_random_buf) {
    __stack_chk_guard[0] = *save_random_buf;
 #if QHYP_SDM855
    hyp_free_buffer_aligned (save_random_buf, 0x1000u);
 #else
    hyp_free_buffer_shm_bridge (save_random_buf, 0x1000u);
 #endif
  }
}

/**
  Called by compiler-generated code when a stack canary has been overwritten.

  Stock only logs and returns; see __security_check_cookie for what follows.

  Original: 0x85718740
**/
__attribute__ ((no_stack_protector))
void
__stack_chk_fail (
  void
  )
{
  HYP_LOGN (HYP_LOG_FATAL, "Stack Protect has detected an incorrect Canary Value!");
}

/**
  Epilogue canary check the compiler emits on this target, in place of the
  inline compare and "bl __stack_chk_fail" of the stock image.

  In stock, __stack_chk_fail returns to the instruction after the bl, which
  is the first instruction of the next function in the image. That function
  then runs with the link register pointing at its own start, so it repeats
  forever. The port logs the same message and then loops.

  @param[in] Cookie  Canary value saved in the function's frame.
**/
__attribute__ ((no_stack_protector))
void
__security_check_cookie (
  uint64  Cookie
  )
{
  if (Cookie != __stack_chk_guard[0]) {
    __stack_chk_fail ();

    for ( ; ;) {
    }
  }
}
