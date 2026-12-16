/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_tz_communicator.c (SC8180X hyp.elf, TZ.XF.5.7).

  Everything the hypervisor needs to talk to TZ:
    - hyp_make_smc / hyp_tzComm_wrapper issue SMCs to TZ.
    - Calls that take TZ locks are interruptible. When TZ returns
      "interrupted", the call's stack frame is parked on a dynamic stack and
      recorded as a session, so a later resume SMC can continue it.
    - The dynamic SMC stacks (QHYP_DYN_STACK_COUNT of them, QHYP_STACK_SIZE
      each, growing down from QHYP_LOG_AREA) are allocated and freed here.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define HYP_MAX_CPUS  8u

//
// dynamic_stack_usage[] marker for an allocated stack.
//
#define HYP_DYNAMIC_STACK_IN_USE  0xDEAD

//
// Number of dynamic stacks; also the dynamic_sp_id[] value for "this CPU
// runs on its percore stack".
//
#define HYP_DYNAMIC_STACK_COUNT  9u
#define HYP_NO_DYNAMIC_STACK     HYP_DYNAMIC_STACK_COUNT

#define HYP_DYNAMIC_STACK_SHIFT  13 /* QHYP_STACK_SIZE */

//
// hyp_dynamic_stack_usage_log[] is a 100-entry ring.
//
#define HYP_STACK_LOG_LAST_INDEX  98u

//
// First interrupted-session ID handed out.
//
#define HYP_FIRST_SESSION_ID  0x61900000

//
// TZ function ID that resumes an interrupted call, and the return value of
// an interrupted call.
//
#define TZ_SMC_RESUME_ID          1
#define TZ_SMC_INTERRUPTED        1
#define TZ_SMC_FAST_CALL_MASK     0xFF00u /* function numbers 0xFFxx */
#define TZ_SMC_ID_MASK            0x3FFFFFFFu
#define HYP_SMC_DEFAULT_AVMID     0x7FFFFFFFu
#define HYP_SMC_PARAM_RSP         0x80000000u/* param_type: response pointer given */
#define HYP_SMC_PARAM_COUNT_MASK  0xFu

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
  Takes the lock protecting g_hyp_tzCommData.

  Original: 0x85717588. Also inlined into hyp_return_dynamic_stack,
  hyp_free_dynamic_stack and hyp_tzComm_wrapper in stock.
**/
__attribute__ ((always_inline))
void
hyp_tzComm_acquire_DataLock (
  void
  )
{
  hyp_mutex_lock ((uint32 *)&hyp_tzComm_data_mx.lock);
}

/**
  Releases the lock protecting g_hyp_tzCommData.

  Original: 0x85717594. Also inlined into hyp_return_dynamic_stack,
  hyp_free_dynamic_stack and hyp_tzComm_wrapper in stock.
**/
__attribute__ ((always_inline))
void
hyp_tzComm_release_DataLock (
  void
  )
{
  hyp_mutex_unlock ((uint32 *)&hyp_tzComm_data_mx.lock);
}

/**
  Initializes the TZ communication state.

  @param[in]  rs_addr  Address TZ resumes interrupted calls at.

  Original: 0x857175a0
**/
void
hyp_tzComm_init (
  uint64  rs_addr
  )
{
  uint32  cpu_id;

  hyp_mutex_init (&hyp_tzComm_data_mx);
  hyp_mutex_init (&hyp_tzComm_call_mx);

  hyp_smc_uni_sid = HYP_FIRST_SESSION_ID;

  for (cpu_id = 0; cpu_id < HYP_MAX_CPUS; cpu_id++) {
    g_hyp_tzCommData.dynamic_sp_id[cpu_id] = HYP_NO_DYNAMIC_STACK;
  }

  g_hyp_tzCommData.resume_addr = rs_addr;
}

