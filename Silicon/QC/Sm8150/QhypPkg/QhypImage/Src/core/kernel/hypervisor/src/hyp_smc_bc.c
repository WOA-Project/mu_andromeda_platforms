/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_bc.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_mode_switch;
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_set_boot_addr;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_handle_tlb_fault;
static uint64               hlos_warm_start_addr[8];
static uint64               hlos_cold_start_addr[8];
static uint64               psci_context_id[8];
static uint64               hlos_in_aarch64[8];

/* 0x85759478 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_mode_switch = { .smc_id = 0x200010f, .param_id = 0x12, .flags = 0x80000000, .func = smc_mode_switch };

/* 0x85759490 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_set_boot_addr = { .smc_id = 0x2000111, .param_id = 6, .func = smc_set_boot_addr };

/* 0x857594a8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_handle_tlb_fault = { .smc_id = 0x2000c1f, .param_id = 1, .func = hyp_handle_tlb_fault };

/* 0x85774b14 HYP_RW */
uint32  hyp_el1_tlb_conflict_counter;

/* 0x858a2f08 HYP_ZI */
static uint64  hlos_warm_start_addr[8];

/* 0x858a2f48 HYP_ZI */
static uint64  hlos_cold_start_addr[8];

/* 0x858a2f88 HYP_ZI */
static uint64  psci_context_id[8];

/* 0x858a2fc8 HYP_ZI */
static uint64  hlos_in_aarch64[8];

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858a300a */
char  first_cpuon_flag;

/* 0x858a3009 */
char  first_suspend_flag;

extern uint8  hyp_cpu_boot_state[8];

/* 0x858a3008 */
char  hyp_set_hlos_in_aarch64_coldBootDone;

//
// Code
//

/**
  Syscall raised after a TLB conflict abort: count it and invalidate the TLBs.

  Original: 0x85716e54
**/
uint64
hyp_handle_tlb_fault (
  uint64  address
  )
{
  ++hyp_el1_tlb_conflict_counter;
  hyp_perform_tlb_inval ();
  return 0;
}

/**
  Return the HLOS entry point recorded for a CPU.

  The warm start address is used once the core has booted, the cold start
  address before that. Hangs on an invalid CPU number.

  Original: 0x85716e7c
**/
uint64
hyp_get_boot_addr (
  uint32  cpu_num,
  int     core_has_booted
  )
{
  uint64  *table;

  if (cpu_num >= 8) {
    while (1) {
    }
  }

  table = hlos_warm_start_addr;
  if (!core_has_booted) {
    table = hlos_cold_start_addr;
  }

  return table[cpu_num];
}

/**
  Return the PSCI context ID HLOS passed for a CPU.

  Original: 0x85716ea8
**/
uint64
hyp_get_boot_context_id (
  uint32  cpu_num
  )
{
  if (cpu_num >= 8) {
    hyp_log (4u, "cpu num error");
  }

  return psci_context_id[cpu_num];
}

/**
  Return 2 if HLOS runs AArch64 on a CPU, 1 for AArch32.

  Hangs on an invalid CPU number.

  Original: 0x85716ee8
**/
uint32
hyp_get_execution_mode (
  uint32  cpu_num
  )
{
  if (cpu_num >= 8) {
    while (1) {
    }
  }

  if (hlos_in_aarch64[cpu_num]) {
    return 2;
  } else {
    return 1;
  }
}

/**
  Record the HLOS execution state on cold boot (first call only).

  Original: 0x85716f10
**/
void
hyp_set_hlos_in_aarch64 (
  uint32  cpu_num,
  uint32  mode
  )
{
  if ((hyp_set_hlos_in_aarch64_coldBootDone & 1) == 0) {
    hyp_set_hlos_in_aarch64_coldBootDone = 1;
    hlos_in_aarch64[cpu_num]             = mode == 2;
  }
}

/**
  Legacy execution mode switch syscall: not supported.

  @retval 0x80000001  Bad boot info size.
  @retval -3          Otherwise.

  Original: 0x85716f3c
**/
uint64
smc_mode_switch (
  hlos_boot_params_t  *hlos_boot_info,
  uint32              hlos_boot_info_sz,
  hyp_smc_rsp_t       *rsp
  )
{
  if (hlos_boot_info_sz != 80) {
    return -2147483647;
  }

  hyp_current_cpu ();
  return -3;
}

