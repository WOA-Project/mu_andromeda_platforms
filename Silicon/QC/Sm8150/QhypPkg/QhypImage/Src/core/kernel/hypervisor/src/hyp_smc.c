/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_is_svc_avail;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_unmap_apps_region_notif;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_share_rpm_region;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_HYP_TO_TA_SVC_FWD_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_GET_KEY_TO_HYP_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_TAGVM;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_SD_CTRL;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_ASSIGN_IO_RANGE;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockHYP_PRNG_GETDATA_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SMMU_TRANSFER_NS_FAULT_INT_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SECURE_MOR_REGIONS_ID;

/* 0x85759370 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smc_is_svc_avail = { .smc_id = 0x2000601, .param_id = 1, .func = smc_is_svc_avail };

/* 0x85759388 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_unmap_apps_region_notif = { .smc_id = 0x32000105, .param_id = 0x22, .func = hyp_unmap_apps_region_notif };

/* 0x857593a0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_share_rpm_region = { .smc_id = 0x200030f, .param_id = 1, .func = hyp_share_rpm_region };

/* 0x857593b8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_HYP_TO_TA_SVC_FWD_ID = { .smc_id = 0x2001c02, .param_id = 0x224, .func = hyp_block_hlos_smc_call };

/* 0x857593d0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_GET_KEY_TO_HYP_ID = { .smc_id = 0x2001c01, .param_id = 0x83, .func = hyp_block_hlos_smc_call };

/* 0x857593e8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_TAGVM = { .smc_id = 0x2000c17, .param_id = 0x225, .func = hyp_block_hlos_smc_call };

/* 0x85759400 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_SD_CTRL = { .smc_id = 0x2000c0f, .param_id = 1, .func = hyp_block_hlos_smc_call };

/* 0x85759418 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_ASSIGN_IO_RANGE = { .smc_id = 0x2000c19, .param_id = 5, .func = hyp_block_hlos_smc_call };

/* 0x85759430 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockHYP_PRNG_GETDATA_ID = { .smc_id = 0x2000a02, .param_id = 0x22, .func = hyp_block_hlos_smc_call };

/* 0x85759448 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SMMU_TRANSFER_NS_FAULT_INT_ID = { .smc_id = 0x2001504, .func = hyp_block_hlos_smc_call };

/* 0x85759460 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SECURE_MOR_REGIONS_ID = { .smc_id = 0x200090b, .param_id = 0x13, .func = hyp_block_hlos_smc_call };

/* 0x8575abf0 / 0x8575abf8 HYP_RW: hyp_syscall_start/end.
 * Port: the stock image bounds the linker section _hyp_syscall$$Base. Under
 * PE/COFF + /OPT:REF section-merging order is not guaranteed, so the entries
 * are listed explicitly in Port/QhypSyscallTable.c (stock address order). */

/* 0x85774b10 HYP_RW */
uint32  hyp_smc_e_busy_cnt;

//
// Code
//

