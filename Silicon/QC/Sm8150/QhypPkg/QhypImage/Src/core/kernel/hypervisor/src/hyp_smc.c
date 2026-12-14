/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMC dispatcher for calls trapped from EL1: SMC ID validation, the Arm
  architecture (SMCCC) and standard (PSCI) service handlers, the hypervisor
  syscall table with its indirect parameter buffers, and forwarding of
  everything else to TZ. Also holds the syscalls hyp_smc.c registers itself.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// SMC function ID fields.
//
#define SMC_FAST_CALL                   0x80000000u
#define SMC_64                          0x40000000u
#define SMC_OWNER_ID(id)                (((id) >> 24) & 0x3F)
#define SMC_RESERVED_FIELD(id)          (((id) >> 16) & 0xFF)
#define SMC_OWNER_ID_MASK               0x3F000000u
#define SMC_FUNC_ID_MASK                0x0000FFFFu
#define SMC_APP_ID_MASK                 0x000000FFu
#define SMC_TRUSTED_APP_OWNER_MASK      0x3E000000u
#define SMC_TRUSTED_APP_OWNER_ID        0x30000000u
#define SMC_RESERVED_FIELD_TRUSTED_OS   0xFF
#define SMC_ID_MASK                     0x3FFFFFFFu
#define SMC_HYPX_ID_MASK                0xFFFFFF00u
#define SMC_PARAM_ID_NARGS(param_id)    ((param_id) & 0xF)
#define SMC_MAX_NARGS                   10
#define SMC_MAX_REG_ARGS                4

#define SMC_OWNER_ARM                   0
#define SMC_OWNER_OEM                   3
#define SMC_OWNER_STANDARD              4
#define SMC_OWNER_TRUSTED_OS_START      50
#define SMC_OWNER_TRUSTED_OS_END        63

#define SMC_OEM_FUNC_IMAGE_MANAGER      1

//
// hyp_make_smc arguments.
//
#define HYP_SMC_PARAM_ID_RSP            0x80000000u   // A response buffer follows the arguments.
#define HYP_SMC_AVMID_NONE              0x7FFFFFFFu
#define HYP_SMC_AARCH64                 1u
#define HYP_SMC_FASTCALL                1u

//
// TZ syscalls.
//
#define TZ_RPM_HALT_XPU_UNLOCK_ID       0x0200030Fu
#define TZ_RPM_HALT_SUPPORTED_ID        0x02000310u
#define TZ_INFO_IS_SVC_AVAILABLE_ID     0x02000601u
#define TZ_INFO_GET_FEATURE_VERSION_ID  0x02000603u
#define TZ_APPS_REGION_NOTIFICATION_ID  0x32000105u
#define TZ_APPS_REGION_NOTIFICATION_PARAM_ID  0x22u

//
// TZ feature whose version query answers SMC_ERR_BUSY while TZ is busy.
//
#define TZ_BUSY_QUERY_FEATURE           10

//
// PSCI (owner 4) function IDs, without the call type bits.
//
#define PSCI_VERSION_ID                 0x04000000u
#define PSCI_CPU_SUSPEND_ID             0x04000001u
#define PSCI_CPU_OFF_ID                 0x04000002u
#define PSCI_CPU_ON_ID                  0x04000003u
#define PSCI_FEATURES_ID                0x0400000Au
#define PSCI_CPU_FREEZE_ID              0x0400000Bu
#define PSCI_CPU_DEFAULT_SUSPEND_ID     0x0400000Cu
#define PSCI_POWER_WFI_ID               0x04000021u

//
// SMCCC Arm architecture calls.
//
#define SMCCC_VERSION_ID                0x80000000u
#define SMCCC_ARCH_FEATURES_ID          0x80000001u
#define SMCCC_ARCH_WORKAROUND_2_ID      0x80007FFFu
#define SMCCC_ARCH_WORKAROUND_1_ID      0x80008000u
#define SMCCC_VERSION_1_1               0x10001
#define SMCCC_SUCCESS                   0
#define SMCCC_NOT_REQUIRED              (-2)

//
// Hypervisor memory map of the RPM regions handed to HLOS.
//
#define RPM_CODE_RAM_BASE               0x00200000
#define RPM_CODE_RAM_SIZE               0x00028000
#define RPM_DATA_RAM_BASE               0x00290000
#define RPM_DATA_RAM_SIZE               0x00014000
#define RPM_MSG_RAM_BASE                0x00778000
#define RPM_MSG_RAM_SIZE                0x00006000

