/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_process_mp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Parsing of the MP (memory protection) data that MPGen builds into the
  kernel: header checks against the running kernel, the read-only,
  write-once (known and unknown writers) and black-listed asset lists, and
  the monitor table built from them.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

#define MP_MARKER_STRING         "--==!!!RTIC MP!!!==--"
#define MP_MARKER_STRING_LEN     24
#define MPGEN_INTERFACE_VER_LOW  0x1e
#define MP_KERNEL_BANNER_LEN     0x200
#define MP_DISCOVERY_NAME_LEN    32

/* mp_rtic_header_t.features[] */
#define MP_FEATURE_RO          3
#define MP_FEATURE_WO_KNOWN    4
#define MP_FEATURE_WO_UNKNOWN  5
#define MP_FEATURE_BL          6

/* mp_section_t.attributes */
#define MP_ATTR_KERNEL_TEXT  0x10
#define MP_ATTR_SKIP         0x40

/* rtic_mp_monitor_t.mp_category */
#define MP_CATEGORY_RO          3
#define MP_CATEGORY_WO_KNOWN    4
#define MP_CATEGORY_WO_UNKNOWN  5
#define MP_CATEGORY_BL          6

#define MP_NUM_WRITERS  2

//
// Data
//
/* 0x85784180 HYP_RW */
boolean  gIsCheckableKernel;

/* 0x85784188 HYP_RW */
rtic_mp_data_t  rtic_mp_data;

//
// Code
//

/**
  Kernel compile-time VA to PA.

  @return 0, or -1 if va lies below the kernel base.

  Original: 0x8573d7ac
**/
int
kp_kernel_compile_va_to_pa (
  uintptr_t  va,
  uintptr_t  *pa
  )
{
  if (linux_kernel_base_va > va) {
    return -1;
  }

  *pa = va - linux_kernel_base_va + gKernelPhysBaseAddr;
  return 0;
}

/**
  Check the MP header against the running kernel and pick up the kernel
  addresses it describes.

  Original: 0x8573d4b0
**/
int
kp_validate_mp_header (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  const mp_rtic_header_t  *hdr;
  uintptr_t               va;
  uintptr_t               end;

  hdr = (const mp_rtic_header_t *)mp_addr;

  if (mp_size < sizeof (mp_rtic_header_t)) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Size is less than sizeof(mp_rtic_header_t)!");
    return -1;
  }

  rtic_mp_data.mp_header      = (mp_rtic_header_t *)mp_addr;
  rtic_mp_data.mp_monitor_len = 0;

  if ((hdr->mpgen_interface_ver & 0xffff) != MPGEN_INTERFACE_VER_LOW) {
    HYP_LOGN (HYP_LOG_ERROR, "MPGen Interface version mismatch!");
    return -1;
  }

  if (strncmp ((const char *)hdr->marker_str, MP_MARKER_STRING, MP_MARKER_STRING_LEN) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Marker string mismatch!");
    return -1;
  }

  gIsCheckableKernel = (hdr->hks.is_checkable_kernel != 0);

  if (linux_kernel_base_va >= linux_kernel_base_va + hdr->hks.kernel_size_le) {
    HYP_LOGN (HYP_LOG_ERROR, "Kernel base VA, size invalid!");
    return -1;
  }

  va = hdr->hks.linux_entry_task_va;
  if (va != 0) {
    if (linux_kernel_base_va >= va) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of entry_task global isnt correct!");
      return -1;
    }

    rtic_mp_data.linux_entry_task_va = va;
  }

  va = hdr->hks.linux_per_cpu_offset_va;
  if (va != 0) {
    if (linux_kernel_base_va >= va) {
      HYP_LOGN (HYP_LOG_ERROR, "Va of per_cpu_offset global isnt correct!");
      return -1;
    }

    rtic_mp_data.linux_per_cpu_offset_va = va;
  }

  va = hdr->hks.linux_kernel_module_base_va;
  if (va != 0) {
    end = va + hdr->hks.linux_kernel_module_size;
    if (va >= end) {
      HYP_LOGN (HYP_LOG_ERROR, "Kernel module base VA, size invalid!");
      return -1;
    }

    rtic_mp_data.kernel_modules_VA_start = va;
    rtic_mp_data.kernel_modules_VA_end   = end;
  }

  va = hdr->hks.linux_banner_el1_va;
  if (va <= linux_kernel_base_va) {
    HYP_LOGN (HYP_LOG_ERROR, "Va of banner isnt correct!");
    return -1;
  }

  if (strncmp ((const char *)(va - linux_kernel_base_va + gKernelPhysBaseAddr), hdr->hks.linux_banner_content, MP_KERNEL_BANNER_LEN) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Kernel Banner mismatch!");
    return -1;
  }

  return 0;
}

