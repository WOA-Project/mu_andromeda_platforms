/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_validate_mp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Handling of HLOS writes to protected kernel pages: the faulting write is
  matched against the MP asset lists, checked against the authorized
  writers, emulated or refused, and reported. Writes the hypervisor cannot
  decode (no ISV) are let through by unprotecting the page until the next
  TVM trap, where the page is protected again and checked.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

/* mp_section_t.attributes */
#define MP_ATTR_KERNEL_TEXT  0x10
#define MP_ATTR_ENFORCE      0x20
#define MP_ATTR_SKIP         0x40
#define MP_ATTR_WRITE_ONCE   0x1000

/* rtic_mp_monitor_t.mp_category */
#define MP_CATEGORY_WO_KNOWN    4
#define MP_CATEGORY_WO_UNKNOWN  5
#define MP_CATEGORY_BL          6

/* el2_actor_report_t.asset_category of the write-once and black-listed lists */
#define KP_REPORT_CATEGORY_WO_KNOWN    2
#define KP_REPORT_CATEGORY_WO_UNKNOWN  3
#define KP_REPORT_CATEGORY_BL          4

#define KP_REPORT_TYPE_INCIDENT  1

#define MP_NUM_WRITERS    2
#define KP_PAGE_SIZE      0x1000u
#define KP_PAGE_MASK      0xfffULL
#define KP_TASK_COMM_LEN  16
#define KP_IPA_FAULT      0xfff

//
// Data
//
/* 0x85784300 HYP_RW */
static boolean  el1_mmu_enabled;

/* 0x85784301 HYP_RW */
static boolean  gKASLROffsetSet;

/* 0x85784302 HYP_RW */
static boolean  valid_write;

/* 0x85784308 HYP_RW */
static uintptr_t  asset_pa_start;

/* 0x85784310 HYP_RW */
static uintptr_t  gKASLROffset;

/* 0x85784318 HYP_RW */
static uintptr_t  kernel_runtime_VA_end;

/* 0x85784320 HYP_RW */
static uintptr_t  kernel_runtime_VA_start;

/* 0x85784328 HYP_RW */
static uintptr_t  kernel_text_VA_end;

/* 0x85784330 HYP_RW */
static uintptr_t  kernel_text_VA_start;

/* 0x85784338 HYP_RW */
uintptr_t  linux_kernel_base_va;

/* 0x85784340 HYP_RW */
static el2_actor_report_t  report;

/* 0x858bb518 HYP_ZI */
static boolean  emulate_operation;

/* 0x858bb519 HYP_ZI */
static boolean  protected_asset;

/* 0x858bb51a HYP_ZI */
static boolean  continue_scan_same_list;

/* 0x858bb51b HYP_ZI */
static boolean  enforce;

/* 0x858bb51c HYP_ZI */
static boolean  code;

/* 0x858bb520 HYP_ZI */
static kp_temp_unprotection_region_t  *kp_temp_unprotection_region_head;

/* 0x858bb528 HYP_ZI */
static kp_temp_unprotection_region_t  *kp_temp_unprotection_region_tail;

//
// Code
//

/**
  Kernel compile-time VA to runtime VA, once the KASLR offset is known.

  Original: 0x8573eef8
**/
uintptr_t
kp_kernel_compileVA_to_runtimeVA (
  uintptr_t  compileVA
  )
{
  if (!gKASLROffsetSet || (linux_kernel_base_va > compileVA)) {
    return compileVA;
  }

  if (rtic_mp_data.mp_header->hks.kernel_size_le + linux_kernel_base_va > compileVA) {
    return compileVA + gKASLROffset;
  }

  return compileVA;
}

/**
  Kernel PA to compile-time VA.

  Original: 0x8573ef7c
**/
uintptr_t
kp_kernel_PA_to_compileVA (
  uintptr_t  pa
  )
{
  return pa - gKernelPhysBaseAddr + linux_kernel_base_va;
}

/**
  Kernel runtime VA to compile-time VA.

  Original: 0x8573ef98
**/
uintptr_t
kp_kernel_runtimeVA_to_compileVA (
  uintptr_t  runtimeVA
  )
{
  if ((kernel_runtime_VA_end > runtimeVA) && (kernel_runtime_VA_start <= runtimeVA)) {
    return runtimeVA - gKASLROffset;
  }

  return runtimeVA;
}