/**
  Takes an interrupted session off the session list so that it can resume.

  Restores the session's SMC ID and dynamic stack on the current CPU, then
  removes it from the list by moving the last session into its slot. As in
  stock, an unknown sid is only logged, and the slot past the end is used.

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
  uint64     cpu_id;
  uint64     i;
  uint64     cur_int_session_num;
  el2_reg_t  *param;

  cpu_id = (int)hyp_current_cpu ();

  cur_int_session_num = g_hyp_tzCommData.cur_int_session_ind;
  for (i = 0; i < cur_int_session_num; i++) {
    if (g_hyp_tzCommData.session_list[i].sid == sid) {
      break;
    }
  }

  if (i >= cur_int_session_num) {
    HYP_LOGN (HYP_LOG_FATAL, "Can't find sid.\n");
  }

  g_hyp_tzCommData.executing_id[cpu_id]  = g_hyp_tzCommData.session_list[i].smc_id;
  g_hyp_tzCommData.dynamic_sp_id[cpu_id] = g_hyp_tzCommData.session_list[i].sp_id;

  param  = g_hyp_tzCommData.session_list[i].resume_data;
  res[0] = g_hyp_tzCommData.session_list[i].sp;
  res[1] = g_hyp_tzCommData.resume_addr;

  g_hyp_tzCommData.cur_int_session_ind--;
  cur_int_session_num--;

  //
  // Move the last session into the freed slot.
  //
  if (cur_int_session_num != 0) {
    g_hyp_tzCommData.session_list[i].smc_id      = g_hyp_tzCommData.session_list[cur_int_session_num].smc_id;
    g_hyp_tzCommData.session_list[i].resume_data = g_hyp_tzCommData.session_list[cur_int_session_num].resume_data;
    g_hyp_tzCommData.session_list[i].sp          = g_hyp_tzCommData.session_list[cur_int_session_num].sp;
    g_hyp_tzCommData.session_list[i].sid         = g_hyp_tzCommData.session_list[cur_int_session_num].sid;
    g_hyp_tzCommData.session_list[i].sp_id       = g_hyp_tzCommData.session_list[cur_int_session_num].sp_id;
  }

  g_hyp_tzCommData.session_list[cur_int_session_num].sp_id       = 0;
  g_hyp_tzCommData.session_list[cur_int_session_num].smc_id      = 0;
  g_hyp_tzCommData.session_list[cur_int_session_num].sp          = 0;
  g_hyp_tzCommData.session_list[cur_int_session_num].resume_data = NULL;
  g_hyp_tzCommData.session_list[cur_int_session_num].sid         = 0;

  return (uint64)param;
}

/**
  Appends an entry to the dynamic stack usage ring.

  Original: 0x8571770c. Also inlined into hyp_get_dynamic_stack,
  hyp_return_dynamic_stack and hyp_free_dynamic_stack in stock.
**/
__attribute__ ((always_inline))
void
hyp_track_dynamic_stack_usage (
  uint64                 cpuid,
  uint8                  stackid,
  stack_usage_operation  operation,
  uint64                 sp
  )
{
  hyp_dynamic_stack_usage_log[hyp_dynamic_stack_usage_log_idx].cpuid     = (uint8)cpuid;
  hyp_dynamic_stack_usage_log[hyp_dynamic_stack_usage_log_idx].stackid   = stackid;
  hyp_dynamic_stack_usage_log[hyp_dynamic_stack_usage_log_idx].operation = operation;
  hyp_dynamic_stack_usage_log[hyp_dynamic_stack_usage_log_idx].sp        = sp;

  if (hyp_dynamic_stack_usage_log_idx > HYP_STACK_LOG_LAST_INDEX) {
    hyp_dynamic_stack_usage_log_idx = 0;
  } else {
    hyp_dynamic_stack_usage_log_idx++;
  }
}

/**
  Allocates a dynamic SMC stack for a CPU.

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
  uint32  stack_id;

  for (stack_id = 0; stack_id < HYP_DYNAMIC_STACK_COUNT; stack_id++) {
    if (g_hyp_tzCommData.dynamic_stack_usage[stack_id] != HYP_DYNAMIC_STACK_IN_USE) {
      break;
    }
  }

  if (stack_id == HYP_DYNAMIC_STACK_COUNT) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to allocate dynamic stack for CPU %d", cpu_id);
    return sp_base;
  }

  g_hyp_tzCommData.dynamic_stack_usage[stack_id] = HYP_DYNAMIC_STACK_IN_USE;
  g_hyp_tzCommData.dynamic_sp_id[cpu_id]         = stack_id;

  sp_base -= stack_id << HYP_DYNAMIC_STACK_SHIFT;

  hyp_track_dynamic_stack_usage (cpu_id, stack_id, ALLOC, sp_base);

  return sp_base;
}

/**
  Returns the saved percore stack pointer of a CPU.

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
  Returns the top of the dynamic stack currently assigned to a CPU.

  Stacks are QHYP_STACK_SIZE bytes and grow down from QHYP_LOG_AREA.

  Original: 0x85717814
**/
uint64
hyp_get_dynamic_stack_base (
  int  cpu_id
  )
{
  uint64  sp_base;
  uint32  stack_id;

  stack_id = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
  sp_base  = (uint64)hyp_log_area - ((uint64)stack_id << HYP_DYNAMIC_STACK_SHIFT);

  return sp_base;
}

