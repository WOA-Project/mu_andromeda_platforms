/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlSMC.c (SC8180X hyp.elf, TZ.XF.5.7).

  HLOS-facing memory assignment SMCs: hyp_assign (move IPA ranges between
  VMs) and ACAllowAccessToSmmuProtectedRegions (debug access to SMMU
  protected regions on non-secure devices).

  The HLOS buffers are validated, mapped into the hypervisor, copied into
  hypervisor-owned buffers and unmapped again before anything is parsed.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2.2) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Buffer limits enforced on the HLOS lists. Stock compiles the IPA list
// limit as "> 0x2000F": the list size is already known to be a multiple
// of 16 there, so both bounds accept the same sizes.
//
#define HYP_ASSIGN_IPA_LIST_MAX_SIZE  0x20000u

//
// VM list limits in bytes: at most 95 (SDM855: 93) source VMs and 95
// (SDM855: 93) destination entries.
//
#if QHYP_SDM855
#define HYP_ASSIGN_SRC_VM_LIST_MAX_SIZE  0x177u
#define HYP_ASSIGN_DST_VM_LIST_MAX_SIZE  0x467u
#else
#define HYP_ASSIGN_SRC_VM_LIST_MAX_SIZE  0x17Fu
#define HYP_ASSIGN_DST_VM_LIST_MAX_SIZE  0x47Fu
#endif

//
// Page alignment checked on every IPA range.
//
#define HYP_ASSIGN_PAGE_MASK  0xFFFull

//
// Content protection (CPZ) VMs: an assignment touching one of them goes
// through ACRemapCPZVmList and cpz_secdisp_validate.
//
#define IS_CPZ_VM(vm)                     \
  (((vm) == AC_VM_CP_TOUCH) ||            \
   ((vm) == AC_VM_CP_BITSTREAM) ||        \
   ((vm) == AC_VM_CP_PIXEL) ||            \
   ((vm) == AC_VM_CP_NON_PIXEL) ||        \
   ((vm) == AC_VM_CP_CAMERA) ||           \
   ((vm) == AC_VM_CP_SECDISP) ||          \
   ((vm) == AC_VM_CP_APP) ||              \
   ((vm) == AC_VM_CP_CAMERA_PREVIEW) ||   \
   ((vm) == AC_VM_CP_NPU) ||              \
   ((vm) == AC_VM_CP_CDSP))

//
// Data
//

/* 0x85759520 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_assign = {
  .smc_id   = 0x2000c16,
  .param_id = 0x1117,
  .flags    = 0x80000000,
  .func     = hyp_assign
};

/* 0x85759538 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_ACAllowAccessToSmmuProtectedRegions = {
  .smc_id   = 0x2000c1a,
  .param_id = 0x115,
  .flags    = 0x80000000,
  .func     = ACAllowAccessToSmmuProtectedRegions
};

//
// Code
//

/**
  Check that every IPA range is non-empty and page aligned.

  Inlined into hyp_assign in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
validate_IPAinfolist (
  hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                  IPAinfoentrycnt
  )
{
  uint32         i;
  cpz_hyp_err_t  ret_status;

  ret_status = CPZ_HYP_SUCCESS;

  for (i = 0; i < IPAinfoentrycnt; i++) {
    if (IPAinfo[i].IPAaddr == 0) {
      ret_status = CPZ_HYP_IPA_ADDRLIST_PTR_ERR;
      break;
    }

    if ((IPAinfo[i].IPAaddr & HYP_ASSIGN_PAGE_MASK) != 0) {
      ret_status = CPZ_HYP_IPA_ADDRUNALIGNED_ERR;
      break;
    }

    if (IPAinfo[i].IPAsize == 0) {
      ret_status = CPZ_HYP_IPA_ADDZEROSIZE_ERR;
      break;
    }

    if ((IPAinfo[i].IPAsize & HYP_ASSIGN_PAGE_MASK) != 0) {
      ret_status = CPZ_HYP_IPA_ADDRSIZEUNALIGNED_ERR;
      break;
    }
  }

  return ret_status;
}

/**
  Validate the HLOS IPA list buffer (pointer, size and wrap-around).

  Inlined into hyp_assign and ACAllowAccessToSmmuProtectedRegions in stock
  (no symbol).
**/
static inline __attribute__ ((always_inline)) err_ret_t
validate_IPAlistBuffer (
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        IPAinfolistsize
  )
{
  err_ret_t  ipa_err;

  ipa_err = hyp_smc_ac_success;

  if (IPAinfo == NULL) {
    ipa_err = hyp_smc_ac_IPAinfonull;
  } else if (IPAinfolistsize == 0) {
    ipa_err = hyp_smc_ac_IPAzerosz;
  } else if ((IPAinfolistsize % sizeof (hyp_memprot_ipa_info_t)) != 0) {
    ipa_err = hyp_smc_ac_IPAsz_na;
  } else if (IPAinfolistsize > HYP_ASSIGN_IPA_LIST_MAX_SIZE) {
    ipa_err = hyp_smc_ac_IPAsz_ovf;
  } else if (((uintptr_t)IPAinfo + IPAinfolistsize) < (uintptr_t)IPAinfo) {
    ipa_err = hyp_smc_ac_IPAsz_ovf;
  }

  return ipa_err;
}

