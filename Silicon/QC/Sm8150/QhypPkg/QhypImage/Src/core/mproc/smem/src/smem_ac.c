/** @file
  QHYP port of core/mproc/smem/src/smem_ac.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMEM access control: maps the SMEM table of contents into the hypervisor,
  then gives each partition's hosts their stage-2 permissions from the TOC
  entry flags.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "smem_internal.h"

#define HYP_LOG_FATAL  4u

#define SMEM_TOC_SIZE  0x1000u

//
// smem_toc_entry_type.flags / hosts_perm values.
//
#define SMEM_TOC_ENTRY_FLAGS_PERM_MASK  3u
#define SMEM_PERM_READ                  1u
#define SMEM_PERM_WRITE                 2u

#define AC_PERM_W  2u
#define AC_PERM_R  4u

//
// TZ secure state: SMEM may be dumped on SSR unless both the secure boot
// (bit 0) and debug disable (bit 2) fuses are blown.
//
#define TZ_INFO_GET_SECURE_STATE_ID        0x02000604u
#define TZ_INFO_GET_SECURE_STATE_PARAM_ID  0x80000000u
#define TZ_SECURE_STATE_DUMP_ALLOW_MASK    0x5u

#define HYP_SMC_AVMID_ANY  0x7FFFFFFFu
#define HYP_SMC_AARCH64    1u
#define HYP_SMC_FASTCALL   0u

//
// Data
//

/* 0x858be830 HYP_ZI */
boolean  smem_init_partitions_completed;

//
// Code
//

/**
  a + b, logging an overflow.

  Original: 0x8572e79c
**/
static uint64
smem_ac_add64 (
  uint64  a,
  uint64  b
  )
{
  if (a > ~b) {
    hyp_log (
      HYP_LOG_FATAL,
      "Integer overflow while doing addition(0x%08X%08X, 0x%08X%08X).",
      (uint32)(a >> 32),
      (uint32)a,
      (uint32)(b >> 32),
      (uint32)b
      );
  }

  return a + b;
}

/**
  Give the hosts their permissions on one partition (HLOS is the source).

  As in stock, the destination list is cleared with a memset call.

  Inlined into smem_init_partitions in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
smem_ac_perms_set (
  uint64  smem_phys_base,
  uint32  part_offset,
  uint32  part_size,
  uint32  *hosts_perm
  )
{
  ACDestinationVmAndMemAttrType  dest_list[SMEM_NUM_HOSTS];
  uint16                         host;
  uint32                         num_dests;
  ACVirtualMachineId             src_list;
  uint32                         permissions;
  ACMapAddrType                  map_info = { 0 };
  int                            err_code;

  memset (dest_list, 0, sizeof (dest_list));

  num_dests = 0;
  src_list  = AC_VM_HLOS;

  for (host = 0; host < SMEM_NUM_HOSTS; host++) {
    if ((hosts_perm[host] == 0) || (smem_ac_host_to_vm_get (host) == AC_VM_NONE)) {
      continue;
    }

    permissions = ((hosts_perm[host] & SMEM_PERM_READ) != 0) ? AC_PERM_R : 0;
    if ((hosts_perm[host] & SMEM_PERM_WRITE) != 0) {
      permissions |= AC_PERM_W;
    }

    if (permissions != 0) {
      dest_list[num_dests].eDestinationVm = smem_ac_host_to_vm_get (host);
      dest_list[num_dests].uPermissions   = permissions;
      dest_list[num_dests].eShareability  = AC_MEMORY_SHAREABLE_INNER;
      dest_list[num_dests].eMemAttributes = AC_CACHE_OUTER_NC_INNER_NC;
      num_dests++;
    }
  }

  if (num_dests != 0) {
    map_info.uInputAddr  = smem_ac_add64 (smem_phys_base, part_offset);
    map_info.uOutputAddr = smem_ac_add64 (smem_phys_base, part_offset);
    map_info.uSize       = part_size;

    err_code = ACMapMemoryRangeExt (dest_list, num_dests, &src_list, 1, &map_info, 1);
    if (err_code != 0) {
      hyp_log (HYP_LOG_FATAL, "HYP Permissions assign failed with err=%d", err_code);
    }
  }
}

/**
  Whether SMEM may be dumped on subsystem restart. Queried from TZ once.

  Inlined into smem_init_partitions in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
smem_ac_ssr_smem_dump_allow (
  void
  )
{
  /* 0x857717e0 HYP_RW */
  static int32  ssr_smem_dump_allow = -1;

  if (ssr_smem_dump_allow == -1) {
    uint32         dump_allow_mask;
    hyp_smc_rsp_t  rsp;
    int            err_code;

    dump_allow_mask = TZ_SECURE_STATE_DUMP_ALLOW_MASK;

    err_code = hyp_make_smc (
                 TZ_INFO_GET_SECURE_STATE_ID,
                 TZ_INFO_GET_SECURE_STATE_PARAM_ID,
                 HYP_SMC_AVMID_ANY,
                 HYP_SMC_AARCH64,
                 HYP_SMC_FASTCALL,
                 &rsp
                 );

    ssr_smem_dump_allow = (err_code == 0) ? (int32)((uint32)rsp.data[0] & dump_allow_mask) : 0;
  }

  return (ssr_smem_dump_allow > 0) ? TRUE : FALSE;
}

