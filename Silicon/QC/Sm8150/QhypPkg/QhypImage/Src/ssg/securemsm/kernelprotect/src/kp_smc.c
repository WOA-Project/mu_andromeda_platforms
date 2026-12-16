/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_smc.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Kernel protection syscalls: the DTB/MP (memory protection) data handoff
  from ABL, the HLOS EL2 report region and the start of HLOS memory
  protection.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

/* QSEE: pass the kernel/DTB location on to RTIC */
#define TZ_KP_NOTIFY_RTIC_DTB_ID     0x02001901u
#define TZ_KP_NOTIFY_RTIC_DTB_PARAM  0x80000043u

/* Smallest report region the HLOS may hand over */
#define KP_EL2_REPORT_MIN_SIZE  0x68u

#define KP_KERNEL_ENTRY_PAGE_SIZE  0x1000u

//
// Data
//
/* 0x85783e00 HYP_RW */
RTICDTBType  DTBInfo;

/* 0x85783e34 HYP_RW */
uint32_t  gKPFeatureEnabled;

/* 0x858bb500 HYP_ZI */
uintptr_t  gKernelPhysBaseAddr;

/* 0x858bb508 HYP_ZI */
boolean  gKPInitHlosProtectionSequenceDone;

/* 0x858bb50c HYP_ZI */
static boolean  sDTBLocationSyscallServed;

/* 0x858bb510 HYP_ZI */
static boolean  sEL2ReportForHLOSSyscallServed;

