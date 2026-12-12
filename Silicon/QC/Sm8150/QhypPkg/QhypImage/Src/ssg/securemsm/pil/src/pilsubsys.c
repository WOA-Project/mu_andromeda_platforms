/** @file
  QHYP port of ssg/securemsm/pil/src/pilsubsys.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
pil_register_subsys (
  tz_pil_proc_e_type  subsys
  );

static int
PILSubsys_setState (
  PILSubsys  *me,
  uint32_t   state
  );

static int
PILSubsys_setMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  );

static int
PILSubsys_tearDown (
  PILSubsys  *me
  );

static int
PILSubsys_dtor (
  PILSubsys  *subsys
  );

static int
PILSubsys_verifyMetadata (
  PILSubsys   *subsys,
  const void  *fw_metadata
  );

static int
PILSubsys_bringUp (
  PILSubsys  *me
  );

static int
PILSubsys_memAssign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  );

static int32_t
PILSourceNS_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  );

static void
PILSourceNS_freeData (
  ElfSource   *me,
  const void  *ptr
  );

//
// Data
//
static PILSubsys    *pil_subsys_list[28];
static pil_mutex_t  pil_subsys_locks[28];

/* 0x858a9e00 HYP_ZI */
static PILSubsys  *pil_subsys_list[28];

/* 0x858a9f00 HYP_ZI */
static pil_mutex_t  pil_subsys_locks[28];

//
// Code
//

// Original: 0x85724624
int
pil_is_subsystem_supported (
  uint32  proc
  )
{
  int  ret;

  ret = 3145792;
  if (proc <= 0x1B) {
    pil_register_subsys ((tz_pil_proc_e_type)proc);
    if (pil_subsys_list[proc]) {
      return 0;
    } else {
      return 3145792;
    }
  }

  return ret;
}

// Original: 0x85724670
void
pil_register_subsys (
  tz_pil_proc_e_type  subsys
  )
{
  int64        value;
  pil_mutex_t  *pilMutex;
  PILSubsys    *peripheralRegister;
  PILSubsys    *me;

  value    = (uint32)subsys;
  pilMutex = &pil_subsys_locks[(uint64)(uint32)subsys];
  hyp_mutex_lock ((uint32 *)&pilMutex->lock);
  if (!pil_subsys_list[subsys]) {
    peripheralRegister = peripheral_register (subsys);
    me                 = peripheralRegister;
    if (peripheralRegister) {
      PIL_ctor (&peripheralRegister->parent);
      secure_memset (&me->state_vars, 0, 8u);
      PILSubsys_envCtor (me);
    }

    pil_subsys_list[value] = me;
  }

  hyp_mutex_unlock ((uint32 *)&pilMutex->lock);
}

// Original: 0x857246f4
pil_mem_owner_t
PILSubsys_getMemOwner (
  PILSubsys  *me
  )
{
  return me->state_vars.mem_owner;
}

// Original: 0x857246fc
tz_pil_proc_e_type
PILSubsys_getImageID (
  PILSubsys  *me
  )
{
  return me->cfg.proc;
}

// Original: 0x85724704
uintptr_t
PILSubsys_getMemStart (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.start;
}

// Original: 0x8572470c
uintptr_t
PILSubsys_getMemEnd (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.end;
}

// Original: 0x85724714
ptrdiff_t
PILSubsys_getMemOffset (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.start - me->parent.state_vars.paddr_start;
}

// Original: 0x85724724
ptrdiff_t
PILSubsys_getImageRange (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.paddr_end - me->parent.state_vars.paddr_start;
}

// Original: 0x85724730
int
PILSubsys_getAddress (
  PILSubsys  *me,
  uintptr_t  img_addr,
  uintptr_t  *load_addr
  )
{
  uintptr_t  paddr_start;
  int        ret;

  paddr_start = me->parent.state_vars.paddr_start;
  ret         = 3145737;
  if ((paddr_start <= img_addr) && (me->parent.state_vars.paddr_end >= img_addr)) {
    ret        = 0;
    *load_addr = img_addr - paddr_start + me->parent.state_vars.mem.start;
  }

  return ret;
}

