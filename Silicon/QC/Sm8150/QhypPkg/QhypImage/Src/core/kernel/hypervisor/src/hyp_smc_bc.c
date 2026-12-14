/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_bc.c (SC8180X hyp.elf, TZ.XF.5.7).

  Boot and power SMCs from the lower EL: PSCI CPU_ON / CPU_SUSPEND / FEATURES
  / VERSION, boot address and AArch32/AArch64 mode switch handling, and the
  TLB conflict abort handler.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// hyp_get_execution_mode results.
//
#define HYP_EXEC_MODE_AARCH32  1u
#define HYP_EXEC_MODE_AARCH64  2u

//
// smc_mode_switch results.
//
#define HYP_MODE_SWITCH_BAD_INFO_SIZE  ((int32)0x80000001)
#define HYP_MODE_SWITCH_UNSUPPORTED    (-3)

//
// set_boot_addr flags and result.
//
#define HYP_BOOT_ADDR_FLAG_AARCH64  0x1u
#define HYP_BOOT_ADDR_FLAG_COLD     0x2u
#define HYP_BOOT_ADDR_FLAG_WARM     0x4u
#define HYP_BOOT_ADDR_BAD_ARG       ((uint32)-2)

//
// Linear CPU numbering of set_boot_addr: cluster * 4 + cpu, 2 clusters.
//
#define HYP_BOOT_ADDR_CPUS_PER_CLUSTER  4
#define HYP_BOOT_ADDR_MAX_CLUSTER       1u
#define HYP_BOOT_ADDR_MAX_CPU           3u

//
// HCR_EL2.RW: EL1 runs AArch64.
//
#define HCR_EL2_RW_SHIFT  31

//
// hyp_cpu_boot_state value of a CPU that has already booted.
//
#define HYP_CPU_BOOTED  1u

#define PSCI_VERSION_FUNC_ID    0x80000000u
#define PSCI_SUCCESS            0
#define HYP_PSCI_CPU_ON_BAD_ID  1

//
// Data
//

/* 0x85759478 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_mode_switch = { .smc_id = 0x200010f, .param_id = 0x12, .flags = 0x80000000, .func = smc_mode_switch };

/* 0x85759490 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_set_boot_addr = { .smc_id = 0x2000111, .param_id = 6, .func = smc_set_boot_addr };

/* 0x857594a8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_handle_tlb_fault = { .smc_id = 0x2000c1f, .param_id = 1, .func = hyp_handle_tlb_fault };

/* 0x858a2f88 HYP_ZI */
static uint64  psci_context_id[8];

/* 0x85774b14 HYP_RW */
uint32  hyp_el1_tlb_conflict_counter;

/* 0x858a2f08 HYP_ZI */
static uint64  hlos_warm_start_addr[8];

/* 0x858a2f48 HYP_ZI */
static uint64  hlos_cold_start_addr[8];

/* 0x858a2fc8 HYP_ZI */
static uint64  hlos_in_aarch64[8];

/* 0x858a3009 HYP_ZI */
static _Bool  first_suspend_flag;

/* 0x858a300a HYP_ZI */
static _Bool  first_cpuon_flag;

//
// Defined in hyp_image_manager.c (0x8575a000, start of HYP_RW).
//
extern uint8  hyp_cpu_boot_state[8];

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
  hyp_el1_tlb_conflict_counter++;
  hyp_perform_tlb_inval ();

  return 0;
}

/**
  Return the HLOS entry point recorded for a CPU: the warm start address once
  the core has booted, the cold start address before that. Hangs on an
  invalid CPU number.

  Original: 0x85716e7c
**/
uint64
hyp_get_boot_addr (
  uint32  cpu_num,
  int     core_has_booted
  )
{
  if (cpu_num >= 8) {
    while (1) {
    }
  }

  if (core_has_booted) {
    return hlos_warm_start_addr[cpu_num];
  }

  return hlos_cold_start_addr[cpu_num];
}

/**
  Return the PSCI context ID HLOS passed for a CPU. As in stock, an invalid
  CPU number is only logged.

  Original: 0x85716ea8
**/
uint64
hyp_get_boot_context_id (
  uint32  cpu_num
  )
{
  if (cpu_num >= 8) {
    HYP_LOGN (HYP_LOG_FATAL, "cpu num error");
  }

  return psci_context_id[cpu_num];
}

