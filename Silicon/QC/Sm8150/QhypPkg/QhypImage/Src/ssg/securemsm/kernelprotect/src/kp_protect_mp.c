/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_protect_mp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Stage 2 protection of the kernel assets listed in the MP data: every
  asset page owned by the kernel protection VM is remapped read-only (or
  read/execute for kernel text) for the HLOS.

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
#define MP_ATTR_SKIP         0x40

#define KP_PAGE_MASK  0xfffULL

//
// Data
//
/* 0x85784218 HYP_RW */
boolean  gEL2ProtectionEnabled;

/* 0x8578421c HYP_RW */
static uint32_t  attributes;

/* 0x85784220 HYP_RW */
static uint32_t  perm;

/* 0x85784228 HYP_RW */
static uintptr_t  addr;

/* 0x85784230 HYP_RW */
static uintptr_t  addr_aligned;

/* 0x85784238 HYP_RW */
static uintptr_t  end_addr;

/* 0x85784240 HYP_RW */
static size_t  size;

/* 0x85784248 HYP_RW */
static size_t  size_aligned;

/* 0x85784280 HYP_RW */
hyp_mutex_t  kp_unprotected_data_mutex;

//
// Code
//

/**
  Remap an HLOS region with the given permissions and attributes, if it is
  owned by the kernel protection VM.

  @return 0 if the region is not owned, otherwise the ACMapMemoryRangeExt
          result.

  Original: 0x8573e5b4
**/
int
kp_protect_hlos_region (
  uintptr_t  addr,
  size_t     size,
  uint32_t   permissions,
  uint32_t   attributes
  )
{
  hyp_memprot_dstVM_perm_info_t  owners[1];
  ACMapAddrType                  mapping;
  ACVirtualMachineId             src;
  ACDestinationVmAndMemAttrType  dest;

  /* As in stock, ctx and ctxsize of the owner entry are left unset. */
  owners[0].dstVM     = AC_VM_KERNEL_PROTECTION;
  owners[0].dstVMperm = VM_PERM_R;

  mapping.uSize       = size;
  mapping.uInputAddr  = addr;
  mapping.uOutputAddr = addr;

  src                 = AC_VM_HLOS;
  dest.eDestinationVm = AC_VM_KERNEL_PROTECTION;
  dest.uPermissions   = permissions;
  dest.eShareability  = AC_MEMORY_SHAREABLE_INNER;
  dest.eMemAttributes = attributes;
  dest.ctx            = 0;
  dest.uCtxSize       = 0;

  if (ACCheckIfVMsOwnTheRegion (owners, 1, &mapping, FALSE) == 0) {
    return 0;
  }

  return ACMapMemoryRangeExt (&dest, 1, &src, 1, &mapping, 1);
}

/**
  Protect the read-only assets.

  Original: 0x8573e654
**/
int
kp_protect_ro_assets (
  void
  )
{
  const mp_attestation_ro_section_t  *entry;

  for (entry = rtic_mp_data.mp_read_only_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_read_only_addr + rtic_mp_data.mp_read_only_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &addr) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of RO asset isnt correct!");
      return -1;
    }

    addr_aligned = addr & ~KP_PAGE_MASK;
    end_addr     = addr + entry->section.length;
    size         = entry->section.length;

    if (end_addr & KP_PAGE_MASK) {
      end_addr = (end_addr + 0x1000) & ~KP_PAGE_MASK;
    }

    size_aligned = end_addr - addr_aligned;
    perm         = VM_PERM_R;

    if (entry->section.attributes & MP_ATTR_KERNEL_TEXT) {
      perm = VM_PERM_RX;
    }

    HYP_LOGN (HYP_LOG_DEBUG, "KP: Protecting RO Asset: %s Address: %x Size: %u Perm: %u", entry->section.name, addr_aligned, size_aligned, perm);
    attributes = AC_CACHE_OUTER_WB_INNER_WB;
    if (kp_protect_hlos_region (addr_aligned, size_aligned, perm, attributes) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Protecting HLOS asset failed! addr_aligned=%x, size_aligned=%x", addr_aligned, size_aligned);
      return -1;
    }
  }

  return 0;
}