/**
  Locate and check the read-only asset list, and work out the kernel text
  range from the assets marked as text.

  Original: 0x8573d7e0
**/
int
kp_process_ro_section (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  const mp_feature_locator_t         *feature;
  const mp_attestation_ro_section_t  *entry;
  uintptr_t                          start;
  uintptr_t                          end;
  uintptr_t                          size;
  uint64_t                           asset_start;
  uint64_t                           asset_end;

  feature = &rtic_mp_data.mp_header->features[MP_FEATURE_RO];
  start   = feature->offset + mp_addr;
  if (start < mp_addr) {
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data offset/size invalid");
    return -1;
  }

  size = feature->size;
  end  = start + size;
  if (end < mp_addr) {
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data offset/size invalid");
    return -1;
  }

  if ((size % sizeof (mp_attestation_ro_section_t)) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data size invalid");
    return -1;
  }

  rtic_mp_data.mp_read_only_addr = (mp_attestation_ro_section_t *)start;
  rtic_mp_data.mp_read_only_size = size;

  if (!((start < mp_addr + mp_size) && (end <= mp_addr + mp_size))) {
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data region is outside of MP Data");
    return -1;
  }

  rtic_mp_data.kernel_text_compile_VA_start = (uintptr_t)-1;
  rtic_mp_data.kernel_text_compile_VA_end   = 0;

  for (entry = (const mp_attestation_ro_section_t *)start; (uintptr_t)entry < end; entry++) {
    asset_start = entry->section.start_addr;
    asset_end   = asset_start + entry->section.length;
    if (asset_end < asset_start) {
      HYP_LOGN (HYP_LOG_ERROR, "MP RO Data start_addr/length invalid");
      return -1;
    }

    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (entry->section.attributes & MP_ATTR_KERNEL_TEXT) {
      if (asset_start < rtic_mp_data.kernel_text_compile_VA_start) {
        rtic_mp_data.kernel_text_compile_VA_start = asset_start;
      }

      if (asset_end > rtic_mp_data.kernel_text_compile_VA_end) {
        rtic_mp_data.kernel_text_compile_VA_end = asset_end;
      }
    }

    rtic_mp_data.mp_monitor_len++;
  }

  return 0;
}

/**
  Locate and check the write-once asset list with known writers.

  Original: 0x8573d9c8
**/
int
kp_process_wo_known_section (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  const mp_feature_locator_t         *feature;
  const mp_attestation_write_once_t  *entry;
  uintptr_t                          start;
  uintptr_t                          end;
  uintptr_t                          size;
  unsigned int                       i;

  feature = &rtic_mp_data.mp_header->features[MP_FEATURE_WO_KNOWN];
  start   = feature->offset + mp_addr;
  if (start < mp_addr) {
    /* As in stock, this check reports the RO string. */
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data offset/size invalid");

    return -1;
  }

  size = feature->size;
  end  = start + size;
  if (end < mp_addr) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Known Data offset/size invalid");
    return -1;
  }

  if ((size % sizeof (mp_attestation_write_once_t)) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Known Data size invalid");
    return -1;
  }

  rtic_mp_data.mp_wo_known_addr = (mp_attestation_write_once_t *)start;
  rtic_mp_data.mp_wo_known_size = size;

  if (!((start < mp_addr + mp_size) && (end <= mp_addr + mp_size))) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Known Data region is outside of MP Data");
    return -1;
  }

  for (entry = (const mp_attestation_write_once_t *)start; (uintptr_t)entry < end; entry++) {
    if (entry->section.start_addr + entry->section.length < entry->section.start_addr) {
      HYP_LOGN (HYP_LOG_ERROR, "MP WO Known Data start_addr/length invalid");
      return -1;
    }

    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    for (i = 0; i < MP_NUM_WRITERS; i++) {
      if (entry->writers[i].length + entry->writers[i].start_addr < entry->writers[i].length) {
        HYP_LOGN (HYP_LOG_ERROR, "MP WO Known Data Writers start_addr/length invalid");
        return -1;
      }
    }

    rtic_mp_data.mp_monitor_len++;
  }

  return 0;
}

