/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_tz_communicator.c (SC8180X hyp.elf, TZ.XF.5.7).

  Everything the hypervisor needs to talk to TZ:
    - hyp_make_smc / hyp_tzComm_wrapper issue SMCs to TZ.
    - Calls that take TZ locks are interruptible. When TZ returns
      "interrupted", the call's stack frame is parked on a dynamic stack and
      recorded as a session, so a later resume SMC can continue it.
    - The dynamic SMC stacks (QHYP_DYN_STACK_COUNT of them, QHYP_STACK_SIZE
      each, growing down from QHYP_LOG_AREA) are allocated and freed here.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// dynamic_stack_usage[] marker for an allocated stack.
//
#define HYP_DYNAMIC_STACK_IN_USE  0xDEAD

//
// dynamic_sp_id[] value for "this CPU runs on its percore stack".
//
#define HYP_NO_DYNAMIC_STACK  9

//
// hyp_dynamic_stack_usage_log[] is a 100-entry ring.
//
#define HYP_STACK_LOG_LAST_INDEX  98

//
// First interrupted-session ID handed out.
//
#define HYP_FIRST_SESSION_ID  0x61900000

//
// Data
//
static hyp_mutex_t  hyp_tzComm_data_mx;
static hyp_mutex_t  hyp_tzComm_call_mx;
static uint64       hyp_smc_uni_sid;
static uint64       tz_smc_interrupted_count;

/* 0x85774b18 HYP_RW */
uint32  hyp_dynamic_stack_usage_log_idx;

/* 0x85774b20 HYP_RW */
uint64  dynamic_sp;

/* 0x85774b28 HYP_RW */
hyp_EL1_SP_Info_t  g_hyp_el1_spInfo;

/* 0x85774b68 HYP_RW */
hyp_tzComm_data_t  g_hyp_tzCommData;

/* 0x85774d70 HYP_RW */
el2_reg_t  *global_param_resume_data;

/* 0x85774d78 HYP_RW */
hyp_dynamic_stack_usage_log_t  hyp_dynamic_stack_usage_log[100];

/* 0x858a3080 HYP_ZI */
static hyp_mutex_t  hyp_tzComm_data_mx;

/* 0x858a3100 HYP_ZI */
static hyp_mutex_t  hyp_tzComm_call_mx;

/* 0x858a3180 HYP_ZI */
static uint64  hyp_smc_uni_sid;

/* 0x858a3188 HYP_ZI */
static uint64  tz_smc_interrupted_count;

//
// Code
//

/**
  Take the lock protecting g_hyp_tzCommData.

  Original: 0x85717588
**/
void
hyp_tzComm_acquire_DataLock (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&hyp_tzComm_data_mx.lock);
}

/**
  Release the lock protecting g_hyp_tzCommData.

  Original: 0x85717594
**/
void
hyp_tzComm_release_DataLock (
  void
  )
{
  hyp_mutex_unlock ((uint32 *)&hyp_tzComm_data_mx.lock);
}

/**
  Initialise the TZ communication state.

  @param[in]  rs_addr  Address TZ resumes interrupted calls at.

  Original: 0x857175a0
**/
void
hyp_tzComm_init (
  uint64  rs_addr
  )
{
  hyp_mutex_init (&hyp_tzComm_data_mx);
  hyp_mutex_init (&hyp_tzComm_call_mx);
  hyp_smc_uni_sid = HYP_FIRST_SESSION_ID;
  __builtin_memset (g_hyp_tzCommData.dynamic_sp_id, HYP_NO_DYNAMIC_STACK, sizeof (g_hyp_tzCommData.dynamic_sp_id));
  g_hyp_tzCommData.resume_addr = rs_addr;
}

