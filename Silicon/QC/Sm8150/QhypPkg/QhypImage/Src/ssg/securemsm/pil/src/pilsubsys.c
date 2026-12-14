/** @file
  QHYP port of ssg/securemsm/pil/src/pilsubsys.c (SC8180X hyp.elf, TZ.XF.5.7).

  Peripheral image loader subsystem layer: one PILSubsys per peripheral,
  created on first use, and the non-secure PIL API (init image, set memory
  area, auth and reset, set state, unlock) driving each subsystem through
  its states:

    INIT -> VERIFIED_METADATA -> MEM_RANGE_SET -> UNMAPPED
         -> SEGMENTS_VERIFIED -> RUNNING

  Peripherals without a PILSubsys are forwarded to the *_unsupported
  handlers.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Error codes.
//
#define PILSUBSYS_ERR_ADDR_OUT_OF_RANGE  0x300009
#define PILSUBSYS_ERR_BRING_UP           0x30000F
#define PILSUBSYS_ERR_TEAR_DOWN          0x300010
#define PILSUBSYS_ERR_SET_STATE_STATE    0x300011
#define PILSUBSYS_ERR_SET_STATE          0x300012
#define PILSUBSYS_ERR_MEM_ASSIGN         0x300013
#define PILSUBSYS_ERR_RESET              0x300014
#define PILSUBSYS_ERR_MEM_AREA_STATE     0x300015
#define PILSUBSYS_ERR_MEM_AREA_OVERLAP   0x300016
#define PILSUBSYS_ERR_AUTH_RESET_STATE   0x300017
#define PILSUBSYS_ERR_SET_STATE_ARG      0x300018
#define PILSUBSYS_ERR_MEM_AREA_ARG       0x300019
#define PILSUBSYS_ERR_UNLOCK_ARG         0x30001A
#define PILSUBSYS_ERR_INIT_IMAGE_ARG     0x30001B
#define PILSUBSYS_ERR_AUTH_RESET_ARG     0x30001C
#define PILSUBSYS_ERR_SOURCE_RANGE       0x300033
#define PILSUBSYS_ERR_NOT_SUPPORTED      0x300040

//
// Log an error with the name of the reporting function.
//
#define PILSUBSYS_LOG_ERR(err)  HYP_LOGN (HYP_LOG_ERROR, "%s [%lx]\n", __func__, (int64)(err))

//
// Local functions
//
static void
pil_register_subsys (
  tz_pil_proc_e_type  subsys
  );

static int
PILSubsys_setMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  );

static int
PILSubsys_dtor (
  PILSubsys  *subsys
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

/* 0x858a9e00 HYP_ZI */
static PILSubsys  *pil_subsys_list[TZ_PIL_AUTH_UNSUPPORTED_PROC];

/* 0x858a9f00 HYP_ZI */
static pil_mutex_t  pil_subsys_locks[TZ_PIL_AUTH_UNSUPPORTED_PROC];

//
// Code
//

/**
  0 if the peripheral has a PILSubsys (creating it on first use).

  Original: 0x85724624
**/
int
pil_is_subsystem_supported (
  unsigned int  proc
  )
{
  if (proc < TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    pil_register_subsys ((tz_pil_proc_e_type)proc);

    if (pil_subsys_list[proc] != NULL) {
      return 0;
    }
  }

  return PILSUBSYS_ERR_NOT_SUPPORTED;
}

/**
  Initialise a new PILSubsys.
  Inlined into pil_register_subsys in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_ctor (
  PILSubsys  *me
  )
{
  _PIL  *parent;

  parent = &me->parent;
  PIL_ctor (parent);

  secure_memset (&me->state_vars, 0, sizeof (me->state_vars));

  return PILSubsys_envCtor (me);
}

/**
  Create the PILSubsys of a peripheral the first time it is used, if the
  target supports it.

  Original: 0x85724670
**/
static void
pil_register_subsys (
  tz_pil_proc_e_type  subsys
  )
{
  hyp_mutex_lock (&pil_subsys_locks[subsys]);

  if (pil_subsys_list[subsys] == NULL) {
    PILSubsys  *ctx;

    ctx = peripheral_register (subsys);
    if (ctx != NULL) {
      PILSubsys_ctor (ctx);
    }

    pil_subsys_list[subsys] = ctx;
  }

  hyp_mutex_unlock (&pil_subsys_locks[subsys]);
}