/* 0x85760ee8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_notify_rtic_dtb_location = { .smc_id = 0x2001901, .param_id = 0x43, .flags = 0x80000000, .func = (hyp_syscall_func_t)hyp_notify_rtic_dtb_location };

/* 0x85760f00 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_share_el2_report_mem_hlos = { .smc_id = 0x2001902, .param_id = 0x22, .flags = 0x80000000, .func = (hyp_syscall_func_t)hyp_share_el2_report_mem_hlos };

/* 0x85760f18 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_enable_hlos_mem_protection = { .smc_id = 0x2001904, .param_id = 0, .flags = 0x80000000, .func = (hyp_syscall_func_t)hyp_enable_hlos_mem_protection };

/* 0x85760f30 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SHARE_EL2_REPORT_MEM_RTIC = { .smc_id = 0x2001903, .param_id = 0x22, .func = (hyp_syscall_func_t)hyp_block_hlos_smc_call };

/* 0x85760f48 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_invalidate_el2_report_mem_hlos = { .smc_id = 0x2001905, .param_id = 0, .flags = 0x80000000, .func = (hyp_syscall_func_t)hyp_invalidate_el2_report_mem_hlos };

//
// Code
//

/**
  ABL hands over the kernel physical base and the DTB location. The DTB
  header (RTICDTBType) is copied out while the DTB is locked away from the
  HLOS, passed on to QSEE, and the MP data it points to is locked, parsed and
  used to arm kernel protection.

  The syscall result goes to rsp->data[0]; the return value is 0 unless rsp
  is NULL.

  Original: 0x8573c5c8
**/
uint64
hyp_notify_rtic_dtb_location (
  uint64_t         KernelPhysBase,
  const uintptr_t  DTBAddress,
  size_t           DTBSize,
  hyp_smc_rsp_t    *rsp
  )
{
  uint32_t                       prop          = 0;
  ACMapAddrType                  dtbMapping    = { 0 };
  ACMapAddrType                  mpMapping     = { 0 };
  ACVirtualMachineId             restoreSrc[2] = { 0 };
  ACVirtualMachineId             hlosSrc       = AC_VM_HLOS;
  VMMapAttr_t                    attr;
  boolean                        isHypMem = FALSE;
  hyp_smc_rsp_t                  smcRsp;
  ACDestinationVmAndMemAttrType  dtbDest[2] = { 0 };
  ACDestinationVmAndMemAttrType  mpDest[2]  = { 0 };
  const RTICDTBType              *dtb;
  uintptr_t                      mpAddr;
  int                            err;
  int64_t                        result;

  if (rsp == NULL) {
    return (uint64)-2;
  }

  if (sDTBLocationSyscallServed == TRUE) {
    result = -KP_ERR_SYSCALL_REISSUED;
    goto out;
  }

  kp_read_dev_cfg_property (&prop);

  if (prop == 0) {
    result = -KP_ERR_FEATURE_CFG_DISABLED;
    goto out;
  }

  if ((DTBSize < sizeof (RTICDTBType)) || (KernelPhysBase == 0) || (DTBAddress == 0)) {
    result = -KP_ERR_INVAL_ARGS_NULL;
    goto out;
  }

  if (DTBSize + DTBAddress < DTBSize) {
    result = -KP_ERR_INVAL_ARGS_OVERFLOW;
    goto out;
  }

  err = isHypMemory (DTBAddress, DTBSize, &isHypMem);
  if ((err != 0) || (isHypMem == TRUE)) {
    HYP_LOGN (HYP_LOG_ERROR, "ABL attempted to pass Hypervisor memory as DTBAddress ptr - EC: %d isHypMem: %d", err, isHypMem);
    result = -KP_ERR_INVAL_REGION;
    goto out;
  }

  //
  // Lock the DTB: read-only to the hypervisor and the HLOS while it is read.
  //
  dtbDest[0].eDestinationVm = AC_VM_HYP;
  dtbDest[0].uPermissions   = VM_PERM_R;
  dtbDest[0].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dtbDest[0].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  dtbDest[0].ctx            = 0;
  dtbDest[0].uCtxSize       = 0;
  dtbDest[1].eDestinationVm = AC_VM_HLOS;
  dtbDest[1].uPermissions   = VM_PERM_RWX;
  dtbDest[1].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dtbDest[1].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  dtbDest[1].ctx            = 0;
  dtbDest[1].uCtxSize       = 0;

  dtbMapping.uSize       = DTBSize;
  dtbMapping.uInputAddr  = DTBAddress;
  dtbMapping.uOutputAddr = DTBAddress;

  err = ACMapMemoryRangeExt (dtbDest, 2, &hlosSrc, 1, &dtbMapping, 1);
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "DTB Data region cannot be access controlled %d", err);
    result = -KP_ERR_FAILED_PROTECT_REGION;
    goto out;
  }

  dtb                       = (const RTICDTBType *)DTBAddress;
  DTBInfo.MPCompileVirtAddr = dtb->MPCompileVirtAddr;
  DTBInfo.MPDataOffset      = dtb->MPDataOffset;
  DTBInfo.MPDataSize        = dtb->MPDataSize;
  memscpy (DTBInfo.sha256, sizeof (DTBInfo.sha256), dtb->sha256, sizeof (dtb->sha256));

  if (gEL2ReportForQSEE.MPHashPtr != NULL) {
    memscpy (gEL2ReportForQSEE.MPHashPtr, sizeof (DTBInfo.sha256), DTBInfo.sha256, sizeof (DTBInfo.sha256));
  }

  //
  // Hand the DTB back to the HLOS.
  //
  restoreSrc[0] = AC_VM_HYP;
  restoreSrc[1] = AC_VM_HLOS;
  secure_memset (dtbDest, 0, sizeof (dtbDest));
  dtbDest[0].eDestinationVm = AC_VM_HLOS;
  dtbDest[0].uPermissions   = VM_PERM_RWX;
  dtbDest[0].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dtbDest[0].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  dtbDest[0].ctx            = 0;
  dtbDest[0].uCtxSize       = 0;

  err = ACMapMemoryRangeExt (dtbDest, 1, restoreSrc, 2, &dtbMapping, 1);
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "DTB Data region restore mapping for HLOS failed %d", err);
    result = -KP_ERR_FAILED_UNMAP_REGION;
    goto out;
  }

  smcRsp.data[0] = 0;
  smcRsp.data[1] = 0;
  smcRsp.data[2] = 0;

  if (hyp_make_smc (
        TZ_KP_NOTIFY_RTIC_DTB_ID,
        TZ_KP_NOTIFY_RTIC_DTB_PARAM,
        3u,
        1u,
        1u,
        KernelPhysBase,
        DTBAddress,
        DTBSize,
        &smcRsp
        ) != 0)
  {
    HYP_LOGN (HYP_LOG_ERROR, "SMC call to qsee from hypervisor failed ");
  }

  if (smcRsp.data[0] != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "SMC call resp: %d", smcRsp.data[0]);
  }

  //
  // Locate the MP data from the DTB header.
  //
  if ((DTBInfo.MPCompileVirtAddr < DTBInfo.MPDataOffset) || (DTBInfo.MPCompileVirtAddr == 0) ||
      (DTBInfo.MPDataOffset == 0) || (DTBInfo.MPDataSize == 0))
  {
    result = -KP_INVAL_DATA;
    goto out;
  }

  linux_kernel_base_va = DTBInfo.MPCompileVirtAddr - DTBInfo.MPDataOffset;

  mpAddr = DTBInfo.MPDataOffset + KernelPhysBase;
  if (mpAddr < DTBInfo.MPDataOffset) {
    result = -KP_INVAL_DATA;
    goto out;
  }

  gKernelPhysBaseAddr = KernelPhysBase;

  if (mpAddr + DTBInfo.MPDataSize < mpAddr) {
    result = -KP_INVAL_DTB_DATA;
    goto out;
  }

  err = isHypMemory (mpAddr, DTBInfo.MPDataSize, &isHypMem);
  if ((err != 0) || (isHypMem == TRUE)) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Data Location information in DTB does not appear valid (overlaps with hyp) with the Kernel Phys address provided by ABL");
    result = -KP_ERR_INVAL_REGION;
    goto out;
  }

  //
  // Lock the MP data: read-only to the hypervisor and the HLOS.
  //
  mpDest[0].eDestinationVm = AC_VM_HYP;
  mpDest[0].uPermissions   = VM_PERM_R;
  mpDest[0].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  mpDest[0].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  mpDest[0].ctx            = 0;
  mpDest[0].uCtxSize       = 0;
  mpDest[1].eDestinationVm = AC_VM_HLOS;
  mpDest[1].uPermissions   = VM_PERM_R;
  mpDest[1].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  mpDest[1].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
  mpDest[1].ctx            = 0;
  mpDest[1].uCtxSize       = 0;

  mpMapping.uSize       = DTBInfo.MPDataSize;
  mpMapping.uInputAddr  = mpAddr;
  mpMapping.uOutputAddr = mpAddr;

  err = ACMapMemoryRangeExt (mpDest, 2, &hlosSrc, 1, &mpMapping, 1);
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Data region cannot be access controlled %d", err);
    result = -KP_ERR_FAILED_PROTECT_REGION;
    goto out;
  }

  if (!gKPStaticallyEnabled) {
    result = -KP_ERR_FEATURE_DISABLED;
    goto out;
  }

  err = kp_process_mp_data (mpAddr, DTBInfo.MPDataSize);
  if (err != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failled Processing MPs %d", err);
    result = -KP_ERR_FAILED_PROCESS_MP;
    goto out;
  }

  if (gIsCheckableKernel) {
    //
    // Make the kernel entry page read-only so its first execution faults
    // into KPPFHandler.
    //
    attr.size       = KP_KERNEL_ENTRY_PAGE_SIZE;
    attr.inputAddr  = KernelPhysBase;
    attr.outputAddr = KernelPhysBase;
    attr.perm       = VM_PERM_R;
    attr.shareAttr  = VM_SHARE_INNER;
    attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
    if (VMMap (AC_VM_HLOS, &attr) != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "VMMap Failed for making kernel entry page RO");
      result = -KP_ERR_FAILED_MAP_REGION;
      goto out;
    }

    gKPFeatureEnabled = 1;
    HYP_LOGN (HYP_LOG_DEBUG, "KP: Qualcomm Kernel Protect is Enabled.");
  }

  sDTBLocationSyscallServed = TRUE;
  result                    = KP_SUCCESS;