/**
  Validate the HLOS source VM list buffer.

  Inlined into hyp_assign and ACAllowAccessToSmmuProtectedRegions in stock
  (no symbol).
**/
static inline __attribute__ ((always_inline)) err_ret_t
validate_srcVMlistBuffer (
  const uint32  *VMlist,
  uint32        VMlistsize
  )
{
  err_ret_t  vm_err;

  vm_err = hyp_smc_ac_success;

  if (VMlist == NULL) {
    vm_err = hyp_smc_ac_vmnull;
  } else if (VMlistsize == 0) {
    vm_err = hyp_smc_ac_vm_zerosz;
  } else if (VMlistsize < sizeof (uint32)) {
    vm_err = hyp_smc_ac_vm_smlsz;
  } else if (((uintptr_t)VMlist + VMlistsize) < (uintptr_t)VMlist) {
    vm_err = hyp_smc_ac_vm_ovf;
  } else if (VMlistsize > HYP_ASSIGN_SRC_VM_LIST_MAX_SIZE) {
    vm_err = hyp_smc_ac_srcvmSize_fail;
  }

  return vm_err;
}

/**
  Validate the HLOS destination VM list buffer.

  Inlined into hyp_assign in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) err_ret_t
validate_dstVMlistBuffer (
  const hyp_memprot_dstVM_perm_info_t  *VMlist,
  uint32                               VMlistsize
  )
{
  err_ret_t  vm_err;

  vm_err = hyp_smc_ac_success;

  if (VMlist == NULL) {
    vm_err = hyp_smc_ac_vmnull;
  } else if (VMlistsize == 0) {
    vm_err = hyp_smc_ac_vm_zerosz;
  } else if (  (VMlistsize < sizeof (hyp_memprot_dstVM_perm_info_t))
            || ((VMlistsize % sizeof (hyp_memprot_dstVM_perm_info_t)) != 0))
  {
    vm_err = hyp_smc_ac_vm_smlsz;
  } else if (VMlistsize > HYP_ASSIGN_DST_VM_LIST_MAX_SIZE) {
    vm_err = hyp_smc_ac_dstvmSize_fail;
  } else if (((uintptr_t)VMlist + VMlistsize) < (uintptr_t)VMlist) {
    vm_err = hyp_smc_ac_vm_ovf;
  }

  return vm_err;
}

/**
  Allocate the hypervisor copies of the HLOS lists and map the HLOS buffers
  RW into the hypervisor stage-1 so they can be copied.

  The destination list is optional (dstVMlistsize == 0). Each HLOS buffer
  is rejected if it overlaps hypervisor memory.

  On failure every allocated copy is freed and the caller's pointer to it
  cleared. SDM855 leaves the pointers set.

  Original: 0x857230f0
**/
static err_ret_t
mapBuffersToHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  boolean      isHypMem;
  err_ret_t    err;
  IxErrnoType  ret;
  VMMapAttr_t  map_attr;

  err      = hyp_smc_ac_failure;
  isHypMem = FALSE;

  if ((IPAinfo_hyp == NULL) || ((*IPAinfo_hyp = hyp_malloc (IPAinfolistsize)) == NULL)) {
    err = hyp_smc_ac_IPAS_malloc;
    goto cleanup;
  }

  if (srcVMlist_hyp == NULL) {
    err = hyp_smc_ac_vmSnull;
    goto cleanup;
  }

  *srcVMlist_hyp = hyp_malloc (srcVMlistsize);
  if (*srcVMlist_hyp == NULL) {
    err = hyp_smc_ac_vmSmalloc;
    goto cleanup;
  }

  if (dstVMlistsize != 0) {
    *destVMlist_hyp = hyp_malloc (dstVMlistsize);
    if (*destVMlist_hyp == NULL) {
      err = hyp_smc_ac_vmSmalloc;
      goto cleanup;
    }
  }

  //
  // IPA list
  //
  ret = isHypMemory ((uint64_t)IPAinfo, IPAinfolistsize, &isHypMem);
  if ((ret != E_SUCCESS) || (isHypMem == TRUE)) {
    HYP_LOGN (HYP_LOG_ERROR, "HLOS attempted to pass Hypervisor memory as IPAinfo ptr - EC: %d isHypMem: %d", ret, isHypMem);
    goto cleanup;
  }

  map_attr.size            = IPAinfolistsize;
  map_attr.inputAddr       = (uint64_t)IPAinfo;
  map_attr.outputAddr      = (uint64_t)IPAinfo;
  map_attr.perm            = VM_PERM_RW;
  map_attr.shareAttr       = VM_SHARE_INNER;
  map_attr.cacheAttr       = VM_CACHE_OUTER_WB_INNER_WB;
  map_attr.vmParam.vmFlags = VM_FLAGS_VERIFY_OWNER;
  if (VMMapExt (AC_VM_HYP, &map_attr) != E_SUCCESS) {
    err = hyp_smc_ac_IPAvmm_fail;
    goto cleanup;
  }

  //
  // Source VM list
  //
  ret = isHypMemory ((uint64_t)sourceVMlist, srcVMlistsize, &isHypMem);
  if ((ret != E_SUCCESS) || (isHypMem == TRUE)) {
    hyp_log (HYP_LOG_ERROR, "HLOS attempted to pass Hypervisor memory as sourceVMlist ptr - EC: %d isHypMem: %d", ret, isHypMem);
    goto cleanup;
  }

  map_attr.size            = srcVMlistsize;
  map_attr.inputAddr       = (uint64_t)sourceVMlist;
  map_attr.outputAddr      = (uint64_t)sourceVMlist;
  map_attr.perm            = VM_PERM_RW;
  map_attr.shareAttr       = VM_SHARE_INNER;
  map_attr.cacheAttr       = VM_CACHE_OUTER_WB_INNER_WB;
  map_attr.vmParam.vmFlags = VM_FLAGS_VERIFY_OWNER;
  if (VMMapExt (AC_VM_HYP, &map_attr) != E_SUCCESS) {
    err = hyp_smc_ac_vm_vmm;
    goto cleanup;
  }

  //
  // Destination VM list (optional)
  //
  if (dstVMlistsize != 0) {
    ret = isHypMemory ((uint64_t)destVMlist, dstVMlistsize, &isHypMem);
    if ((ret != E_SUCCESS) || (isHypMem == TRUE)) {
      hyp_log (HYP_LOG_ERROR, "HLOS attempted to pass Hypervisor memory as destVMlist ptr - EC: %d isHypMem: %d", ret, isHypMem);
      goto cleanup;
    }

    map_attr.size            = dstVMlistsize;
    map_attr.inputAddr       = (uint64_t)destVMlist;
    map_attr.outputAddr      = (uint64_t)destVMlist;
    map_attr.perm            = VM_PERM_RW;
    map_attr.shareAttr       = VM_SHARE_INNER;
    map_attr.cacheAttr       = VM_CACHE_OUTER_WB_INNER_WB;
    map_attr.vmParam.vmFlags = VM_FLAGS_VERIFY_OWNER;
    if (VMMapExt (AC_VM_HYP, &map_attr) != E_SUCCESS) {
      err = hyp_smc_ac_vm_vmm;
      goto cleanup;
    }

    cache_d_inval_region ((v_addr_t)destVMlist, dstVMlistsize);
  }

  cache_d_inval_region ((v_addr_t)sourceVMlist, srcVMlistsize);
  cache_d_inval_region ((v_addr_t)IPAinfo, IPAinfolistsize);

  return hyp_smc_ac_success;