/**
  Legacy "set boot address" syscall.

  Each mask selects affinity levels; every selected (cluster, cpu) pair with
  cluster <= 1 and cpu <= 3 maps to linear CPU cluster * 4 + cpu.
  Flags: bit 0 = HLOS is AArch64, bit 1 = set the cold boot address,
  bit 2 = set the warm boot address (of all CPUs).

  @return 0, or 0xFFFFFFFE for bad arguments.

  Original: 0x85716f64
**/
uint64
smc_set_boot_addr (
  el2_reg_t  boot_addr,
  el2_reg_t  cpu_mask,
  el2_reg_t  cluster_mask,
  el2_reg_t  aff2_mask,
  el2_reg_t  aff3_mask,
  el2_reg_t  flags
  )
{
  uint64  ret;
  char    aff3;
  char    aff2;
  int     aff2_left;
  uint32  cluster_base;
  uint32  cluster;
  int     cluster_left;
  int     cluster_bit;
  uint32  cpu;
  uint32  cpu_index;
  int     cpu_left;
  int     cpu_bit;
  int64   i;
  uint64  *warm_addr;

  if ((flags & 6) == 0) {
    return 4294967294LL;
  }

  ret = 4294967294LL;
  if ((_DWORD)cpu_mask && (_DWORD)cluster_mask && (_DWORD)aff2_mask && (_DWORD)aff3_mask) {
    aff3 = 0;
    while (((1 << aff3) & (uint32)aff3_mask) == 0) {
NextAff3:
      ret          = 0;
      LODWORD (aff3_mask) = aff3_mask & ~(1 << aff3++);
      if (!(_DWORD)aff3_mask) {
        return ret;
      }
    }

    aff2 = 0;
    aff2_left      = aff2_mask;
    while (((1 << aff2) & aff2_left) == 0) {
NextAff2:
      aff2_left &= ~(1 << aff2++);
      if (!aff2_left) {
        goto NextAff3;
      }
    }

    cluster_base = 0;
    cluster = 0;
    cluster_left = cluster_mask;
    while (1) {
      cluster_bit = 1 << cluster;
      if (((1 << cluster) & cluster_left) != 0) {
        break;
      }

NextCluster:
      ++cluster;
      cluster_left &= ~cluster_bit;
      cluster_base += 4;
      if (!cluster_left) {
        goto NextAff2;
      }
    }

    cpu = 0;
    cpu_index = cluster_base;
    cpu_left = cpu_mask;
    while (1) {
      cpu_bit = 1 << cpu;
      if (((1 << cpu) & cpu_left) != 0) {
        break;
      }

      ++cpu;
      cpu_left &= ~cpu_bit;
      ++cpu_index;
      if (!cpu_left) {
        goto NextCluster;
      }
    }

    ret = 0;
    if ((cluster <= 1) && (cpu <= 3) && (cpu_index < 8)) {
      if ((flags & 2) != 0) {
        hlos_cold_start_addr[cpu_index] = (uint32)boot_addr;
      }

      if ((flags & 4) != 0) {
        i           = 0;
        warm_addr = hlos_warm_start_addr;
        do {
          ++i;
          *warm_addr++ = (uint32)boot_addr;
        } while (i != 8);
      }

      ret = 0;
      if ((flags & 1) != 0) {
        hlos_in_aarch64[cpu_index] = 1;
      }
    }
  }

  return ret;
}

/**
  PSCI CPU_SUSPEND.

  Records HLOS's resume address, context ID and execution state for the CPU,
  then forwards the call to TZ with the hypervisor's own resume entry:
  hyp_leave_cpuoff once the CPU has booted, hyp_main otherwise.

  Original: 0x857170a4
**/
uint64
hyp_psci_cpu_suspend (
  uint32             smc_id,
  uint64             power_state,
  uint64             entry_point_address,
  uint64             context_id,
  hyp_msg_tracker_t  *tracker
  )
{
  int64   cpu_id;
  char    suspend_logged;
  uint64  uptime_usecs;
  uint64  el1_is_aarch64;
  uint64  hyp_entry;

  cpu_id                       = (int)hyp_current_cpu ();
  hlos_warm_start_addr[cpu_id] = entry_point_address;
  suspend_logged          = first_suspend_flag;
  hlos_cold_start_addr[cpu_id] = entry_point_address;
  psci_context_id[cpu_id]      = context_id;
  if ((suspend_logged & 1) == 0) {
    first_suspend_flag = 1;
    uptime_usecs       = hyp_get_uptime_usecs ();
    hyp_log (3u, "first suspend time: %lu", uptime_usecs);
  }

  el1_is_aarch64 = (get_hcr_el2 () >> 31) & 1;
  if (hyp_cpu_boot_state[cpu_id] == 1) {
    hyp_entry = (uint32)hyp_leave_cpuoff;
  } else {
    hyp_entry = (uint64)(uintptr_t)hyp_main & 0xFFFFFFFF; // Stock: Image$$HYP_CODE_1$$Base (== hyp_main)
  }

  hlos_in_aarch64[cpu_id] = el1_is_aarch64;
  return hyp_tzComm_wrapper (smc_id, power_state, hyp_entry, context_id, 0, 0, 0, tracker, 0);
}