/**
  Return the HLOS execution state of a CPU. Hangs on an invalid CPU number.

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

  return hlos_in_aarch64[cpu_num] ? HYP_EXEC_MODE_AARCH64 : HYP_EXEC_MODE_AARCH32;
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
  static uint32  coldBootDone = 0;

  if (!coldBootDone) {
    coldBootDone             = 1;
    hlos_in_aarch64[cpu_num] = (mode == HYP_EXEC_MODE_AARCH64);
  }
}

/**
  Legacy execution mode switch syscall. Everything past the boot info size
  check is compiled out in stock: it always fails.

  @retval 0xFFFFFFFF80000001  Bad boot info size.
  @retval -3                  Otherwise.

  Original: 0x85716f3c
**/
uint64
smc_mode_switch (
  hlos_boot_params_t  *hlos_boot_info,
  uint32              hlos_boot_info_sz,
  hyp_smc_rsp_t       *rsp
  )
{
  if (hlos_boot_info_sz != sizeof (hlos_boot_params_t)) {
    return HYP_MODE_SWITCH_BAD_INFO_SIZE;
  }

  hyp_current_cpu ();

  return HYP_MODE_SWITCH_UNSUPPORTED;
}

/**
  Linear CPU number of the first (cpu, cluster) pair selected by the affinity
  bitmasks, or -1 if that pair is out of range or nothing is selected.

  Inlined into smc_set_boot_addr in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int32
convert_cpu_id (
  const uint32  affl0_bmsk,
  const uint32  affl1_bmsk,
  const uint32  affl2_bmsk,
  const uint32  affl3_bmsk
  )
{
  uint32  a0_ii;
  uint32  a0_bm;
  uint32  a1_ii;
  uint32  a1_bm;
  uint32  a2_bm;
  uint32  a2_ii;
  uint32  a3_bm;
  uint32  a3_ii;

  for (a3_ii = 0, a3_bm = affl3_bmsk; a3_bm != 0; a3_bm &= ~(1u << a3_ii), a3_ii++) {
    if ((a3_bm & (1u << a3_ii)) == 0) {
      continue;
    }

    for (a2_ii = 0, a2_bm = affl2_bmsk; a2_bm != 0; a2_bm &= ~(1u << a2_ii), a2_ii++) {
      if ((a2_bm & (1u << a2_ii)) == 0) {
        continue;
      }

      for (a1_ii = 0, a1_bm = affl1_bmsk; a1_bm != 0; a1_bm &= ~(1u << a1_ii), a1_ii++) {
        if ((a1_bm & (1u << a1_ii)) == 0) {
          continue;
        }

        for (a0_ii = 0, a0_bm = affl0_bmsk; a0_bm != 0; a0_bm &= ~(1u << a0_ii), a0_ii++) {
          if ((a0_bm & (1u << a0_ii)) != 0) {
            int  cpu_ii = (int)(a1_ii * HYP_BOOT_ADDR_CPUS_PER_CLUSTER + a0_ii);

            if ((a1_ii > HYP_BOOT_ADDR_MAX_CLUSTER) || (a0_ii > HYP_BOOT_ADDR_MAX_CPU)) {
              return -1;
            }

            return cpu_ii;
          }
        }
      }
    }
  }

  return -1;
}

/**
  Store the boot address for the selected CPU: its cold boot address, every
  CPU's warm boot address, and its execution state, as the flags ask.

  Inlined into smc_set_boot_addr in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
set_boot_addr_loop (
  uint32        boot_addr,
  const uint32  affl0_bmsk,
  const uint32  affl1_bmsk,
  const uint32  affl2_bmsk,
  const uint32  affl3_bmsk,
  uint32        flags
  )
{
  int32  cpu_id;

  cpu_id = convert_cpu_id (affl0_bmsk, affl1_bmsk, affl2_bmsk, affl3_bmsk);
  if ((cpu_id < 0) || (cpu_id >= 8)) {
    return;
  }

  if ((flags & HYP_BOOT_ADDR_FLAG_COLD) != 0) {
    hlos_cold_start_addr[cpu_id] = boot_addr;
  }

  if ((flags & HYP_BOOT_ADDR_FLAG_WARM) != 0) {
    for (int i = 0; i < 8; i++) {
      hlos_warm_start_addr[i] = boot_addr;
    }
  }

  if ((flags & HYP_BOOT_ADDR_FLAG_AARCH64) != 0) {
    hlos_in_aarch64[cpu_id] = 1;
  }
}

/**
  Validate the arguments of the legacy "set boot address" call.

  Inlined into smc_set_boot_addr in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
set_boot_addr (
  uint32  boot_addr,
  uint32  affl0_bmsk,
  uint32  affl1_bmsk,
  uint32  affl2_bmsk,
  uint32  affl3_bmsk,
  uint32  flags
  )
{
  if ((flags & (HYP_BOOT_ADDR_FLAG_COLD | HYP_BOOT_ADDR_FLAG_WARM)) == 0) {
    return HYP_BOOT_ADDR_BAD_ARG;
  }

  if ((affl0_bmsk == 0) || (affl1_bmsk == 0) || (affl2_bmsk == 0) || (affl3_bmsk == 0)) {
    return HYP_BOOT_ADDR_BAD_ARG;
  }

  set_boot_addr_loop (boot_addr, affl0_bmsk, affl1_bmsk, affl2_bmsk, affl3_bmsk, flags);

  return 0;
}

/**
  Legacy "set boot address" syscall.

  @return 0, or 0xFFFFFFFE for bad arguments.

  Original: 0x85716f64
**/
uint64
smc_set_boot_addr (
  el2_reg_t  p0,
  el2_reg_t  p1,
  el2_reg_t  p2,
  el2_reg_t  p3,
  el2_reg_t  p4,
  el2_reg_t  p5
  )
{
  return set_boot_addr ((uint32)p0, (uint32)p1, (uint32)p2, (uint32)p3, (uint32)p4, (uint32)p5);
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
  uint32  hyp_psci_entry_addr;

  cpu_id                       = hyp_current_cpu ();
  hlos_warm_start_addr[cpu_id] = hlos_cold_start_addr[cpu_id] = entry_point_address;
  psci_context_id[cpu_id]      = context_id;

  if (!first_suspend_flag) {
    first_suspend_flag = TRUE;
    HYP_LOGN (HYP_LOG_ERROR, "first suspend time: %lu", hyp_get_uptime_usecs ());
  }

  hlos_in_aarch64[cpu_id] = (get_hcr_el2 () >> HCR_EL2_RW_SHIFT) & 1;

  //
  // Stock uses Image$$HYP_CODE_1$$Base, which is hyp_main.
  //
  if (hyp_cpu_boot_state[cpu_id] == HYP_CPU_BOOTED) {
    hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_leave_cpuoff;
  } else {
    hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_main;
  }

  return hyp_tzComm_wrapper (smc_id, power_state, hyp_psci_entry_addr, context_id, 0, 0, 0, tracker, 0);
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
  int64   cpu_id;
  uint32  hyp_psci_entry_addr;

  cpu_id                       = hyp_current_cpu ();
  hlos_warm_start_addr[cpu_id] = hlos_cold_start_addr[cpu_id] = entry_point_address;
  psci_context_id[cpu_id]      = context_id;
  hlos_in_aarch64[cpu_id]      = (get_hcr_el2 () >> HCR_EL2_RW_SHIFT) & 1;

  //
  // Stock uses Image$$HYP_CODE_1$$Base, which is hyp_main.
  //
  if (hyp_cpu_boot_state[cpu_id] == HYP_CPU_BOOTED) {
    hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_leave_cpuoff;
  } else {
    hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_main;
  }

  if (!first_suspend_flag) {
    first_suspend_flag = TRUE;
    HYP_LOGN (HYP_LOG_ERROR, "first default_suspend time: %lu", hyp_get_uptime_usecs ());
  }

  return hyp_tzComm_wrapper (smc_id, hyp_psci_entry_addr, context_id, 0, 0, 0, 0, tracker, 0);
}