cleanup:
  if ((IPAinfo_hyp != NULL) && (*IPAinfo_hyp != NULL)) {
    hyp_free (*IPAinfo_hyp);
 #if !QHYP_SDM855
    *IPAinfo_hyp = NULL;
 #endif
  }

  if ((srcVMlist_hyp != NULL) && (*srcVMlist_hyp != NULL)) {
    hyp_free (*srcVMlist_hyp);
 #if !QHYP_SDM855
    *srcVMlist_hyp = NULL;
 #endif
  }

  if ((destVMlist_hyp != NULL) && (*destVMlist_hyp != NULL)) {
    hyp_free (*destVMlist_hyp);
 #if !QHYP_SDM855
    *destVMlist_hyp = NULL;
 #endif
  }

  return err;
}

/**
  Copy the IPA, source VM and destination VM lists (already mapped into the
  hypervisor by mapBuffersToHyp) into the hypervisor-owned buffers.

  The IPA list comes straight from HLOS and may be unaligned, hence the
  packed hyp_memprot_ipa_info_t (byte-wise copies, as in stock). The copies
  are field by field: clang would turn whole-struct assignments into memcpy
  calls, which stock (LLVM 4) expanded inline.

  Original: 0x85722a84
**/
void
copyBuffersToHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  uint32  i;

  for (i = 0; i < IPAinfolistsize / sizeof (hyp_memprot_ipa_info_t); i++) {
    (*IPAinfo_hyp)[i].IPAaddr = IPAinfo[i].IPAaddr;
    (*IPAinfo_hyp)[i].IPAsize = IPAinfo[i].IPAsize;
  }

  for (i = 0; i < srcVMlistsize / sizeof (uint32); i++) {
    (*srcVMlist_hyp)[i] = sourceVMlist[i];
  }

  for (i = 0; i < dstVMlistsize / sizeof (hyp_memprot_dstVM_perm_info_t); i++) {
    (*destVMlist_hyp)[i].dstVM     = destVMlist[i].dstVM;
    (*destVMlist_hyp)[i].dstVMperm = destVMlist[i].dstVMperm;
    (*destVMlist_hyp)[i].ctx       = destVMlist[i].ctx;
    (*destVMlist_hyp)[i].ctxsize   = destVMlist[i].ctxsize;
  }
}