/**
  PSCI CPU_DEFAULT_SUSPEND; same bookkeeping as hyp_psci_cpu_suspend.

  Original: 0x857171a4
**/
uint64
hyp_psci_cpu_default_suspend (
  uint32             smc_id,
  uint64             entry_point_address,
  uint64             context_id,
  hyp_msg_tracker_t  *tracker
  )
{
  int     cpu;
  uint64  hcr_el2;
  char    suspend_logged;
  int     boot_state;
  uint64  uptime_usecs;
  uint64  hyp_entry;

  cpu                       = hyp_current_cpu ();
  hlos_warm_start_addr[cpu] = entry_point_address;
  hlos_cold_start_addr[cpu] = entry_point_address;
  psci_context_id[cpu]      = context_id;
  hcr_el2                   = get_hcr_el2 ();
  suspend_logged       = first_suspend_flag;
  boot_state                     = hyp_cpu_boot_state[cpu];
  hlos_in_aarch64[cpu]      = (hcr_el2 >> 31) & 1;
  if ((suspend_logged & 1) == 0) {
    first_suspend_flag = 1;
    uptime_usecs       = hyp_get_uptime_usecs ();
    hyp_log (3u, "first default_suspend time: %lu", uptime_usecs);
  }

  if (boot_state == 1) {
    hyp_entry = (uint32)hyp_leave_cpuoff;
  } else {
    hyp_entry = (uint64)(uintptr_t)hyp_main & 0xFFFFFFFF; // Stock: Image$$HYP_CODE_1$$Base (== hyp_main)
  }

  return hyp_tzComm_wrapper (smc_id, hyp_entry, context_id, 0, 0, 0, 0, tracker, 0);
}

/**
  Linear CPU number from an MPIDR value (Aff0 | Aff1).

  Original: 0x857172a0
**/
uint64
convert_mpidr_to_cpu_id (
  uint64  mpidr
  )
{
  return (uint8)(mpidr | BYTE1 (mpidr));
}

/**
  PSCI_FEATURES: PSCI_VERSION is reported here, everything else by TZ.

  Original: 0x857172ac
**/
uint64
hyp_psci_features (
  uint32             smc_id,
  uint32             func_id,
  hyp_msg_tracker_t  *tracker
  )
{
  if (func_id == 0x80000000) {
    return 0;
  } else {
    return hyp_tzComm_wrapper (smc_id, func_id, 0, 0, 0, 0, 0, tracker, 0);
  }
}

/**
  PSCI CPU_ON.

  Records HLOS's entry point, context ID and execution state for the target
  CPU, then asks TZ to power it on at the hypervisor's own entry point.

  @retval 1  Invalid target CPU.

  Original: 0x85717300
**/
uint64
hyp_psci_cpu_on (
  uint32             smc_id,
  uint64             target_cpu,
  uint64             entry_point_address,
  uint64             context_id,
  hyp_msg_tracker_t  *tracker
  )
{
  uint64  cpu_id;
  int     boot_state;
  uint64  uptime_usecs;
  uint64  hyp_entry;

  cpu_id = (uint8)(target_cpu | BYTE1 (target_cpu));
  if (cpu_id > 7) {
    return 1;
  }

  hlos_warm_start_addr[cpu_id] = entry_point_address;
  hlos_cold_start_addr[cpu_id] = entry_point_address;
  hlos_in_aarch64[cpu_id]      = (get_hcr_el2 () >> 31) & 1;
  psci_context_id[cpu_id]      = context_id;
  hyp_clear_warmboot_marker (cpu_id);
  boot_state = hyp_cpu_boot_state[cpu_id];
  if ((first_cpuon_flag & 1) == 0) {
    first_cpuon_flag = 1;
    uptime_usecs     = hyp_get_uptime_usecs ();
    hyp_log (3u, "first psci cpuon time: %lu", uptime_usecs);
  }

  if (boot_state == 1) {
    hyp_entry = (uint32)hyp_leave_cpuoff;
  } else {
    hyp_entry = (uint64)(uintptr_t)hyp_main & 0xFFFFFFFF; // Stock: Image$$HYP_CODE_1$$Base (== hyp_main)
  }

  return hyp_tzComm_wrapper (smc_id, target_cpu, hyp_entry, context_id, 0, 0, 0, tracker, 0);
}

/**
  Vendor power WFI call: not supported (-1).

  Original: 0x85717414
**/
uint64
hyp_psci_power_wfi (
  uint32  smc_id
  )
{
  return -1;
}

/**
  PSCI_VERSION.

  Original: 0x8571741c
**/
uint64
hyp_psci_get_version (
  void
  )
{
  return hyp_psci_version;
}