/**
  Work out the KASLR offset from the EL1 vector base the kernel installed,
  and the runtime ranges of the kernel and its text.

  Original: 0x8573efc4
**/
void
kp_calc_update_kaslr_offset (
  uintptr_t  vbar_el1
  )
{
  const mp_rtic_header_t  *hdr;

  if (((vbar_el1 >> 48) == 0) || gKASLROffsetSet) {
    return;
  }

  hdr = rtic_mp_data.mp_header;
  if (hdr->hks.vectors_el1_va == vbar_el1) {
    return;
  }

  gKASLROffset    = vbar_el1 - hdr->hks.vectors_el1_va;
  gKASLROffsetSet = TRUE;

  kernel_runtime_VA_start = kp_kernel_compileVA_to_runtimeVA (linux_kernel_base_va);
  kernel_runtime_VA_end   = hdr->hks.kernel_size_le + kernel_runtime_VA_start;
  kernel_text_VA_start    = kp_kernel_compileVA_to_runtimeVA (rtic_mp_data.kernel_text_compile_VA_start);
  kernel_text_VA_end      = kp_kernel_compileVA_to_runtimeVA (rtic_mp_data.kernel_text_compile_VA_end);
}

/**
  Kernel runtime VA to PA through the EL1 stage 1 tables.

  @return The PA, or 0 if the VA does not translate.

  Original: 0x8573f0e8
**/
uintptr_t
kp_kernel_runtimeVA_to_PA (
  uintptr_t  runtime_va
  )
{
  uintptr_t  pa;

  pa = get_ipa_perm_abort (runtime_va, FALSE);
  if (pa == KP_IPA_FAULT) {
    HYP_LOGN (HYP_LOG_ERROR, "Converting VA->IPA on p_addr (0x%x) failed!", KP_IPA_FAULT);
    return 0;
  }

  return pa | (runtime_va & KP_PAGE_MASK);
}

/**
  Whether the part of an asset that lies in the page at asset_page_addr
  differs from the backup taken when the page was unprotected.

  Original: 0x8573f14c
**/
_Bool
kp_check_unprotected_asset (
  uint32_t   attributes,
  uint64_t   asset_start_addr,
  uint32_t   asset_length,
  uintptr_t  asset_page_addr,
  uintptr_t  backed_up_asset_ptr
  )
{
  uintptr_t  asset_pa;
  uintptr_t  page_end;
  size_t     len;

  if (attributes & MP_ATTR_SKIP) {
    return FALSE;
  }

  if (kp_kernel_compile_va_to_pa (asset_start_addr, &asset_pa) != 0) {
    return FALSE;
  }

  if (asset_pa < asset_page_addr) {
    return FALSE;
  }

  page_end = asset_page_addr + KP_PAGE_SIZE;
  if ((page_end <= asset_pa) || (backed_up_asset_ptr == 0)) {
    return FALSE;
  }

  len = asset_length;

  if (asset_pa + asset_length > page_end) {
    len = page_end - asset_pa;
  }

  return memcmp ((const void *)(backed_up_asset_ptr + (asset_pa - asset_page_addr)), (const void *)asset_pa, len) != 0;
}

/**
  Compare every asset in a re-protected page with its backup.

  Original: 0x8573f200
**/
void
kp_validate_unprotected_asset_update (
  uintptr_t  page_addr,
  uintptr_t  backed_up_asset_ptr
  )
{
  const mp_attestation_ro_section_t    *ro;
  const mp_attestation_write_once_t    *wo;
  const mp_attestation_black_listed_t  *bl;
  uint32_t                             updated;
  el2_actor_report_t                   update_report;

  updated = 0;

  for (ro = rtic_mp_data.mp_read_only_addr;
       (uintptr_t)ro < (uintptr_t)rtic_mp_data.mp_read_only_addr + rtic_mp_data.mp_read_only_size;
       ro++)
  {
    updated |= kp_check_unprotected_asset (ro->section.attributes, ro->section.start_addr, ro->section.length, page_addr, backed_up_asset_ptr);
  }

  for (wo = rtic_mp_data.mp_wo_known_addr;
       (uintptr_t)wo < (uintptr_t)rtic_mp_data.mp_wo_known_addr + rtic_mp_data.mp_wo_known_size;
       wo++)
  {
    updated |= kp_check_unprotected_asset (wo->section.attributes, wo->section.start_addr, wo->section.length, page_addr, backed_up_asset_ptr);
  }

  for (wo = rtic_mp_data.mp_wo_unknown_addr;
       (uintptr_t)wo < (uintptr_t)rtic_mp_data.mp_wo_unknown_addr + rtic_mp_data.mp_wo_unknown_size;
       wo++)
  {
    updated |= kp_check_unprotected_asset (wo->section.attributes, wo->section.start_addr, wo->section.length, page_addr, backed_up_asset_ptr);
  }

  for (bl = rtic_mp_data.mp_black_listed_addr;
       (uintptr_t)bl < (uintptr_t)rtic_mp_data.mp_black_listed_addr + rtic_mp_data.mp_black_listed_size;
       bl++)
  {
    updated |= kp_check_unprotected_asset (bl->section.attributes, bl->section.start_addr, bl->section.length, page_addr, backed_up_asset_ptr);
  }

  if (updated & 1) {
    secure_memset (&update_report, 0, sizeof (update_report));
    update_report.response    = 0;
    update_report.report_type = 0;
    /* As in stock, the name is taken from the black-listed iterator after its loop. */
    strlcpy (update_report.asset_name, (const char *)bl->section.name, sizeof (update_report.asset_name));
    kp_write_report (&gEL2ReportForHLOS, &update_report);
    kp_write_report (&gEL2ReportForQSEE, &update_report);
  }
}