//
// Saved EL1 register frames on the percore stack (see Hypx_read_write_reg).
//
#define HYPX_REG_FIRST                  4
#define HYPX_REG_LAST                   30
#define HYPX_REG_FIRST_CALLEE_SAVED     18
#define HYPX_GPREGS_FRAME_OFFSET        0x70
#define HYP_DYNAMIC_STACK_SIZE          0x2000

//
// Indirect parameter buffer: arguments 4..10 (7 registers).
//
#define SMC_INDIRECT_PARAM_COUNT        7

//
// Data
//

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

#if !QHYP_SDM855

/* 0x85759448 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SMMU_TRANSFER_NS_FAULT_INT_ID = { .smc_id = 0x2001504, .func = hyp_block_hlos_smc_call };

/* 0x85759460 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SECURE_MOR_REGIONS_ID = { .smc_id = 0x200090b, .param_id = 0x13, .func = hyp_block_hlos_smc_call };

#endif

//
// 0x8575abf0 / 0x8575abf8 HYP_RW: hyp_syscall_start/end.
//
// Port: the stock entries above are static and collected in the linker
// section _hyp_syscall$$Base, which hyp_syscall_start/end bound. PE/COFF
// with /OPT:REF gives no ordering or retention guarantee for such a section,
// so the entries are global here and listed explicitly in
// Port/QhypSyscallTable.c (stock address order).
//

/* 0x85774b10 HYP_RW */
uint32  hyp_smc_e_busy_cnt;

//
// Code
//

/**
  Read or write one of the EL1 registers x4..x30 saved by the SMC entry path.

  Used by hypx callbacks. val must point into the current CPU's dynamic SMC
  stack. x4..x17 live in the saved GP register frame (percore stack + 0x70),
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
  uint64  dynamic_stack_base;
  uint64  *reg_to_modify;

  if (!bHlosRegionMappedinEl2) {
    return E_NOT_SUPPORTED;
  }

  if ((reg_index < HYPX_REG_FIRST) || (reg_index > HYPX_REG_LAST) || (val == NULL)) {
    return E_INVALID_ARG;
  }

  dynamic_stack_base = hyp_get_dynamic_stack_base (hyp_current_cpu ());
  if (((uint64)val < dynamic_stack_base - HYP_DYNAMIC_STACK_SIZE) || ((uint64)val > dynamic_stack_base - sizeof (uint64))) {
    return E_OUT_OF_RANGE;
  }

  reg_to_modify = (uint64 *)hyp_get_percore_stack (hyp_current_cpu ());
  if (reg_index < HYPX_REG_FIRST_CALLEE_SAVED) {
    reg_to_modify = (uint64 *)((uint8 *)reg_to_modify + HYPX_GPREGS_FRAME_OFFSET) + (reg_index - HYPX_REG_FIRST);
  } else {
    reg_to_modify = reg_to_modify + (reg_index - HYPX_REG_FIRST_CALLEE_SAVED);
  }

  if (is_write) {
    *reg_to_modify = *val;
  } else {
    *val = *reg_to_modify;
  }

  return E_SUCCESS;
}

/**
  Hand the RPM code, data and message RAM over to HLOS.

  Checks TZ supports the request, asks TZ to halt the RPM and XPU unlock its
  regions, then maps the three regions 1:1 into the HLOS stage 2 tables.

  @param[in] val  Argument forwarded to the TZ halt request.

  @return 0, an SMC_ERR_* code or the failing TZ/VMMap status.

  Original: 0x85716084
**/
uint64
hyp_share_rpm_region (
  uint32  val
  )
{
  uint32         err;
  hyp_smc_rsp_t  rsp;
  VMMapAttr_t    vmap_attr;

  if (hyp_make_smc (TZ_RPM_HALT_SUPPORTED_ID, HYP_SMC_PARAM_ID_RSP, HYP_SMC_AVMID_NONE, HYP_SMC_AARCH64, HYP_SMC_FASTCALL, &rsp) != 0) {
    return SMC_ERR_FAILURE;
  }

  if (rsp.data[0] == 0) {
    return SMC_ERR_SYSCALL_FAILED;
  }

  err = hyp_make_smc (TZ_RPM_HALT_XPU_UNLOCK_ID, 1, HYP_SMC_AVMID_NONE, HYP_SMC_AARCH64, HYP_SMC_FASTCALL, val);
  if (err != 0) {
    hyp_log (HYP_LOG_ERROR, "Syscall into TZ to Halt and XPU unlock RPM Regions failed!");
    return err;
  }

  vmap_attr.size       = RPM_CODE_RAM_SIZE;
  vmap_attr.inputAddr  = RPM_CODE_RAM_BASE;
  vmap_attr.outputAddr = RPM_CODE_RAM_BASE;
  vmap_attr.perm       = VM_PERM_R;
  vmap_attr.shareAttr  = VM_SHARE_DEFAULT;
  vmap_attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;

  err = VMMap (AC_VM_HLOS, &vmap_attr);
  if (err != 0) {
    hyp_log (HYP_LOG_ERROR, "Failed to map RPM Code Region to HLOS using VMMap ");
    return err;
  }

  vmap_attr.size       = RPM_DATA_RAM_SIZE;
  vmap_attr.inputAddr  = RPM_DATA_RAM_BASE;
  vmap_attr.outputAddr = RPM_DATA_RAM_BASE;

  err = VMMap (AC_VM_HLOS, &vmap_attr);
  if (err != 0) {
    hyp_log (HYP_LOG_ERROR, "Failed to map RPM Data Region to HLOS using VMMap ");
    return err;
  }

  vmap_attr.size       = RPM_MSG_RAM_SIZE;
  vmap_attr.inputAddr  = RPM_MSG_RAM_BASE;
  vmap_attr.outputAddr = RPM_MSG_RAM_BASE;

  err = VMMap (AC_VM_HLOS, &vmap_attr);
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failed to map RPM Msg Region to HLOS using VMMap ");
    return err;
  }

  return 0;
}

