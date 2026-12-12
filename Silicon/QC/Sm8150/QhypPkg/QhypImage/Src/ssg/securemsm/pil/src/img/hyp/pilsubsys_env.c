/** @file
  QHYP port of ssg/securemsm/pil/src/img/hyp/pilsubsys_env.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
protect_metadata (
  PILMemProtector  *me,
  uintptr_t        addr,
  size_t           size,
  uintptr_t        *vaddr
  );

static int
pil_map_or_unmap_subsys_region (
  PILSubsys                 *subsys,
  const ACVirtualMachineId  *fromVM,
  int                       num_from_VM,
  const ACVirtualMachineId  *toVM,
  int                       num_to_VM
  );

static int
pil_init_image_to_tz (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  );

static int
pil_set_mem_area_to_tz (
  tz_pil_proc_e_type  proc,
  uintnt              start,
  uintnt              size
  );

static int
pil_auth_reset_to_tz (
  tz_pil_proc_e_type  proc
  );

static int
pil_unlock_to_tz (
  tz_pil_proc_e_type  proc
  );

static int
pil_set_state_to_tz (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  );

static int
pil_zero_peripheral_memory (
  void
  );

//
// Code
//

// Original: 0x8572514c
int
pil_map_memory (
  const ACVirtualMachineId  *srcVM,
  int                       num_src_vm,
  const ACVirtualMachineId  *destVM,
  int                       num_dest_vm,
  uint64_t                  inputAddr,
  uint64_t                  outputAddr,
  uint64_t                  size,
  uint32                    permissions,
  uintptr_t                 *vaddr
  )
{
  const ACVirtualMachineId       *acVirtualMachineId;
  uint32                         ret;
  uint64                         value;
  ACVirtualMachineId             *acVirtualMachineId2;
  const ACVirtualMachineId       *acVirtualMachineId3;
  ACDestinationVmAndMemAttrType  *buffer;
  ACDestinationVmAndMemAttrType  *pmem;
  int64                          value2;
  ACMemoryAttributesType         *p_eMemAttributes;
  ACVirtualMachineId             value3;
  int                            value4;
  int                            value5;
  int                            value6;
  bool                           flag;
  int                            value7;
  ACMapAddrType                  mapping;

  acVirtualMachineId = destVM;
  ret                = 3145794;
  if (num_src_vm && num_dest_vm) {
    if (num_src_vm != num_dest_vm) {
      goto LABEL_10;
    }

    value               = 0;
    acVirtualMachineId2 = srcVM;
    acVirtualMachineId3 = destVM;
    do {
      if (*acVirtualMachineId2 != *acVirtualMachineId3) {
        break;
      }

      ++acVirtualMachineId3;
      ++acVirtualMachineId2;
      ++value;
    } while (value < num_src_vm);

    if (value == num_src_vm) {
      return 0;
    } else {
LABEL_10:
      mapping.uSize       = size;
      mapping.uInputAddr  = inputAddr;
      mapping.uOutputAddr = outputAddr;
      buffer              = (ACDestinationVmAndMemAttrType *)hyp_malloc (32LL * num_dest_vm);
      pmem                = buffer;
      if (buffer) {
        if (num_dest_vm >= 1) {
          value2           = 0;
          p_eMemAttributes = &buffer->eMemAttributes;
          do {
            value3 = *acVirtualMachineId;
            ++value2;
            *(_QWORD *)(p_eMemAttributes + 1) = 0;
            *((_DWORD *)p_eMemAttributes + 3) = 0;
            *((_DWORD *)p_eMemAttributes - 3) = value3;
            *((_DWORD *)p_eMemAttributes - 2) = permissions;
            value5                            = *acVirtualMachineId++;
            value4                            = value5;
            if (value5 == 4) {
              value6 = 1;
            } else {
              value6 = 13;
            }

            flag = value4 == 3;
            if (value4 == 3) {
              value7 = 0;
            } else {
              value7 = 3;
            }

            if (flag) {
              value6 = 15;
            }

            *((_DWORD *)p_eMemAttributes - 1) = value7;
            *p_eMemAttributes                 = value6;
            p_eMemAttributes                 += 8;
          } while (value2 != num_dest_vm);
        }

        if (ACMapMemoryRangeExt (buffer, num_dest_vm, srcVM, num_src_vm, &mapping, 1u)) {
          hyp_log (3u, "%s [%lx]\n", "pil_map_memory", 3145796);
          ret = 3145796;
        } else {
          ret = 0;
          if (vaddr) {
            *vaddr = mapping.uInputAddr;
          }
        }

        hyp_free (pmem);
      } else {
        hyp_log (3u, "%s [%lx]\n", "pil_map_memory", 3145795);
        return 3145795;
      }
    }
  } else {
    hyp_log (3u, "%s [%lx]\n", "pil_map_memory", 3145794);
  }

  return ret;
}

// Original: 0x8572533c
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

// Original: 0x85725358
int
protect_metadata (
  PILMemProtector  *me,
  uintptr_t        addr,
  size_t           size,
  uintptr_t        *vaddr
  )
{
  size_t              size2;
  uint64_t            start;
  uintptr_t           end;
  int                 pilMapMemory;
  uint64_t            size3;
  ACVirtualMachineId  destVM;
  ACVirtualMachineId  srcVM;

  size2 = size;
  start = me->start;
  if ((start > addr) || (end = me->end, (end < addr))) {
    pilMapMemory = 3145784;
    hyp_log (3u, "%s [%lx]\n", "protect_metadata", 3145784);
    goto LABEL_4;
  }

  if (end == start) {
    goto LABEL_12;
  }

  if (end > addr) {
    size2 = size + addr - end;
    if (size + addr <= end) {
      pilMapMemory = 0;
      if (!vaddr) {
        return pilMapMemory;
      }

      goto LABEL_5;
    }
  }

  destVM       = AC_VM_HLOS;
  srcVM        = AC_VM_HYP;
  pilMapMemory = pil_map_memory (&srcVM, 1, &destVM, 1, start, start, end - start, 7u, 0);
  if (!pilMapMemory) {
    me->start_va = 0;
    size2        = end + size2 - start;
    start        = me->start;
    me->end      = start;
LABEL_12:
    size3        = (size2 + 4095) & 0xFFFFFFFFFFFFF000LL;
    destVM       = AC_VM_HYP;
    srcVM        = AC_VM_HLOS;
    pilMapMemory = pil_map_memory (&srcVM, 1, &destVM, 1, start, start, size3, 6u, &me->start_va);
    if (!pilMapMemory) {
      me->end = me->start + size3;
      if (!vaddr) {
        return pilMapMemory;
      }

      goto LABEL_5;
    }
  }

LABEL_4:
  if (vaddr) {
LABEL_5:
    *vaddr = me->start_va + addr - me->start;
  }

  return pilMapMemory;
}

// Original: 0x857254e8
int
PILMetadataProtector_dtor (
  PILMemProtector  *me
  )
{
  uint64_t            start;
  uintptr_t           end;
  ACVirtualMachineId  destVM;
  ACVirtualMachineId  src_vm;

  start = me->start;
  end   = me->end;
  if (end == start) {
    return 0;
  }

  src_vm = AC_VM_HYP;
  destVM = AC_VM_HLOS;
  return pil_map_memory (&src_vm, 1, &destVM, 1, start, start, end - start, 7u, 0);
}

// Original: 0x85725568
int
PILSubsys_envCtor (
  PILSubsys  *me
  )
{
  return 0;
}

// Original: 0x85725570
int
PILSubsys_envMemAssign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  pil_mem_owner_t           mem_owner;
  ACVirtualMachineId        value;
  int                       value2;
  const ACVirtualMachineId  *p_toVM;
  int                       num_VMs;
  const ACVirtualMachineId  *VMs;
  bool                      flag;
  ACVirtualMachineId        value3;
  int                       numToVM;
  ACVirtualMachineId        value4;
  int                       value5;
  ACVirtualMachineId        toVM;

  mem_owner = me->state_vars.mem_owner;
  if ((to != PIL_SUBSYS) && (mem_owner != PIL_SUBSYS)) {
    if (mem_owner) {
      value = AC_VM_HYP;
    } else {
      value = AC_VM_HLOS;
    }

    if (to) {
      value2 = 4;
    } else {
      value2 = 3;
    }

    p_toVM  = &toVM;
    num_VMs = 1;
    value5  = value2;
    toVM    = value;
    VMs     = (const ACVirtualMachineId *)&value5;
LABEL_15:
    numToVM = 1;
    return pil_map_or_unmap_subsys_region (me, p_toVM, num_VMs, VMs, numToVM);
  }

  if (mem_owner == PIL_SUBSYS) {
    flag    = to == PIL_HLOS;
    p_toVM  = me->cfg.VMs;
    num_VMs = me->cfg.num_VMs;
    if (flag) {
      value3 = AC_VM_HLOS;
    } else {
      value3 = AC_VM_HYP;
    }

    VMs  = &toVM;
    toVM = value3;
    goto LABEL_15;
  }

  if (to == PIL_SUBSYS) {
    VMs     = me->cfg.VMs;
    numToVM = me->cfg.num_VMs;
    if (mem_owner) {
      value4 = AC_VM_HYP;
    } else {
      value4 = AC_VM_HLOS;
    }

    p_toVM  = &toVM;
    num_VMs = 1;
    toVM    = value4;
    return pil_map_or_unmap_subsys_region (me, p_toVM, num_VMs, VMs, numToVM);
  }

  return 0;
}

// Original: 0x85725648
int
pil_map_or_unmap_subsys_region (
  PILSubsys                 *subsys,
  const ACVirtualMachineId  *fromVM,
  int                       num_from_VM,
  const ACVirtualMachineId  *toVM,
  int                       num_to_VM
  )
{
  uint64_t   MemStart;
  uintptr_t  MemEnd;
  uint32     permissions;

  MemStart = PILSubsys_getMemStart (subsys);
  MemEnd   = PILSubsys_getMemEnd (subsys);
  if ((num_to_VM == 1) && (*toVM == AC_VM_HYP)) {
    permissions = 6;
  } else {
    permissions = 7;
  }

  return pil_map_memory (
           (ACVirtualMachineId *)fromVM,
           num_from_VM,
           toVM,
           num_to_VM,
           MemStart,
           MemStart,
           MemEnd - MemStart,
           permissions,
           0
           );
}

// Original: 0x857256e0
int
PILSubsys_envAuthImage (
  PILSubsys   *me,
  const void  *fw_metadata,
  const void  *p_hash_seg,
  size_t      hash_seg_sz
  )
{
  tz_pil_proc_e_type  ImageID;

  if (me->cfg.self_auth) {
    return 0;
  }

  ImageID = PILSubsys_getImageID (me);
  return pil_init_image_to_tz (ImageID, fw_metadata);
}

// Original: 0x8572571c
int
pil_init_image_to_tz (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  uint32  smc_param_id;
  int     ret;

  smc_param_id = hyp_create_smc_param_id (2u, 0, 2);
  if (!hyp_make_smc (0x2000201u, smc_param_id, 0x7FFFFFFFu, 1u, 0, (uint32)proc, fw_metadata)) {
    return 0;
  }

  ret = 3145797;
  hyp_log (3u, "%s [%lx]\n", "pil_init_image_to_tz", 3145797);
  return ret;
}

// Original: 0x857257ac
int
PILSubsys_envSetMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  tz_pil_proc_e_type  ImageID;

  if (me->cfg.self_auth) {
    return 0;
  }

  ImageID = PILSubsys_getImageID (me);
  return pil_set_mem_area_to_tz (ImageID, start, end - start);
}

// Original: 0x857257f0
int
pil_set_mem_area_to_tz (
  tz_pil_proc_e_type  proc,
  uintnt              start,
  uintnt              size
  )
{
  uint32  smc_param_id;
  int     ret;

  smc_param_id = hyp_create_smc_param_id (3u, 0, 0, 0);
  if (!hyp_make_smc (0x2000202u, smc_param_id, 0x7FFFFFFFu, 1u, 0, (uint32)proc, start, size)) {
    return 0;
  }

  ret = 3145798;
  hyp_log (3u, "%s [%lx]\n", "pil_set_mem_area_to_tz", 3145798);
  return ret;
}

// Original: 0x85725894
int
PILSubsys_envAuthReset (
  PILSubsys  *me
  )
{
  tz_pil_proc_e_type  ImageID;

  if (me->cfg.self_auth) {
    return 0;
  }

  ImageID = PILSubsys_getImageID (me);
  return pil_auth_reset_to_tz (ImageID);
}

// Original: 0x857258b8
int
pil_auth_reset_to_tz (
  tz_pil_proc_e_type  proc
  )
{
  uint32  smc_param_id;
  int     ret;

  smc_param_id = hyp_create_smc_param_id (1u, 0);
  if (!hyp_make_smc (0x2000205u, smc_param_id, 0x7FFFFFFFu, 1u, 0, (uint32)proc)) {
    return 0;
  }

  ret = 3145799;
  hyp_log (3u, "%s [%lx]\n", "pil_auth_reset_to_tz", 3145799);
  return ret;
}

// Original: 0x8572593c
int
PILSubsys_envUnlock (
  PILSubsys  *me
  )
{
  tz_pil_proc_e_type  ImageID;

  if (me->cfg.self_auth) {
    return 0;
  }

  ImageID = PILSubsys_getImageID (me);
  return pil_unlock_to_tz (ImageID);
}

// Original: 0x85725960
int
pil_unlock_to_tz (
  tz_pil_proc_e_type  proc
  )
{
  uint32  smc_param_id;
  int     ret;

  smc_param_id = hyp_create_smc_param_id (1u, 0);
  if (!hyp_make_smc (0x2000206u, smc_param_id, 0x7FFFFFFFu, 1u, 0, (uint32)proc)) {
    return 0;
  }

  ret = 3145800;
  hyp_log (3u, "%s [%lx]\n", "pil_unlock_to_tz", 3145800);
  return ret;
}

// Original: 0x857259e4
int
PILSubsys_envSetState (
  PILSubsys           *me,
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  if (me->cfg.self_auth) {
    return 0;
  } else {
    return pil_set_state_to_tz (state, proc);
  }
}

// Original: 0x85725a00
int
pil_set_state_to_tz (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  uint32  smc_param_id;
  int     ret;

  smc_param_id = hyp_create_smc_param_id (2u, 0, 0);
  if (!hyp_make_smc (0x200010Au, smc_param_id, 0x7FFFFFFFu, 1u, 0, state, (uint32)proc)) {
    return 0;
  }

  ret = 3145801;
  hyp_log (3u, "%s [%lx]\n", "pil_set_state_to_tz", 3145801);
  return ret;
}

/**
  Zero every peripheral memory region TZ still has on record.

  TZ hands back one region per call (data[0] = start, data[1] = size) until
  it returns an error or a zero size. Each region is mapped into the
  hypervisor stage-1 table, cleared, flushed and unmapped again. A map or
  unmap failure is logged and ends the walk; the init itself never fails.

  Original: 0x85725a98
**/
int
PILSubsys_envInit (
  void
  )
{
  hyp_smc_rsp_t  rsp;
  VMMapAttr_t    map_attr;
  uint64         region_start;
  uint64         region_size;

  rsp.data[0] = 0;
  rsp.data[1] = 0;
  rsp.data[2] = 0;

  while (!hyp_make_smc (0x200020Eu, 0x80000001u, 0x7FFFFFFFu, 1u, 0, 0, &rsp)) {
    region_size = rsp.data[1];
    if (region_size == 0) {
      break;
    }

    region_start = rsp.data[0];

    map_attr.size       = region_size;
    map_attr.inputAddr  = region_start;
    map_attr.outputAddr = region_start;
    map_attr.perm       = VM_PERM_RW;
    map_attr.shareAttr  = VM_SHARE_INNER;
    map_attr.cacheAttr  = VM_CACHE_OUTER_WT_INNER_WT;
    if (VMMap (AC_VM_HYP, &map_attr)) {
      hyp_log (3u, "%s: Failed to map peripheral memory\n", "pil_zero_peripheral_memory");
      return 0;
    }

    secure_memset_dword ((void *)region_start, 0, region_size);
    cache_d_clean_and_inval_all ();

    if (VMUnmap (AC_VM_HYP, region_start, region_size)) {
      hyp_log (3u, "%s: Failed to unmap peripheral memory\n", "pil_zero_peripheral_memory");
      return 0;
    }
  }

  return 0;
}