/**
  Protect every temporarily unprotected page again and check the assets in
  the pages that were backed up.

  @return 0, or -1 if any page could not be handled.

  Original: 0x8573f5c4
**/
int
kp_reprotect_unprotected_addrs (
  uint32_t  *unprotected_asset_found
  )
{
  kp_temp_unprotection_region_t  *entry;
  VMMapAttr_t                    attr;
  int                            ret;

  ret = 0;

  while (kp_temp_unprotection_region_head != NULL) {
    *unprotected_asset_found = 1;

    attr.size       = KP_PAGE_SIZE;
    attr.inputAddr  = kp_temp_unprotection_region_head->addr;
    attr.outputAddr = kp_temp_unprotection_region_head->addr;
    attr.perm       = kp_temp_unprotection_region_head->perm;
    attr.shareAttr  = VM_SHARE_INNER;
    attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
    if (VMMap_NoCommit (AC_VM_HLOS, &attr) != E_SUCCESS) {
      HYP_LOGN (HYP_LOG_ERROR, "Cannot re-protect the asset! addr=%x", kp_temp_unprotection_region_head->addr);
      ret = -1;
    }

    entry = kp_temp_unprotection_region_head;
    if (entry->protected_asset) {
      if (entry->backed_up_asset_ptr != 0) {
        HYP_LOGN (HYP_LOG_ERROR, "This should never happen.");
        ret = -1;
      }
    } else if (entry->backed_up_asset_ptr == 0) {
      HYP_LOGN (HYP_LOG_ERROR, "This should never happen.");
      ret = -1;
    } else {
      kp_validate_unprotected_asset_update (entry->addr, entry->backed_up_asset_ptr);
      hyp_free ((void *)kp_temp_unprotection_region_head->backed_up_asset_ptr);
    }

    entry                            = kp_temp_unprotection_region_head;
    kp_temp_unprotection_region_head = entry->next;
    hyp_free (entry);
  }

  kp_temp_unprotection_region_tail = NULL;

  return ret;
}

/**
  Queue a page for re-protection. A page that holds no protected asset is
  backed up first so its assets can be checked when it is re-protected.

  @return 0, or -1 on allocation failure or a corrupted queue.

  Original: 0x8573f730
**/
int
kp_add_unprotected_addr (
  uintptr_t  addr,
  uint32_t   perm,
  _Bool      protected_asset
  )
{
  kp_temp_unprotection_region_t  *entry;
  void                           *backup;
  int                            ret;

  entry = hyp_malloc (sizeof (kp_temp_unprotection_region_t));
  if (entry == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "KPPF: No memory available to add new entry for temp unprotected region.");
    ret = -1;
    goto exit;
  }

  entry->addr            = addr;
  entry->perm            = perm;
  entry->protected_asset = protected_asset;

  if (protected_asset) {
    entry->backed_up_asset_ptr = 0;
  } else {
    backup                     = hyp_malloc (KP_PAGE_SIZE);
    entry->backed_up_asset_ptr = (uintptr_t)backup;

    if (backup == NULL) {
      HYP_LOGN (HYP_LOG_ERROR, "KPPF: No memory available to add new entry for temp unprotected region backup.");
      ret = -1;
      goto exit;
    }

    memscpy (backup, KP_PAGE_SIZE, (const void *)addr, KP_PAGE_SIZE);
  }

  entry->next = NULL;

  if ((kp_temp_unprotection_region_head == NULL) && (kp_temp_unprotection_region_tail == NULL)) {
    kp_temp_unprotection_region_head = entry;
    ret                              = 0;
  } else if ((kp_temp_unprotection_region_head != NULL) && (kp_temp_unprotection_region_tail != NULL)) {
    kp_temp_unprotection_region_tail->next = entry;
    ret                                    = 0;
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "KPPF: TAIL and HEAD should both either be NULL or populated with an entry pointer");

    if (entry->backed_up_asset_ptr != 0) {
      hyp_free ((void *)entry->backed_up_asset_ptr);
    }

    hyp_free (entry);
    ret = -1;
  }