// Original: 0x8572476c
const ElfFile *
PILSubsys_getELF (
  PILSubsys  *me
  )
{
  return &me->parent.state_vars.ef;
}

// Original: 0x85724774
int
pil_set_state_api_ns (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int          pilSetStateUnsupported;
  PILSubsys    *subsys;
  pil_mutex_t  *me;

  int  (*subsys_set_state)(
    PILSubsys_s *,
    uint32_t
    );

  pilSetStateUnsupported = 3145745;
  if (proc) {
    if ((uint32)proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) {
      hyp_log (3u, "%s [%lx]\n", "pil_set_state_api_ns", 3145752);
      return 3145752;
    }
  } else {
    proc = TZ_PIL_AUTH_VIDEO_PROC;
  }

  subsys = pil_subsys_list[proc];
  if (!subsys) {
    pilSetStateUnsupported = pil_set_state_unsupported (state, proc);
    if (!pilSetStateUnsupported) {
      return pilSetStateUnsupported;
    }

    goto LABEL_15;
  }

  me = &pil_subsys_locks[(uint64)(uint32)proc];
  hyp_mutex_lock ((uint32 *)&me->lock);
  if (subsys->state_vars.state == PILSUBSYS_STATE_RUNNING) {
    subsys_set_state = subsys->cfg.subsys_set_state;
    if (subsys_set_state && subsys_set_state (subsys, state)) {
      hyp_log (3u, "%s [%lx]\n", "PILSubsys_setState", 3145746);
      pilSetStateUnsupported = 3145746;
    } else {
      pilSetStateUnsupported = 0;
    }
  } else {
    hyp_log (3u, "%s [%lx]\n", "PILSubsys_setState", 3145745);
  }

  hyp_mutex_unlock ((uint32 *)&me->lock);
  if (pilSetStateUnsupported) {
LABEL_15:
    hyp_log (3u, "%s [%lx]\n", "pil_set_state_api_ns", pilSetStateUnsupported);
  }

  return pilSetStateUnsupported;
}

// Original: 0x857248a8
int
pil_mem_area_api_ns (
  tz_pil_proc_e_type  proc,
  uintptr_t           start,
  uintptr_t           size
  )
{
  PILSubsys    *subsys;
  pil_mutex_t  *pilMutex;
  int          pILSubsysSetMemArea;

  if (((uint32)proc > TZ_PIL_AUTH_IPA_UC_PROC) || (size - 1 >= ~start)) {
    pILSubsysSetMemArea = 3145753;
    hyp_log (3u, "%s [%lx]\n", "pil_mem_area_api_ns", 3145753);
  } else {
    subsys = pil_subsys_list[proc];
    if (subsys) {
      pilMutex = &pil_subsys_locks[(uint64)(uint32)proc];
      hyp_mutex_lock ((uint32 *)&pilMutex->lock);
      pILSubsysSetMemArea = PILSubsys_setMemArea (subsys, start, size + start);
      hyp_mutex_unlock ((uint32 *)&pilMutex->lock);
      if (!pILSubsysSetMemArea) {
        return pILSubsysSetMemArea;
      }

      goto LABEL_8;
    }

    pILSubsysSetMemArea = pil_set_mem_area_unsupported (proc, start, size);
    if (pILSubsysSetMemArea) {
LABEL_8:
      hyp_log (3u, "%s [%lx]\n", "pil_mem_area_api_ns", pILSubsysSetMemArea);
    }
  }

  return pILSubsysSetMemArea;
}