/**
  Handler for TZ services HLOS may not call through the hypervisor.

  @return SMC_ERR_SYSCALL_NOT_AVAILABLE always.

  Original: 0x857161f4
**/
uint64
hyp_block_hlos_smc_call (
  void
  )
{
  return SMC_ERR_SYSCALL_NOT_AVAILABLE;
}

/**
  TZ notification that a TZ application region is being protected.

  Moves the region from HLOS to AC_VM_HLOS_UNMAPPED, remaps it non-cached
  for EL2 when the hypervisor already maps it, then asks TZ to XPU protect
  it.

  @return 0, or the first failing status.

  Original: 0x857161fc
**/
uint64
hyp_unmap_apps_region_notif (
  uint32  app_rgn_addr,
  uint32  app_rgn_size
  )
{
  ACVirtualMachineId             src_list;
  VMMapStatus_t                  mapStatus;
  IxErrnoType                    vmMapRet;
  ACMapAddrType                  map_attr;
  ACDestinationVmAndMemAttrType  dest_list;
  uint32                         err;
  VMMapAttr_t                    mapAttr;

  src_list = AC_VM_HLOS;

  err = VMIsMapped (AC_VM_HLOS, app_rgn_addr, app_rgn_size, &mapStatus);
  if (err != 0) {
    hyp_log (HYP_LOG_ERROR, "Failed to find whether region is mapped to HLOS VM or not");
    return err;
  }

  HYP_LOGN (HYP_LOG_ERROR, "Is TZ APP region mapped to HLOS VM = %d", mapStatus);

  if (mapStatus == VM_MAPPED) {
    dest_list.eDestinationVm = AC_VM_HLOS_UNMAPPED;
    dest_list.uPermissions   = VM_PERM_RW;
    dest_list.eShareability  = AC_MEMORY_SHAREABLE_NONE;
    dest_list.eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
    dest_list.uCtxSize       = 0;
    dest_list.ctx            = 0;

    map_attr.uInputAddr  = app_rgn_addr;
    map_attr.uOutputAddr = app_rgn_addr;
    map_attr.uSize       = app_rgn_size;

    err = ACMapMemoryRangeExt (&dest_list, 1, &src_list, 1, &map_attr, 1);
    if (err != 0) {
      hyp_log (HYP_LOG_ERROR, "Failed to unmap apps_region buf from HLOS");
      return err;
    }
  }

  mapStatus = VM_UNMAPPED;

  err = VMIsMapped (AC_VM_HYP, app_rgn_addr, app_rgn_size, &mapStatus);
  if (err != 0) {
    hyp_log (HYP_LOG_ERROR, "Failed to find whether region is mapped to HYP VM or not");
    return err;
  }

  HYP_LOGN (HYP_LOG_ERROR, "Is TZ APP region mapped to HYP VM = %d", mapStatus);

  if (mapStatus == VM_MAPPED) {
    vmMapRet = VMUnmap_NoCommit_Forced (AC_VM_HYP, app_rgn_addr, app_rgn_size);
    if (vmMapRet != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_FATAL, "remap_region: Failed to unmap region from EL2 0x%x:0x%x", app_rgn_addr, app_rgn_size);
    }

    //
    // As in stock, shareAttr and vmParam are left uninitialized.
    //
    mapAttr.inputAddr  = app_rgn_addr;
    mapAttr.outputAddr = app_rgn_addr;
    mapAttr.size       = app_rgn_size;
    mapAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
    mapAttr.perm       = VM_PERM_RW;

    vmMapRet = VMMap_NoCommit_Forced (AC_VM_HYP, &mapAttr);
    if (vmMapRet != E_SUCCESS) {
      hyp_log (HYP_LOG_FATAL, "Failed to remap TZ APPS region from EL2");
    } else {
      HYP_LOGN (HYP_LOG_ERROR, "Mapped TZ APPS region as non-cached to EL2");
    }
  }

  err = hyp_make_smc (
          TZ_APPS_REGION_NOTIFICATION_ID,
          TZ_APPS_REGION_NOTIFICATION_PARAM_ID,
          HYP_SMC_AVMID_NONE,
          HYP_SMC_AARCH64,
          HYP_SMC_FASTCALL,
          app_rgn_addr,
          app_rgn_size
          );
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failed syscall to XPU protect app_region");
  }

  return err;
}