exit:
  /* As in stock, the tail is updated on every path, failures included. */
  kp_temp_unprotection_region_tail = entry;

  return ret;
}

/**
  TVM trap after an unprotected write: protect the pages again, then retry
  the trapped instruction.

  Original: 0x8573f854
**/
int
kp_handle_tvm_fault (
  void
  )
{
  uint32_t  unprotected_asset_found;
  int       ret;

  unprotected_asset_found = 0;
  hyp_mutex_lock (&kp_unprotected_data_mutex);
  kp_disable_tvm ();

  ret = kp_reprotect_unprotected_addrs (&unprotected_asset_found);

  if (unprotected_asset_found && (VMCommitMappings_With_Boost (AC_VM_HLOS) != E_SUCCESS)) {
    HYP_LOGN (HYP_LOG_ERROR, "Cannot committ mapping updates in tvm fault!");
    hyp_mutex_unlock (&kp_unprotected_data_mutex);

    return -1;
  }

  if (ret != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "kp_reprotect_unprotected_addrs failed");
  }

  _WriteStatusReg (elr_el2, _ReadStatusReg (elr_el2) - 4);
  hyp_mutex_unlock (&kp_unprotected_data_mutex);

  return ret;
}

/**
  The task_struct of the task running on this CPU, read through
  per_cpu_offset and entry_task.

  @return The task_struct runtime VA, or 0 if it cannot be read.

  Original: 0x8573f940
**/
uint64_t
kp_get_incident_actor (
  void
  )
{
  hyp_memprot_dstVM_perm_info_t  owners[1];
  ACMapAddrType                  mapping;
  uintptr_t                      per_cpu_offset_pa;
  uintptr_t                      entry_task_va;
  uintptr_t                      task_pa;
  uint64_t                       offset;

  if ((rtic_mp_data.linux_entry_task_va == 0) || (rtic_mp_data.linux_per_cpu_offset_va == 0)) {
    return 0;
  }

  if (kp_kernel_compile_va_to_pa (rtic_mp_data.linux_per_cpu_offset_va, &per_cpu_offset_pa) != 0) {
    return 0;
  }

  entry_task_va      = kp_kernel_compileVA_to_runtimeVA (rtic_mp_data.linux_entry_task_va);
  per_cpu_offset_pa += hyp_current_cpu () * sizeof (uint64_t);

  /* As in stock, ctx and ctxsize of the owner entry are left unset. */
  owners[0].dstVM     = AC_VM_HLOS;
  owners[0].dstVMperm = VM_PERM_R;
  mapping.uSize       = KP_PAGE_SIZE;
  mapping.uInputAddr  = per_cpu_offset_pa;
  mapping.uOutputAddr = per_cpu_offset_pa;
  if (ACCheckIfVMsOwnTheRegion (owners, 1, &mapping, FALSE) != 0) {
    return 0;
  }

  offset = *(const uint64_t *)per_cpu_offset_pa;
  if (offset < KP_PAGE_SIZE) {
    return 0;
  }

  task_pa             = kp_kernel_runtimeVA_to_PA (offset + entry_task_va);
  mapping.uSize       = KP_PAGE_SIZE;
  mapping.uInputAddr  = task_pa;
  mapping.uOutputAddr = task_pa;
  if (ACCheckIfVMsOwnTheRegion (owners, 1, &mapping, FALSE) != 0) {
    return 0;
  }

  return *(const uint64_t *)task_pa;
}

