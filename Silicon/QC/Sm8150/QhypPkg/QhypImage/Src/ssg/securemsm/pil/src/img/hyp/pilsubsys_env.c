/** @file
  QHYP port of ssg/securemsm/pil/src/img/hyp/pilsubsys_env.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor environment of the PIL subsystem driver: stage 2 ownership
  moves of subsystem and metadata memory between HLOS, the hypervisor and
  the subsystem VMs, the PIL calls forwarded to TZ, and the syscall entry
  points.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define PIL_LOG_ERR(err)  HYP_LOGN (HYP_LOG_ERROR, "%s [%lx]\n", __func__, (err))

//
// Error codes of this file.
//
#define PIL_ERR_METADATA_RANGE  0x300038
#define PIL_ERR_MAP_BAD_VMS     0x300042
#define PIL_ERR_MAP_NO_MEMORY   0x300043
#define PIL_ERR_MAP_FAILED      0x300044
#define PIL_ERR_TZ_INIT_IMAGE   0x300045
#define PIL_ERR_TZ_MEM_AREA     0x300046
#define PIL_ERR_TZ_AUTH_RESET   0x300047
#define PIL_ERR_TZ_UNLOCK       0x300048
#define PIL_ERR_TZ_SET_STATE    0x300049

//
// AC permissions.
//
#define AC_PERM_X  0x1
#define AC_PERM_W  0x2
#define AC_PERM_R  0x4

//
// TZ SMC IDs (owner SIP; service 1 = boot, 2 = PIL) and arguments.
//
#define TZ_BOOT_SET_REMOTE_STATE_ID  0x0200010A
#define TZ_PIL_INIT_ID               0x02000201
#define TZ_PIL_MEM_ID                0x02000202
#define TZ_PIL_AUTH_RESET_ID         0x02000205
#define TZ_PIL_UNLOCK_AREA_ID        0x02000206
#define TZ_PIL_GET_ZERO_REGION_ID    0x0200020E

#define TZ_PIL_GET_ZERO_REGION_PARAM_ID  0x80000001u
#define TZ_SMC_AVMID                     0x7FFFFFFFu
#define TZ_SMC_AARCH64                   1u
#define TZ_SMC_TYPE_STD                  0

#define SMC_PARAM_TYPE_VAL     0
#define SMC_PARAM_TYPE_BUF_RW  2

#define PIL_PAGE_SIZE  0x1000

//
// Code
//

/**
  Move [inputAddr, inputAddr + size) from the srcVM to the destVM stage 2
  tables. Nothing is done when both VM lists are the same. On SDM1000 the
  mapped input address is returned in vaddr on success.

  Original: 0x8572514c
**/
int
pil_map_memory (
  const ACVirtualMachineId  *srcVM,
  int                       num_src_vm,
  const ACVirtualMachineId  *destVM,
  int                       num_dest_vm,
  uint64_t                  inputAddr,
  uint64_t                  outputAddr,
  uint64_t                  size,
  unsigned int              permissions
#if !                       QHYP_SDM855
               ,
  uintptr_t                 *vaddr
#endif
  )
{
  int                            ret;
  ACDestinationVmAndMemAttrType  *mem_attr;

  ret = PIL_ERR_MAP_BAD_VMS;

  if ((num_src_vm == 0) || (num_dest_vm == 0)) {
    PIL_LOG_ERR (ret);
    return ret;
  }

  if (num_src_vm == num_dest_vm) {
    size_t  i;

    for (i = 0; i < (size_t)num_src_vm; i++) {
      if (srcVM[i] != destVM[i]) {
        break;
      }
    }

    if (i == (size_t)num_src_vm) {
      return 0;
    }
  }

  {
    ACMapAddrType  mapping;

    mapping.uSize       = size;
    mapping.uInputAddr  = inputAddr;
    mapping.uOutputAddr = outputAddr;

    mem_attr = hyp_malloc (num_dest_vm * sizeof (ACDestinationVmAndMemAttrType));
    if (mem_attr == NULL) {
      ret = PIL_ERR_MAP_NO_MEMORY;
      PIL_LOG_ERR (ret);

      return ret;
    }

    {
      int  i;

      for (i = 0; i < num_dest_vm; i++) {
        mem_attr[i].eDestinationVm = destVM[i];
        mem_attr[i].uPermissions   = permissions;
        mem_attr[i].ctx            = 0;
        mem_attr[i].uCtxSize       = 0;

        if (destVM[i] == AC_VM_HLOS) {
          mem_attr[i].eShareability  = AC_MEMORY_SHAREABLE_NONE;
          mem_attr[i].eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB;
        } else if (destVM[i] == AC_VM_HYP) {
          mem_attr[i].eShareability  = AC_MEMORY_SHAREABLE_INNER;
          mem_attr[i].eMemAttributes = AC_CACHE_DEVICE_nGnRE;
        } else {
          mem_attr[i].eShareability  = AC_MEMORY_SHAREABLE_INNER;
          mem_attr[i].eMemAttributes = AC_CACHE_OUTER_WB_INNER_NC;
        }
      }
    }

    ret = ACMapMemoryRangeExt (mem_attr, num_dest_vm, srcVM, num_src_vm, &mapping, 1);
    if (ret != 0) {
      ret = PIL_ERR_MAP_FAILED;
      PIL_LOG_ERR (ret);
    } else {
 #if !QHYP_SDM855
      if (vaddr != NULL) {
        *vaddr = mapping.uInputAddr;
      }

 #endif
      ret = 0;
    }

    hyp_free (mem_attr);
  }

  return ret;
}