// Original: 0x85725be4
int
pil_init_image_syscall (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  int  result;

  result = pil_init_image_api_ns (proc, fw_metadata);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c00
int
pil_auth_reset_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  result;

  result = pil_auth_reset_api_ns (proc);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c1c
int
pil_mem_area_syscall (
  tz_pil_proc_e_type  proc,
  uintptr_t           start,
  uintptr_t           size
  )
{
  int  result;

  result = pil_mem_area_api_ns (proc, start, size);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c38
int
pil_unlock_area_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  result;

  result = pil_unlock_area_api_ns (proc);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c54
int
pil_is_subsystem_supported_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  result;

  result = pil_is_subsystem_supported (proc);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c70
int
pil_is_subsystem_mandated_syscall (
  tz_pil_proc_e_type  proc
  )
{
  int  result;

  result = pil_is_subsystem_supported (proc);
  if (result > 0) {
    return -result;
  }

  return result;
}

// Original: 0x85725c8c
int
pil_set_state_syscall (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int  result;

  result = pil_set_state_api_ns (state, proc);
  if (result > 0) {
    return -result;
  }

  return result;
}

//
// Port: tail-call wrappers the decompiler did not emit (stock: single B).
//

// Original: 0x857257a8
int
pil_init_image_unsupported (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  return pil_init_image_to_tz (proc, fw_metadata);
}

// Original: 0x85725890
int
pil_set_mem_area_unsupported (
  tz_pil_proc_e_type  proc,
  uintnt              start,
  uintnt              size
  )
{
  return pil_set_mem_area_to_tz (proc, start, size);
}

// Original: 0x85725938
int
pil_auth_reset_unsupported (
  tz_pil_proc_e_type  proc
  )
{
  return pil_auth_reset_to_tz (proc);
}

// Original: 0x857259e0
int
pil_unlock_unsupported (
  tz_pil_proc_e_type  proc
  )
{
  return pil_unlock_to_tz (proc);
}

// Original: 0x85725a8c
int
pil_set_state_unsupported (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  return pil_set_state_to_tz (state, proc);
}