/**
  Answer "is SMC service available" queries for services the hypervisor
  owns.

  @retval 0                         smc_id is handled here; rsp->data[0] is 1.
  @retval SMC_ERR_NOT_FOUND_IN_HYP  Not a hypervisor syscall; the dispatcher
                                    forwards the query to TZ.

  Original: 0x85716400
**/
uint64
smc_is_svc_avail (
  uint32         smc_id,
  hyp_smc_rsp_t  *rsp
  )
{
  if (tzbsp_syscall_lookup (smc_id) == NULL) {
    return SMC_ERR_NOT_FOUND_IN_HYP;
  }

  rsp->data[0] = 1;
  return 0;
}

/**
  TRUE for the Trusted OS owner IDs (50..63).

  Inlined into tzbsp_validate_smc_id in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
IS_OWNER_TRUSTED_OS (
  uint32_t  owner_id
  )
{
  return (owner_id >= SMC_OWNER_TRUSTED_OS_START) && (owner_id <= SMC_OWNER_TRUSTED_OS_END);
}

/**
  Reject fast call SMC IDs with a non-zero reserved field (bits 16..23).
  Trusted OS owners may set it to 0xFF.

  @retval 0                           Valid.
  @retval SMC_ERR_RESERVED_FIELD_MBZ  Reserved field set.

  Original: 0x857164ac
**/
int
tzbsp_validate_smc_id (
  uint32  smc_id
  )
{
  if ((smc_id & SMC_FAST_CALL) && (SMC_RESERVED_FIELD (smc_id) != 0)) {
    if ((SMC_RESERVED_FIELD (smc_id) != SMC_RESERVED_FIELD_TRUSTED_OS) || !IS_OWNER_TRUSTED_OS (SMC_OWNER_ID (smc_id))) {
      return SMC_ERR_RESERVED_FIELD_MBZ;
    }
  }

  return 0;
}