#if QHYP_SDM855

/**
  Grow the metadata window to cover addr + size: the part past me->end (or,
  for an empty window, the range from addr) is page rounded and taken
  read/write into the hypervisor, and me->end moves to its end. Only an
  addr below me->start is refused.

  Original: 0x85726eec
**/
static int
protect_metadata (
  PILMemProtector  *me,
  uintptr_t        addr,
  size_t           size
  )
{
  int                 ret;
  uintptr_t           base;
  ACVirtualMachineId  src_vm;
  ACVirtualMachineId  dest_vm;

  if (me->start > addr) {
    return PIL_ERR_METADATA_RANGE;
  }

  if (me->end == me->start) {
    base = addr;
  } else {
    base = me->end;

    if (me->end > addr) {
      if ((addr + size) <= me->end) {
        return 0;
      }

      size = addr + size - me->end;
    }
  }

  base &= ~(uintptr_t)(PIL_PAGE_SIZE - 1);
  size  = (size + PIL_PAGE_SIZE - 1) & ~(size_t)(PIL_PAGE_SIZE - 1);

  src_vm  = AC_VM_HLOS;
  dest_vm = AC_VM_HYP;
  ret     = pil_map_memory (&src_vm, 1, &dest_vm, 1, base, base, size, AC_PERM_R | AC_PERM_W);
  if (ret == 0) {
    me->end = base + size;
  }

  return ret;
}

#else