/**
  Returns the interrupted-session ID recorded for a CPU.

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
  Returns TRUE if the CPU currently runs on a dynamic stack.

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
  Releases the dynamic stack a CPU runs on and switches back to its percore
  stack. As in stock, inconsistencies are only logged.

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
  uint32  ind;
  uint32  stack_id;

  ind = (sp_base - sp) >> HYP_DYNAMIC_STACK_SHIFT;

  hyp_tzComm_acquire_DataLock ();

  stack_id = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
  if (stack_id != ind) {
    HYP_LOGN (HYP_LOG_FATAL, "Stack free: stack id mismatch error for cpu %x", cpu_id);
  }

  if (stack_id >= HYP_DYNAMIC_STACK_COUNT) {
    HYP_LOGN (HYP_LOG_FATAL, "Stack ID is non-existent");
  }

  if (g_hyp_tzCommData.dynamic_stack_usage[stack_id] == HYP_DYNAMIC_STACK_IN_USE) {
    g_hyp_tzCommData.dynamic_stack_usage[stack_id] = 0;
  } else {
    HYP_LOGN (HYP_LOG_FATAL, "Attempted to release a free dynamic stack with id %d", stack_id);
  }

  g_hyp_tzCommData.dynamic_sp_id[cpu_id] = HYP_NO_DYNAMIC_STACK;
  hyp_track_dynamic_stack_usage (cpu_id, stack_id, RETURN, 0);

  hyp_tzComm_release_DataLock ();

  return g_hyp_tzCommData.percore_stg[cpu_id].sp_percore;
}

/**
  Frees the dynamic stack assigned to a CPU, if any.

  Original: 0x85717978
**/
void
hyp_free_dynamic_stack (
  uint64  cpu_id
  )
{
  uint32  stack_id;

  hyp_tzComm_acquire_DataLock ();

  stack_id = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
  if (stack_id == HYP_NO_DYNAMIC_STACK) {
    hyp_tzComm_release_DataLock ();
    return;
  }

  /* As in stock, this bound is one past the last stack. */
  if (stack_id >= HYP_DYNAMIC_STACK_COUNT + 1) {
    HYP_LOGN (HYP_LOG_FATAL, "Recycle stack failed for CPU %d", cpu_id);
  } else if (g_hyp_tzCommData.dynamic_stack_usage[stack_id] == HYP_DYNAMIC_STACK_IN_USE) {
    g_hyp_tzCommData.dynamic_stack_usage[stack_id] = 0;
  } else {
    HYP_LOGN (HYP_LOG_FATAL, "Attempted to recycle a free dynamic stack with id %d", stack_id);
  }

  g_hyp_tzCommData.dynamic_sp_id[cpu_id] = HYP_NO_DYNAMIC_STACK;
  hyp_track_dynamic_stack_usage (cpu_id, stack_id, FREE, 0);

  hyp_tzComm_release_DataLock ();
}