/**
  Read or write one of the EL1 registers x4..x30 saved by the SMC entry path.

  Used by hypx callbacks. val must point into the current CPU's dynamic SMC
  stack. x4..x17 live in the saved GP register frame (percore stack + 112),
  x18..x30 in the callee-saved frame at the base of the percore stack.

  @param[in]      reg_index  Register number (4..30).
  @param[in]      is_write   TRUE to store *val into the register.
  @param[in,out]  val        Value to write, or buffer for the value read.

  @retval E_SUCCESS        Done.
  @retval E_NOT_SUPPORTED  HLOS memory is not mapped in EL2 yet.
  @retval E_INVALID_ARG    Bad register index or NULL val.
  @retval E_OUT_OF_RANGE   val is not on the dynamic SMC stack.

  Original: 0x85715fc0
**/
IxErrnoType
Hypx_read_write_reg (
  uint32   reg_index,
  boolean  is_write,
  uint64   *val
  )
{
  uint32       reg_offset;
  IxErrnoType  result;
  int          stack_cpu;
  uint64       dynamic_stack_base;
  int          frame_cpu;
  uint64       percore_stack;
  int          slot_bias;
  uint64       reg_frame;
  int64        slot;

  if (!bHlosRegionMappedinEl2) {
    return E_NOT_SUPPORTED;
  }

  reg_offset = reg_index - 4;
  result     = E_INVALID_ARG;
  if (reg_index - 4 <= 0x1A) {
    if (val) {
      stack_cpu          = hyp_current_cpu ();
      dynamic_stack_base = hyp_get_dynamic_stack_base (stack_cpu);
      result             = E_OUT_OF_RANGE;
      if ((dynamic_stack_base - 0x2000 <= (uint64)val) && (dynamic_stack_base - 8 >= (uint64)val)) {
        frame_cpu     = hyp_current_cpu ();
        percore_stack = hyp_get_percore_stack (frame_cpu);
        if (reg_offset >= 0xE) {
          slot_bias = -18;
        } else {
          slot_bias = -4;
        }

        if (reg_offset >= 0xE) {
          reg_frame = percore_stack;
        } else {
          reg_frame = percore_stack + 112;
        }

        slot   = slot_bias + reg_index;
        result = E_SUCCESS;
        if (is_write) {
          *(_QWORD *)(reg_frame + 8 * slot) = *val;
        } else {
          *val = *(_QWORD *)(reg_frame + 8 * slot);
        }
      }
    }
  }

  return result;
}

/**
  Hand the RPM code, data and message RAM over to HLOS.

  Checks TZ supports the request, asks TZ to halt the RPM and XPU-unlock its
  regions (SMC 0x200030F), then maps the three regions 1:1 into the HLOS
  stage 2 tables.

  Original: 0x85716084
**/
uint64
hyp_share_rpm_region (
  uint32  val
  )
{
  uint32       smc;
  VMMapAttr_t  pMapAttrvar;
  _QWORD       support_rsp[3];

  if (hyp_make_smc (0x2000310u, 0x80000000, 0x7FFFFFFFu, 1u, 1u, support_rsp)) {
    return -2147483647;
  }

  if (!support_rsp[0]) {
    return -2;
  }

  smc = hyp_make_smc (0x200030Fu, 1u, 0x7FFFFFFFu, 1u, 1u, val);
  if (smc) {
    hyp_log (3u, "Syscall into TZ to Halt and XPU unlock RPM Regions failed!");
    return smc;
  }

  pMapAttrvar.inputAddr         = 0x200000;
  pMapAttrvar.outputAddr        = 0x200000;
  *(_QWORD *) &pMapAttrvar.perm = 4;
  pMapAttrvar.size              = 163840;
  pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
  smc                           = VMMap (AC_VM_HLOS, &pMapAttrvar);
  if (smc) {
    hyp_log (3u, "Failed to map RPM Code Region to HLOS using VMMap ");
    return smc;
  }

  pMapAttrvar.outputAddr = 2686976;
  pMapAttrvar.size       = 81920;
  pMapAttrvar.inputAddr  = 2686976;
  smc                    = VMMap (AC_VM_HLOS, &pMapAttrvar);
  if (smc) {
    hyp_log (3u, "Failed to map RPM Data Region to HLOS using VMMap ");
    return smc;
  }

  pMapAttrvar.size       = 24576;
  pMapAttrvar.inputAddr  = 7831552;
  pMapAttrvar.outputAddr = 7831552;
  smc                    = VMMap (AC_VM_HLOS, &pMapAttrvar);
  if (smc) {
    hyp_log (3u, "Failed to map RPM Msg Region to HLOS using VMMap ");
    return smc;
  }

  return 0;
}

/**
  Handler for TZ services HLOS may not call through the hypervisor.

  @return -3 (not permitted) always.

  Original: 0x857161f4
**/
uint64
hyp_block_hlos_smc_call (
  void
  )
{
  return -3;
}