/**
  Take an interrupted session off the session list so that it can resume.

  Restores the session's SMC ID and dynamic stack on the current CPU, then
  removes it from the list by moving the last session into its slot.

  @param[out]  res  res[0] = saved stack pointer, res[1] = TZ resume address.
  @param[in]   sid  Session ID returned to HLOS when the call was interrupted.

  @return The session's saved resume data block.

  Original: 0x857175fc
**/
uint64
hyp_get_int_data (
  uint64  *res,
  uint64  sid
  )
{
  uint64                       index;
  int64                        cpu_id;
  int64                        session_count;
  hyp_smc_int_data_t           *session;
  volatile hyp_smc_int_data_t  *found;
  hyp_smc_int_data_t           *found_slot;
  uint64                       result;
  uint32                       remaining;
  int64                        last_index;
  hyp_smc_int_data_t           *last;
  el2_reg_t                    *resume_data;
  uint64                       sp;
  uint64                       last_sid;
  volatile hyp_smc_int_data_t  *last_slot;
  hyp_smc_int_data_t           *last_slot_plain;

  index         = 0;
  cpu_id        = (int)hyp_current_cpu ();
  session_count = g_hyp_tzCommData.cur_int_session_ind;
  if (g_hyp_tzCommData.cur_int_session_ind) {
    session = g_hyp_tzCommData.session_list;
    while (session->sid != sid) {
      ++index;
      ++session;
      if (index >= g_hyp_tzCommData.cur_int_session_ind) {
        goto NotFound;
      }
    }
  } else {
NotFound:
    hyp_log (4u, "Can't find sid.\n");
  }

  //
  // Stock accesses the session fields through raw offsets; the volatile view
  // keeps the port's accesses identical (sp_id is a plain byte access).
  //
  found                                  = g_hyp_tzCommData.session_list + index;
  found_slot                             = g_hyp_tzCommData.session_list + index;
  g_hyp_tzCommData.executing_id[cpu_id]  = found->smc_id;
  g_hyp_tzCommData.dynamic_sp_id[cpu_id] = found_slot->sp_id;
  result                                 = (uint64)found->resume_data;
  remaining                              = g_hyp_tzCommData.cur_int_session_ind;
  *res                                   = found->sp;
  last_index                             = session_count - 1;
  res[1]                                 = g_hyp_tzCommData.resume_addr;
  g_hyp_tzCommData.cur_int_session_ind   = remaining - 1;

  //
  // Move the last session into the freed slot.
  //
  if (session_count != 1) {
    last                                     = &g_hyp_tzCommData.session_list[last_index];
    sp                                       = last->sp;
    resume_data                              = last->resume_data;
    last_sid                                 = last->sid;
    found->smc_id                            = last->smc_id;
    LOBYTE (last)                            = last->sp_id;
    found->resume_data                       = resume_data;
    found->sp                                = sp;
    g_hyp_tzCommData.session_list[index].sid = last_sid;
    found_slot->sp_id                        = (char)last;
  }

  last_slot              = g_hyp_tzCommData.session_list + last_index;
  last_slot_plain        = g_hyp_tzCommData.session_list + last_index;
  last_slot_plain->sp_id = 0;
  last_slot->smc_id      = 0;
  last_slot->sp          = 0;
  last_slot->resume_data = 0;
  last_slot->sid         = 0;
  return result;
}

/**
  Append an entry to the dynamic stack usage ring.

  Original: 0x8571770c
**/
void
hyp_track_dynamic_stack_usage (
  uint64                 cpuid,
  uint8                  stackid,
  stack_usage_operation  operation,
  uint64                 sp
  )
{
  hyp_dynamic_stack_usage_log_t  *entry;
  uint32                         next_index;

  entry = &hyp_dynamic_stack_usage_log[hyp_dynamic_stack_usage_log_idx];
  if (hyp_dynamic_stack_usage_log_idx <= HYP_STACK_LOG_LAST_INDEX) {
    next_index = hyp_dynamic_stack_usage_log_idx + 1;
  } else {
    next_index = 0;
  }

  entry->cpuid                    = cpuid;
  entry->stackid                  = stackid;
  entry->operation                = operation;
  entry->sp                       = sp;
  hyp_dynamic_stack_usage_log_idx = next_index;
}