/**
  Returns 1 if an SMC is the resume of a known interrupted session.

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
  int  i;

  if (smc_id != TZ_SMC_RESUME_ID) {
    return 0;
  }

  tz_smc_interrupted_count++;

  for (i = 0; i < g_hyp_tzCommData.cur_int_session_ind; i++) {
    if (g_hyp_tzCommData.session_list[i].sid == session_id) {
      return 1;
    }
  }

  return 0;
}

#if !QHYP_SDM855

/**
  Records the EL1 stack pointer of a CPU. As in stock, an out-of-range
  cpu_id is only logged.

  Original: 0x85717ac4. Also inlined into hyp_smc_set_ctx_sp in stock.
**/
__attribute__ ((always_inline))
void
hyp_smc_set_el1_spinfo (
  uint64  cpu_id,
  uint64  sp_percore
  )
{
  if (cpu_id >= HYP_MAX_CPUS) {
    HYP_LOGN (HYP_LOG_FATAL, "Parameter cpu_id out of boundary.");
  }

  g_hyp_el1_spInfo.percore_sp_stg[cpu_id] = sp_percore;
}

#endif

/**
  Records a CPU's SMC context, percore stack and interrupt return handler.
  As in stock, an out-of-range cpu_id is only logged (on SDM1000 twice, the
  second time by hyp_smc_set_el1_spinfo).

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
  if (cpu_id >= HYP_MAX_CPUS) {
    HYP_LOGN (HYP_LOG_FATAL, "Parameter cpu_id out of boundary.");
  }

  g_hyp_tzCommData.percore_stg[cpu_id].ctx_p       = ctx_p;
  g_hyp_tzCommData.percore_stg[cpu_id].sp_percore  = sp_percore;
  g_hyp_tzCommData.percore_stg[cpu_id].int_handler = int_handler;

 #if !QHYP_SDM855
  hyp_smc_set_el1_spinfo (cpu_id, sp_percore);
 #endif
}

/**
  Returns 1 if an SMC takes TZ locks and must use the interruptible path.

  Fast calls (function number 0xFFxx) and the IDs listed in
  hyp_nonlocking_smcid[] are non-locking.

  Original: 0x85717bb0
**/
uint64
hyp_isLockSyscall (
  uint64  smc_id
  )
{
  int  i;

  if ((smc_id & TZ_SMC_FAST_CALL_MASK) == TZ_SMC_FAST_CALL_MASK) {
    return 0;
  }

  for (i = 0; hyp_nonlocking_smcid[i] != 0; i++) {
    if ((smc_id & TZ_SMC_ID_MASK) == hyp_nonlocking_smcid[i]) {
      return 0;
    }
  }

  return 1;
}

