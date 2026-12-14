/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Kernel protection: registration with the hypervisor trap path, the EL1
  permission fault and TVM (trap virtual memory controls) handlers.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

#define HCR_EL2_TVM  (1ULL << 26)
#define ESR_EL2_ISV  24

#define KP_PERM_FAULT_DATA_COUNT  256

/* TZ: share the EL2 report region with QSEE */
#define TZ_KP_SHARE_EL2_REPORT_QSEE_ID     0x02001903u
#define TZ_KP_SHARE_EL2_REPORT_QSEE_PARAM  0x80000022u
#define KP_REPORT_REGION_SIZE              0x1000u

//
// Data
//
/* 0x85782578 HYP_RW */
static uint32_t  kp_perm_fault_data_index;

/* 0x85782580 HYP_RW */
static kp_perm_fault_t  kp_perm_fault_data[KP_PERM_FAULT_DATA_COUNT];

/* 0x85783d80 HYP_RW */
static hyp_mutex_t  kp_fault_data_mutex;

/* 0x858bb4e8 HYP_ZI */
boolean  gKPStaticallyEnabled;

/* 0x858bb4e9 HYP_ZI */
static boolean  gKPInitProtectionSequenceDone;

/* 0x858bb4f0 HYP_ZI */
static hypxTVMHandler  *gTrapTVMHandler;

/* 0x858bb4f8 HYP_ZI */
uint32_t  gTVMEnableFlag;

//
// Code
//

/**
  TVM trap: an EL1 write to a virtual memory control register.

  @return 0 to let the write through, ~0 to block it.

  Original: 0x8573c104
**/
uint64
KPTVMHandler (
  uint64  write_val
  )
{
  return (kp_handle_tvm_fault () != 0) ? (uint64)-1 : 0;
}

/**
  Install the TVM handler and trap EL1 writes to the VM control registers.

  Original: 0x8573c120
**/
void
kp_enable_tvm (
  void
  )
{
  if (gTrapTVMHandler != NULL) {
    *gTrapTVMHandler = KPTVMHandler;
    _WriteStatusReg (hcr_el2, _ReadStatusReg (hcr_el2) | HCR_EL2_TVM);
  }
}

/**
  Stop trapping EL1 writes to the VM control registers.

  Original: 0x8573c148
**/
void
kp_disable_tvm (
  void
  )
{
  _WriteStatusReg (hcr_el2, _ReadStatusReg (hcr_el2) & ~HCR_EL2_TVM);
}

/**
  Record a permission fault in the kp_perm_fault_data ring.

  Original: 0x8573c158
**/
void
kp_add_perm_fault_info (
  uintptr_t  addr,
  uintptr_t  vaddr,
  _Bool      isv_valid
  )
{
  kp_perm_fault_t  *entry;

  hyp_mutex_lock (&kp_fault_data_mutex);

  if (kp_perm_fault_data_index >= KP_PERM_FAULT_DATA_COUNT) {
    kp_perm_fault_data_index = 0;
  }

  entry                         = &kp_perm_fault_data[kp_perm_fault_data_index];
  entry->kp_perm_fault_isv_data = isv_valid;
  entry->kp_perm_fault_addr     = addr;
  entry->kp_perm_fault_virtaddr = vaddr;

  kp_perm_fault_data[kp_perm_fault_data_index++].kp_perm_fault_core_data = hyp_current_cpu ();

  hyp_mutex_unlock (&kp_fault_data_mutex);
}