/**
  Allocate a dynamic SMC stack for a CPU.

  @param[in]  cpu_id   CPU the stack is for.
  @param[in]  sp_base  Top of the dynamic stack area.

  @return Top of the allocated stack, or sp_base when none is free.

  Original: 0x85717740
**/
uint64
hyp_get_dynamic_stack (
  int     cpu_id,
  uint64  sp_base
  )
{
  uint64                         sp;
  uint32                         stack_id;
  uint32                         *usage;
  int64                          log_index;
  hyp_dynamic_stack_usage_log_t  *entry;
  uint32                         next_index;

  sp       = sp_base;
  stack_id = 0;
  usage    = g_hyp_tzCommData.dynamic_stack_usage;
  while (*usage == HYP_DYNAMIC_STACK_IN_USE) {
    ++stack_id;
    ++usage;
    if (stack_id >= HYP_NO_DYNAMIC_STACK) {
      if (stack_id == HYP_NO_DYNAMIC_STACK) {
        hyp_log (4u, "Failed to allocate dynamic stack for CPU %d", cpu_id);
        return sp;
      }

      break;
    }
  }

  log_index                                      = hyp_dynamic_stack_usage_log_idx;
  g_hyp_tzCommData.dynamic_stack_usage[stack_id] = HYP_DYNAMIC_STACK_IN_USE;
  sp                                             = sp_base - (stack_id << 13);
  entry                                          = &hyp_dynamic_stack_usage_log[log_index];
  g_hyp_tzCommData.dynamic_sp_id[cpu_id]         = stack_id;
  entry->cpuid                                   = cpu_id;
  if ((uint32)log_index <= HYP_STACK_LOG_LAST_INDEX) {
    next_index = log_index + 1;
  } else {
    next_index = 0;
  }

  entry->stackid                  = stack_id;
  entry->operation                = ALLOC;
  entry->sp                       = sp;
  hyp_dynamic_stack_usage_log_idx = next_index;
  return sp;
}

/**
  Return the saved percore stack pointer of a CPU.

  Original: 0x857177fc
**/
uint64
hyp_get_percore_stack (
  int  cpu_id
  )
{
  return g_hyp_tzCommData.percore_stg[cpu_id].sp_percore;
}

/**
  Return the top of the dynamic stack currently assigned to a CPU.

  Stacks are QHYP_STACK_SIZE bytes and grow down from QHYP_LOG_AREA.

  Original: 0x85717814
**/
uint64
hyp_get_dynamic_stack_base (
  int  cpu_id
  )
{
  return (uint64)&hyp_log_area[-QHYP_STACK_SIZE * (uint64)g_hyp_tzCommData.dynamic_sp_id[cpu_id]];
}

/**
  Return the interrupted-session ID recorded for a CPU.

  Original: 0x85717834
**/
uint64
hyp_get_sid_from_per_core (
  int  cpu_id
  )
{
  return g_hyp_tzCommData.percore_stg[cpu_id].sid;
}

/**
  Return TRUE if the CPU currently runs on a dynamic stack.

  Original: 0x8571784c
**/
boolean
hyp_is_using_dynamic_stack (
  int  cpu_id
  )
{
  return g_hyp_tzCommData.dynamic_sp_id[cpu_id] != HYP_NO_DYNAMIC_STACK;
}

/**
  Release the dynamic stack a CPU runs on and switch back to its percore stack.

  @param[in]  cpu_id   Current CPU.
  @param[in]  sp       Current stack pointer, used to cross-check the stack ID.
  @param[in]  sp_base  Top of the dynamic stack area.

  @return The CPU's percore stack pointer.

  Original: 0x85717868
**/
uint64
hyp_return_dynamic_stack (
  uint64  cpu_id,
  uint64  sp,
  uint64  sp_base
  )
{
  uint64                         sp_stack_id;
  int64                          stack_id;
  volatile uint32                *usage;
  int64                          log_index;
  bool                           log_wraps;
  hyp_dynamic_stack_usage_log_t  *entry;
  uint32                         next_index;

  sp_stack_id = (sp_base - sp) >> 13;
  hyp_mutex_lock ((uint32 *)&hyp_tzComm_data_mx.lock);
  stack_id = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
  if ((_DWORD)stack_id != (_DWORD)sp_stack_id) {
    hyp_log (4u, "Stack free: stack id mismatch error for cpu %x", cpu_id);
  }

  if ((uint32)stack_id >= HYP_NO_DYNAMIC_STACK) {
    hyp_log (4u, "Stack ID is non-existent");
  }

  usage = g_hyp_tzCommData.dynamic_stack_usage + stack_id;
  if (*usage == HYP_DYNAMIC_STACK_IN_USE) {
    *usage = 0;
  } else {
    hyp_log (4u, "Attempted to release a free dynamic stack with id %d", stack_id);
  }

  log_index                              = hyp_dynamic_stack_usage_log_idx;
  log_wraps                              = hyp_dynamic_stack_usage_log_idx > HYP_STACK_LOG_LAST_INDEX;
  g_hyp_tzCommData.dynamic_sp_id[cpu_id] = HYP_NO_DYNAMIC_STACK;
  entry                                  = &hyp_dynamic_stack_usage_log[log_index];
  if (log_wraps) {
    next_index = 0;
  } else {
    next_index = log_index + 1;
  }

  entry->cpuid                    = cpu_id;
  entry->stackid                  = stack_id;
  entry->operation                = RETURN;
  entry->sp                       = 0;
  hyp_dynamic_stack_usage_log_idx = next_index;
  hyp_mutex_unlock ((uint32 *)&hyp_tzComm_data_mx.lock);
  return g_hyp_tzCommData.percore_stg[cpu_id].sp_percore;
}