/**
  Locate and check the write-once asset list with unknown writers.

  Original: 0x8573dc18
**/
int
kp_process_wo_unknown_section (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  const mp_feature_locator_t         *feature;
  const mp_attestation_write_once_t  *entry;
  uintptr_t                          start;
  uintptr_t                          end;
  uintptr_t                          size;
  unsigned int                       i;

  feature = &rtic_mp_data.mp_header->features[MP_FEATURE_WO_UNKNOWN];
  start   = feature->offset + mp_addr;
  if (start < mp_addr) {
    /* As in stock, this check reports the RO string. */
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data offset/size invalid");

    return -1;
  }

  size = feature->size;
  end  = start + size;
  if (end < mp_addr) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Unknown Data offset/size invalid");
    return -1;
  }

  if ((size % sizeof (mp_attestation_write_once_t)) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Unknown Data size invalid");
    return -1;
  }

  rtic_mp_data.mp_wo_unknown_addr = (mp_attestation_write_once_t *)start;
  rtic_mp_data.mp_wo_unknown_size = size;

  if (!((start < mp_addr + mp_size) && (end <= mp_addr + mp_size))) {
    HYP_LOGN (HYP_LOG_ERROR, "MP WO Unknown Data region is outside of MP Data");
    return -1;
  }

  for (entry = (const mp_attestation_write_once_t *)start; (uintptr_t)entry < end; entry++) {
    if (entry->section.start_addr + entry->section.length < entry->section.start_addr) {
      HYP_LOGN (HYP_LOG_ERROR, "MP WO Unknown Data start_addr/length invalid");
      return -1;
    }

    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    for (i = 0; i < MP_NUM_WRITERS; i++) {
      if (entry->writers[i].length + entry->writers[i].start_addr < entry->writers[i].length) {
        HYP_LOGN (HYP_LOG_ERROR, "MP WO Unknown Data Writers start_addr/length invalid");
        return -1;
      }
    }

    rtic_mp_data.mp_monitor_len++;
  }

  return 0;
}

/**
  Locate and check the black-listed asset list.

  Original: 0x8573de68
**/
int
kp_process_bl_section (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  const mp_feature_locator_t           *feature;
  const mp_attestation_black_listed_t  *entry;
  uintptr_t                            start;
  uintptr_t                            end;
  uintptr_t                            size;
  unsigned int                         i;

  feature = &rtic_mp_data.mp_header->features[MP_FEATURE_BL];
  start   = feature->offset + mp_addr;
  if (start < mp_addr) {
    /* As in stock, this check reports the RO string. */
    HYP_LOGN (HYP_LOG_ERROR, "MP RO Data offset/size invalid");

    return -1;
  }

  size = feature->size;
  end  = start + size;
  if (end < mp_addr) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Black Listed Data offset/size invalid");
    return -1;
  }

  if ((size % sizeof (mp_attestation_black_listed_t)) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Black Listed Data size invalid");
    return -1;
  }

  rtic_mp_data.mp_black_listed_addr = (mp_attestation_black_listed_t *)start;
  rtic_mp_data.mp_black_listed_size = size;

  if (!((start < mp_addr + mp_size) && (end <= mp_addr + mp_size))) {
    HYP_LOGN (HYP_LOG_ERROR, "MP Black Listed Data region is outside of MP Data");
    return -1;
  }

  for (entry = (const mp_attestation_black_listed_t *)start; (uintptr_t)entry < end; entry++) {
    if (entry->section.start_addr + entry->section.length < entry->section.start_addr) {
      HYP_LOGN (HYP_LOG_ERROR, "MP Black listed Data start_addr/length invalid");
      return -1;
    }

    if (entry->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    for (i = 0; i < MP_NUM_WRITERS; i++) {
      if (entry->writers[i].length + entry->writers[i].start_addr < entry->writers[i].length) {
        HYP_LOGN (HYP_LOG_ERROR, "MP Black Listed Data Writers start_addr/length invalid");
        return -1;
      }
    }

    rtic_mp_data.mp_monitor_len++;
  }

  return 0;
}

/**
  Find the discovery item named _id from _start_index on, check its size
  against _structure_size and record where it lies.

  @return 0 when found and valid, -1 otherwise.

  Original: 0x8573e0bc
**/
int
kp_process_dynamic_section (
  uintptr_t            mp_addr,
  size_t               mp_size,
  const unsigned int   _start_index,
  const char *const    _id,
  size_t               _structure_size,
  unsigned int *const  _found_index
  )
{
  const mp_rtic_header_t        *hdr;
  const mp_feature_discovery_t  *item;
  unsigned int                  count;
  unsigned int                  i;
  int                           item_size;
  uintptr_t                     addr;

  hdr   = rtic_mp_data.mp_header;
  count = hdr->num_discovery_items;

  for (i = _start_index; i < count; i++) {
    item = &hdr->feature_discovery[i];
    if (strncmp (item->name, _id, MP_DISCOVERY_NAME_LEN) != 0) {
      continue;
    }

    item_size = (int)item->size;
    if ((size_t)item_size != _structure_size) {
      HYP_LOGN (HYP_LOG_ERROR, "`%s` discovery item size mismatch %d vs %d (MP)", _id, _structure_size, item_size);
      return -1;
    }

    addr = item->offset + mp_addr;
    if (addr < mp_addr) {
      return -1;
    }

    rtic_mp_data.mp_kernel_task_struct_offsets = (mp_kernel_task_struct_offsets_t *)addr;

    if (_found_index != NULL) {
      *_found_index = i;
    }

    return 0;
  }

  return -1;
}