/**
  Protect the write-once assets with known writers.

  Original: 0x8573e868
**/
int
kp_protect_wo_known_assets (
  void
  )
{
  const mp_attestation_write_once_t  *entry;

  for (entry = rtic_mp_data.mp_wo_known_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_wo_known_addr + rtic_mp_data.mp_wo_known_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &addr) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of WO Known asset isnt correct!");
      return -1;
    }

    addr_aligned = addr & ~KP_PAGE_MASK;
    end_addr     = addr + entry->section.length;
    size         = entry->section.length;

    if (end_addr & KP_PAGE_MASK) {
      end_addr = (end_addr + 0x1000) & ~KP_PAGE_MASK;
    }

    size_aligned = end_addr - addr_aligned;
    perm         = VM_PERM_R;

    if (entry->section.attributes & MP_ATTR_KERNEL_TEXT) {
      perm = VM_PERM_RX;
    }

    HYP_LOGN (HYP_LOG_DEBUG, "KP: Protecting WO Known Asset: %s Address: %x Size: %u Perm: %u", entry->section.name, addr_aligned, size_aligned, perm);
    attributes = AC_CACHE_OUTER_WB_INNER_WB;
    if (kp_protect_hlos_region (addr_aligned, size_aligned, perm, attributes) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Protecting HLOS asset failed! addr_aligned=%x, size_aligned=%x", addr_aligned, size_aligned);
      return -1;
    }
  }

  return 0;
}

/**
  Protect the write-once assets with unknown writers.

  Original: 0x8573ea7c
**/
int
kp_protect_wo_unknown_assets (
  void
  )
{
  const mp_attestation_write_once_t  *entry;

  for (entry = rtic_mp_data.mp_wo_unknown_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_wo_unknown_addr + rtic_mp_data.mp_wo_unknown_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &addr) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of WO Unknown asset isnt correct!");
      return -1;
    }

    addr_aligned = addr & ~KP_PAGE_MASK;
    end_addr     = addr + entry->section.length;
    size         = entry->section.length;

    if (end_addr & KP_PAGE_MASK) {
      end_addr = (end_addr + 0x1000) & ~KP_PAGE_MASK;
    }

    size_aligned = end_addr - addr_aligned;
    perm         = VM_PERM_R;

    if (entry->section.attributes & MP_ATTR_KERNEL_TEXT) {
      perm = VM_PERM_RX;
    }

    HYP_LOGN (HYP_LOG_DEBUG, "KP: Protecting WO UnKnown Asset: %s Address: %x Size: %u Perm: %u", entry->section.name, addr_aligned, size_aligned, perm);
    attributes = AC_CACHE_OUTER_WB_INNER_WB;
    if (kp_protect_hlos_region (addr_aligned, size_aligned, perm, attributes) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Protecting HLOS asset failed! addr_aligned=%x, size_aligned=%x", addr_aligned, size_aligned);
      return -1;
    }
  }

  return 0;
}

/**
  Protect the black-listed assets.

  Original: 0x8573ec90
**/
int
kp_protect_bl_assets (
  void
  )
{
  const mp_attestation_black_listed_t  *entry;

  for (entry = rtic_mp_data.mp_black_listed_addr;
       (uintptr_t)entry < (uintptr_t)rtic_mp_data.mp_black_listed_addr + rtic_mp_data.mp_black_listed_size;
       entry++)
  {
    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (kp_kernel_compile_va_to_pa (entry->section.start_addr, &addr) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of Black Listed asset isnt correct!");
      return -1;
    }

    addr_aligned = addr & ~KP_PAGE_MASK;
    end_addr     = addr + entry->section.length;
    size         = entry->section.length;

    if (end_addr & KP_PAGE_MASK) {
      end_addr = (end_addr + 0x1000) & ~KP_PAGE_MASK;
    }

    size_aligned = end_addr - addr_aligned;
    perm         = VM_PERM_R;

    if (entry->section.attributes & MP_ATTR_KERNEL_TEXT) {
      perm = VM_PERM_RX;
    }

    HYP_LOGN (HYP_LOG_DEBUG, "KP: Protecting BL Asset: %s Address: %x Size: %u Perm: %u", entry->section.name, addr_aligned, size_aligned, perm);
    attributes = AC_CACHE_OUTER_WB_INNER_WB;
    if (kp_protect_hlos_region (addr_aligned, size_aligned, perm, attributes) != 0) {
      HYP_LOGN (HYP_LOG_ERROR, "Protecting HLOS asset failed! addr_aligned=%x, size_aligned=%x", addr_aligned, size_aligned);
      return -1;
    }
  }

  return 0;
}

/**
  Protect all kernel assets and switch EL2 protection on.

  Original: 0x8573eea4
**/
int
kp_protect_kernel_assets (
  void
  )
{
  if ((kp_protect_ro_assets () != 0) ||
      (kp_protect_wo_known_assets () != 0) ||
      (kp_protect_wo_unknown_assets () != 0) ||
      (kp_protect_bl_assets () != 0))
  {
    return -1;
  }

  hyp_mutex_init (&kp_unprotected_data_mutex);
  gEL2ProtectionEnabled = TRUE;

  return 0;
}

#endif