#if QHYP_SDM855

/**
  Unmap the HLOS buffers mapped by mapBuffersToHyp.

  On failure the hypervisor copies are freed but, as in stock, the caller's
  pointers are not cleared, so hyp_assign frees them again on exit.

  Original: 0x85724328
**/
static err_ret_t
unmapBuffersFromHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  err_ret_t  err;

  err = hyp_smc_ac_vm_vmu;

  if (VMUnmap (AC_VM_HYP, (uint64_t)IPAinfo, IPAinfolistsize) != E_SUCCESS) {
    err = hyp_smc_ac_IPAvmu_fail;
    goto cleanup;
  }

  if (VMUnmap (AC_VM_HYP, (uint64_t)sourceVMlist, srcVMlistsize) != E_SUCCESS) {
    goto cleanup;
  }

  if (dstVMlistsize != 0) {
    if (VMUnmap (AC_VM_HYP, (uint64_t)destVMlist, dstVMlistsize) != E_SUCCESS) {
      goto cleanup;
    }
  }

  return hyp_smc_ac_success;

cleanup:
  if ((IPAinfo_hyp != NULL) && (*IPAinfo_hyp != NULL)) {
    hyp_free (*IPAinfo_hyp);
  }

  if ((srcVMlist_hyp != NULL) && (*srcVMlist_hyp != NULL)) {
    hyp_free (*srcVMlist_hyp);
  }

  if ((destVMlist_hyp != NULL) && (*destVMlist_hyp != NULL)) {
    hyp_free (*destVMlist_hyp);
  }

  return err;
}