/**
  Replace an indirect parameter pointer with the arguments it points to.

  Syscalls with more than four arguments pass arguments 4..10 in a buffer
  pointed to by x5 (param3). The buffer is mapped into EL2, read as 32-bit or
  64-bit values as the call convention says, and unmapped again.

  As in stock, a buffer that is hypervisor memory is only logged when the
  check itself succeeds, and the dispatch then goes on with the raw pointer
  in param3. A failed VMMap is also only logged before the buffer is read.

  @return E_SUCCESS, or the isHypMemory or VMMap status.

  Inlined into hyp_smc_handler in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
loadIndirectParam (
  ctx_gpregs_t  *ctx_p
  )
{
  boolean      isHypMem;
  uint64_t     mapped_size;
  uint64_t     mapped_addr;
  IxErrnoType  errno;
  VMMapAttr_t  vm_map_attr;

  isHypMem = FALSE;
  errno    = E_SUCCESS;

  if (SMC_PARAM_ID_NARGS (ctx_p->param_list_id) > SMC_MAX_REG_ARGS) {
    mapped_addr = ctx_p->param3;
    mapped_size = SMC_INDIRECT_PARAM_COUNT * sizeof (uint64_t);

    errno = isHypMemory (mapped_addr, mapped_size, &isHypMem);
    if ((errno != E_SUCCESS) || (isHypMem == TRUE)) {
      HYP_LOGN (
        HYP_LOG_ERROR,
        "HLOS has attempted to pass Hypervisor memory as an indirect pointer - EC: %d isHypMem: %d",
        errno,
        isHypMem
        );
      return errno;
    }

    vm_map_attr.inputAddr  = mapped_addr;
    vm_map_attr.outputAddr = mapped_addr;
    vm_map_attr.size       = mapped_size;
    vm_map_attr.perm       = VM_PERM_R;
    vm_map_attr.shareAttr  = VM_SHARE_INNER;
    vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;

    errno = VMMap (AC_VM_HYP, &vm_map_attr);
    if (errno != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_FATAL, "Failed to map indirect parameters");
    }

    if (ctx_p->func_id & SMC_64) {
      uint64_t  *p_indirect_param;

      p_indirect_param = (uint64_t *)ctx_p->param3;
      ctx_p->param3    = p_indirect_param[0];
      ctx_p->param4    = p_indirect_param[1];
      ctx_p->param5    = p_indirect_param[2];
      ctx_p->param6    = p_indirect_param[3];
      ctx_p->param7    = p_indirect_param[4];
      ctx_p->param8    = p_indirect_param[5];
      ctx_p->param9    = p_indirect_param[6];
    } else {
      uint32_t  *p_indirect_param;

      p_indirect_param = (uint32_t *)ctx_p->param3;
      ctx_p->param3    = p_indirect_param[0];
      ctx_p->param4    = p_indirect_param[1];
      ctx_p->param5    = p_indirect_param[2];
      ctx_p->param6    = p_indirect_param[3];
      ctx_p->param7    = p_indirect_param[4];
      ctx_p->param8    = p_indirect_param[5];
      ctx_p->param9    = p_indirect_param[6];
    }

    HMM_Unmap (mapped_addr, mapped_size, TRUE);
  }

  return errno;
}

/**
  Call a hypervisor syscall with the number of arguments it registered,
  followed by the response buffer.

  @return The syscall's result, or SMC_ERR_SYSCALL_NOT_SUPPORTED for more
          than 10 arguments.

  Inlined into hyp_smc_handler in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint64
hyp_do_syscall (
  ctx_gpregs_t        *ctx_p,
  hyp_syscall_func_t  func,
  uint32              args,
  hyp_smc_rsp_t       *rsp
  )
{
  uint64  ret;

  rsp->data[0] = 0;
  rsp->data[1] = 0;
  rsp->data[2] = 0;

  switch (args) {
    case 0:
      ret = func (rsp);
      break;
    case 1:
      ret = func (ctx_p->param0, rsp);
      break;
    case 2:
      ret = func (ctx_p->param0, ctx_p->param1, rsp);
      break;
    case 3:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, rsp);
      break;
    case 4:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, rsp);
      break;
    case 5:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, rsp);
      break;
    case 6:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, ctx_p->param5, rsp);
      break;
    case 7:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, ctx_p->param5, ctx_p->param6, rsp);
      break;
    case 8:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, ctx_p->param5, ctx_p->param6, ctx_p->param7, rsp);
      break;
    case 9:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, ctx_p->param5, ctx_p->param6, ctx_p->param7, ctx_p->param8, rsp);
      break;
    case 10:
      ret = func (ctx_p->param0, ctx_p->param1, ctx_p->param2, ctx_p->param3, ctx_p->param4, ctx_p->param5, ctx_p->param6, ctx_p->param7, ctx_p->param8, ctx_p->param9, rsp);
      break;
    default:
      ret = SMC_ERR_SYSCALL_NOT_SUPPORTED;
      break;
  }

  return ret;
}

/**
  Handle standard service (PSCI) SMCs.

  PSCI_VERSION, CPU_SUSPEND, CPU_ON, PSCI_FEATURES, CPU_DEFAULT_SUSPEND and
  the vendor power WFI call are handled in EL2; every other call is
  forwarded to TZ.

  @param[in]  smc_id  Function ID without the call type bits.
  @param[in]  ctx_p   Saved EL1 arguments.
  @param[out] rsp     Response registers, or NULL.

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

  tracker = hyp_msg_tracker_create (ctx_p->func_id, NULL);

  if (rsp != NULL) {
    rsp->data[0] = 0;
    rsp->data[1] = 0;
    rsp->data[2] = 0;
  }

  switch (smc_id) {
    case PSCI_VERSION_ID:
      return hyp_psci_get_version ();
    case PSCI_FEATURES_ID:
      return hyp_psci_features (ctx_p->func_id, ctx_p->param_list_id, tracker);
    case PSCI_CPU_ON_ID:
      return hyp_psci_cpu_on (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, ctx_p->param1, tracker);
    case PSCI_CPU_SUSPEND_ID:
      return hyp_psci_cpu_suspend (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, ctx_p->param1, tracker);
    case PSCI_CPU_DEFAULT_SUSPEND_ID:
      return hyp_psci_cpu_default_suspend (ctx_p->func_id, ctx_p->param_list_id, ctx_p->param0, tracker);
    case PSCI_POWER_WFI_ID:
      return hyp_psci_power_wfi (ctx_p->func_id);
    default:
      return hyp_tzComm_wrapper (
               ctx_p->func_id,
               ctx_p->param_list_id,
               ctx_p->param0,
               ctx_p->param1,
               ctx_p->param2,
               ctx_p->param3,
               ctx_p->param4,
               tracker,
               rsp
               );
  }
}

/**
  TRUE for the PSCI function IDs the hypervisor intercepts, and for
  SMCCC_ARCH_WORKAROUND_1.

  Original: 0x85716670
**/
boolean
hyp_is_psci_std_call (
  uint32  smc_id
  )
{
  if (smc_id == SMCCC_ARCH_WORKAROUND_1_ID) {
    return TRUE;
  }

  switch (smc_id & SMC_ID_MASK) {
    case PSCI_VERSION_ID:
    case PSCI_CPU_SUSPEND_ID:
    case PSCI_CPU_OFF_ID:
    case PSCI_CPU_ON_ID:
    case PSCI_FEATURES_ID:
    case PSCI_CPU_FREEZE_ID:
    case PSCI_CPU_DEFAULT_SUSPEND_ID:
    case PSCI_POWER_WFI_ID:
      return TRUE;
    default:
      return FALSE;
  }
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
  return SMCCC_VERSION_1_1;
}

