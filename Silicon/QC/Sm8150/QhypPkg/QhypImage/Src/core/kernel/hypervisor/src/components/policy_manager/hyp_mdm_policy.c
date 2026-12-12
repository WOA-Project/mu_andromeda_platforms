/** @file
  QHYP port of core/kernel/hypervisor/src/components/policy_manager/hyp_mdm_policy.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMC message trackers: one per CPU, recording the routing policy and the
  calling VM of the message being handled, plus a copy of the tracker of an
  interrupted message.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define HYP_LOG_ERROR  4u

#define HYP_MSG_TRACKER_CPUS  8u

#define HYP_SMC_OWNER_MASK      0x3F000000u
#define HYP_SMC_OWNER_TZ_APPS   0x32000000u /* owner 50 */
#define HYP_SMC_SVC_MASK        0x0000FF00u
#define HYP_SMC_SVC_APP_MGR     0x00000100u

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

/**
  Returns the routing policy of msg_id: app manager services go to the app
  manager, everything else is handled locally. Unknown SMCs (no syscall
  entry) go to TZ.

  Original: 0x85718d68. Also inlined into hyp_msg_tracker_create in stock.
**/
__attribute__ ((always_inline))
uint32
convert_msg_id_to_routing_policy (
  uint32               msg_id,
  hyp_syscall_entry_t  *syscall_ref
  )
{
  uint32  ret;

  if ((msg_id & HYP_SMC_SVC_MASK) == HYP_SMC_SVC_APP_MGR) {
    ret = MSG_ROUTE_TO_APP_MGR;
  } else {
    ret = MSG_ROUTE_TO_LOCAL;
  }

  if (syscall_ref == NULL) {
    ret = MSG_ROUTE_TO_TZ;
  }

  return ret;
}

/**
  (Re)initializes the tracker of the current CPU for msg_id.

  Original: 0x85718d84
**/
struct hyp_msg_tracker_s *
hyp_msg_tracker_create (
  uint32               msg_id,
  hyp_syscall_entry_t  *syscall_ref
  )
{
  hyp_msg_tracker_t  *p;
  uint8              cpu_id;

  cpu_id = (uint8)hyp_current_cpu ();
  p      = &g_hyp_per_cpu_msg_trackers[cpu_id];

  p->state       = MSG_STATE_INIT;
  p->policy      = convert_msg_id_to_routing_policy (msg_id, syscall_ref);
  p->syscall_ref = syscall_ref;

  if ((msg_id & HYP_SMC_OWNER_MASK) == HYP_SMC_OWNER_TZ_APPS) {
    if ((msg_id & HYP_SMC_SVC_MASK) == HYP_SMC_SVC_APP_MGR) {
      p->avmid = AC_VM_HLOS;
    }
  } else {
    p->avmid = AC_VM_NONE;
  }

  p->msg_id = msg_id;

  return p;
}

/**
  Returns the tracker of the current CPU, creating a fresh one when it does
  not track id.

  Original: 0x85718e10
**/
struct hyp_msg_tracker_s *
hyp_msg_tracker_get_from_current_cpu_context (
  hyp_msg_id_t  id
  )
{
  hyp_msg_tracker_t  *p;
  uint8              cpu_id;

  cpu_id = (uint8)hyp_current_cpu ();
  if (cpu_id >= HYP_MSG_TRACKER_CPUS) {
    return NULL;
  }

  p = &g_hyp_per_cpu_msg_trackers[cpu_id];
  if ((p->state == MSG_STATE_NULL) || (p->msg_id != id)) {
    return hyp_msg_tracker_create (id, NULL);
  }

  return p;
}

/**
  Returns the saved tracker of the interrupted message.

  Original: 0x85718e80
**/
hyp_msg_tracker_t *
hyp_msg_tracker_get_interrupted_context (
  void
  )
{
  return &g_hyp_interrupted_tracker;
}

/**
  Saves a copy of tracker as the interrupted message tracker.

  Original: 0x85718e8c
**/
void
hyp_msg_tracker_set_interrupted_context (
  hyp_msg_tracker_t  *tracker
  )
{
  hyp_msg_tracker_t  *p;

  if (tracker == NULL) {
    hyp_log (HYP_LOG_ERROR, "NULL input msg_tracker ");
    return;
  }

  p = &g_hyp_interrupted_tracker;
  memscpy (p, sizeof (*p), tracker, sizeof (*tracker));
}

/**
  Returns the routing policy of tracker.

  Original: 0x85718ebc
**/
hyp_msg_routing_t
hyp_msg_tracker_get_routing (
  struct hyp_msg_tracker_s  *tracker
  )
{
  if (tracker == NULL) {
    hyp_log (HYP_LOG_ERROR, "NULL input msg_tracker ");
    return MSG_ROUTE_TO_NULL;
  }

  return (hyp_msg_routing_t)tracker->policy;
}

/**
  Returns the SMC ID tracked by tracker.

  Original: 0x85718ef8
**/
uint32
hyp_msg_tracker_get_smc_id (
  struct hyp_msg_tracker_s  *tracker
  )
{
  if (tracker == NULL) {
    hyp_log (HYP_LOG_ERROR, "NULL input msg_tracker ");
    return 0xFFFFFFFFu;
  }

  return tracker->msg_id;
}

/**
  Releases tracker; trackers are static, so there is nothing to do.

  Original: 0x85718f28
**/
void
hyp_msg_tracker_delete (
  hyp_msg_tracker_t  *tracker
  )
{
}

/**
  Returns the calling VM recorded in tracker.

  Original: 0x85718f2c
**/
uint32
hyp_msg_tracker_get_avmid (
  hyp_msg_tracker_t  *tracker
  )
{
  if (tracker == NULL) {
    hyp_log (HYP_LOG_ERROR, "NULL input msg_tracker ");
    return 0xFFFFFFFFu;
  }

  return tracker->avmid;
}

/**
  Records the calling VM in tracker.

  Original: 0x85718f5c
**/
void
hyp_msg_tracker_set_avmid (
  hyp_msg_tracker_t  *tracker,
  uint32             avmid
  )
{
  if (tracker == NULL) {
    hyp_log (HYP_LOG_ERROR, "NULL input msg_tracker ");
    return;
  }

  tracker->avmid = avmid;
}

/**
  Returns the SMC ID of the interrupted message.

  Original: 0x85718f78
**/
uint32
hyp_msg_tracker_get_interrupted_smc_id (
  void
  )
{
  return g_hyp_interrupted_tracker.msg_id;
}