/**
  Permissions of every host on the partition described by toc_entry.

  A partition with no particular host (both hosts SMEM_INVALID_HOST or
  both SMEM_COMMON_HOST) is opened to every host but TZ. The modem/SPSS
  partition is also opened to TZ. HLOS gets read access when SMEM may be
  dumped on SSR.

  Inlined into smem_init_partitions in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
smem_ac_hosts_perm (
  smem_toc_entry_type  *toc_entry,
  uint32               *hosts_perm
  )
{
  uint32          permissions;
  smem_host_type  host0;
  smem_host_type  host1;
  uint16          host;

  host0 = toc_entry->host0;
  host1 = toc_entry->host1;

  secure_memset (hosts_perm, 0, sizeof (uint32) * SMEM_NUM_HOSTS);

  if (toc_entry->size == 0) {
    return;
  }

  permissions = toc_entry->flags & SMEM_TOC_ENTRY_FLAGS_PERM_MASK;

  if (  ((host0 == SMEM_INVALID_HOST) && (host1 == SMEM_INVALID_HOST))
     || ((host0 == SMEM_COMMON_HOST) && (host1 == SMEM_COMMON_HOST)))
  {
    for (host = 0; host < SMEM_NUM_HOSTS; host++) {
      if (host == SMEM_TZ) {
        continue;
      }

      hosts_perm[host] = permissions;
    }
  } else if ((host0 < SMEM_NUM_HOSTS) && (host1 < SMEM_NUM_HOSTS)) {
    hosts_perm[host0] = permissions;
    hosts_perm[host1] = permissions;

    if (  ((host0 == SMEM_MODEM) && (host1 == SMEM_SPSS))
       || ((host0 == SMEM_SPSS) && (host1 == SMEM_MODEM)))
    {
      hosts_perm[SMEM_TZ] = permissions;
    }
  }

  if (smem_ac_ssr_smem_dump_allow () && (hosts_perm[SMEM_APPS] == 0)) {
    hosts_perm[SMEM_APPS] = SMEM_PERM_READ;
  }
}

/**
  Map the SMEM TOC into the hypervisor and apply every partition's host
  permissions. As in stock, the TOC identifier is not checked here.

  Original: 0x8572e44c
**/
void
smem_init_partitions (
  void
  )
{
  uint64         smem_phys_base;
  uint8          *smem_base;
  uint32         entry_indx;
  smem_toc_type  *toc_header;
  uint32         smem_size;

  smem_init ();

  smem_base      = smem_info.smem_base_addr;
  smem_phys_base = (uint64)smem_info.smem_phys_base_addr;
  smem_size      = smem_info.smem_size;

  {
    VMMapAttr_t  vm_map_attr = { 0 };

    vm_map_attr.inputAddr  = smem_phys_base + smem_size - SMEM_TOC_SIZE;
    vm_map_attr.outputAddr = vm_map_attr.inputAddr;
    vm_map_attr.size       = SMEM_TOC_SIZE;
    vm_map_attr.perm       = VM_PERM_R;
    vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
    vm_map_attr.shareAttr  = VM_SHARE_INNER;

    if (VMMap (AC_VM_HYP, &vm_map_attr) != E_SUCCESS) {
      hyp_log (HYP_LOG_FATAL, "Hypervisor could not map TOC, smem_size=%d.", smem_size);
      return;
    }
  }

  toc_header = (smem_toc_type *)(smem_base + smem_size - SMEM_TOC_SIZE);

  for (entry_indx = 0; entry_indx < toc_header->num_entries; entry_indx++) {
    uint32               hosts_perm[SMEM_NUM_HOSTS];
    smem_toc_entry_type  *toc_entry;

    toc_entry = &toc_header->entry[entry_indx];

    smem_ac_hosts_perm (toc_entry, hosts_perm);
    smem_ac_perms_set (smem_phys_base, toc_entry->offset, toc_entry->size, hosts_perm);
  }

  smem_init_partitions_completed = TRUE;
}