/**
  Grow the metadata window [me->start, me->end) to cover addr + size: the
  current window is given back to HLOS, then the page rounded window from
  me->start is taken read/write into the hypervisor. The hypervisor address
  of addr is returned in vaddr (as in stock, also on failure).

  Original: 0x85725358
**/
static int
protect_metadata (
  PILMemProtector  *me,
  uintptr_t        addr,
  size_t           size,
  uintptr_t        *vaddr
  )
{
  int  ret;

  if ((addr < me->start) || (addr > me->end)) {
    ret = PIL_ERR_METADATA_RANGE;
    PIL_LOG_ERR (ret);
    goto out;
  }

  if (me->end != me->start) {
    if (addr < me->end) {
      if ((addr + size) <= me->end) {
        ret = 0;
        goto out;
      }

      size = addr + size - me->end;
    }

    size = me->end + size - me->start;

    {
      ACVirtualMachineId  src_vm;
      ACVirtualMachineId  dest_vm;

      src_vm  = AC_VM_HYP;
      dest_vm = AC_VM_HLOS;
      ret     = pil_map_memory (&src_vm, 1, &dest_vm, 1, me->start, me->start, me->end - me->start, AC_PERM_R | AC_PERM_W | AC_PERM_X PIL_MAP_NO_VADDR);
      if (ret != 0) {
        goto out;
      }
    }

    me->end      = me->start;
    me->start_va = 0;
  }

  size = (size + PIL_PAGE_SIZE - 1) & ~(size_t)(PIL_PAGE_SIZE - 1);

  {
    ACVirtualMachineId  src_vm;
    ACVirtualMachineId  dest_vm;

    src_vm  = AC_VM_HLOS;
    dest_vm = AC_VM_HYP;
    ret     = pil_map_memory (&src_vm, 1, &dest_vm, 1, me->start, me->start, size, AC_PERM_R | AC_PERM_W, &me->start_va);
    if (ret != 0) {
      goto out;
    }
  }

  me->end = me->start + size;

out:
  if (vaddr != NULL) {
    *vaddr = me->start_va + addr - me->start;
  }

  return ret;
}

#endif

/**
  Original: 0x8572533c
**/
int
PILMetadataProtector_ctor (
  PILMemProtector         *me,
  uintptr_t               fw_metadata_base,
  const pil_subsys_cfg_t  *cfg
  )
{
  me->start   = fw_metadata_base;
  me->end     = fw_metadata_base;
  me->protect = protect_metadata;

  return 0;
}

/**
  Give the metadata window back to HLOS.

  Original: 0x857254e8
**/
int
PILMetadataProtector_dtor (
  PILMemProtector  *me
  )
{
  int  ret;

  if (me->end == me->start) {
    return 0;
  }

  {
    ACVirtualMachineId  src_vm;
    ACVirtualMachineId  dest_vm;

    src_vm  = AC_VM_HYP;
    dest_vm = AC_VM_HLOS;
    ret     = pil_map_memory (&src_vm, 1, &dest_vm, 1, me->start, me->start, me->end - me->start, AC_PERM_R | AC_PERM_W | AC_PERM_X PIL_MAP_NO_VADDR);
  }

  return ret;
}

/**
  Original: 0x85725568
**/
int
PILSubsys_envCtor (
  PILSubsys  *me
  )
{
  return 0;
}

/**
  Move the subsystem memory region from the fromVM to the toVM tables:
  read/write if it goes to the hypervisor alone, else read/write/execute.

  Original: 0x85725648
**/
static int
pil_map_or_unmap_subsys_region (
  PILSubsys                 *subsys,
  const ACVirtualMachineId  *fromVM,
  int                       num_from_VM,
  const ACVirtualMachineId  *toVM,
  int                       num_to_VM
  )
{
  unsigned int  permissions;
  uintptr_t     start;
  uintptr_t     end;

  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  if ((num_to_VM == 1) && (toVM[0] == AC_VM_HYP)) {
    permissions = AC_PERM_R | AC_PERM_W;
  } else {
    permissions = AC_PERM_R | AC_PERM_W | AC_PERM_X;
  }

  return pil_map_memory (fromVM, num_from_VM, toVM, num_to_VM, start, start, end - start, permissions PIL_MAP_NO_VADDR);
}