/**
  Free the dynamic stack assigned to a CPU, if any.

  Original: 0x85717978
**/
void
hyp_free_dynamic_stack (
  uint64  cpu_id
  )
{
  int64                          stack_id;
  volatile uint32                *usage;
  int64                          log_index;
  bool                           log_wraps;
  hyp_dynamic_stack_usage_log_t  *entry;
  uint32                         next_index;

  hyp_mutex_lock ((uint32 *)&hyp_tzComm_data_mx.lock);
  stack_id = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
  if (stack_id != HYP_NO_DYNAMIC_STACK) {
    if ((uint32)stack_id < 0xA) {
      usage = g_hyp_tzCommData.dynamic_stack_usage + stack_id;
      if (*usage == HYP_DYNAMIC_STACK_IN_USE) {
        *usage = 0;
      } else {
        hyp_log (4u, "Attempted to recycle a free dynamic stack with id %d", stack_id);
      }
    } else {
      hyp_log (4u, "Recycle stack failed for CPU %d", cpu_id);
    }

    log_index                              = hyp_dynamic_stack_usage_log_idx;
    log_wraps                              = hyp_dynamic_stack_usage_log_idx > HYP_STACK_LOG_LAST_INDEX;
    g_hyp_tzCommData.dynamic_sp_id[cpu_id] = HYP_NO_DYNAMIC_STACK;
    entry                                  = &hyp_dynamic_stack_usage_log[log_index];
    if (log_wraps) {
      next_index = 0;
    } else {
      next_index = log_index + 1;
    }

    entry->cpuid                    = cpu_id;
    entry->stackid                  = stack_id;
    entry->operation                = FREE;
    entry->sp                       = 0;
    hyp_dynamic_stack_usage_log_idx = next_index;
  }

  hyp_mutex_unlock ((uint32 *)&hyp_tzComm_data_mx.lock);
}

/**
  Return 1 if an SMC is the resume of a known interrupted session.

  @param[in]  smc_id      Function ID; 1 is the TZ "resume" call.
  @param[in]  session_id  Session to look up.

  Original: 0x85717a68
**/
int
hyp_tzComm_is_resume (
  uint64  smc_id,
  uint64  session_id
  )
{
  int                 index;
  hyp_smc_int_data_t  *session;

  if (smc_id != 1) {
    return 0;
  }

  ++tz_smc_interrupted_count;
  if (!g_hyp_tzCommData.cur_int_session_ind) {
    return 0;
  }

  index = 0;
  for (session = g_hyp_tzCommData.session_list; session->sid != session_id; ++session) {
    if (g_hyp_tzCommData.cur_int_session_ind <= ++index) {
      return 0;
    }
  }

  return 1;
}

/**
  Record the EL1 stack pointer of a CPU.

  Original: 0x85717ac4
**/
void
hyp_smc_set_el1_spinfo (
  uint64  cpu_id,
  uint64  sp_percore
  )
{
  if (cpu_id >= 8) {
    hyp_log (4u, "Parameter cpu_id out of boundary.");
  }

  g_hyp_el1_spInfo.percore_sp_stg[cpu_id] = sp_percore;
}