/**
  SMCCC_ARCH_FEATURES.

  SMCCC_VERSION and ARCH_FEATURES are always present. For the two
  ARCH_WORKAROUND calls the result depends on the core: 1 (not affected) on
  CPUs 0..3, 0 (implemented) on the big cores. As in stock, other functions
  report SMCCC_NOT_REQUIRED.

  Original: 0x857166c0
**/
uint64
hyp_smc_smccc_arch_feature (
  uint32  arch_func_id
  )
{
  switch (arch_func_id) {
    case SMCCC_VERSION_ID:
    case SMCCC_ARCH_FEATURES_ID:
      return SMCCC_SUCCESS;
    case SMCCC_ARCH_WORKAROUND_2_ID:
    case SMCCC_ARCH_WORKAROUND_1_ID:
      return hyp_current_cpu () < 4;
    default:
      return SMCCC_NOT_REQUIRED;
  }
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
  uint64  ret;

  if (rsp != NULL) {
    rsp->data[0] = 0;
    rsp->data[1] = 0;
    rsp->data[2] = 0;
  }

  switch (smc_id) {
    case SMCCC_VERSION_ID:
      ret = hyp_smc_smccc_get_version ();
      break;
    case SMCCC_ARCH_FEATURES_ID:
      ret = hyp_smc_smccc_arch_feature (ctx_p->param_list_id);
      break;
    case SMCCC_ARCH_WORKAROUND_1_ID:
      ret = 0;
      break;
    default:
      HYP_LOGN (HYP_LOG_ERROR, "ARM SMC 0x%x not in hyp", smc_id);
    // fall through
    case SMCCC_ARCH_WORKAROUND_2_ID:
    {
      hyp_msg_tracker_t  *tracker;

      tracker = hyp_msg_tracker_create (ctx_p->func_id, NULL);
      ret     = hyp_tzComm_wrapper (
                  ctx_p->func_id,
                  ctx_p->param_list_id,
                  ctx_p->param0,
                  ctx_p->param1,
                  ctx_p->param2,
                  ctx_p->param3,
                  ctx_p->param4,
                  tracker,
                  rsp
                  );
      break;
    }
  }

  return ret;
}