/**
  Current owner of the subsystem memory.

  Original: 0x857246f4
**/
pil_mem_owner_t
PILSubsys_getMemOwner (
  PILSubsys  *me
  )
{
  return me->state_vars.mem_owner;
}

/**
  Peripheral of the subsystem.

  Original: 0x857246fc
**/
tz_pil_proc_e_type
PILSubsys_getImageID (
  PILSubsys  *me
  )
{
  return me->cfg.proc;
}

/**
  Start of the subsystem memory area. Also inlined into PILSubsys_setMemArea
  in stock.

  Original: 0x85724704
**/
__attribute__ ((always_inline)) uintptr_t
PILSubsys_getMemStart (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.start;
}

/**
  End of the subsystem memory area.

  Original: 0x8572470c
**/
uintptr_t
PILSubsys_getMemEnd (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.end;
}

/**
  Offset from the image (ELF physical) addresses to the memory area.

  Original: 0x85724714
**/
ptrdiff_t
PILSubsys_getMemOffset (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.mem.start - me->parent.state_vars.paddr_start;
}

/**
  Size of the image address range.

  Original: 0x85724724
**/
ptrdiff_t
PILSubsys_getImageRange (
  PILSubsys  *me
  )
{
  return me->parent.state_vars.paddr_end - me->parent.state_vars.paddr_start;
}

/**
  Translate an image address into the memory area.

  Original: 0x85724730
**/
int
PILSubsys_getAddress (
  PILSubsys  *me,
  uintptr_t  img_addr,
  uintptr_t  *load_addr
  )
{
  if ((img_addr < me->parent.state_vars.paddr_start) ||
      (img_addr > me->parent.state_vars.paddr_end))
  {
    return PILSUBSYS_ERR_ADDR_OUT_OF_RANGE;
  }

  *load_addr = (img_addr - me->parent.state_vars.paddr_start) +
               me->parent.state_vars.mem.start;
  return 0;
}

/**
  ELF file of the subsystem image.

  Original: 0x8572476c
**/
const ElfFile *
PILSubsys_getELF (
  PILSubsys  *me
  )
{
  return &me->parent.state_vars.ef;
}