// Original: 0x8572498c
int
PILSubsys_setMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  pilsubsys_state_t  state;
  int                result;
  int64              value;
  PILSubsys          **pilSubsysList;
  int64              value2;
  int64              value3;
  uintptr_t          uintptr;
  uintptr_t          uintptr2;
  bool               flag;
  bool               flag2;
  bool               flag3;

  state  = me->state_vars.state;
  result = 3145749;
  if ((uint32)(state - 1) <= 1) {
    result = PILSubsys_envSetMemArea (me, start, end);
    if (!result) {
      result = PIL_setMemArea (&me->parent, start, end);
      if (!result) {
        value         = 0;
        pilSubsysList = pil_subsys_list;
        do {
          value3 = (int64)*pilSubsysList++;
          value2 = value3;
          if (value3 && (*(_DWORD *)(value2 + 232) >= 2u)) {
            uintptr  = *(_QWORD *)(value2 + 128);
            uintptr2 = *(_QWORD *)(value2 + 136);
            flag     = uintptr <= start && uintptr2 > start;
            if (  flag
               || (((flag3 = uintptr2 >= end), (flag2 = uintptr2 > end), flag3) ? (flag3 = uintptr >= end) : (flag3 = 1), !flag3 || (uintptr > start) && !flag2))
            {
              result = 3145750;
            }
          }

          ++value;
        } while (value != 28);

        if (!result) {
          me->state_vars.state = PILSUBSYS_STATE_MEM_RANGE_SET;
        }
      }
    }
  }

  return result;
}

// Original: 0x85724a68
int
pil_unlock_area_api_ns (
  tz_pil_proc_e_type  proc
  )
{
  int        pILSubsysDtor;
  PILSubsys  *subsys;

  if ((uint32)proc < TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    subsys = pil_subsys_list[proc];
    if (subsys) {
      hyp_mutex_lock ((uint32 *)&pil_subsys_locks[(uint64)(uint32)proc].lock);
      pILSubsysDtor = PILSubsys_dtor (subsys);
      hyp_mutex_unlock ((uint32 *)&pil_subsys_locks[(uint64)(uint32)proc].lock);
      if (!pILSubsysDtor) {
        return pILSubsysDtor;
      }
    } else {
      pILSubsysDtor = pil_unlock_unsupported (proc);
      if (!pILSubsysDtor) {
        return pILSubsysDtor;
      }
    }

    hyp_log (4u, "Error shutting down subsystem [%d]", proc);
    return pILSubsysDtor;
  }

  pILSubsysDtor = 3145754;
  hyp_log (3u, "%s [%lx]\n", "pil_unlock_area_api_ns", 3145754);
  return pILSubsysDtor;
}

// Original: 0x85724b28
int
PILSubsys_dtor (
  PILSubsys  *subsys
  )
{
  pilsubsys_state_vars_t  *p_state_vars;
  int                     pILSubsysEnvUnlock;
  uint32                  state;

  int  (*subsys_tear_down)(
    PILSubsys_s *
    );

  p_state_vars = &subsys->state_vars;
  if (subsys->state_vars.state == PILSUBSYS_STATE_INIT) {
    goto LABEL_11;
  }

  pILSubsysEnvUnlock = PILSubsys_envUnlock (subsys);
  if (pILSubsysEnvUnlock) {
    return pILSubsysEnvUnlock;
  }

  state = p_state_vars->state;
  if (p_state_vars->state != PILSUBSYS_STATE_RUNNING) {
LABEL_9:
    if (state < 3) {
      goto LABEL_11;
    }

    goto LABEL_10;
  }

  subsys_tear_down = subsys->cfg.subsys_tear_down;
  if (subsys_tear_down) {
    if (subsys_tear_down (subsys)) {
      pILSubsysEnvUnlock = 3145744;
      hyp_log (3u, "%s [%lx]\n", "PILSubsys_tearDown", 3145744);
      return pILSubsysEnvUnlock;
    }

    state = p_state_vars->state;
    goto LABEL_9;
  }

LABEL_10:
  pILSubsysEnvUnlock = PILSubsys_memAssign (subsys, PIL_HLOS);
  if (pILSubsysEnvUnlock) {
    return pILSubsysEnvUnlock;
  }

LABEL_11:
  secure_memset (p_state_vars, 0, 8u);
  return PIL_dtor (&subsys->parent);
}