/**
  Move the subsystem memory from its current owner to "to": HLOS and the
  image owner (the hypervisor) map to one VM each, the subsystem to the VMs
  of its configuration.

  Original: 0x85725570
**/
int
PILSubsys_envMemAssign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  int              ret;
  pil_mem_owner_t  from;

  from = me->state_vars.mem_owner;

  if ((to != PIL_SUBSYS) && (from != PIL_SUBSYS)) {
    ACVirtualMachineId  src_vm;
    ACVirtualMachineId  dest_vm;

    src_vm  = (from == PIL_HLOS) ? AC_VM_HLOS : AC_VM_HYP;
    dest_vm = (to == PIL_HLOS) ? AC_VM_HLOS : AC_VM_HYP;
    ret     = pil_map_or_unmap_subsys_region (me, &src_vm, 1, &dest_vm, 1);
  } else if (from == PIL_SUBSYS) {
    ACVirtualMachineId  dest_vm;

    dest_vm = (to == PIL_HLOS) ? AC_VM_HLOS : AC_VM_HYP;
    ret     = pil_map_or_unmap_subsys_region (me, me->cfg.VMs, me->cfg.num_VMs, &dest_vm, 1);
  } else if (to == PIL_SUBSYS) {
    ACVirtualMachineId  src_vm;

    src_vm = (from == PIL_HLOS) ? AC_VM_HLOS : AC_VM_HYP;
    ret    = pil_map_or_unmap_subsys_region (me, &src_vm, 1, me->cfg.VMs, me->cfg.num_VMs);
  } else {
    ret = 0;
  }

  return ret;
}

/**
  Original: 0x8572571c
**/
static int
pil_init_image_to_tz (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  int  ret;

  ret = hyp_make_smc (
          TZ_PIL_INIT_ID,
          hyp_create_smc_param_id (2, SMC_PARAM_TYPE_VAL, SMC_PARAM_TYPE_BUF_RW),
          TZ_SMC_AVMID,
          TZ_SMC_AARCH64,
          TZ_SMC_TYPE_STD,
          (uint32)proc,
          fw_metadata
          );
  if (ret != 0) {
    ret = PIL_ERR_TZ_INIT_IMAGE;
    PIL_LOG_ERR (ret);
  }

  return ret;
}

/**
  Original: 0x857256e0
**/
int
PILSubsys_envAuthImage (
  PILSubsys   *me,
  const void  *fw_metadata,
  const void  *p_hash_seg,
  size_t      hash_seg_sz
  )
{
  int  ret;

  if (me->cfg.self_auth) {
    return 0;
  }

  ret = pil_init_image_to_tz (PILSubsys_getImageID (me), fw_metadata);

  return ret;
}

/**
  Original: 0x857257a8
**/
int
pil_init_image_unsupported (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  return pil_init_image_to_tz (proc, fw_metadata);
}

/**
  Original: 0x857257f0
**/
static int
pil_set_mem_area_to_tz (
  tz_pil_proc_e_type  proc,
  uintnt              start,
  uintnt              size
  )
{
  int  ret;

  ret = hyp_make_smc (
          TZ_PIL_MEM_ID,
          hyp_create_smc_param_id (3, SMC_PARAM_TYPE_VAL, SMC_PARAM_TYPE_VAL, SMC_PARAM_TYPE_VAL),
          TZ_SMC_AVMID,
          TZ_SMC_AARCH64,
          TZ_SMC_TYPE_STD,
          (uint32)proc,
          start,
          size
          );
  if (ret != 0) {
    ret = PIL_ERR_TZ_MEM_AREA;
    PIL_LOG_ERR (ret);
  }

  return ret;
}

/**
  Original: 0x857257ac
**/
int
PILSubsys_envSetMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  int  ret;

  if (me->cfg.self_auth) {
    return 0;
  }

  ret = pil_set_mem_area_to_tz (PILSubsys_getImageID (me), start, end - start);

  return ret;
}

/**
  Original: 0x85725890
**/
int
pil_set_mem_area_unsupported (
  tz_pil_proc_e_type  proc,
  uintnt              start,
  uintnt              size
  )
{
  return pil_set_mem_area_to_tz (proc, start, size);
}