/**
  A write the hypervisor cannot decode: unprotect the page, let the write
  run, and trap the next VM control register write to protect it again.

  Original: 0x8573fa44
**/
int
kp_handle_isv_invalid_fault (
  uintptr_t  addr,
  _Bool      code,
  _Bool      protected_asset
  )
{
  VMMapAttr_t  attr;
  uintptr_t    vectors_pa;
  uint32_t     perm;

  if (kp_kernel_compile_va_to_pa (rtic_mp_data.mp_header->hks.vectors_el1_va, &vectors_pa) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "conversion compile VA to PA of EL1 vector failed!");
    return -1;
  }

  addr &= ~KP_PAGE_MASK;
  hyp_mutex_lock (&kp_unprotected_data_mutex);

  perm = code ? VM_PERM_RX : VM_PERM_R;
  if (kp_add_unprotected_addr (addr, perm, protected_asset) != 0) {
    hyp_mutex_unlock (&kp_unprotected_data_mutex);
    return -1;
  }

  attr.size       = KP_PAGE_SIZE;
  attr.inputAddr  = addr;
  attr.outputAddr = addr;
  attr.perm       = perm | VM_PERM_W;
  attr.shareAttr  = VM_SHARE_INNER;
  attr.cacheAttr  = VM_CACHE_OUTER_WB_INNER_WB;
  if (VMMap_NoCommit (AC_VM_HLOS, &attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "Failed to unprotect the asset!");
    hyp_mutex_unlock (&kp_unprotected_data_mutex);

    return -1;
  }

  kp_enable_tvm ();

  if (VMCommitMappings_With_Boost (AC_VM_HLOS) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "Cannot committ mapping updates in ISV fault!");
    hyp_mutex_unlock (&kp_unprotected_data_mutex);

    return -1;
  }

  _WriteStatusReg (elr_el2, _ReadStatusReg (elr_el2) - 4);
  hyp_mutex_unlock (&kp_unprotected_data_mutex);

  return 0;
}

/**
  Perform the trapped write on the HLOS' behalf.

  Original: 0x8573fbe4
**/
int
kp_emulate_write_access (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid,
  _Bool      code,
  _Bool      protected_asset
  )
{
  if (!isv_valid) {
    return kp_handle_isv_invalid_fault (phys_fault_addr, code, protected_asset);
  }

  switch (size) {
    case 1:
      *(volatile uint8_t *)phys_fault_addr = (uint8_t)write_val;
      break;
    case 2:
      *(volatile uint16_t *)phys_fault_addr = (uint16_t)write_val;
      break;
    case 4:
      *(volatile uint32_t *)phys_fault_addr = (uint32_t)write_val;
      break;
    case 8:
      *(volatile uint64_t *)phys_fault_addr = write_val;
      break;
    default:
      break;
  }

  return 0;
}

/**
  Whether the monitor still permits writes to the asset; a write-once asset
  loses that permission with its first write.

  Original: 0x8573fc34
**/
_Bool
kp_is_write_allowed_by_monitor (
  const mp_section_t   mp_section,
  const unsigned char  mp_category
  )
{
  rtic_mp_monitor_t  *monitor;
  unsigned int       i;
  _Bool              permitted;

  monitor = rtic_mp_data.mp_monitor;
  if (monitor == NULL) {
    return TRUE;
  }

  for (i = 0; i < rtic_mp_data.mp_monitor_len; i++) {
    if ((monitor[i].mp_start_addr == mp_section.start_addr) && (monitor[i].mp_category == mp_category)) {
      permitted = monitor[i].writes_permitted;

      if ((mp_section.attributes & MP_ATTR_WRITE_ONCE) && monitor[i].writes_permitted) {
        monitor[i].writes_permitted = FALSE;
      }

      return permitted;
    }
  }

  return FALSE;
}

/**
  Whether the faulting instruction lies in one of the asset's authorized
  writers.

  Original: 0x8573fd14
**/
_Bool
kp_is_current_writer_authorized (
  const mp_section_t             mp_section,
  const unsigned char            mp_category,
  const mp_authorized_writers_t  *writers,
  _Bool                          el1_mmu_enabled
  )
{
  uintptr_t     pc;
  uintptr_t     kernel_size;
  unsigned int  i;

  pc          = _ReadStatusReg (elr_el2);
  kernel_size = rtic_mp_data.mp_header->hks.kernel_size_le;

  if (!el1_mmu_enabled) {
    if ((pc < gKernelPhysBaseAddr) || (pc >= kernel_size + gKernelPhysBaseAddr)) {
      return FALSE;
    }

    pc = pc - gKernelPhysBaseAddr + linux_kernel_base_va;
  } else if ((pc >= gKernelPhysBaseAddr) && (pc < kernel_size + gKernelPhysBaseAddr)) {
    pc = pc - gKernelPhysBaseAddr + linux_kernel_base_va;
  } else if ((pc < linux_kernel_base_va) || (pc >= kernel_size + linux_kernel_base_va)) {
    pc = kp_kernel_runtimeVA_to_compileVA (pc);
  }

  for (i = 0; i < MP_NUM_WRITERS; i++) {
    if ((writers[i].start_addr != 0) && (pc >= writers[i].start_addr) &&
        (pc < writers[i].start_addr + writers[i].length))
    {
      return kp_is_write_allowed_by_monitor (mp_section, mp_category);
    }
  }

  return FALSE;
}