/**
  Fill the monitor table with one entry per asset of the four lists.

  Original: 0x8573e210
**/
int
kp_populate_mp_monitor (
  void
  )
{
  rtic_mp_monitor_t                    *monitor;
  const mp_attestation_ro_section_t    *ro;
  const mp_attestation_write_once_t    *wo;
  const mp_attestation_black_listed_t  *bl;
  uintptr_t                            end;
  unsigned int                         idx;

  monitor = rtic_mp_data.mp_monitor;
  if (monitor == NULL) {
    return -1;
  }

  idx = 0;

  ro  = rtic_mp_data.mp_read_only_addr;
  end = (uintptr_t)ro + rtic_mp_data.mp_read_only_size;
  for ( ; (uintptr_t)ro < end; ro++) {
    if (ro->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (idx < rtic_mp_data.mp_monitor_len) {
      monitor[idx].mp_start_addr    = ro->section.start_addr;
      monitor[idx].mp_category      = MP_CATEGORY_RO;
      monitor[idx].writes_permitted = FALSE;
      idx++;
    }
  }

  wo  = rtic_mp_data.mp_wo_known_addr;
  end = (uintptr_t)wo + rtic_mp_data.mp_wo_known_size;
  for ( ; (uintptr_t)wo < end; wo++) {
    if (wo->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (idx < rtic_mp_data.mp_monitor_len) {
      monitor[idx].mp_start_addr    = wo->section.start_addr;
      monitor[idx].mp_category      = MP_CATEGORY_WO_KNOWN;
      monitor[idx].writes_permitted = TRUE;
      idx++;
    }
  }

  wo  = rtic_mp_data.mp_wo_unknown_addr;
  end = (uintptr_t)wo + rtic_mp_data.mp_wo_unknown_size;
  for ( ; (uintptr_t)wo < end; wo++) {
    if (wo->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (idx < rtic_mp_data.mp_monitor_len) {
      monitor[idx].mp_start_addr    = wo->section.start_addr;
      monitor[idx].mp_category      = MP_CATEGORY_WO_UNKNOWN;
      monitor[idx].writes_permitted = TRUE;
      idx++;
    }
  }

  bl  = rtic_mp_data.mp_black_listed_addr;
  end = (uintptr_t)bl + rtic_mp_data.mp_black_listed_size;
  for ( ; (uintptr_t)bl < end; bl++) {
    if (bl->section.attributes & MP_ATTR_SKIP) {
      continue;
    }

    if (idx < rtic_mp_data.mp_monitor_len) {
      monitor[idx].mp_start_addr    = bl->section.start_addr;
      monitor[idx].mp_category      = MP_CATEGORY_BL;
      monitor[idx].writes_permitted = TRUE;
      idx++;
    }
  }

  return 0;
}

/**
  Parse the MP data at mp_addr and build the monitor table.

  @return 0 on success, -1 if any part of the MP data is invalid.

  Original: 0x8573e4f0
**/
int
kp_process_mp_data (
  uintptr_t  mp_addr,
  size_t     mp_size
  )
{
  if ((kp_validate_mp_header (mp_addr, mp_size) != 0) ||
      (kp_process_ro_section (mp_addr, mp_size) != 0) ||
      (kp_process_wo_known_section (mp_addr, mp_size) != 0) ||
      (kp_process_wo_unknown_section (mp_addr, mp_size) != 0) ||
      (kp_process_bl_section (mp_addr, mp_size) != 0))
  {
    return -1;
  }

  rtic_mp_data.mp_kernel_task_struct_offsets = NULL;
  kp_process_dynamic_section (mp_addr, mp_size, 0, "mp_kernel_task_struct_offsets_t", sizeof (mp_kernel_task_struct_offsets_t), NULL);

  rtic_mp_data.mp_monitor = NULL;
  if (rtic_mp_data.mp_monitor_len != 0) {
    rtic_mp_data.mp_monitor = (rtic_mp_monitor_t *)hyp_alloc_buffer_aligned (
                                                     rtic_mp_data.mp_monitor_len * sizeof (rtic_mp_monitor_t),
                                                     VM_PERM_RW,
                                                     VM_SHARE_NONE,
                                                     VM_CACHE_OUTER_WB_INNER_WB
                                                     );
    kp_populate_mp_monitor ();
  }

  return 0;
}

#endif