/**
  Record a CPU's SMC context, percore stack and interrupt return handler.

  The out-of-range case logs twice, as stock does.

  Original: 0x85717b08
**/
void
hyp_smc_set_ctx_sp (
  uint64     cpu_id,
  ctx_reg_t  *ctx_p,
  uint64     sp_percore,
  uint64     int_handler
  )
{
  hyp_smc_percore_t  *bad_percore;
  hyp_smc_percore_t  *percore;

  if (cpu_id <= 7) {
    percore              = &g_hyp_tzCommData.percore_stg[cpu_id];
    percore->ctx_p       = ctx_p;
    percore->sp_percore  = sp_percore;
    percore->int_handler = int_handler;
  } else {
    hyp_log (4u, "Parameter cpu_id out of boundary.");
    bad_percore              = &g_hyp_tzCommData.percore_stg[cpu_id];
    bad_percore->ctx_p       = ctx_p;
    bad_percore->sp_percore  = sp_percore;
    bad_percore->int_handler = int_handler;
    hyp_log (4u, "Parameter cpu_id out of boundary.");
  }

  g_hyp_el1_spInfo.percore_sp_stg[cpu_id] = sp_percore;
}

/**
  Return 1 if an SMC takes TZ locks and must use the interruptible path.

  Fast calls (function number 0xFFxx) and the IDs listed in
  hyp_nonlocking_smcid[] are non-locking.

  Original: 0x85717bb0
**/
uint64
hyp_isLockSyscall (
  uint64  smc_id
  )
{
  int           nonlocking_id;
  uint64        masked_id;
  const uint32  *next;
  uint64        result;
  int           entry;

  if ((~(_WORD)smc_id & 0xFF00) != 0) {
    nonlocking_id = 0x2000601;
    masked_id     = smc_id & 0x3FFFFFFF;
    next          = &hyp_nonlocking_smcid[1];
    result        = 1;
    while (masked_id != nonlocking_id) {
      entry         = *next++;
      nonlocking_id = entry;
      if (!entry) {
        return result;
      }
    }
  }

  return 0;
}

/**
  Issue an SMC to TZ on behalf of HLOS or the hypervisor.

  Lock syscalls go through the interruptible path: the argument block below
  is laid out for hyp_tzComm_interruptible_call (Asm/QhypEntry.S), which
  keeps its stack frame alive when TZ returns "interrupted" (x0 == 1) so the
  call can be resumed by hyp_tzComm_resume.

  Original: 0x85717c00
**/
uint64
hyp_tzComm_wrapper (
  uint32             smc_id,
  uint64             x1,
  uint64             x2,
  uint64             x3,
  uint64             x4,
  uint64             x5,
  uint64             x6,
  hyp_msg_tracker_t  *tracker,
  hyp_smc_rsp_t      *rsp
  )
{
  uint64             block[8];
  uint64             ret;
  int64              cpu;
  hyp_smc_percore_t  *percore;

  if (!tracker) {
    hyp_log (4u, "Bad input arg: msg tracker cannot be NULL\n");
  }

  cpu = (int)hyp_current_cpu ();
  if (!hyp_isLockSyscall (smc_id)) {
    ret = hyp_tzComm_non_interruptible_call (tracker, x1, x2, x3, x4, x5, x6, rsp);
  } else {
    hyp_mutex_lock ((uint32 *)&hyp_tzComm_call_mx.lock);
    block[0]                                      = (uint64)tracker;
    block[1]                                      = x1;
    block[2]                                      = x2;
    block[3]                                      = x3;
    block[4]                                      = x4;
    block[5]                                      = x5;
    block[6]                                      = x6;
    block[7]                                      = (uint64)rsp;
    global_param_resume_data                      = (el2_reg_t *)block;
    g_hyp_tzCommData.percore_stg[cpu].resume_data = (el2_reg_t *)block;
    hyp_msg_tracker_set_interrupted_context (tracker);
    ret     = hyp_tzComm_interruptible_call (block, &dynamic_sp);
    cpu     = (int)hyp_current_cpu ();
    percore = &g_hyp_tzCommData.percore_stg[cpu];
    if (ret == 1) {
      uint32              *executing;
      uint32              session;
      uint64              sid;
      hyp_smc_int_data_t  *entry;

      //
      // TZ was interrupted: record the session so that it can be resumed.
      //
      executing = &g_hyp_tzCommData.executing_id[cpu];
      if (!*executing) {
        *executing = smc_id;
      }

      hyp_mutex_lock ((uint32 *)&hyp_tzComm_data_mx.lock);
      g_hyp_tzCommData.int_smc_id = *executing;
      *executing                  = 0;
      session                     = g_hyp_tzCommData.cur_int_session_ind;
      sid                         = hyp_smc_uni_sid++;
      if (session) {
        hyp_log (4u, "Interrupt session exceeds maximum support.\n");
      }

      *global_param_resume_data            = (el2_reg_t)hyp_msg_tracker_get_interrupted_context ();
      entry                                = &g_hyp_tzCommData.session_list[session];
      entry->sid                           = sid;
      entry->resume_data                   = global_param_resume_data;
      entry->sp                            = dynamic_sp;
      percore->sid                         = sid;
      percore->dynamic_sp                  = dynamic_sp;
      g_hyp_tzCommData.cur_int_session_ind = g_hyp_tzCommData.cur_int_session_ind + 1;
      entry->sp_id                         = g_hyp_tzCommData.dynamic_sp_id[cpu];
      percore->ctx_p->in.func_id           = 1;
      g_hyp_tzCommData.dynamic_sp_id[cpu]  = HYP_NO_DYNAMIC_STACK;
      hyp_mutex_unlock ((uint32 *)&hyp_tzComm_data_mx.lock);

      //
      // Does not return: continues in hyp_smc64_interrupt_func.
      //
      smc_interrupted_return_to_assembly (percore->int_handler, (uint64)percore->ctx_p, (uint64)&percore->ctx_p->in);
    } else {
      percore->sid = 0;
    }

    hyp_mutex_unlock ((uint32 *)&hyp_tzComm_call_mx.lock);
  }

  if (g_hyp_tzCommData.executing_id[cpu] == smc_id) {
    g_hyp_tzCommData.executing_id[cpu] = 0;
  }

  return ret;
}