/**
  Whether the write [addr, addr + size) touches the asset. A write that
  only shares a page with the asset is marked for emulation.

  Original: 0x857401d0
**/
static _Bool
kp_addr_in_protected_addr_range (
  uintptr_t  addr,
  size_t     size,
  uintptr_t  asset_start,
  size_t     asset_length
  )
{
  uintptr_t  asset_end;
  uintptr_t  write_end;
  uintptr_t  asset_end_page;

  asset_end = asset_start + asset_length;
  write_end = addr + size;

  if (((write_end <= asset_end) && (addr >= asset_start)) ||
      ((addr >= asset_start) && (asset_end > addr)) ||
      ((write_end > asset_start) && (write_end <= asset_end)) ||
      ((asset_start >= addr) && (write_end > asset_start)))
  {
    kp_report_pf_counter (PF_COUNTER_ASSET);
    return TRUE;
  }

  asset_end_page = asset_end;

  if (asset_end & KP_PAGE_MASK) {
    asset_end_page = (asset_end + KP_PAGE_SIZE) & ~KP_PAGE_MASK;
  }

  if (((asset_start & ~KP_PAGE_MASK) <= addr) && (write_end <= asset_end_page)) {
    kp_report_pf_counter (PF_COUNTER_NON_ASSET);
    emulate_operation = TRUE;
  }

  continue_scan_same_list = (write_end > asset_end);

  return FALSE;
}

/**
  Match the write against the read-only assets.

  @return 1 if no asset matched, 0 if the write was handled, -1 on error.

  Original: 0x8573ffa0
**/
int
kp_scan_ro_assets (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid
  )
{
  const mp_attestation_ro_section_t  *entry;
  _Bool                              hit;

  for (entry = rtic_mp_data.mp_read_only_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_read_only_addr + rtic_mp_data.mp_read_only_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &asset_pa_start) != 0) {
      continue;
    }

    hit             = kp_addr_in_protected_addr_range (phys_fault_addr, size, asset_pa_start, entry->section.length);
    protected_asset = hit;

    if (emulate_operation || hit) {
      code = (entry->section.attributes & MP_ATTR_KERNEL_TEXT) != 0;
    }

    if (hit) {
      enforce = (entry->section.attributes & MP_ATTR_ENFORCE) != 0;
      if (enforce) {
        kp_report_pf_counter (PF_COUNTER_ENFORCE);
      } else {
        if (kp_emulate_write_access (phys_fault_addr, size, write_val, isv_valid, code, hit) != 0) {
          return -1;
        }

        cache_d_clean_and_inval_region (phys_fault_addr, size);
      }

      report.response       = enforce;
      report.report_type    = KP_REPORT_TYPE_INCIDENT;
      report.asset_category = (entry->section.attributes & MP_ATTR_KERNEL_TEXT) != 0;
      strlcpy (report.asset_name, (const char *)entry->section.name, sizeof (report.asset_name));
      kp_write_report (&gEL2ReportForHLOS, &report);
      kp_write_report (&gEL2ReportForQSEE, &report);

      return 0;
    }

    if (!continue_scan_same_list) {
      break;
    }
  }

  return 1;
}

/**
  Match the write against the write-once assets with known writers.

  @return 1 if no asset matched, 0 if the write was handled, -1 on error.

  Original: 0x85740290
**/
int
kp_scan_wo_known_assets (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid
  )
{
  const mp_attestation_write_once_t  *entry;
  _Bool                              hit;

  for (entry = rtic_mp_data.mp_wo_known_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_wo_known_addr + rtic_mp_data.mp_wo_known_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &asset_pa_start) != 0) {
      continue;
    }

    hit             = kp_addr_in_protected_addr_range (phys_fault_addr, size, asset_pa_start, entry->section.length);
    protected_asset = hit;

    if (emulate_operation || hit) {
      code = (entry->section.attributes & MP_ATTR_KERNEL_TEXT) != 0;
    }

    if (hit) {
      enforce     = (entry->section.attributes & MP_ATTR_ENFORCE) != 0;
      valid_write = kp_is_current_writer_authorized (entry->section, MP_CATEGORY_WO_KNOWN, entry->writers, el1_mmu_enabled);
      if (!valid_write && enforce) {
        kp_report_pf_counter (PF_COUNTER_ENFORCE);
      } else {
        if (kp_emulate_write_access (phys_fault_addr, size, write_val, isv_valid, code, protected_asset) != 0) {
          return -1;
        }

        cache_d_clean_and_inval_region (phys_fault_addr, size);
      }

      if (!valid_write) {
        kp_report_pf_counter (PF_COUNTER_WRITER);
        report.response       = enforce;
        report.report_type    = KP_REPORT_TYPE_INCIDENT;
        report.asset_category = KP_REPORT_CATEGORY_WO_KNOWN;
        strlcpy (report.asset_name, (const char *)entry->section.name, sizeof (report.asset_name));
        kp_write_report (&gEL2ReportForHLOS, &report);
        kp_write_report (&gEL2ReportForQSEE, &report);
      }

      return 0;
    }

    if (!continue_scan_same_list) {
      break;
    }
  }

  return 1;
}