/**
  TZ notification that a TZ application region is being protected.

  Removes the region from the HLOS stage 2 tables, remaps it non-cached for
  EL2 when the hypervisor already maps it, then asks TZ to XPU protect it.

  Original: 0x857161fc
**/
uint64
hyp_unmap_apps_region_notif (
  uint32  app_rgn_addr,
  uint32  app_rgn_size
  )
{
  uint64                         input_addr;
  uint64                         region_size;
  uint32                         smc;
  VMMapStatus_t                  pMapStatus;
  VMMapAttr_t                    pMapAttrvar;
  ACMapAddrType                  pMappings;
  ACVirtualMachineId             pSourceVmList;
  ACDestinationVmAndMemAttrType  pACDestinationVmAndMemAttrList;

  input_addr    = app_rgn_addr;
  region_size   = app_rgn_size;
  pSourceVmList = AC_VM_HLOS;
  smc           = VMIsMapped (AC_VM_HLOS, app_rgn_addr, app_rgn_size, &pMapStatus);
  if (smc) {
    hyp_log (3u, "Failed to find whether region is mapped to HLOS VM or not");
  } else {
    hyp_log (3u, "Is TZ APP region mapped to HLOS VM = %d", pMapStatus);
    if (pMapStatus != VM_MAPPED) {
      goto RemapForHyp;
    }

    pACDestinationVmAndMemAttrList.uCtxSize                    = 0;
    pMappings.uInputAddr                                       = input_addr;
    pMappings.uOutputAddr                                      = input_addr;
    pMappings.uSize                                            = region_size;
    *(_QWORD *) &pACDestinationVmAndMemAttrList.eDestinationVm = 0x60000000ELL;
    *(_QWORD *) &pACDestinationVmAndMemAttrList.eShareability  = 0xF00000000LL;
    pACDestinationVmAndMemAttrList.ctx                         = 0;
    smc                                                        = ACMapMemoryRangeExt (&pACDestinationVmAndMemAttrList, 1u, &pSourceVmList, 1u, &pMappings, 1u);
    if (smc) {
      hyp_log (3u, "Failed to unmap apps_region buf from HLOS");
    } else {
RemapForHyp:
      pMapStatus = VM_UNMAPPED;
      smc        = VMIsMapped (AC_VM_HYP, input_addr, region_size, &pMapStatus);
      if (smc) {
        hyp_log (3u, "Failed to find whether region is mapped to HYP VM or not");
      } else {
        hyp_log (3u, "Is TZ APP region mapped to HYP VM = %d", pMapStatus);
        if (pMapStatus == VM_MAPPED) {
          if (VMUnmap_NoCommit_Forced (AC_VM_HYP, input_addr, region_size)) {
            hyp_log (4u, "remap_region: Failed to unmap region from EL2 0x%x:0x%x", app_rgn_addr, app_rgn_size);
          }

          pMapAttrvar.inputAddr  = input_addr;
          pMapAttrvar.outputAddr = input_addr;
          pMapAttrvar.size       = region_size;
          pMapAttrvar.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
          pMapAttrvar.perm       = VM_PERM_RW;
          if (VMMap_NoCommit_Forced (AC_VM_HYP, &pMapAttrvar)) {
            hyp_log (4u, "Failed to remap TZ APPS region from EL2");
          } else {
            hyp_log (3u, "Mapped TZ APPS region as non-cached to EL2");
          }
        }

        smc = hyp_make_smc (0x32000105u, 0x22u, 0x7FFFFFFFu, 1u, 1u, app_rgn_addr, app_rgn_size);
        if (smc) {
          hyp_log (3u, "Failed syscall to XPU protect app_region");
        }
      }
    }
  }

  return smc;
}