/**
  Build and issue an SMC to TZ from variadic arguments.

  (param_type & 0xF) parameters follow smc_type. Parameters past the third
  are packed in a cache-cleaned buffer passed as the fourth when there are
  five or more. When bit 31 of param_type is set, the last argument is the
  response pointer.

  @param[in]  smc_id      SMC function ID (owner/service/function).
  @param[in]  param_type  SMCCC parameter ID, bit 31 = response pointer given.
  @param[in]  avmid       VM the call is made for, 0x7FFFFFFF to keep the default.
  @param[in]  smc_aarch   1 for an SMC64 call.
  @param[in]  smc_type    1 for a fast call.

  @return The TZ status.

  Original: 0x85717e68
**/
int
hyp_make_smc (
  uint32  smc_id,
  uint32  param_type,
  uint32  avmid,
  uint32  smc_aarch,
  uint32  smc_type,
  ...
  )
{
  va_list            va;
  uint64             param[4];
  uint64             ext[10];
  uint64             count;
  uint64             i;
  hyp_msg_id_t       msg_id;
  hyp_smc_rsp_t      *rsp;
  hyp_msg_tracker_t  *tracker;

  va_start (va, smc_type);
  memset (param, 0, sizeof (param));
  memset (ext, 0, sizeof (ext));
  count = param_type & 0xF;
  for (i = 0; i < count; i++) {
    if ((count != 4) && (i > 2)) {
      ext[i - 3] = va_arg (va, uint64);
    } else {
      param[i] = va_arg (va, uint64);
    }
  }

  msg_id = smc_id | ((smc_aarch == 1) << 30) | ((uint32)(smc_type == 1) << 31);
  rsp    = ((param_type & 0x80000000) != 0) ? va_arg (va, hyp_smc_rsp_t *) : 0;
  va_end (va);
  if (count >= 5) {
    cache_d_clean_and_inval_region ((v_addr_t)ext, sizeof (ext));
    param[3] = (uint64)ext;
  }

  tracker = hyp_msg_tracker_get_from_current_cpu_context (msg_id);
  if (!tracker) {
    hyp_log (4u, "Can't create hyp originated msg tracker.\n");
  }

  if (avmid != 0x7FFFFFFF) {
    hyp_msg_tracker_set_avmid (tracker, avmid);
  }

  return hyp_tzComm_wrapper (msg_id, param_type & 0x7FFFFFFF, param[0], param[1], param[2], param[3], 0, tracker, rsp);
}