/**
  Match the write against the write-once assets with unknown writers.

  @return 1 if no asset matched, 0 if the write was handled, -1 on error.

  Original: 0x85740510
**/
int
kp_scan_wo_unknown_assets (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid
  )
{
  const mp_attestation_write_once_t  *entry;
  _Bool                              hit;

  for (entry = rtic_mp_data.mp_wo_unknown_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_wo_unknown_addr + rtic_mp_data.mp_wo_unknown_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &asset_pa_start) != 0) {
      continue;
    }

    hit             = kp_addr_in_protected_addr_range (phys_fault_addr, size, asset_pa_start, entry->section.length);
    protected_asset = hit;

    if (emulate_operation || hit) {
      code = (entry->section.attributes & MP_ATTR_KERNEL_TEXT) != 0;
    }

    if (hit) {
      kp_report_pf_counter (PF_COUNTER_WU);
      enforce     = (entry->section.attributes & MP_ATTR_ENFORCE) != 0;
      valid_write = kp_is_current_writer_authorized (entry->section, MP_CATEGORY_WO_UNKNOWN, entry->writers, el1_mmu_enabled);
      if (!valid_write && enforce) {
        kp_report_pf_counter (PF_COUNTER_ENFORCE);
      } else {
        if (kp_emulate_write_access (phys_fault_addr, size, write_val, isv_valid, code, protected_asset) != 0) {
          return -1;
        }

        cache_d_clean_and_inval_region (phys_fault_addr, size);
      }

      if (!valid_write) {
        kp_report_pf_counter (PF_COUNTER_WRITER);
        report.response       = enforce;
        report.report_type    = KP_REPORT_TYPE_INCIDENT;
        report.asset_category = KP_REPORT_CATEGORY_WO_UNKNOWN;
        strlcpy (report.asset_name, (const char *)entry->section.name, sizeof (report.asset_name));
        kp_write_report (&gEL2ReportForHLOS, &report);
        kp_write_report (&gEL2ReportForQSEE, &report);
      }

      return 0;
    }

    if (!continue_scan_same_list) {
      break;
    }
  }

  return 1;
}

/**
  Match the write against the black-listed assets.

  @return 1 if no asset matched, 0 if the write was handled, -1 on error.

  Original: 0x8574079c
**/
int
kp_scan_bl_assets (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid
  )
{
  const mp_attestation_black_listed_t  *entry;
  _Bool                                hit;

  for (entry = rtic_mp_data.mp_black_listed_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_black_listed_addr + rtic_mp_data.mp_black_listed_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &asset_pa_start) != 0) {
      continue;
    }

    hit             = kp_addr_in_protected_addr_range (phys_fault_addr, size, asset_pa_start, entry->section.length);
    protected_asset = hit;

    if (emulate_operation || hit) {
      code = (entry->section.attributes & MP_ATTR_KERNEL_TEXT) != 0;
    }

    if (hit) {
      kp_report_pf_counter (PF_COUNTER_AW);
      enforce     = (entry->section.attributes & MP_ATTR_ENFORCE) != 0;
      valid_write = kp_is_current_writer_authorized (entry->section, MP_CATEGORY_BL, entry->writers, el1_mmu_enabled);
      if (!valid_write && enforce) {
        kp_report_pf_counter (PF_COUNTER_ENFORCE);
      } else {
        if (kp_emulate_write_access (phys_fault_addr, size, write_val, isv_valid, code, protected_asset) != 0) {
          return -1;
        }

        cache_d_clean_and_inval_region (phys_fault_addr, size);
      }

      if (!valid_write) {
        kp_report_pf_counter (PF_COUNTER_WRITER);
        report.response       = enforce;
        report.report_type    = KP_REPORT_TYPE_INCIDENT;
        report.asset_category = KP_REPORT_CATEGORY_BL;
        strlcpy (report.asset_name, (const char *)entry->section.name, sizeof (report.asset_name));
        kp_write_report (&gEL2ReportForHLOS, &report);
        kp_write_report (&gEL2ReportForQSEE, &report);
      }

      return 0;
    }

    if (!continue_scan_same_list) {
      break;
    }
  }

  return 1;
}