/**
  Answer "is SMC service available" queries for services the hypervisor owns.

  @retval 0    smc_id is handled here; rsp->data[0] is set to 1.
  @retval -14  Not a hypervisor syscall; the caller forwards the query to TZ.

  Original: 0x85716400
**/
uint64
smc_is_svc_avail (
  uint32         smc_id,
  hyp_smc_rsp_t  *rsp
  )
{
  if (!tzbsp_syscall_lookup (smc_id)) {
    return -14;
  }

  rsp->data[0] = 1;
  return 0;
}

/**
  Find the syscall table entry registered for an SMC ID.

  The owner field is masked differently for SIP (0x30000000) and other
  owners before the comparison. Entries declaring more than 10 parameters
  are rejected.

  @return The matching entry, or NULL.

  Original: 0x85716438
**/
tzbsp_syscall_entry_t *
tzbsp_syscall_lookup (
  uint32  smc_id
  )
{
  tzbsp_syscall_entry_t  *tzbsp_syscall_entry;
  uint32                 id_mask;
  uint32                 masked_id;
  uint32                 i;

  if ((smc_id & 0x3E000000) == 0x30000000) {
    id_mask = 1056964863;
  } else {
    id_mask = 1057030143;
  }

  masked_id = id_mask & smc_id;
  for (i = 0; i < hyp_syscall_table_count; i++) {
    tzbsp_syscall_entry = (tzbsp_syscall_entry_t *)hyp_syscall_table[i];
    if (masked_id == tzbsp_syscall_entry->smc_id) {
      return (tzbsp_syscall_entry->param_id & 0xF) <= 0xA ? tzbsp_syscall_entry : 0;
    }
  }

  return 0;
}

/**
  Reject fast-call SMC IDs that use a reserved owner/function encoding.

  @retval 0   Valid.
  @retval -4  Reserved encoding.

  Original: 0x857164ac
**/
int
tzbsp_validate_smc_id (
  uint32  smc_id
  )
{
  if (((smc_id & 0x80000000) != 0) && BYTE2 (smc_id) && ((BYTE2 (smc_id) != 255) || ((HIBYTE (smc_id) & 0x3F) - 50 >= 0xEu))) {
    return -4;
  } else {
    return 0;
  }
}

/**
  Handle standard service (PSCI) SMCs.

  PSCI_VERSION, CPU_SUSPEND, CPU_ON, PSCI_FEATURES, CPU_DEFAULT_SUSPEND and
  the vendor power WFI call are handled in EL2; every other call is
  forwarded to TZ.

  Original: 0x857164e0
**/
uint64
hyp_smc_std_calls (
  uint32         smc_id,
  ctx_gpregs_t   *ctx_p,
  hyp_smc_rsp_t  *rsp
  )
{
  hyp_msg_tracker_t  *tracker;

  tracker = hyp_msg_tracker_create (ctx_p->func_id, 0);
  if (rsp) {
    rsp->data[1] = 0;
    rsp->data[2] = 0;
    rsp->data[0] = 0;
  }

  if ((int)smc_id > 67108873) {
    switch (smc_id) {
      case 0x400000Au:
        return hyp_psci_features (ctx_p->func_id, ctx_p->param_list_id, tracker);
      case 0x400000Cu:
        return hyp_psci_cpu_default_suspend (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, tracker);
      case 0x4000021u:
        return hyp_psci_power_wfi (ctx_p->func_id);
    }
  } else {
    switch (smc_id) {
      case 0x4000000u:
        return hyp_psci_get_version ();
      case 0x4000001u:
        return hyp_psci_cpu_suspend (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, ctx_p->param1, tracker);
      case 0x4000003u:
        return hyp_psci_cpu_on (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, ctx_p->param1, tracker);
    }
  }

  return hyp_tzComm_wrapper (
           ctx_p->func_id,
           ctx_p->param_list_id,
           ctx_p->param0,
           ctx_p->param1,
           ctx_p->param2,
           ctx_p->param3,
           ctx_p->param4,
           tracker,
           (int64)rsp
           );
}