/**
  Linear CPU number from an MPIDR value (Aff0 | Aff1).

  Also inlined into hyp_psci_cpu_on in stock.

  Original: 0x857172a0
**/
__attribute__ ((always_inline)) uint64
convert_mpidr_to_cpu_id (
  uint64  mpidr
  )
{
  uint64  x0;
  uint64  x1;

  x0 = mpidr & 0xFF;
  x1 = (mpidr >> 8) & 0xFF;

  return x0 | x1;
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
  if (func_id == PSCI_VERSION_FUNC_ID) {
    return PSCI_SUCCESS;
  }

  return hyp_tzComm_wrapper (smc_id, func_id, 0, 0, 0, 0, 0, tracker, 0);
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
  uint32  hyp_psci_entry_addr;

  cpu_id = convert_mpidr_to_cpu_id (target_cpu);
  if (cpu_id < 8) {
    hlos_warm_start_addr[cpu_id] = hlos_cold_start_addr[cpu_id] = entry_point_address;
    hlos_in_aarch64[cpu_id]      = (get_hcr_el2 () >> HCR_EL2_RW_SHIFT) & 1;
    psci_context_id[cpu_id]      = context_id;
    hyp_clear_warmboot_marker (cpu_id);

    //
    // Stock uses Image$$HYP_CODE_1$$Base, which is hyp_main.
    //
    if (hyp_cpu_boot_state[cpu_id] == HYP_CPU_BOOTED) {
      hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_leave_cpuoff;
    } else {
      hyp_psci_entry_addr = (uint32)(uintptr_t)hyp_main;
    }

    if (!first_cpuon_flag) {
      first_cpuon_flag = TRUE;
      HYP_LOGN (HYP_LOG_ERROR, "first psci cpuon time: %lu", hyp_get_uptime_usecs ());
    }

    return hyp_tzComm_wrapper (smc_id, target_cpu, hyp_psci_entry_addr, context_id, 0, 0, 0, tracker, 0);
  }

  return HYP_PSCI_CPU_ON_BAD_ID;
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