out:
  rsp->data[2] = 0;
  rsp->data[0] = (uint64)result;
  rsp->data[1] = 0;

  return 0;
}

/**
  The HLOS hands over the region the hypervisor writes its EL2 incident
  reports to. The region is locked read-only for the HLOS, cleared, and set
  up as the HLOS report region.

  Original: 0x8573cd3c
**/
uint64
hyp_share_el2_report_mem_hlos (
  const uintptr_t  EL2ReportMemAddress,
  size_t           EL2ReportMemSize,
  hyp_smc_rsp_t    *rsp
  )
{
  ACVirtualMachineId             hlosSrc  = AC_VM_HLOS;
  boolean                        isHypMem = FALSE;
  ACMapAddrType                  mapping;
  ACDestinationVmAndMemAttrType  dest[2];
  int64_t                        result;

  if (rsp == NULL) {
    return (uint64)-2;
  }

  if (sEL2ReportForHLOSSyscallServed) {
    result = -KP_ERR_SYSCALL_REISSUED;
    goto out;
  }

  if (!gKPStaticallyEnabled || !gKPFeatureEnabled) {
    result = -KP_ERR_FEATURE_DISABLED;
    goto out;
  }

  if ((EL2ReportMemAddress == 0) || (EL2ReportMemSize == 0)) {
    result = -KP_ERR_INVAL_ARGS_NULL;
    goto out;
  }

  if (EL2ReportMemSize + EL2ReportMemAddress < EL2ReportMemSize) {
    result = -KP_ERR_INVAL_ARGS_OVERFLOW;
    goto out;
  }

  if (EL2ReportMemSize < KP_EL2_REPORT_MIN_SIZE) {
    result = -KP_ERR_INSUFFICIENT_REGION_SIZE;
    goto out;
  }

  if ((isHypMemory (EL2ReportMemAddress, EL2ReportMemSize, &isHypMem) != 0) || (isHypMem == TRUE)) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Data Location information in DTB does not appear valid (overlaps with hyp) with the Kernel Phys address provided by ABL");
    result = -KP_ERR_INVAL_REGION;
    goto out;
  }

  dest[0].eDestinationVm = AC_VM_HYP;
  dest[0].uPermissions   = VM_PERM_RW;
  dest[0].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dest[0].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  dest[0].ctx            = 0;
  dest[0].uCtxSize       = 0;
  dest[1].eDestinationVm = AC_VM_HLOS;
  dest[1].uPermissions   = VM_PERM_R;
  dest[1].eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dest[1].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
  dest[1].ctx            = 0;
  dest[1].uCtxSize       = 0;

  mapping.uSize       = EL2ReportMemSize;
  mapping.uInputAddr  = EL2ReportMemAddress;
  mapping.uOutputAddr = EL2ReportMemAddress;

  if (ACMapMemoryRangeExt (dest, 2, &hlosSrc, 1, &mapping, 1) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "EL2 report for HLOS region cannot be access controlled");
    result = -KP_ERR_FAILED_PROTECT_REGION;
    goto out;
  }

  secure_memset ((void *)EL2ReportMemAddress, 0, EL2ReportMemSize);
  kp_populate_report_region_struct (EL2ReportMemAddress, EL2ReportMemSize, &gEL2ReportForHLOS);
  kp_populate_report_header (&gEL2ReportForHLOS);
  result                         = KP_SUCCESS;
  sEL2ReportForHLOSSyscallServed = TRUE;