/**
  Pass a state change (suspend, resume, ...) to a running subsystem.
  Inlined into pil_set_state_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_setState (
  PILSubsys  *me,
  uint32_t   state
  )
{
  int  ret;

  if (me->state_vars.state != PILSUBSYS_STATE_RUNNING) {
    ret = PILSUBSYS_ERR_SET_STATE_STATE;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  if (me->cfg.subsys_set_state != NULL) {
    if (me->cfg.subsys_set_state (me, state) != 0) {
      ret = PILSUBSYS_ERR_SET_STATE;
      PILSUBSYS_LOG_ERR (ret);

      return ret;
    }
  }

  return 0;
}

/**
  Non-secure API: set the state of a peripheral. Peripheral 0 stands for
  video.

  Original: 0x85724774
**/
int
pil_set_state_api_ns (
  uint32_t            state,
  tz_pil_proc_e_type  proc
  )
{
  int        ret;
  PILSubsys  *subsys;

  if (proc == TZ_PIL_AUTH_MODEM_PROC) {
    proc = TZ_PIL_AUTH_VIDEO_PROC;
  } else if (proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    ret = PILSUBSYS_ERR_SET_STATE_ARG;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  subsys = pil_subsys_list[proc];
  if (subsys != NULL) {
    hyp_mutex_lock (&pil_subsys_locks[proc]);
    ret = PILSubsys_setState (subsys, state);
    hyp_mutex_unlock (&pil_subsys_locks[proc]);
  } else {
    ret = pil_set_state_unsupported (state, proc);
  }

  if (ret != 0) {
    PILSUBSYS_LOG_ERR (ret);
  }

  return ret;
}

/**
  Non-secure API: set the memory area [start, start + size) the image of a
  peripheral is loaded to.

  Original: 0x857248a8
**/
int
pil_mem_area_api_ns (
  tz_pil_proc_e_type  proc,
  uintptr_t           start,
  uintptr_t           size
  )
{
  int        ret;
  PILSubsys  *subsys;

  if ((proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) ||
      ((size - 1) >= ~start))
  {
    ret = PILSUBSYS_ERR_MEM_AREA_ARG;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  subsys = pil_subsys_list[proc];
  if (subsys != NULL) {
    hyp_mutex_lock (&pil_subsys_locks[proc]);
    ret = PILSubsys_setMemArea (subsys, start, start + size);
    hyp_mutex_unlock (&pil_subsys_locks[proc]);
  } else {
    ret = pil_set_mem_area_unsupported (proc, start, size);
  }

  if (ret != 0) {
    PILSUBSYS_LOG_ERR (ret);
  }

  return ret;
}

/**
  Set the memory area of a subsystem with verified metadata. The area may
  not overlap the area of any other subsystem that has one; as in stock this
  includes the subsystem itself when its area is already set.

  Original: 0x8572498c
**/
static int
PILSubsys_setMemArea (
  PILSubsys  *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  int  ret;

  if ((me->state_vars.state != PILSUBSYS_STATE_VERIFIED_METADATA) &&
      (me->state_vars.state != PILSUBSYS_STATE_MEM_RANGE_SET))
  {
    return PILSUBSYS_ERR_MEM_AREA_STATE;
  }

  ret = PILSubsys_envSetMemArea (me, start, end);
  if (ret != 0) {
    return ret;
  }

  ret = PIL_setMemArea (&me->parent, start, end);
  if (ret != 0) {
    return ret;
  }

  {
    size_t  i;

    for (i = 0; i < TZ_PIL_AUTH_UNSUPPORTED_PROC; i++) {
      if ((pil_subsys_list[i] != NULL) &&
          (pil_subsys_list[i]->state_vars.state >= PILSUBSYS_STATE_MEM_RANGE_SET))
      {
        uintptr_t  compare_start;
        uintptr_t  compare_end;

        compare_start = PILSubsys_getMemStart (pil_subsys_list[i]);
        compare_end   = pil_subsys_list[i]->parent.state_vars.mem.end;

        if (((compare_start <= start) && (start < compare_end)) ||
            ((compare_start < end) && (end <= compare_end)) ||
            ((start < compare_start) && (compare_end <= end)))
        {
          ret = PILSUBSYS_ERR_MEM_AREA_OVERLAP;
        }
      }
    }
  }

  if (ret == 0) {
    me->state_vars.state = PILSUBSYS_STATE_MEM_RANGE_SET;
  }

  return ret;
}

/**
  Non-secure API: shut a peripheral down and give its memory back.

  Original: 0x85724a68
**/
int
pil_unlock_area_api_ns (
  tz_pil_proc_e_type  proc
  )
{
  int        ret;
  PILSubsys  *subsys;

  if (proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    ret = PILSUBSYS_ERR_UNLOCK_ARG;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  subsys = pil_subsys_list[proc];
  if (subsys != NULL) {
    hyp_mutex_lock (&pil_subsys_locks[proc]);
    ret = PILSubsys_dtor (subsys);
    hyp_mutex_unlock (&pil_subsys_locks[proc]);
  } else {
    ret = pil_unlock_unsupported (proc);
  }

  if (ret != 0) {
    HYP_LOGN (HYP_LOG_FATAL, "Error shutting down subsystem [%d]", proc);
  }

  return ret;
}

/**
  Stop a running subsystem.
  Inlined into PILSubsys_dtor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_tearDown (
  PILSubsys  *me
  )
{
  int  ret;

  if (me->cfg.subsys_tear_down != NULL) {
    if (me->cfg.subsys_tear_down (me) != 0) {
      ret = PILSUBSYS_ERR_TEAR_DOWN;
      PILSUBSYS_LOG_ERR (ret);

      return ret;
    }
  }

  return 0;
}

/**
  Bring a subsystem back to INIT: stop it, return its memory to HLOS and
  forget the image.

  Original: 0x85724b28
**/
static int
PILSubsys_dtor (
  PILSubsys  *subsys
  )
{
  int  ret;

  if (subsys->state_vars.state != PILSUBSYS_STATE_INIT) {
    ret = PILSubsys_envUnlock (subsys);
    if (ret != 0) {
      return ret;
    }

    if (subsys->state_vars.state == PILSUBSYS_STATE_RUNNING) {
      ret = PILSubsys_tearDown (subsys);
      if (ret != 0) {
        return ret;
      }
    }

    if (subsys->state_vars.state >= PILSUBSYS_STATE_UNMAPPED) {
      ret = PILSubsys_memAssign (subsys, PIL_HLOS);
      if (ret != 0) {
        return ret;
      }
    }
  }

  secure_memset (&subsys->state_vars, 0, sizeof (subsys->state_vars));

  return PIL_dtor (&subsys->parent);
}

/**
  Set up the metadata source: reads go through the metadata protector.
  Inlined into pil_init_image_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
PILSourceNS_ctor (
  PILSourceNS             *me,
  const void              *ptr,
  const pil_subsys_cfg_t  *cfg
  )
{
  me->elfSource.getData  = PILSourceNS_getData;
  me->elfSource.freeData = PILSourceNS_freeData;
  me->ptr                = ptr;
  PILMetadataProtector_ctor (&me->mdt_protect, (uintptr_t)ptr, cfg);
}

/**
  Tear down the metadata source.
  Inlined into pil_init_image_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
PILSourceNS_dtor (
  PILSourceNS  *me
  )
{
  PILMetadataProtector_dtor (&me->mdt_protect);
}

/**
  Reset the subsystem, then parse and authenticate the image metadata (ELF
  and program headers, hash segment). As in stock, a failed reset is only
  logged.
  Inlined into pil_init_image_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_verifyMetadata (
  PILSubsys   *subsys,
  const void  *fw_metadata
  )
{
  void         *p_hash_seg;
  int          ret;
  size_t       hash_seg_sz;
  PILSourceNS  elfSourceNS;

  p_hash_seg  = NULL;
  hash_seg_sz = 0;
  __builtin_memset (&elfSourceNS, 0, sizeof (elfSourceNS));

  if (PILSubsys_dtor (subsys) != 0) {
    PILSUBSYS_LOG_ERR (PILSUBSYS_ERR_RESET);
  }

  PILSourceNS_ctor (&elfSourceNS, fw_metadata, &subsys->cfg);

  ret = PIL_parseMetadata (&subsys->parent, fw_metadata, &elfSourceNS.elfSource, &p_hash_seg, &hash_seg_sz);
  if (ret == 0) {
    ret = PILSubsys_envAuthImage (subsys, fw_metadata, p_hash_seg, hash_seg_sz);
    if (ret == 0) {
      subsys->state_vars.state = PILSUBSYS_STATE_VERIFIED_METADATA;
    }
  }

  PILSourceNS_dtor (&elfSourceNS);

  if (ret != 0) {
    PILSubsys_dtor (subsys);
  }

  return ret;
}

/**
  Non-secure API: start loading a peripheral image by verifying its
  metadata.

  Original: 0x85724bf8
**/
int
pil_init_image_api_ns (
  tz_pil_proc_e_type  proc,
  const void          *fw_metadata
  )
{
  int        ret;
  PILSubsys  *subsys;

  if ((proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) ||
      (fw_metadata == NULL))
  {
    ret = PILSUBSYS_ERR_INIT_IMAGE_ARG;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  pil_register_subsys (proc);

  subsys = pil_subsys_list[proc];
  if (subsys != NULL) {
    hyp_mutex_lock (&pil_subsys_locks[proc]);
    ret = PILSubsys_verifyMetadata (subsys, fw_metadata);
    hyp_mutex_unlock (&pil_subsys_locks[proc]);
  } else {
    ret = pil_init_image_unsupported (proc, fw_metadata);
  }

  if (ret != 0) {
    PILSUBSYS_LOG_ERR (ret);
  }

  return ret;
}

/**
  Start a subsystem whose segments are verified.
  Inlined into pil_auth_reset_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_bringUp (
  PILSubsys  *me
  )
{
  int  ret;

  if (me->cfg.subsys_bring_up != NULL) {
    if (me->cfg.subsys_bring_up (me) != 0) {
      ret = PILSUBSYS_ERR_BRING_UP;
      PILSUBSYS_LOG_ERR (ret);

      return ret;
    }
  }

  return 0;
}

/**
  Lock the loaded image (setting the memory area from the image if none was
  given), authenticate its segments, hand the memory to the subsystem and
  start it. Any failure resets the subsystem.
  Inlined into pil_auth_reset_api_ns in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
PILSubsys_authReset (
  PILSubsys  *subsys
  )
{
  int  ret;

  if ((subsys->state_vars.state != PILSUBSYS_STATE_VERIFIED_METADATA) &&
      (subsys->state_vars.state != PILSUBSYS_STATE_MEM_RANGE_SET))
  {
    ret = PILSUBSYS_ERR_AUTH_RESET_STATE;
    goto Error;
  }

  if (subsys->state_vars.state != PILSUBSYS_STATE_MEM_RANGE_SET) {
    uintptr_t  fw_end;
    uintptr_t  fw_start;

    PIL_getImageRange (&subsys->parent, &fw_start, &fw_end);
    ret = PILSubsys_setMemArea (subsys, fw_start, fw_end);
    if (ret != 0) {
      goto Error;
    }

    subsys->state_vars.state = PILSUBSYS_STATE_MEM_RANGE_SET;
  }

  ret = PILSubsys_memAssign (subsys, PIL_IMAGE);
  if (ret != 0) {
    goto Error;
  }

  subsys->state_vars.state = PILSUBSYS_STATE_UNMAPPED;

  ret = PILSubsys_envAuthReset (subsys);
  if (ret != 0) {
    goto Error;
  }

  subsys->state_vars.state = PILSUBSYS_STATE_SEGMENTS_VERIFIED;

  ret = PILSubsys_memAssign (subsys, PIL_SUBSYS);
  if (ret != 0) {
    goto Error;
  }

  ret = PILSubsys_bringUp (subsys);
  if (ret != 0) {
    goto Error;
  }

  subsys->state_vars.state = PILSUBSYS_STATE_RUNNING;

  return 0;

Error:
  PILSubsys_dtor (subsys);
  return ret;
}

/**
  Non-secure API: authenticate the loaded image of a peripheral and take
  it out of reset.

  Original: 0x85724dcc
**/
int
pil_auth_reset_api_ns (
  tz_pil_proc_e_type  proc
  )
{
  int        ret;
  PILSubsys  *subsys;

  if (proc >= TZ_PIL_AUTH_UNSUPPORTED_PROC) {
    ret = PILSUBSYS_ERR_AUTH_RESET_ARG;
    PILSUBSYS_LOG_ERR (ret);

    return ret;
  }

  subsys = pil_subsys_list[proc];
  if (subsys != NULL) {
    hyp_mutex_lock (&pil_subsys_locks[proc]);
    ret = PILSubsys_authReset (subsys);
    hyp_mutex_unlock (&pil_subsys_locks[proc]);
  } else {
    ret = pil_auth_reset_unsupported (proc);
  }

  if (ret != 0) {
    PILSUBSYS_LOG_ERR (ret);
  }

  return ret;
}

/**
  Initialise the per-peripheral locks and the target layer.

  Original: 0x85724f94
**/
int
PILSubsys_init (
  void
  )
{
  {
    size_t  i;

    for (i = 0; i < TZ_PIL_AUTH_UNSUPPORTED_PROC; i++) {
      hyp_mutex_init (&pil_subsys_locks[i]);
    }
  }

  return PILSubsys_envInit ();
}

/**
  Give the subsystem memory to HLOS, the image loader or the subsystem.
  Transfers to or from the subsystem use the subsystem's own map hook when
  it has one.

  Original: 0x85724fd0
**/
static int
PILSubsys_memAssign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  int  ret;

  if (((to == PIL_SUBSYS) || (me->state_vars.mem_owner == PIL_SUBSYS)) &&
      (me->cfg.subsys_map != NULL))
  {
    if (me->cfg.subsys_map (me, to) != 0) {
      ret = PILSUBSYS_ERR_MEM_ASSIGN;
      PILSUBSYS_LOG_ERR (ret);

      return ret;
    }
  } else {
    ret = PILSubsys_envMemAssign (me, to);
    if (ret != 0) {
      return ret;
    }
  }

  me->state_vars.mem_owner = to;

  return 0;
}

/**
  ElfSource read of the non-secure metadata: the range is checked and made
  accessible through the metadata protector.

  Original: 0x8572506c
**/
static int32_t
PILSourceNS_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  )
{
  int32_t      ret;
  PILSourceNS  *me;

  me = (PILSourceNS *)e;
  {
    uintptr_t  base;
    uintptr_t  offset_addr;

    base = (uintptr_t)me->ptr;

    if ((~offset < size) ||
        ((offset + size) > ~base))
    {
      ret = PILSUBSYS_ERR_SOURCE_RANGE;
      PILSUBSYS_LOG_ERR (ret);
    } else {
      offset_addr = base + offset;

 #if QHYP_SDM855
      ret = me->mdt_protect.protect (&me->mdt_protect, offset_addr, size);
 #else
      ret = me->mdt_protect.protect (&me->mdt_protect, offset_addr, size, &offset_addr);
 #endif
      if (ret == 0) {
        *meOut = (void *)offset_addr;
      }
    }
  }

  return ret;
}

/**
  ElfSource release: nothing to do.

  Original: 0x85725134
**/
static void
PILSourceNS_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
}