#else

/**
  Unmap the HLOS buffers mapped by mapBuffersToHyp. The hypervisor copies
  are left to the caller.

  Original: 0x8572336c
**/
static err_ret_t
unmapBuffersFromHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize
  )
{
  err_ret_t  err;

  err = hyp_smc_ac_vm_vmu;

  if (VMUnmap (AC_VM_HYP, (uint64_t)IPAinfo, IPAinfolistsize) != E_SUCCESS) {
    err = hyp_smc_ac_IPAvmu_fail;
    goto exit;
  }

  if (VMUnmap (AC_VM_HYP, (uint64_t)sourceVMlist, srcVMlistsize) != E_SUCCESS) {
    goto exit;
  }

  if (dstVMlistsize != 0) {
    if (VMUnmap (AC_VM_HYP, (uint64_t)destVMlist, dstVMlistsize) != E_SUCCESS) {
      goto exit;
    }
  }

  err = hyp_smc_ac_success;

exit:
  return err;
}

#endif

/**
  hyp_assign SMC: reassign IPA ranges from the source VMs to the
  destination VMs with the requested permissions.

  The result code goes to rsp->data[0]: hyp_smc_ac_* (0x1xxxxxxx) for
  buffer errors, the same plus hyp_smc_ac_marker (0x2xxxxxxx) for errors
  on the destination list and from the map/unmap helpers, or the
  cpz_hyp_err_t / ACMapMemoryRange result.

  On SDM855, as in stock, a map/unmap helper failure frees the hypervisor
  copies without clearing the pointers, so they are freed again on exit.

  Original: 0x85722bfc
**/
uint64
hyp_assign (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  uint64                               spare,
  hyp_smc_rsp_t                        *rsp
  )
{
  hyp_memprot_dstVM_perm_info_t  *destVMlist_hyp;
  uint32                         *srcVMlist_hyp;
  hyp_memprot_ipa_info_t         *IPAinfo_hyp;
  SmcErrnoType                   smc_err;
  uint32                         assign_call;
  int32                          final_res;
  int                            err;
  err_ret_t                      int_err;
  uint32                         dstVMlistcnt;
  uint32                         srcVMlistcnt;
  uint32                         i;
  uint32                         ipaentrycount;

  destVMlist_hyp = NULL;
  srcVMlist_hyp  = NULL;
  IPAinfo_hyp    = NULL;
  smc_err        = SMC_ERR_SYSCALL_FAILED;
  assign_call    = 0;
  err            = 0;

  if (rsp == NULL) {
    return SMC_ERR_SYSCALL_FAILED;
  }

  if (spare != 0) {
    final_res = hyp_smc_ac_failure;
    goto exit;
  }

  int_err = validate_IPAlistBuffer (IPAinfo, IPAinfolistsize);
  if (int_err != hyp_smc_ac_success) {
    final_res = int_err;
    goto exit;
  }

  int_err = validate_srcVMlistBuffer (sourceVMlist, srcVMlistsize);
  if (int_err != hyp_smc_ac_success) {
    final_res = int_err;
    goto exit;
  }

  int_err = validate_dstVMlistBuffer (destVMlist, dstVMlistsize);
  if (int_err != hyp_smc_ac_success) {
    final_res = int_err + hyp_smc_ac_marker;
    goto exit;
  }

  //
  // Bring the lists into hypervisor memory before parsing them.
  //
  int_err = mapBuffersToHyp (
              IPAinfo,
              IPAinfolistsize,
              &IPAinfo_hyp,
              sourceVMlist,
              srcVMlistsize,
              &srcVMlist_hyp,
              destVMlist,
              dstVMlistsize,
              &destVMlist_hyp
              );
  if (int_err != hyp_smc_ac_success) {
    final_res = int_err + hyp_smc_ac_marker;
    goto exit;
  }

  copyBuffersToHyp (
    IPAinfo,
    IPAinfolistsize,
    &IPAinfo_hyp,
    sourceVMlist,
    srcVMlistsize,
    &srcVMlist_hyp,
    destVMlist,
    dstVMlistsize,
    &destVMlist_hyp
    );

  int_err = unmapBuffersFromHyp (
              IPAinfo,
              IPAinfolistsize,
 #if QHYP_SDM855
              &IPAinfo_hyp,
              sourceVMlist,
              srcVMlistsize,
              &srcVMlist_hyp,
              destVMlist,
              dstVMlistsize,
              &destVMlist_hyp
 #else
              sourceVMlist,
              srcVMlistsize,
              destVMlist,
              dstVMlistsize
 #endif
              );
  if (int_err != hyp_smc_ac_success) {
    final_res = int_err + hyp_smc_ac_marker;
    goto exit;
  }

  if (qhee_hyp_assign_pre_validation (IPAinfo_hyp, IPAinfolistsize, srcVMlist_hyp, srcVMlistsize, destVMlist_hyp, dstVMlistsize) != 0) {
    final_res = hyp_smc_ac_prevalidation_fail;
    goto exit;
  }

  ipaentrycount = IPAinfolistsize / sizeof (hyp_memprot_ipa_info_t);
  srcVMlistcnt  = srcVMlistsize / sizeof (uint32);
  dstVMlistcnt  = dstVMlistsize / sizeof (hyp_memprot_dstVM_perm_info_t);

  //
  // With the SHM bridge enabled, TZ can be neither a source nor a
  // destination.
  //
  if (bSHMBridgeHypEnabled) {
    for (i = 0; i < srcVMlistcnt; i++) {
      if (srcVMlist_hyp[i] == AC_VM_TZ) {
        err = hyp_smc_ac_tz_vm_not_allowed;
        break;
      }
    }

    for (i = 0; i < dstVMlistcnt; i++) {
      if (destVMlist_hyp[i].dstVM == AC_VM_TZ) {
        err = hyp_smc_ac_tz_vm_not_allowed;
        break;
      }
    }

    if (err != 0) {
      final_res = err + hyp_smc_ac_marker;
      goto exit;
    }
  }

  //
  // Content protection assignments: the destination list is searched
  // first, the source list only if no destination is a CPZ VM.
  //
  for (i = 0; i < dstVMlistcnt; i++) {
    if (IS_CPZ_VM (destVMlist_hyp[i].dstVM)) {
      assign_call = 1;
      break;
    }
  }

  if (assign_call == 0) {
    for (i = 0; i < srcVMlistcnt; i++) {
      if (IS_CPZ_VM (srcVMlist_hyp[i])) {
        assign_call = 1;
        break;
      }
    }
  }

  if (assign_call != 0) {
    final_res = ACRemapCPZVmList (srcVMlist_hyp, srcVMlistcnt, destVMlist_hyp, dstVMlistcnt);
    if (final_res != 0) {
      goto exit;
    }

    final_res = cpz_secdisp_validate (IPAinfo_hyp, ipaentrycount, srcVMlist_hyp, srcVMlistcnt, destVMlist_hyp, dstVMlistcnt);
    if (final_res != 0) {
      goto exit;
    }
  }

  final_res = validate_IPAinfolist (IPAinfo_hyp, ipaentrycount);
  if (final_res != 0) {
    goto exit;
  }

  final_res = ACMapMemoryRange (destVMlist_hyp, dstVMlistcnt, srcVMlist_hyp, srcVMlistcnt, IPAinfo_hyp, ipaentrycount);
  if (final_res == 0) {
    smc_err = SMC_SUCCESS;
  }

exit:
  if (IPAinfo_hyp != NULL) {
    hyp_free (IPAinfo_hyp);
  }

  if (srcVMlist_hyp != NULL) {
    hyp_free (srcVMlist_hyp);
  }

  if (destVMlist_hyp != NULL) {
    hyp_free (destVMlist_hyp);
  }

  rsp->data[1] = 0;
  rsp->data[2] = 0;
  rsp->data[0] = final_res;

  return smc_err;
}