out:
  rsp->data[1] = 0;
  rsp->data[2] = 0;
  rsp->data[0] = (uint64)result;

  return 0;
}

/**
  The HLOS asks for its memory protection to start: the kernel assets found
  in the MP data are protected, once.

  @return -2 if rsp is NULL, -1 if the hypervisor does not run an AArch64
          EL1, 0 otherwise (the syscall result is in rsp->data[0]).

  Original: 0x8573cf28
**/
uint64
hyp_enable_hlos_mem_protection (
  hyp_smc_rsp_t  *rsp
  )
{
  int64_t  result;

  if (rsp == NULL) {
    return (uint64)-2;
  }

  if ((_ReadStatusReg (hcr_el2) >> 31) == 0) {
    return (uint64)-1;
  }

  if (gKPInitHlosProtectionSequenceDone) {
    result = -KP_ERR_SYSCALL_REISSUED;
  } else if (!gKPStaticallyEnabled || !gKPFeatureEnabled) {
    result = -KP_ERR_FEATURE_DISABLED;
  } else {
    gKPInitHlosProtectionSequenceDone = TRUE;

    if (kp_protect_kernel_assets () != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "kp_protect_kernel_assets failed!");
      result = -KP_ERR_FAILED_PROTECT_REGION;
    } else {
      kp_update_report_header (&gEL2ReportForQSEE);
      result = KP_SUCCESS;
    }
  }

  rsp->data[2] = 0;
  rsp->data[0] = (uint64)result;
  rsp->data[1] = 0;

  return 0;
}

/**
  The HLOS withdraws its EL2 report region: no further reports are written
  to it.

  Original: 0x8573d004
**/
uint64
hyp_invalidate_el2_report_mem_hlos (
  hyp_smc_rsp_t  *rsp
  )
{
  int64_t  result;

  if (rsp == NULL) {
    return (uint64)-2;
  }

  if (sEL2ReportForHLOSSyscallServed != TRUE) {
    result = -KP_ERR_SYSCALL_REISSUED;
  } else {
    kp_set_reportRegionReady (&gEL2ReportForHLOS, FALSE);
    result = KP_SUCCESS;
  }

  rsp->data[1] = 0;
  rsp->data[2] = 0;
  rsp->data[0] = (uint64)result;

  return 0;
}

#endif