/**
  Return TRUE for the PSCI function IDs the hypervisor intercepts.

  Original: 0x85716670
**/
boolean
hyp_is_psci_std_call (
  uint32  smc_id
  )
{
  uint32  function_offset;

  if (smc_id == 0x80008000u) {
    return TRUE;
  }

  //
  // Offset of the function from PSCI_VERSION (0x84000000 / 0xC4000000).
  // Bits 0-3, 10-12 and 33 select VERSION..CPU_ON, SYSTEM_OFF/RESET/
  // FEATURES and SYSTEM_RESET2.
  //
  function_offset = (smc_id & 0x3FFFFFFFu) - 0x4000000u;
  if (function_offset > 0x21u) {
    return FALSE;
  }

  return ((1ULL << function_offset) & 0x200001C0FULL) != 0;
}

/**
  SMCCC_VERSION: report SMCCC v1.1.

  Original: 0x857166b8
**/
uint64
hyp_smc_smccc_get_version (
  void
  )
{
  return 65537;
}

/**
  SMCCC_ARCH_FEATURES.

  SMCCC_VERSION and ARCH_FEATURES are always present. For the two
  ARCH_WORKAROUND calls the result depends on the core: 1 (not required) on
  CPUs 0-3, 0 (required and implemented) on the big cores.

  Original: 0x857166c0
**/
uint64
hyp_smc_smccc_arch_feature (
  uint32  arch_func_id
  )
{
  if ((arch_func_id | 1) == 0x80000001) {
    return 0;
  }

  if (arch_func_id + 2147450881 > 1) {
    return -2;
  }

  return (int)hyp_current_cpu () < 4;
}

/**
  Handle Arm architecture service SMCs.

  SMCCC_VERSION and ARCH_FEATURES are answered here. ARCH_WORKAROUND_1 is a
  no-op. ARCH_WORKAROUND_2 and unknown calls are forwarded to TZ.

  Original: 0x85716710
**/
uint64
hyp_smc_arm_calls (
  uint32         smc_id,
  ctx_gpregs_t   *ctx_p,
  hyp_smc_rsp_t  *rsp
  )
{
  hyp_msg_tracker_t  *tracker;

  if (rsp) {
    rsp->data[1] = 0;
    rsp->data[2] = 0;
    rsp->data[0] = 0;
  }

  if ((int)smc_id > -2147450882) {
    if (smc_id == -2147450881) {
ForwardToTz:
      tracker = hyp_msg_tracker_create (ctx_p->func_id, 0);
      return hyp_tzComm_wrapper (
               ctx_p->func_id,
               ctx_p->param_list_id,
               ctx_p->param0,
               ctx_p->param1,
               ctx_p->param2,
               ctx_p->param3,
               ctx_p->param4,
               tracker,
               (int64)rsp
               );
    }

    if (smc_id == -2147450880) {
      return 0;
    }

NotHandled:
    hyp_log (3u, "ARM SMC 0x%x not in hyp", smc_id);
    goto ForwardToTz;
  }

  if (smc_id != 0x80000000) {
    if (smc_id == -2147483647) {
      return hyp_smc_smccc_arch_feature (ctx_p->param_list_id);
    }

    goto NotHandled;
  }

  return 65537;
}

/**
  Build an SMCCC parameter ID.

  Bits 0..3 hold the argument count (at most 10), then each argument gets a
  2-bit type at bit 4 + 2 * index.

  Original: 0x857167f0
**/
uint32
hyp_create_smc_param_id (
  uint32  num_args,
  ...
  )
{
  uint32   count;
  uint32   result;
  uint32   i;
  va_list  va;

  count  = (num_args >= 0xA) ? 10 : num_args;
  result = num_args & 0xF;
  va_start (va, num_args);
  for (i = 0; i < count; i++) {
    result |= ((uint32)va_arg (va, uint64) & 3) << (4 + 2 * i);
  }

  va_end (va);
  return result;
}