/**
  Open SMMU-protected ranges up to the given VMs on non-secure devices.

  Every IPA range must lie inside one of the debugWhiteList regions. The
  ranges are then mapped RW into the stage-2 table of each source VM, as
  device memory when they fall in a device region.

  Original: 0x85723448
**/
uint64
ACAllowAccessToSmmuProtectedRegions (
  const uint32                  *VMlist,
  uint32                        VMlistsize,
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        IPAinfolistsize,
  uint64                        spare,
  hyp_smc_rsp_t                 *rsp
  )
{
  boolean                 bIsWithinWhiteList;
  uint64                  uSmcRet;
  uint32                  pRetVal;
  uint32                  *srcVMlist_hyp;
  hyp_memprot_ipa_info_t  *IPAinfo_hyp;
  AC_ERROR_CODE           eRet;
  int32                   final_res;
  err_ret_t               uErr;
  uint32                  i;
  uint32                  uNumVMList;
  uint32                  uNumMappings;
  uint32                  j;
  ACVirtualMachineId      eVm;
  uint32                  uStatus;
  VMMapAttr_t             mapattr;

  uSmcRet            = (uint64)SMC_ERR_SYSCALL_FAILED;
  pRetVal            = 0xFF;
  srcVMlist_hyp      = NULL;
  IPAinfo_hyp        = NULL;
  bIsWithinWhiteList = FALSE;

  {
    bool32  bIsNonSecureDevice;

    if (ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice) != AC_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "Cannot determine device is secure or non-secure");
      final_res = AC_ERR_INCORRECT_DEVICE;
      goto exit;
    }

    if (!bIsNonSecureDevice) {
      HYP_LOGN (HYP_LOG_ERROR, "Cannot use this feature on secure devices");
      final_res = AC_ERR_ITS_A_SECURE_DEVICE;
      goto exit;
    }

    uErr = validate_IPAlistBuffer (IPAinfo, IPAinfolistsize);
    if (uErr != hyp_smc_ac_success) {
      final_res = uErr;
      HYP_LOGN (HYP_LOG_ERROR, "validate_IPAlist failed");
      goto exit;
    }

    uErr = validate_srcVMlistBuffer (VMlist, VMlistsize);
    if (uErr != hyp_smc_ac_success) {
      final_res = uErr;
      hyp_log (HYP_LOG_ERROR, "validate_VMlist src failed");
      goto exit;
    }
  }

  uErr = mapBuffersToHyp (IPAinfo, IPAinfolistsize, &IPAinfo_hyp, VMlist, VMlistsize, &srcVMlist_hyp, NULL, 0, NULL);
  if (uErr != hyp_smc_ac_success) {
    final_res = uErr + hyp_smc_ac_marker;
    hyp_log (HYP_LOG_ERROR, "mapAndCopyIPAList failed");
    goto exit;
  }

  copyBuffersToHyp (IPAinfo, IPAinfolistsize, &IPAinfo_hyp, VMlist, VMlistsize, &srcVMlist_hyp, NULL, 0, NULL);

 #if QHYP_SDM855
  uErr = unmapBuffersFromHyp (IPAinfo, IPAinfolistsize, &IPAinfo_hyp, VMlist, VMlistsize, &srcVMlist_hyp, NULL, 0, NULL);
 #else
  uErr = unmapBuffersFromHyp (IPAinfo, IPAinfolistsize, VMlist, VMlistsize, NULL, 0);
 #endif
  if (uErr != hyp_smc_ac_success) {
    final_res = uErr + hyp_smc_ac_marker;
    hyp_log (HYP_LOG_ERROR, "mapAndCopyDestVMList failed");
    goto exit;
  }

  uNumVMList = VMlistsize / sizeof (uint32);
  for (i = 0; i < uNumVMList; i++) {
    if (srcVMlist_hyp[i] >= AC_VM_LAST) {
      HYP_LOGN (HYP_LOG_ERROR, "Invalid Source");
      final_res = AC_ERR_INCORRECT_VM;
      goto exit;
    }
  }

  //
  // Every IPA range must be covered by a whitelist region. As in stock,
  // pRetVal keeps its last value between ranges, and a range check failure
  // only stops the scan if the current range is not yet whitelisted.
  //
  uNumMappings = IPAinfolistsize / sizeof (hyp_memprot_ipa_info_t);
  final_res    = 0;

  for (i = 0; i < uNumMappings; i++) {
    bIsWithinWhiteList = FALSE;

    for (j = 0; j < uDebugWhiteListCount; j++) {
      eRet = ACIsWithinRange (
               IPAinfo_hyp[i].IPAaddr,
               IPAinfo_hyp[i].IPAsize,
               debugWhiteList[j].uMemoryStart,
               debugWhiteList[j].uMemorySize,
               &pRetVal
               );
      if (eRet != AC_SUCCESS) {
        HYP_LOGN (HYP_LOG_ERROR, "ACIsWithinRange failed");
        final_res = AC_ERR_API_FAILED;
        break;
      }

      if (pRetVal == 0) {
        bIsWithinWhiteList = TRUE;
      }
    }

    if (!bIsWithinWhiteList) {
      break;
    }
  }

  if (final_res != 0) {
    goto exit;
  }

  if (!bIsWithinWhiteList) {
    HYP_LOGN (HYP_LOG_ERROR, "Not Allowed to open up the given ranges");
    final_res = AC_ERR_NOT_IN_WHITELIST;
    goto exit;
  }

  //
  // Map every range into every source VM. A range check failure or an
  // invalid range abandons the current VM and moves on to the next one;
  // only the outcome for the last VM is reported and the VMMap result is
  // ignored, as in stock. As in stock, cacheAttr is left unset for a range
  // type other than 0, 1 or 2 (ACIsDeviceMemoryRange only reports those).
  //
  eRet = AC_SUCCESS;

  for (i = 0; i < uNumVMList; i++) {
    eVm = srcVMlist_hyp[i];

    for (j = 0; j < uNumMappings; j++) {
      mapattr.size       = IPAinfo_hyp[j].IPAsize;
      mapattr.inputAddr  = IPAinfo_hyp[j].IPAaddr;
      mapattr.outputAddr = IPAinfo_hyp[j].IPAaddr;
      mapattr.perm       = VM_PERM_RW;
      mapattr.shareAttr  = VM_SHARE_NONE;

      eRet = ACIsDeviceMemoryRange (IPAinfo_hyp[j].IPAaddr, IPAinfo_hyp[j].IPAsize, &uStatus);
      if (eRet != AC_SUCCESS) {
        break;
      }

      if (uStatus == 0) {
        mapattr.cacheAttr = VM_CACHE_DEVICE_nGnRE;
      } else if (uStatus == 1) {
        mapattr.cacheAttr = VM_CACHE_OUTER_WB_INNER_WB;
      } else if (uStatus == 2) {
        eRet = AC_ERR_OVERLAPPING_MEMORY;
        break;
      }

      VMMap (eVm, &mapattr);
    }
  }

  final_res = eRet;

  if (eRet == AC_SUCCESS) {
    uSmcRet = SMC_SUCCESS;
  }

exit:
  if (rsp != NULL) {
    rsp->data[1] = 0;
    rsp->data[2] = 0;
    rsp->data[0] = final_res;
  }

  if (IPAinfo_hyp != NULL) {
    hyp_free (IPAinfo_hyp);
  }

  if (srcVMlist_hyp != NULL) {
    hyp_free (srcVMlist_hyp);
  }

  return uSmcRet;
}