/**
  Original: 0x857258b8
**/
static int
pil_auth_reset_to_tz (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = hyp_make_smc (
          TZ_PIL_AUTH_RESET_ID,
          hyp_create_smc_param_id (1, SMC_PARAM_TYPE_VAL),
          TZ_SMC_AVMID,
          TZ_SMC_AARCH64,
          TZ_SMC_TYPE_STD,
          (uint32)proc
          );
  if (ret != 0) {
    ret = PIL_ERR_TZ_AUTH_RESET;
    PIL_LOG_ERR (ret);
  }

  return ret;
}

/**
  Original: 0x85725894
**/
int
PILSubsys_envAuthReset (
  PILSubsys  *me
  )
{
  int  ret;

  if (me->cfg.self_auth) {
    return 0;
  }

  ret = pil_auth_reset_to_tz (PILSubsys_getImageID (me));

  return ret;
}

/**
  Original: 0x85725938
**/
int
pil_auth_reset_unsupported (
  tz_pil_proc_e_type  proc
  )
{
  return pil_auth_reset_to_tz (proc);
}

/**
  Original: 0x85725960
**/
static int
pil_unlock_to_tz (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = hyp_make_smc (
          TZ_PIL_UNLOCK_AREA_ID,
          hyp_create_smc_param_id (1, SMC_PARAM_TYPE_VAL),
          TZ_SMC_AVMID,
          TZ_SMC_AARCH64,
          TZ_SMC_TYPE_STD,
          (uint32)proc
          );
  if (ret != 0) {
    ret = PIL_ERR_TZ_UNLOCK;
    PIL_LOG_ERR (ret);
  }

  return ret;
}

/**
  Original: 0x8572593c
**/
int
PILSubsys_envUnlock (
  PILSubsys  *me
  )
{
  int  ret;

  if (me->cfg.self_auth) {
    return 0;
  }

  ret = pil_unlock_to_tz (PILSubsys_getImageID (me));

  return ret;
}

/**
  Original: 0x857259e0
**/
int
pil_unlock_unsupported (
  tz_pil_proc_e_type  proc
  )
{
  return pil_unlock_to_tz (proc);
}

/**
  Original: 0x85725a00
**/
static int
pil_set_state_to_tz (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = hyp_make_smc (
          TZ_BOOT_SET_REMOTE_STATE_ID,
          hyp_create_smc_param_id (2, SMC_PARAM_TYPE_VAL, SMC_PARAM_TYPE_VAL),
          TZ_SMC_AVMID,
          TZ_SMC_AARCH64,
          TZ_SMC_TYPE_STD,
          state,
          (uint32)proc
          );
  if (ret != 0) {
    ret = PIL_ERR_TZ_SET_STATE;
    PIL_LOG_ERR (ret);
  }

  return ret;
}

/**
  Original: 0x857259e4
**/
int
PILSubsys_envSetState (
  PILSubsys           *me,
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  if (me->cfg.self_auth) {
    return 0;
  }

  ret = pil_set_state_to_tz (state, proc);

  return ret;
}

/**
  Original: 0x85725a8c
**/
int
pil_set_state_unsupported (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  return pil_set_state_to_tz (state, proc);
}

/**
  As in stock, "mandated" is answered by the "supported" query.

  Inlined into pil_is_subsystem_mandated_syscall in stock; the symbol is
  kept for external callers.

  Original: 0x85725a90
**/
__attribute__ ((always_inline)) int
pil_is_subsystem_mandated_api_ns (
  unsigned int  proc
  )
{
  return pil_is_subsystem_supported (proc);
}

/**
  Inlined into pil_is_subsystem_supported_syscall in stock; the symbol is
  kept for external callers.

  Original: 0x85725a94
**/
__attribute__ ((always_inline)) int
pil_is_subsystem_supported_api_ns (
  unsigned int  proc
  )
{
  return pil_is_subsystem_supported (proc);
}