// Original: 0x85724bf8
int
pil_init_image_api_ns (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  PILSubsys        *subsys;
  pil_mutex_t      *pil_mutex;
  int              inited;
  size_t           hash_seg_sz;
  void             *pp_hash_seg;
  ElfSource        esNS;
  const void       *ptr;
  PILMemProtector  me;

  if (((uint32)proc > TZ_PIL_AUTH_IPA_UC_PROC) || !fw_metadata) {
    hyp_log (3u, "%s [%lx]\n", "pil_init_image_api_ns", 3145755);
    return 3145755;
  }

  pil_register_subsys (proc);
  subsys = pil_subsys_list[proc];
  if (!subsys) {
    inited = pil_init_image_unsupported (proc, fw_metadata);
    if (!inited) {
      return inited;
    }

LABEL_13:
    hyp_log (3u, "%s [%lx]\n", "pil_init_image_api_ns", inited);
    return inited;
  }

  pil_mutex = &pil_subsys_locks[(uint64)(uint32)proc];
  hyp_mutex_lock ((uint32 *)&pil_mutex->lock);
  __builtin_memset (&me, 0, sizeof (me));
  esNS.freeData = 0;
  ptr           = 0;
  pp_hash_seg   = 0;
  esNS.getData  = 0;
  hash_seg_sz   = 0;
  if (PILSubsys_dtor (subsys)) {
    hyp_log (3u, "%s [%lx]\n", "PILSubsys_verifyMetadata", 3145748);
  }

  ptr           = fw_metadata;
  esNS.getData  = PILSourceNS_getData;
  esNS.freeData = PILSourceNS_freeData;
  PILMetadataProtector_ctor (&me, (uintptr_t)fw_metadata, &subsys->cfg);
  inited = PIL_parseMetadata (&subsys->parent, fw_metadata, &esNS, &pp_hash_seg, &hash_seg_sz);
  if (inited || ((inited = PILSubsys_envAuthImage (subsys, fw_metadata, pp_hash_seg, hash_seg_sz)) != 0)) {
    PILMetadataProtector_dtor (&me);
    PILSubsys_dtor (subsys);
  } else {
    subsys->state_vars.state = PILSUBSYS_STATE_VERIFIED_METADATA;
    PILMetadataProtector_dtor (&me);
  }

  hyp_mutex_unlock ((uint32 *)&pil_mutex->lock);
  if (inited) {
    goto LABEL_13;
  }

  return inited;
}

