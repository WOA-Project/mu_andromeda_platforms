/** @file
  QHYP port of core/kernel/hypervisor/src/components/policy_manager/hyp_mdm_policy.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static hyp_msg_tracker_t  g_hyp_per_cpu_msg_trackers[8];
static hyp_msg_tracker_t  g_hyp_interrupted_tracker;

/* 0x858a3408 HYP_ZI */
static hyp_msg_tracker_t  g_hyp_per_cpu_msg_trackers[8];

/* 0x858a34c8 HYP_ZI */
static hyp_msg_tracker_t  g_hyp_interrupted_tracker;

//
// Code
//

// Original: 0x85718d68
uint32
convert_msg_id_to_routing_policy (
  uint32               msg_id,
  hyp_syscall_entry_t  *syscall_ref
  )
{
  uint32  ret;

  if ((msg_id & 0xFF00) == 0x100) {
    ret = 3;
  } else {
    ret = 1;
  }

  if (syscall_ref) {
    return ret;
  } else {
    return 0;
  }
}

// Original: 0x85718d84
struct hyp_msg_tracker_s *
hyp_msg_tracker_create (
  uint32               msg_id,
  hyp_syscall_entry_t  *syscall_ref
  )
{
  int64              cpu;
  hyp_msg_tracker_s  *result;
  int                value;
  uint32             value2;
  uint32             policy2;
  hyp_msg_tracker_t  *p;
  int                avmid2;

  cpu    = (uint8)hyp_current_cpu ();
  result = &g_hyp_per_cpu_msg_trackers[(uint32)cpu];
  if ((msg_id & 0xFF00) == 0x100) {
    value = 3;
  } else {
    value = 1;
  }

  result->syscall_ref = syscall_ref;
  value2              = msg_id & 0x3F000000;
  if (syscall_ref) {
    policy2 = value;
  } else {
    policy2 = 0;
  }

  result->state  = MSG_STATE_INIT;
  result->policy = policy2;
  if ((value2 != 838860800) || ((msg_id & 0xFF00) == 0x100)) {
    p = &g_hyp_per_cpu_msg_trackers[cpu];
    if (value2 == 838860800) {
      avmid2 = 3;
    } else {
      avmid2 = 0;
    }

    p->avmid = avmid2;
  }

  result->msg_id = msg_id;
  return result;
}

// Original: 0x85718e10
struct hyp_msg_tracker_s *
hyp_msg_tracker_get_from_current_cpu_context (
  hyp_msg_id_t  id
  )
{
  uint8              cpu_id;
  hyp_msg_tracker_s  *result;

  cpu_id = hyp_current_cpu ();
  if ((cpu_id & 0xF8u) > 7) {
    return 0;
  }

  result = &g_hyp_per_cpu_msg_trackers[cpu_id];
  if ((result->state == MSG_STATE_NULL) || (result->msg_id != id)) {
    return hyp_msg_tracker_create (id, 0);
  }

  return result;
}

// Original: 0x85718e80
hyp_msg_tracker_t *
hyp_msg_tracker_get_interrupted_context (
  void
  )
{
  return &g_hyp_interrupted_tracker;
}

// Original: 0x85718e8c
void
hyp_msg_tracker_set_interrupted_context (
  hyp_msg_tracker_t  *tracker
  )
{
  if (tracker) {
    memscpy (&g_hyp_interrupted_tracker, 0x18u, tracker, 0x18u);
  } else {
    hyp_log (4u, "NULL input msg_tracker ");
  }
}

// Original: 0x85718ebc
hyp_msg_routing_t
hyp_msg_tracker_get_routing (
  struct hyp_msg_tracker_s  *tracker
  )
{
  hyp_msg_routing_t  ret;

  if (tracker) {
    return tracker->policy;
  }

  ret = MSG_ROUTE_TO_NULL;
  hyp_log (4u, "NULL input msg_tracker ");
  return ret;
}

// Original: 0x85718ef8
uint32
hyp_msg_tracker_get_smc_id (
  struct hyp_msg_tracker_s  *tracker
  )
{
  if (tracker) {
    return tracker->msg_id;
  }

  hyp_log (4u, "NULL input msg_tracker ");
  return -1;
}

// Original: 0x85718f2c
uint32
hyp_msg_tracker_get_avmid (
  hyp_msg_tracker_t  *tracker
  )
{
  if (tracker) {
    return tracker->avmid;
  }

  hyp_log (4u, "NULL input msg_tracker ");
  return -1;
}

// Original: 0x85718f5c
void
hyp_msg_tracker_set_avmid (
  hyp_msg_tracker_t  *tracker,
  uint32             avmid
  )
{
  if (tracker) {
    tracker->avmid = avmid;
  } else {
    hyp_log (4u, "NULL input msg_tracker ");
  }
}

// Original: 0x85718f78
uint32
hyp_msg_tracker_get_interrupted_smc_id (
  void
  )
{
  return g_hyp_interrupted_tracker.msg_id;
}