/**
  Zero every peripheral memory region TZ still has on record.

  TZ hands back one region per call (data[0] = start, data[1] = size) until
  it returns an error or a zero size. Each region is mapped into the
  hypervisor stage 1 table, cleared, flushed and unmapped again. A map or
  unmap failure is logged and ends the walk.

  Inlined into PILSubsys_envInit in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
pil_zero_peripheral_memory (
  void
  )
{
  uint64_t       subsys_start_addr;
  uint64_t       subsys_size;
  int            ret;
  unsigned int   i;
  hyp_smc_rsp_t  rsp;

  __builtin_memset (&rsp, 0, sizeof (rsp));

  for (i = 0; ; i++) {
    ret = hyp_make_smc (
            TZ_PIL_GET_ZERO_REGION_ID,
            TZ_PIL_GET_ZERO_REGION_PARAM_ID,
            TZ_SMC_AVMID,
            TZ_SMC_AARCH64,
            TZ_SMC_TYPE_STD,
            0,
            &rsp
            );
    if (ret != 0) {
      break;
    }

    subsys_start_addr = rsp.data[0];
    subsys_size       = rsp.data[1];

    if (subsys_size == 0) {
      break;
    }

    {
      VMMapAttr_t  vm_map_attr;

      vm_map_attr.inputAddr  = subsys_start_addr;
      vm_map_attr.outputAddr = subsys_start_addr;
      vm_map_attr.size       = subsys_size;
      vm_map_attr.perm       = VM_PERM_RW;
      vm_map_attr.shareAttr  = VM_SHARE_INNER;
      vm_map_attr.cacheAttr  = VM_CACHE_OUTER_WT_INNER_WT;

      ret = VMMap (AC_VM_HYP, &vm_map_attr);
      if (ret != 0) {
        hyp_log (HYP_LOG_ERROR, "%s: Failed to map peripheral memory\n", __func__);
        break;
      }

      secure_memset_dword ((void *)subsys_start_addr, 0, subsys_size);

      cache_d_clean_and_inval_all ();

      vm_map_attr.perm      = VM_PERM_RWX;
      vm_map_attr.shareAttr = VM_SHARE_NONE;
      vm_map_attr.cacheAttr = VM_CACHE_DEFAULT;

      ret = VMUnmap (AC_VM_HYP, subsys_start_addr, subsys_size);
      if (ret != 0) {
        HYP_LOGN (HYP_LOG_ERROR, "%s: Failed to unmap peripheral memory\n", __func__);
        break;
      }
    }
  }

  return ret;
}

/**
  PIL environment init: scrub the peripheral memory regions TZ reports. The
  init itself never fails.

  Original: 0x85725a98
**/
int
PILSubsys_envInit (
  void
  )
{
  int  ret;

  ret = pil_zero_peripheral_memory ();
  (void)ret;

  return 0;
}

/**
  Syscall entry points: positive PIL errors are returned negated.

  Original: 0x85725be4
**/
int
pil_init_image_syscall (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  int  ret;

  ret = pil_init_image_api_ns (proc, fw_metadata);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c00
**/
int
pil_auth_reset_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = pil_auth_reset_api_ns (proc);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c1c
**/
int
pil_mem_area_syscall (
  tz_pil_proc_e_type  proc,
  uintptr_t           start,
  uintptr_t           size
  )
{
  int  ret;

  ret = pil_mem_area_api_ns (proc, start, size);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c38
**/
int
pil_unlock_area_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = pil_unlock_area_api_ns (proc);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c54
**/
int
pil_is_subsystem_supported_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = pil_is_subsystem_supported_api_ns (proc);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c70
**/
int
pil_is_subsystem_mandated_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = pil_is_subsystem_mandated_api_ns (proc);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}

/**
  Original: 0x85725c8c
**/
int
pil_set_state_syscall (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int  ret;

  ret = pil_set_state_api_ns (state, proc);
  if (ret > 0) {
    ret = -ret;
  }

  return ret;
}