/**
  Issues an SMC to TZ on behalf of HLOS or the hypervisor.

  Lock syscalls go through the interruptible path: param[] is laid out for
  hyp_tzComm_interruptible_call (Asm/QhypEntry.S), which keeps its stack
  frame alive when TZ returns "interrupted" so the call can be resumed by
  hyp_tzComm_resume.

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
  el2_reg_t  param[10];
  uint64     lock_flag;
  uint64     cpu_id;
  uint64     retval;
  uint64     session_ind;
  uint64     hyp_session_id;

  if (tracker == NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "Bad input arg: msg tracker cannot be NULL\n");
  }

  lock_flag = hyp_isLockSyscall (smc_id);
  cpu_id    = (int)hyp_current_cpu ();

  if (lock_flag) {
    hyp_mutex_lock ((uint32 *)&hyp_tzComm_call_mx.lock);

    param[0] = (el2_reg_t)tracker;
    param[1] = x1;
    param[2] = x2;
    param[3] = x3;
    param[4] = x4;
    param[5] = x5;
    param[6] = x6;
    param[7] = (el2_reg_t)rsp;

    global_param_resume_data                         = param;
    g_hyp_tzCommData.percore_stg[cpu_id].resume_data = param;

    hyp_msg_tracker_set_interrupted_context (tracker);

    retval = hyp_tzComm_interruptible_call (param, &dynamic_sp);
    cpu_id = (int)hyp_current_cpu ();

    if (retval == TZ_SMC_INTERRUPTED) {
      //
      // TZ was interrupted: record the session so that it can be resumed.
      //
      if (g_hyp_tzCommData.executing_id[cpu_id] == 0) {
        g_hyp_tzCommData.executing_id[cpu_id] = smc_id;
      }

      hyp_tzComm_acquire_DataLock ();

      hyp_session_id                        = hyp_smc_uni_sid++;
      g_hyp_tzCommData.int_smc_id           = g_hyp_tzCommData.executing_id[cpu_id];
      g_hyp_tzCommData.executing_id[cpu_id] = 0;

      session_ind = g_hyp_tzCommData.cur_int_session_ind;
      if (session_ind != 0) {
        HYP_LOGN (HYP_LOG_FATAL, "Interrupt session exceeds maximum support.\n");
      }

      *global_param_resume_data = (el2_reg_t)hyp_msg_tracker_get_interrupted_context ();

      g_hyp_tzCommData.percore_stg[cpu_id].sid               = hyp_session_id;
      g_hyp_tzCommData.session_list[session_ind].sid         = hyp_session_id;
      g_hyp_tzCommData.session_list[session_ind].sp          = dynamic_sp;
      g_hyp_tzCommData.percore_stg[cpu_id].dynamic_sp        = dynamic_sp;
      g_hyp_tzCommData.session_list[session_ind].resume_data = global_param_resume_data;
      g_hyp_tzCommData.session_list[session_ind].sp_id       = g_hyp_tzCommData.dynamic_sp_id[cpu_id];
      g_hyp_tzCommData.cur_int_session_ind++;

      g_hyp_tzCommData.percore_stg[cpu_id].ctx_p->in.func_id = TZ_SMC_RESUME_ID;
      g_hyp_tzCommData.dynamic_sp_id[cpu_id]                 = HYP_NO_DYNAMIC_STACK;

      hyp_tzComm_release_DataLock ();

      //
      // Does not return: continues in hyp_smc64_interrupt_func.
      //
      smc_interrupted_return_to_assembly (
        g_hyp_tzCommData.percore_stg[cpu_id].int_handler,
        (uint64)g_hyp_tzCommData.percore_stg[cpu_id].ctx_p,
        (uint64)&g_hyp_tzCommData.percore_stg[cpu_id].ctx_p->in
        );
    } else {
      g_hyp_tzCommData.percore_stg[cpu_id].sid = 0;
    }

    hyp_mutex_unlock ((uint32 *)&hyp_tzComm_call_mx.lock);
  } else {
    retval = hyp_tzComm_non_interruptible_call (tracker, x1, x2, x3, x4, x5, x6, rsp);
  }

  if (g_hyp_tzCommData.executing_id[cpu_id] == smc_id) {
    g_hyp_tzCommData.executing_id[cpu_id] = 0;
  }

  return retval;
}

/**
  Builds and issues an SMC to TZ from variadic arguments.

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
  uint64             param[4]         = { 0 };
  uint64             extra_params[10] = { 0 };
  int                ret_val;
  uint32             num_args;
  uint32             i;
  hyp_smc_rsp_t      *rsp;
  hyp_msg_tracker_t  *tracker;
  uint64             id;
  boolean            rsp_req;
  va_list            list_ptr;

  num_args = param_type & HYP_SMC_PARAM_COUNT_MASK;

  id = smc_id | ((uint32)(smc_aarch == 1) << 30) | ((uint32)(smc_type == 1) << 31);

  rsp_req     = (param_type & HYP_SMC_PARAM_RSP) ? TRUE : FALSE;
  param_type &= ~HYP_SMC_PARAM_RSP;

  va_start (list_ptr, smc_type);

  for (i = 0; i < num_args; i++) {
    if ((num_args == 4) || (i < 3)) {
      param[i] = va_arg (list_ptr, uint64);
    } else {
      extra_params[i - 3] = va_arg (list_ptr, uint64);
    }
  }

  if (rsp_req) {
    rsp = va_arg (list_ptr, hyp_smc_rsp_t *);
  } else {
    rsp = NULL;
  }

  va_end (list_ptr);

  if (num_args >= 5) {
    cache_d_clean_and_inval_region ((v_addr_t)extra_params, sizeof (extra_params));
    param[3] = (uint64)extra_params;
  }

  tracker = hyp_msg_tracker_get_from_current_cpu_context ((hyp_msg_id_t)id);
  if (tracker == NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "Can't create hyp originated msg tracker.\n");
  }

  if (avmid != HYP_SMC_DEFAULT_AVMID) {
    hyp_msg_tracker_set_avmid (tracker, avmid);
  }

  ret_val = hyp_tzComm_wrapper ((uint32)id, param_type, param[0], param[1], param[2], param[3], 0, tracker, rsp);

  return ret_val;
}