// Original: 0x85724dcc
int
pil_auth_reset_api_ns (
  tz_pil_proc_e_type  proc
  )
{
  int                pILSubsysMemAssign;
  PILSubsys          *me;
  pil_mutex_t        *pilMutex;
  pilsubsys_state_t  state;

  int  (*subsys_bring_up)(
    PILSubsys_s *
    );
  uintptr_t  end;
  uintptr_t  start;

  if ((uint32)proc < TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    me = pil_subsys_list[proc];
    if (!me) {
      pILSubsysMemAssign = pil_auth_reset_unsupported (proc);
      if (!pILSubsysMemAssign) {
        return pILSubsysMemAssign;
      }

      goto LABEL_16;
    }

    pilMutex = &pil_subsys_locks[(uint64)(uint32)proc];
    hyp_mutex_lock ((uint32 *)&pilMutex->lock);
    state = me->state_vars.state;
    if ((uint32)(state - 1) <= 1) {
      if (state != PILSUBSYS_STATE_MEM_RANGE_SET) {
        PIL_getImageRange (&me->parent, &start, &end);
        pILSubsysMemAssign = PILSubsys_setMemArea (me, start, end);
        if (pILSubsysMemAssign) {
          goto LABEL_14;
        }

        me->state_vars.state = PILSUBSYS_STATE_MEM_RANGE_SET;
      }

      pILSubsysMemAssign = PILSubsys_memAssign (me, PIL_IMAGE);
      if (!pILSubsysMemAssign) {
        me->state_vars.state = PILSUBSYS_STATE_UNMAPPED;
        pILSubsysMemAssign   = PILSubsys_envAuthReset (me);
        if (!pILSubsysMemAssign) {
          me->state_vars.state = PILSUBSYS_STATE_SEGMENTS_VERIFIED;
          pILSubsysMemAssign   = PILSubsys_memAssign (me, PIL_SUBSYS);
          if (!pILSubsysMemAssign) {
            subsys_bring_up = me->cfg.subsys_bring_up;
            if (!subsys_bring_up || !subsys_bring_up (me)) {
              pILSubsysMemAssign   = 0;
              me->state_vars.state = PILSUBSYS_STATE_RUNNING;
LABEL_15:
              hyp_mutex_unlock ((uint32 *)&pilMutex->lock);
              if (!pILSubsysMemAssign) {
                return pILSubsysMemAssign;
              }

LABEL_16:
              hyp_log (3u, "%s [%lx]\n", "pil_auth_reset_api_ns", pILSubsysMemAssign);
              return pILSubsysMemAssign;
            }

            hyp_log (3u, "%s [%lx]\n", "PILSubsys_bringUp", 3145743);
            pILSubsysMemAssign = 3145743;
          }
        }
      }
    } else {
      pILSubsysMemAssign = 3145751;
    }

LABEL_14:
    PILSubsys_dtor (me);
    goto LABEL_15;
  }

  hyp_log (3u, "%s [%lx]\n", "pil_auth_reset_api_ns", 3145756);
  return 3145756;
}

// Original: 0x85724f94
int
PILSubsys_init (
  void
  )
{
  int64        value;
  pil_mutex_t  *lock;

  value = 0;
  lock  = pil_subsys_locks;
  do {
    hyp_mutex_init (lock);
    ++value;
    ++lock;
  } while (value != 28);

  return PILSubsys_envInit ();
}

// Original: 0x85724fd0
int
PILSubsys_memAssign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  int  (*subsys_map)(
    PILSubsys_s *,
    pil_mem_owner_t
    );
  int  pILSubsysEnvMemAssign;

  if ((to != PIL_SUBSYS) && (me->state_vars.mem_owner != PIL_SUBSYS) || ((subsys_map = me->cfg.subsys_map) == 0)) {
    pILSubsysEnvMemAssign = PILSubsys_envMemAssign (me, to);
    if (pILSubsysEnvMemAssign) {
      return pILSubsysEnvMemAssign;
    }

LABEL_7:
    pILSubsysEnvMemAssign    = 0;
    me->state_vars.mem_owner = to;
    return pILSubsysEnvMemAssign;
  }

  if (!subsys_map (me, to)) {
    goto LABEL_7;
  }

  pILSubsysEnvMemAssign = 3145747;
  hyp_log (3u, "%s [%lx]\n", "PILSubsys_memAssign", 3145747);
  return pILSubsysEnvMemAssign;
}

// Original: 0x8572506c
int32_t
PILSourceNS_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  )
{
  int32_t      ret;
  PILSourceNS  *me = (PILSourceNS *)e;
  uintptr_t    out;

  if ((~offset < size) || (offset + size > ~(uintptr_t)me->ptr)) {
    ret = 3145779;
    hyp_log (3u, "%s [%lx]\n", "PILSourceNS_getData", 3145779);
    return ret;
  }

  out = (uintptr_t)me->ptr + offset;
  ret = me->mdt_protect.protect (&me->mdt_protect, (uintptr_t)me->ptr + offset, size, &out);
  if (ret == 0) {
    *meOut = (void *)out;
  }

  return ret;
}

// Original: 0x85725134
void
PILSourceNS_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
}