/**
  Find the syscall table entry registered for an SMC ID.

  Trusted application owners (48, 49) are matched on owner and application
  ID, every other owner on owner and function ID. Entries declaring more
  than 10 parameters are rejected.

  Port: stock walks the entries between hyp_syscall_start and
  hyp_syscall_end; the port walks Port/QhypSyscallTable.c (see Data above).

  @return The matching entry, or NULL.

  Original: 0x85716438
**/
tzbsp_syscall_entry_t *
tzbsp_syscall_lookup (
  uint32  smc_id
  )
{
  uint32                 i;
  uint32                 owner_id_mask;
  uint32                 func_id_mask;
  uint32                 app_id_mask;
  tzbsp_syscall_entry_t  *cur;

  owner_id_mask = SMC_OWNER_ID_MASK;
  func_id_mask  = SMC_FUNC_ID_MASK;
  app_id_mask   = SMC_APP_ID_MASK;

  if ((smc_id & SMC_TRUSTED_APP_OWNER_MASK) == SMC_TRUSTED_APP_OWNER_ID) {
    smc_id &= owner_id_mask | app_id_mask;
  } else {
    smc_id &= owner_id_mask | func_id_mask;
  }

  for (i = 0; i < hyp_syscall_table_count; i++) {
    cur = (tzbsp_syscall_entry_t *)hyp_syscall_table[i];
    if (cur->smc_id == smc_id) {
      if (SMC_PARAM_ID_NARGS (cur->param_id) > SMC_MAX_NARGS) {
        return NULL;
      }

      return cur;
    }
  }

  return NULL;
}

/**
  Build an SMC parameter ID: the argument count (at most 10 types are
  encoded) in bits 0..3, then a 2-bit type per argument from bit 4.

  @param[in] num_args  Number of arguments, followed by one type per
                       argument.

  Original: 0x857167f0
**/
uint32
hyp_create_smc_param_id (
  uint32  num_args,
  ...
  )
{
  uint32   i;
  uint32   permitted_num_args;
  uint32   param_id;
  uint32   arg;
  va_list  list_ptr;

  param_id = SMC_PARAM_ID_NARGS (num_args);

  va_start (list_ptr, num_args);

  permitted_num_args = (num_args < SMC_MAX_NARGS) ? num_args : SMC_MAX_NARGS;
  for (i = 0; i < permitted_num_args; i++) {
    arg       = va_arg (list_ptr, uint32);
    param_id |= (arg & 0x3) << (4 + 2 * i);
  }

  va_end (list_ptr);

  return param_id;
}

/**
  TRUE when a syscall that takes TZ locks must fail fast because TZ is busy.

  As in stock, only the low byte of hyp_isLockSyscall's result is tested.

  Inlined into hyp_smc_handler in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
hyp_query_tz_ebusy (
  uint32  smc_id
  )
{
  uint64  func_id_mask;
  uint64  owner_id_mask;

  func_id_mask  = SMC_FUNC_ID_MASK;
  owner_id_mask = SMC_OWNER_ID_MASK;

  if ((boolean)hyp_isLockSyscall (smc_id & (owner_id_mask | func_id_mask))) {
    if (hyp_query_tz_busy () == SMC_ERR_BUSY) {
      return TRUE;
    }
  }

  return FALSE;
}

/**
  Ask TZ whether it is busy.

  @return SMC_ERR_BUSY while TZ is busy.

  Also inlined into hyp_smc_handler in stock.

  Original: 0x857168d0
**/
__attribute__ ((always_inline)) int
hyp_query_tz_busy (
  void
  )
{
  tzbsp_smc_rsp_t  rsp_ptr = { 0 };
  int              ret;

  ret = hyp_make_smc (
          TZ_INFO_GET_FEATURE_VERSION_ID,
          HYP_SMC_PARAM_ID_RSP | 1,
          HYP_SMC_AVMID_NONE,
          HYP_SMC_AARCH64,
          HYP_SMC_FASTCALL,
          TZ_BUSY_QUERY_FEATURE,
          &rsp_ptr
          );

  return ret;
}