/**
  Ask TZ whether it is busy (SMC 0x2000603).

  Original: 0x857168d0
**/
int
hyp_query_tz_busy (
  void
  )
{
  _QWORD  rsp[7];

  __builtin_memset (rsp, 0, sizeof (rsp));
  return hyp_make_smc (0x2000603u, 0x80000001, 0x7FFFFFFFu, 1u, 1u, 10, rsp);
}

/**
  C entry point for SMCs trapped from EL1.

  Validates the function ID, truncates SMC32 arguments, then routes the call:
  - owner 0 (Arm architecture) and 4 (standard/PSCI) to their handlers,
  - owner 3 to the registered hypx callback or the image manager,
  - everything else to the syscall table, or to TZ when no hypervisor
  handler exists or the message tracker routes it there.
  Syscalls with more than four arguments read the rest from an indirect
  buffer in HLOS memory, which is checked not to alias hypervisor memory.

  @param[in]   ctx_p        Saved EL1 context.
  @param[in]   caller_mode  1 or 2 (SMC from EL1 or from the hypervisor).
  @param[out]  res_p        Return code and response registers.

  @return 0 always; the SMC result is in res_p.

  Original: 0x85716940
**/
uint32
hyp_smc_handler (
  ctx_reg_t     *ctx_p,
  uint64        caller_mode,
  smc_result_t  *res_p
  )
{
  el2_reg_t            func_id;
  el2_reg_t            param_list_id;
  el2_reg_t            ret;
  el2_reg_t            param1_low;
  el2_reg_t            param2_low;
  el2_reg_t            param3_low;
  uint32               owner;
  hyp_syscall_entry_t  *syscall;
  hyp_msg_tracker_s    *tracker;
  hyp_msg_routing_t    routing;
  uint32               num_params;
  uint64_t             indirect_va;
  IxErrnoType          hyp_mem_status;
  IxErrnoType          map_status;
  int64                indirect1;
  int64                indirect0;
  int64                indirect2;
  int64                indirect3;
  int64                indirect4;
  int64                indirect5;
  int64                indirect6;

  int64  (*func)(
    hyp_smc_rsp_t *
    );
  _QWORD       args[14];
  boolean      isHyp[4];
  VMMapAttr_t  pMapAttrvar;

  memset (args, 0, sizeof (args));
  if (ctx_p) {
    if (caller_mode - 1 >= 2) {
      hyp_log (4u, "SMC caller_mode unknowon\n");
    }

    memscpy (args, 0x70u, &ctx_p->in, 0x70u);
    func_id       = ctx_p->in.func_id;
    param_list_id = ctx_p->in.param_list_id;
    LODWORD (ret) = tzbsp_validate_smc_id (func_id);
    if ((_DWORD)ret) {
      goto ReturnInt;
    }

    if ((func_id & 0x40000000) == 0) {
      param1_low       = LODWORD (ctx_p->in.param1);
      param2_low       = LODWORD (ctx_p->in.param2);
      param3_low       = LODWORD (ctx_p->in.param3);
      ctx_p->in.param0 = LODWORD (ctx_p->in.param0);
      ctx_p->in.param1 = param1_low;
      ctx_p->in.param2 = param2_low;
      ctx_p->in.param3 = param3_low;
    }

    owner = BYTE3 (func_id) & 0x3F;
    switch (owner) {
      case 4u:
        ret = hyp_smc_std_calls (func_id & 0x3FFFFFFF, &ctx_p->in, &res_p->rsp);
        goto Return;
      case 3u:
        if (((func_id & 0xFFFFFF00) == hypxSMC) && hypxcallback) {
          ret = hypxcallback (
                  (uint32)func_id,
                  param_list_id,
                  ctx_p->in.param0,
                  ctx_p->in.param1,
                  ctx_p->in.param2,
                  ctx_p->in.param3,
                  ctx_p->in.param4,
                  res_p->rsp.data,
                  &res_p->rsp.data[1],
                  &res_p->rsp.data[2]
                  );
          goto Return;
        }

        if ((uint8)func_id == 1) {
          LODWORD (ret) = hyp_image_manager ((SMC_PARAMETERS *)param_list_id, (IMG_LAUNCH_ACTION)ctx_p->in.param0);
ReturnInt:
          ret = (int)ret;
Return:
          res_p->ret = ret;
          return 0;
        }

        break;
      case 0u:
        ret = hyp_smc_arm_calls (func_id, &ctx_p->in, &res_p->rsp);
        goto Return;
    }

    syscall = (hyp_syscall_entry_t *)tzbsp_syscall_lookup (func_id);
    tracker = hyp_msg_tracker_create (func_id, syscall);
    if (!tracker) {
      hyp_log (4u, "Failed to create msg_tracker ");
    }

    routing = hyp_msg_tracker_get_routing (tracker);
    if (!syscall || (routing == MSG_ROUTE_TO_TZ)) {
      hyp_msg_tracker_set_avmid (tracker, 3u);
      ret = hyp_tzComm_wrapper (
              ctx_p->in.func_id,
              ctx_p->in.param_list_id,
              ctx_p->in.param0,
              ctx_p->in.param1,
              ctx_p->in.param2,
              ctx_p->in.param3,
              ctx_p->in.param4,
              tracker,
              (int64)&res_p->rsp
              );
      goto Return;
    }

    //
    // hyp_query_tz_ebusy (inlined): syscalls that take TZ locks fail fast
    // with -12 (busy) while TZ is busy.
    //
    if ((uint8)hyp_isLockSyscall (func_id & 0x3F00FFFF)) {
      memset (&pMapAttrvar, 0, sizeof (pMapAttrvar));
      if (hyp_make_smc (0x2000603u, 0x80000001, 0x7FFFFFFFu, 1u, 1u, 10, &pMapAttrvar) == -12) {
        ret = -12;
        ++hyp_smc_e_busy_cnt;
        goto Return;
      }
    }

    //
    // The caller's parameter ID must match the registered one exactly.
    //
    num_params = syscall->param_id & 0xF;
    if (num_params > 0xA) {
      ret = -3;
      goto Return;
    }

    if ((param_list_id & 0xF) != num_params) {
      ret = -5;
      goto Return;
    }

    if (syscall->param_id != (_DWORD)param_list_id) {
      ret = -10;
      goto Return;
    }

    //
    // loadIndirectParam (inlined): arguments 5..10 come from a 7-entry buffer
    // pointed to by x5. It must not alias hypervisor memory.
    //
    if (num_params >= 5) {
      isHyp[0] = 0;
      if ((args[1] & 0xF) > 4u) {
        indirect_va    = args[5];
        hyp_mem_status = isHypMemory (args[5], 0x38u, isHyp);
        map_status     = hyp_mem_status;
        if ((hyp_mem_status == E_SUCCESS) && (isHyp[0] != 1)) {
          pMapAttrvar.inputAddr         = indirect_va;
          pMapAttrvar.outputAddr        = indirect_va;
          pMapAttrvar.size              = 56;
          *(_QWORD *) &pMapAttrvar.perm = 0x300000004LL;
          pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_NC_INNER_NC;
          map_status                    = VMMap (AC_VM_HYP, &pMapAttrvar);
          if (map_status) {
            hyp_log (4u, "Failed to map indirect parameters");
          }

          if ((args[0] & 0x40000000LL) != 0) {
            indirect0 = *(_QWORD *)args[5];
            indirect1 = *(_QWORD *)(args[5] + 8LL);
            indirect2 = *(_QWORD *)(args[5] + 16LL);
            indirect3 = *(_QWORD *)(args[5] + 24LL);
            indirect4 = *(_QWORD *)(args[5] + 32LL);
            indirect5 = *(_QWORD *)(args[5] + 40LL);
            indirect6 = *(_QWORD *)(args[5] + 48LL);
          } else {
            indirect0 = *(uint32 *)args[5];
            indirect1 = *(uint32 *)(args[5] + 4LL);
            indirect2 = *(uint32 *)(args[5] + 8LL);
            indirect3 = *(uint32 *)(args[5] + 12LL);
            indirect4 = *(uint32 *)(args[5] + 16LL);
            indirect5 = *(uint32 *)(args[5] + 20LL);
            indirect6 = *(uint32 *)(args[5] + 24LL);
          }

          args[5]  = indirect0;
          args[8]  = indirect1;
          args[9]  = indirect2;
          args[10] = indirect3;
          args[11] = indirect4;
          args[12] = indirect5;
          args[13] = indirect6;
          HMM_Unmap (indirect_va, 0x38u, 1);
          if (map_status == E_SUCCESS) {
            goto Dispatch;
          }

ReturnMapStatus:
          ret = (uint32)map_status;
          goto Return;
        }

        hyp_log (
          3u,
          "HLOS has attempted to pass Hypervisor memory as an indirect pointer - EC: %d isHypMem: %d",
          hyp_mem_status,
          isHyp[0]
          );
        if (map_status) {
          goto ReturnMapStatus;
        }
      }
    }

Dispatch:
    //
    // hyp_do_syscall (inlined).
    //
    func               = (int64 (*)(hyp_smc_rsp_t *)) syscall->func;
    res_p->rsp.data[0] = 0;
    res_p->rsp.data[1] = 0;
    res_p->rsp.data[2] = 0;
    {
      //
      // Dispatch with the exact arity the syscall was registered with:
      // up to 10 parameters (x2..x5 then the indirect/extended dst[8..13]) + rsp.
      //
      typedef uint64         U;
      typedef hyp_smc_rsp_t  *R;
      R     rsp = &res_p->rsp;
      void  *f  = (void *)func;

      switch (param_list_id & 0xF) {
        case 0: ret = ((int64 (*)(R)) f)(rsp);
          break;
        case 1: ret = ((int64 (*)(U, R)) f)(args[2], rsp);
          break;
        case 2: ret = ((int64 (*)(U, U, R)) f)(args[2], args[3], rsp);
          break;
        case 3: ret = ((int64 (*)(U, U, U, R)) f)(args[2], args[3], args[4], rsp);
          break;
        case 4: ret = ((int64 (*)(U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], rsp);
          break;
        case 5: ret = ((int64 (*)(U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], rsp);
          break;
        case 6: ret = ((int64 (*)(U, U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], args[9], rsp);
          break;
        case 7: ret = ((int64 (*)(U, U, U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], args[9], args[10], rsp);
          break;
        case 8: ret = ((int64 (*)(U, U, U, U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], args[9], args[10], args[11], rsp);
          break;
        case 9: ret = ((int64 (*)(U, U, U, U, U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], args[9], args[10], args[11], args[12], rsp);
          break;
        case 10: ret = ((int64 (*)(U, U, U, U, U, U, U, U, U, U, R)) f)(args[2], args[3], args[4], args[5], args[8], args[9], args[10], args[11], args[12], args[13], rsp);
          break;
        default:
          ret = -1;
          goto Return;
      }

      if (((func_id & 0x3F00FFFF) == 0x2000601) && (ret == -14)) {
        ret = hyp_tzComm_wrapper (
                ctx_p->in.func_id,
                ctx_p->in.param_list_id,
                ctx_p->in.param0,
                ctx_p->in.param1,
                ctx_p->in.param2,
                ctx_p->in.param3,
                ctx_p->in.param4,
                tracker,
                (int64)&res_p->rsp
                );
      }
    }
    goto Return;
  }

  return 0;
}