/**
  Stage 2 permission fault from HLOS.

  An instruction fetch (InD) can only be the first one from the kernel entry
  page, which is then given back to HLOS read/write/execute. A data write is
  translated to its IPA when the EL1 MMU is on, recorded, and checked against
  the protected assets (and emulated when allowed).

  @return 0 when handled, ~0 otherwise.

  Original: 0x8573c1ec
**/
uint64_t
KPPFHandler (
  uintptr_t  faddr,
  uint64_t   write_val,
  size_t     size,
  _Bool      InD
  )
{
  VMMapAttr_t  attr;
  uintptr_t    ipa;
  uint64       esr;
  uint64       pa;
  _Bool        isv_valid;

  if (!gKPStaticallyEnabled || !gKPFeatureEnabled) {
    return (uint64_t)-1;
  }

  if (InD) {
    if ((gKernelPhysBaseAddr != faddr) || gKPInitProtectionSequenceDone) {
      return (uint64_t)-1;
    }

    gKPInitProtectionSequenceDone = TRUE;

    attr.size       = 0x1000;
    attr.inputAddr  = faddr;
    attr.outputAddr = faddr;
    attr.perm       = VM_PERM_RWX;
    attr.shareAttr  = VM_SHARE_INNER;
    attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
    if (VMMap (AC_VM_HLOS, &attr) != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "VMMap Failed for making kernel entry page RO");
      return (uint64_t)-1;
    }

    hyp_mutex_init (&kp_fault_data_mutex);

    return 0;
  }

  if (!gEL2ProtectionEnabled) {
    return (uint64_t)-1;
  }

  ipa = faddr;
  esr = _ReadStatusReg (esr_el2);

  if (_ReadStatusReg (sctlr_el1) & 1) {
    if (!gTVMEnableFlag) {
      kp_calc_update_kaslr_offset (_ReadStatusReg (vbar_el1));
    }

    pa = get_ipa_perm_abort (faddr, TRUE);
    if (pa == 0xfff) {
      HYP_LOGN (HYP_LOG_ERROR, "Converting VA->IPA on Perm Fault Failed!");
      return (uint64_t)-1;
    }

    ipa = pa | (faddr & 0xfff);
  }

  isv_valid = (esr >> ESR_EL2_ISV) & 1;
  size      = 1 << (uint32_t)size;

  kp_add_perm_fault_info (ipa, faddr, isv_valid);

  if (kp_validate_access_and_emulate (ipa, size, write_val, isv_valid) != 0) {
    return (uint64_t)-1;
  }

  return 0;
}

/**
  Read the "enable_kp" property of "/kp/general".

  @return 0, or 1 when the property is missing.

  Original: 0x8573c398
**/
int
kp_read_dev_cfg_property (
  uint32_t  *proValue
  )
{
  DALSYSPropertyVar  prop_var;
  DALSYSMemAddr      hProps[2];

  if ((DALSYS_GetDALPropertyHandleStr ("/kp/general", hProps) != 0) ||
      (DALSYS_GetPropertyValue (hProps, "enable_kp", 0, &prop_var) != 0))
  {
    return 1;
  }

  *proValue = prop_var.Val.dwVal;
  return 0;
}

/**
  Hand a zeroed page to QSEE for the EL2 incident report and set up its
  report region. The page is freed again if QSEE does not take it.

  Original: 0x8573c420
**/
void
kp_share_report_region_with_qsee (
  void
  )
{
  uint64         *buf;
  hyp_smc_rsp_t  rsp;

  buf = hyp_alloc_buffer_aligned (KP_REPORT_REGION_SIZE, VM_PERM_RW, VM_SHARE_NONE, VM_CACHE_OUTER_WB_INNER_WB);
  if (buf == NULL) {
    return;
  }

  secure_memset (buf, 0, KP_REPORT_REGION_SIZE);

  if (hyp_make_smc (
        TZ_KP_SHARE_EL2_REPORT_QSEE_ID,
        TZ_KP_SHARE_EL2_REPORT_QSEE_PARAM,
        0x7FFFFFFFu,
        1u,
        1u,
        buf,
        KP_REPORT_REGION_SIZE,
        &rsp
        ) != 0)
  {
    HYP_LOGN (HYP_LOG_ERROR, "Prividing EL2 report Address to QSEE returned Failure");
  } else if (rsp.data[0] != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Prividing EL2 report Address to QSEE provided Failed response");
  } else {
    kp_populate_report_region_struct ((uintptr_t)buf, KP_REPORT_REGION_SIZE, &gEL2ReportForQSEE);
    kp_populate_report_header (&gEL2ReportForQSEE);

    return;
  }

  hyp_free_buffer_aligned (buf, KP_REPORT_REGION_SIZE);
}

/**
  Register kernel protection with the hypervisor trap path when the
  "enable_kp" property is set: the permission fault handler is returned in
  pf_handler and the TVM handler slot is remembered for kp_enable_tvm.

  @return 0 when kernel protection is enabled, 1 otherwise.

  Original: 0x8573c524
**/
int
kp_register (
  hypxTVMHandler  *trap_handler,
  hypxPFHandler   *pf_handler
  )
{
  uint32_t  enable_kp;

  kp_share_report_region_with_qsee ();

  if (kp_read_dev_cfg_property (&enable_kp) != 0) {
    return 1;
  }

  gKPStaticallyEnabled = (enable_kp != 0);

  if (!enable_kp) {
    return 1;
  }

  if (pf_handler != NULL) {
    *pf_handler = (hypxPFHandler)KPPFHandler;
  }

  if (trap_handler != NULL) {
    gTrapTVMHandler = trap_handler;
  }

  return 0;
}

#endif