/**
  C entry point for SMCs trapped from EL1.

  Validates the function ID, truncates SMC32 arguments, then routes the
  call:
  - owner 0 (Arm architecture) and 4 (standard/PSCI) to their handlers,
  - owner 3 to the registered hypx callback or the image manager,
  - everything else to the syscall table, or to TZ when no hypervisor
    handler exists or the message tracker routes it there.
  Syscalls with more than four arguments read the rest from an indirect
  buffer in HLOS memory, which is checked not to alias hypervisor memory.

  As in stock, SMC32 arguments are truncated in the saved context only: the
  syscall table dispatch uses the copy taken before.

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
  uint64                 retval;
  uint32                 param_id;
  uint32                 smc_id;
  uint32                 nargs;
  ctx_gpregs_t           *in;
  tzbsp_syscall_entry_t  *sc_entry;
  hyp_msg_tracker_t      *tracker;
  ctx_gpregs_t           local_in;

  memset (&local_in, 0, sizeof (local_in));

  if (ctx_p == NULL) {
    return 0;
  }

  if ((caller_mode != 1) && (caller_mode != 2)) {
    HYP_LOGN (HYP_LOG_FATAL, "SMC caller_mode unknowon\n");
  }

  in = &ctx_p->in;
  memscpy (&local_in, sizeof (local_in), in, sizeof (*in));

  smc_id   = in->func_id;
  param_id = in->param_list_id;

  retval = tzbsp_validate_smc_id (smc_id);
  if (retval != 0) {
    goto exit;
  }

  if (!(smc_id & SMC_64)) {
    in->param0 = (uint32)in->param0;
    in->param1 = (uint32)in->param1;
    in->param2 = (uint32)in->param2;
    in->param3 = (uint32)in->param3;
  }

  switch (SMC_OWNER_ID (smc_id)) {
    case SMC_OWNER_ARM:
      retval = hyp_smc_arm_calls (smc_id, in, &res_p->rsp);
      goto exit;
    case SMC_OWNER_STANDARD:
      retval = hyp_smc_std_calls (smc_id & SMC_ID_MASK, in, &res_p->rsp);
      goto exit;
    case SMC_OWNER_OEM:
      if (((smc_id & SMC_HYPX_ID_MASK) == hypxSMC) && (hypxcallback != NULL)) {
        retval = hypxcallback (
                   smc_id,
                   in->param_list_id,
                   in->param0,
                   in->param1,
                   in->param2,
                   in->param3,
                   in->param4
 #if !QHYP_SDM855
                              ,
                   &res_p->rsp.data[0],
                   &res_p->rsp.data[1],
                   &res_p->rsp.data[2]
 #endif
                   );
        goto exit;
      }

      if ((smc_id & 0xFF) == SMC_OEM_FUNC_IMAGE_MANAGER) {
        retval = hyp_image_manager ((SMC_PARAMETERS *)in->param_list_id, (IMG_LAUNCH_ACTION)in->param0);
        goto exit;
      }

      break;
    default:
      break;
  }

  sc_entry = tzbsp_syscall_lookup (smc_id);

  tracker = hyp_msg_tracker_create (smc_id, (hyp_syscall_entry_t *)sc_entry);
  if (tracker == NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to create msg_tracker ");
  }

  if ((hyp_msg_tracker_get_routing (tracker) == MSG_ROUTE_TO_TZ) || (sc_entry == NULL)) {
    hyp_msg_tracker_set_avmid (tracker, AC_VM_HLOS);
    retval = hyp_tzComm_wrapper (
               in->func_id,
               in->param_list_id,
               in->param0,
               in->param1,
               in->param2,
               in->param3,
               in->param4,
               tracker,
               &res_p->rsp
               );
    goto exit;
  }

  if (hyp_query_tz_ebusy (smc_id)) {
    retval = SMC_ERR_BUSY;
    hyp_smc_e_busy_cnt++;
    goto exit;
  }

  //
  // The caller's parameter ID must match the registered one exactly.
  //
  nargs = SMC_PARAM_ID_NARGS (sc_entry->param_id);
  if (nargs > SMC_MAX_NARGS) {
    retval = SMC_ERR_SYSCALL_NOT_AVAILABLE;
    goto exit;
  }

  if (SMC_PARAM_ID_NARGS (param_id) != nargs) {
    retval = SMC_ERR_NUM_ARGS_MISMATCH;
    goto exit;
  }

  if (sc_entry->param_id != param_id) {
    retval = SMC_ERR_PARAM_ID_MISMATCH;
    goto exit;
  }

  if (nargs > SMC_MAX_REG_ARGS) {
    retval = loadIndirectParam (&local_in);
    if (retval != E_SUCCESS) {
      goto exit;
    }
  }

  retval = hyp_do_syscall (&local_in, (hyp_syscall_func_t)sc_entry->func, nargs, &res_p->rsp);

  //
  // "Is service available" queries for services the hypervisor does not own
  // are answered by TZ.
  //
  if (((smc_id & (SMC_OWNER_ID_MASK | SMC_FUNC_ID_MASK)) == TZ_INFO_IS_SVC_AVAILABLE_ID) && (retval == (uint64)SMC_ERR_NOT_FOUND_IN_HYP)) {
    retval = hyp_tzComm_wrapper (
               in->func_id,
               in->param_list_id,
               in->param0,
               in->param1,
               in->param2,
               in->param3,
               in->param4,
               tracker,
               &res_p->rsp
               );
  }

exit:
  res_p->ret = retval;
  return 0;
}