/**
  Handle an HLOS write to a protected page.

  @return 0 if the write was handled, -1 if it is refused, 1 for neither.

  Original: 0x85740a24
**/
int
kp_validate_access_and_emulate (
  uintptr_t  phys_fault_addr,
  size_t     size,
  uint64_t   write_val,
  _Bool      isv_valid
  )
{
  int  ret;

  kp_report_pf_counter (PF_COUNTER);
  el1_mmu_enabled = (_ReadStatusReg (sctlr_el1) & 1) != 0;
  secure_memset (&report, 0, sizeof (report));

  if (!isv_valid) {
    kp_report_pf_counter (PF_COUNTER_ISV_INVALID);
    size = 8;
  }

  ret = kp_scan_ro_assets (phys_fault_addr, size, write_val, isv_valid);
  if (ret != 1) {
    return ret;
  }

  ret = kp_scan_wo_known_assets (phys_fault_addr, size, write_val, isv_valid);
  if (ret != 1) {
    return ret;
  }

  ret = kp_scan_wo_unknown_assets (phys_fault_addr, size, write_val, isv_valid);
  if (ret != 1) {
    return ret;
  }

  ret = kp_scan_bl_assets (phys_fault_addr, size, write_val, isv_valid);
  if (ret != 1) {
    return ret;
  }

  if (!emulate_operation) {
    return -1;
  }

  ret = kp_emulate_write_access (phys_fault_addr, size, write_val, isv_valid, code, FALSE);
  cache_d_clean_and_inval_region (phys_fault_addr, size);

  return ret;
}

/**
  Check the task_struct offsets found in the MP data.

  Original: 0x85740b58
**/
int
check_kernel_task_struct_sanity (
  void
  )
{
  const mp_kernel_task_struct_offsets_t  *offsets;

  offsets = rtic_mp_data.mp_kernel_task_struct_offsets;
  if (offsets == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "task_struct sanity test failed: offsets not found");
    return -1;
  }

  if ((offsets->offset_state | offsets->offset_pid | offsets->offset_comm) < 0) {
    HYP_LOGN (HYP_LOG_ERROR, "task_struct sanity test failed: offset error");
    return -1;
  }

  return 0;
}

/**
  Walk the parent chain from process_task_va and record pid, state and name
  of each task.

  @return The number of actor_data entries filled.

  Original: 0x85740c14
**/
uint8_t
kp_get_incident_actor_data (
  uint64_t          process_task_va,
  el2_actor_data_t  *actor_data,
  size_t            actor_data_size
  )
{
  const mp_kernel_task_struct_offsets_t  *offsets;
  uintptr_t                              pid_pa;
  uintptr_t                              state_pa;
  uintptr_t                              comm_pa;
  uintptr_t                              parent_pa;
  long long                              state;
  uint32_t                               max_actors;
  uint32_t                               count;

  if (check_kernel_task_struct_sanity () != 0) {
    return 0;
  }

  if ((actor_data == NULL) || (actor_data_size == 0)) {
    return 0;
  }

  offsets = rtic_mp_data.mp_kernel_task_struct_offsets;
  pid_pa  = kp_kernel_runtimeVA_to_PA (process_task_va + offsets->offset_pid);
  if (pid_pa == 0) {
    return 0;
  }

  max_actors = (uint32_t)(actor_data_size / sizeof (el2_actor_data_t));
  for (count = 0; (count < max_actors) && (*(const int *)pid_pa != 0); count++) {
    state_pa = kp_kernel_runtimeVA_to_PA (process_task_va + offsets->offset_state);
    comm_pa  = kp_kernel_runtimeVA_to_PA (process_task_va + offsets->offset_comm);

    if (offsets->offset_parent != -1) {
      parent_pa = kp_kernel_runtimeVA_to_PA (process_task_va + offsets->offset_parent);
    } else {
      parent_pa = 0;
    }

    state                   = (state_pa != 0) ? *(const long long *)state_pa : -1;
    actor_data[count].pid   = *(const int *)pid_pa;
    actor_data[count].state = state;

    if (comm_pa == 0) {
      return (uint8_t)(count + 1);
    }

    strlcpy (actor_data[count].name, (const char *)comm_pa, KP_TASK_COMM_LEN);

    if ((parent_pa == 0) || (state == -1)) {
      return (uint8_t)(count + 1);
    }

    process_task_va = *(const uint64_t *)parent_pa;
    pid_pa          = kp_kernel_runtimeVA_to_PA (process_task_va + offsets->offset_pid);
    if (pid_pa == 0) {
      return (uint8_t)(count + 1);
    }
  }

  return (uint8_t)count;
}

#endif
