/** @file
  QHYP port of core/peripherals/src/video/video.c (SC8180X hyp.elf, TZ.XF.5.7).

  Video (Venus) subsystem PIL support: firmware memory assignment and
  scanning, clock enable, the firmware and virtual address range programming,
  and bring up / tear down.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Maximum number of ELF segments in a video firmware image.
//
#define SEG_LIST_SIZE  32

//
// Local functions
//
static video_start_state_t
video_init_and_start (
  void
  );

static void
video_program_vars (
  void
  );

//
// Data
//
static video_va_range_t  video_vars[3];

/* 0x858a9d40 HYP_ZI */
static video_va_range_t  video_vars[3];

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858a9d38 */
char  video_fw_loaded;

/* 0x858a9d39 */
char  video_va_ranges_set;

//
// Code
//

/**
  Map an ELF p_flags value (PF_X = 1, PF_W = 2, PF_R = 4) to AC permissions;
  the two encodings coincide.

  Inlined into pil_video_mem_assign in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) unsigned int
elf_to_ac_permissions (
  uint32_t  flags
  )
{
  unsigned int  permissions;

  permissions = flags & 7;

  return permissions;
}

/**
  Fill [addr, addr + sz) with random data: map it into the hypervisor through
  the intermediate (HLOS unmapped) VM, have TZ fill it with PRNG output, then
  hand it back to the intermediate VM.

  Inlined into pil_video_mem_assign in stock (no out-of-line copy).

  @retval 0  Success.
  @retval 1  A mapping or the PRNG SMC failed.
**/
static inline __attribute__ ((always_inline)) int
pil_video_prng_fill (
  uintptr_t  addr,
  size_t     sz
  )
{
  int  ret;

  ret = 0;
  {
    ACVirtualMachineId             intermediate_VM;
    ACVirtualMachineId             hyp_VM;
    ACMapAddrType                  mapping;
    ACDestinationVmAndMemAttrType  mem_attr;

    intermediate_VM = AC_VM_HLOS_UNMAPPED;
    hyp_VM          = AC_VM_HYP;

    mapping.uSize       = sz;
    mapping.uInputAddr  = addr;
    mapping.uOutputAddr = addr;

    mem_attr.eDestinationVm = hyp_VM;
    mem_attr.uPermissions   = 6;
    mem_attr.eShareability  = 3;
    mem_attr.eMemAttributes = 5;
    mem_attr.ctx            = 0;
    mem_attr.uCtxSize       = 0;

    if (ACMapMemoryRangeExt (&mem_attr, 1u, &intermediate_VM, 1u, &mapping, 1u)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s Map to Hyp failed", __func__);
      return 1;
    }

    //
    // TZ PRNG fill (SIP service 0x0A, function 0x02).
    //
    if (hyp_make_smc (0x2000A02u, 0x22u, 0x7FFFFFFFu, 1u, 0, addr, sz)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s PRNG generation failed", __func__);
      return 1;
    }

    mem_attr.eDestinationVm = intermediate_VM;
    mem_attr.uPermissions   = 7;
    if (ACMapMemoryRangeExt (&mem_attr, 1u, &hyp_VM, 1u, &mapping, 1u)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s Unmap from Hyp failed", __func__);
      return 1;
    }
  }

  return ret;
}

/**
  Turn the video clocks on and give them a microsecond to settle.

  Inlined into video_init_and_start and video_set_state in stock (no
  out-of-line copy).
**/
static inline __attribute__ ((always_inline)) void
video_enable_clks (
  void
  )
{
  pil_video_enable_clocks ();
  busywait (1u);
}

#if !QHYP_SDM855

/**
  Read the ELF segments into vidseginfo and decide which ones need their own
  stage-2 mapping.

  Consecutive valid segments with the same flags are folded into the last
  mapped segment while they fit in its 4 KB-rounded range; every segment that
  starts a new mapping must be 4 KB aligned.

  Original: 0x8571f05c
**/
int
video_prescan_seg_info (
  const ElfFile     *pEf,
  video_seg_info_t  *vidseginfo,
  size_t            segCount
  )
{
  int               ret;
  ElfSegment        seg;
  int               mapped_seg_index;
  size_t            prev_seg_index;
  video_seg_info_t  *pCurSeg;
  video_seg_info_t  *pPrevSeg;
  video_seg_info_t  *pMapSeg;

  __builtin_memset (&seg, 0, sizeof (seg));
  mapped_seg_index = -1;
  prev_seg_index   = 0;

  if (pEf == NULL) {
    hyp_log (HYP_LOG_ERROR, "%s ElfFile pointer is NULL", __func__);
    return 1;
  }

  {
    size_t  i;

    for (i = 0; i < segCount; i++) {
      ret = ElfFile_getSegmentInfo (pEf, i, &seg);
      if (ret) {
        hyp_log (HYP_LOG_ERROR, "%s ElfFile_getSegmentInfo failed", __func__);
        return 1;
      }

      memcpy (&vidseginfo[i].seg, &seg, sizeof (seg));
      vidseginfo[i].needsMapping = 0;
    }
  }

  {
    size_t  cur_seg_index;

    for (cur_seg_index = 0; cur_seg_index < segCount; prev_seg_index = cur_seg_index++) {
      pCurSeg = &vidseginfo[cur_seg_index];
      if (!pil_is_valid_segment (&pCurSeg->seg) || !pCurSeg->seg.memsz) {
        continue;
      }

      if (mapped_seg_index == -1) {
        if (pCurSeg->seg.paddr & 0xFFF) {
          hyp_log (HYP_LOG_ERROR, "%s first segment is not 4K aligned", __func__);
          return 1;
        }
      } else {
        pPrevSeg = &vidseginfo[prev_seg_index];
        if (  pil_is_valid_segment (&pPrevSeg->seg)
           && pPrevSeg->seg.memsz
           && (pCurSeg->seg.flags == pPrevSeg->seg.flags))
        {
          int  mappable_seg_range;
          int  cur_seg_range;

          pMapSeg            = &vidseginfo[mapped_seg_index];
          mappable_seg_range = ((int)pMapSeg->seg.paddr + (int)pMapSeg->seg.memsz + (int)pCurSeg->seg.memsz + 0xFFF) & 0xFFFFF000;
          cur_seg_range      = (int)pCurSeg->seg.paddr + (int)pCurSeg->seg.memsz;
          if (mappable_seg_range >= cur_seg_range) {
            pMapSeg->seg.memsz   += pCurSeg->seg.memsz;
            pCurSeg->needsMapping = 0;
            continue;
          }

          if (pCurSeg->seg.paddr & 0xFFF) {
            hyp_log (HYP_LOG_ERROR, "%s Invalid segment", __func__);
            return 1;
          }
        } else if (pCurSeg->seg.paddr & 0xFFF) {
          hyp_log (HYP_LOG_ERROR, "%s Segment is not 4K aligned, returning failure", __func__);
          return 1;
        }
      }

      mapped_seg_index      = (int)cur_seg_index;
      pCurSeg->needsMapping = 1;
    }
  }

  return 0;
}

#endif

/**
  Move the video firmware region between its owners.

  To PIL_SUBSYS: the whole region goes from its current owner to the
  intermediate (HLOS unmapped) VM, the last segment is PRNG-filled, and each
  mapped segment is given to the video firmware VM with its ELF permissions.
  From PIL_SUBSYS: the segments go back to the intermediate VM, then the whole
  region to the new owner (HLOS RWX, image RW, otherwise R).

  Original: 0x8571f260
**/
int
pil_video_mem_assign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
 #if QHYP_SDM855
  ACVirtualMachineId  vmids[1];
  pil_mem_owner_t     from;
  ACVirtualMachineId  hlos_vm;
  ACVirtualMachineId  img_vm;
  ACVirtualMachineId  intermediateVM;
  const ElfFile       *ef;
  size_t              phNum;
  uintptr_t           start;
  uintptr_t           end;
  ptrdiff_t           diff;
  ACVirtualMachineId  *fromVM;
  ACVirtualMachineId  *toVM;
  unsigned int        permissions;
  size_t              i;
  ElfSegment          seg;

  from           = PILSubsys_getMemOwner (me);
  img_vm         = AC_VM_VIDEO_FW;
  vmids[0]       = AC_VM_HYP;
  hlos_vm        = AC_VM_HLOS;
  intermediateVM = AC_VM_HLOS_UNMAPPED;

  ef    = PILSubsys_getELF (me);
  phNum = ElfFile_getSegmentCount (ef);
  start = PILSubsys_getMemStart (me);
  end   = PILSubsys_getMemEnd (me);
  diff  = PILSubsys_getMemOffset (me);

  if (to == PIL_SUBSYS) {
    if (from == PIL_HLOS) {
      fromVM = &hlos_vm;
    } else if (from == PIL_IMAGE) {
      fromVM = vmids;
    } else {
      fromVM = NULL;
    }

    if (pil_map_memory (fromVM, 1, &intermediateVM, 1, start, start, end - start, 7)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s Map to intermediate VM failed", __func__);
      return 1;
    }

    for (i = 0; i < phNum; i++) {
      if (ElfFile_getSegmentInfo (ef, i, &seg)) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Segment info failed", __func__);
        return 1;
      }

      if (!pil_is_valid_segment (&seg) || !seg.memsz) {
        continue;
      }

      //
      // The last segment is filled with random data before the firmware
      // VM gets it.
      //
      if (i == phNum - 1) {
        if (pil_video_prng_fill (seg.paddr + diff, seg.memsz)) {
          HYP_LOGN (HYP_LOG_ERROR, "%s PRNG fill failed", __func__);
          return 1;
        }
      }

      if (pil_map_memory (&intermediateVM, 1, &img_vm, 1, seg.vaddr, seg.paddr + diff, seg.memsz, elf_to_ac_permissions ((uint32_t)seg.flags))) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Map to subsys VM failed", __func__);
        return 1;
      }
    }

    return 0;
  }

  if (from != PIL_SUBSYS) {
    return 0;
  }

  if (to == PIL_HLOS) {
    permissions = 7;
    toVM        = &hlos_vm;
  } else if (to == PIL_IMAGE) {
    permissions = 6;
    toVM        = vmids;
  } else {
    //
    // As in stock, any other owner passes its own value as the permissions.
    //
    permissions = (unsigned int)to;
    toVM        = NULL;
  }

  for (i = 0; i < phNum; i++) {
    if (ElfFile_getSegmentInfo (ef, i, &seg)) {
      HYP_LOGN (HYP_LOG_ERROR, "%s Segment info failed", __func__);
      return 1;
    }

    if (pil_is_valid_segment (&seg) && seg.memsz) {
      if (pil_map_memory (&img_vm, 1, &intermediateVM, 1, seg.vaddr, seg.paddr + diff, seg.memsz, 7)) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Map to intermediate VM failed", __func__);
        return 1;
      }
    }
  }

  if (pil_map_memory (&intermediateVM, 1, toVM, 1, start, start, end - start, permissions)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Map to HLOS failed", __func__);
    return 1;
  }

  return 0;
 #else
  video_seg_info_t    vidseginfo[SEG_LIST_SIZE];
  ACVirtualMachineId  vmids[1];
  int                 ret;
  pil_mem_owner_t     from;
  ACVirtualMachineId  hlos_vm;
  ACVirtualMachineId  img_vm;
  ACVirtualMachineId  intermediateVM;
  int                 num_vmids;
  unsigned int        all_permissions;
  int                 num_to_VM;
  int                 num_from_VM;
  const ElfFile       *ef;
  size_t              phNum;
  uintptr_t           start;
  uintptr_t           end;
  ptrdiff_t           diff;
  ACVirtualMachineId  *fromVM;
  ACVirtualMachineId  *toVM;

  from = PILSubsys_getMemOwner (me);
  memset (vidseginfo, 0, sizeof (vidseginfo));
  img_vm          = AC_VM_VIDEO_FW;
  vmids[0]        = AC_VM_HYP;
  hlos_vm         = AC_VM_HLOS;
  intermediateVM  = AC_VM_HLOS_UNMAPPED;
  num_vmids       = 1;
  all_permissions = 7;
  num_to_VM       = 1;
  num_from_VM     = 1;

  ef    = PILSubsys_getELF (me);
  phNum = ElfFile_getSegmentCount (ef);
  start = PILSubsys_getMemStart (me);
  end   = PILSubsys_getMemEnd (me);
  diff  = PILSubsys_getMemOffset (me);

  if (phNum > SEG_LIST_SIZE) {
    hyp_log (HYP_LOG_ERROR, "%s Segment list count (0x%0x) is greater than SEG_LIST_SIZE (0x%0x)", __func__, phNum, SEG_LIST_SIZE);
    return 1;
  }

  if (to == PIL_SUBSYS) {
    if (from == PIL_HLOS) {
      fromVM = &hlos_vm;
    } else if (from == PIL_IMAGE) {
      fromVM = vmids;
    } else {
      fromVM = NULL;
    }

    if (pil_map_memory (fromVM, num_from_VM, &intermediateVM, num_vmids, start, start, end - start, all_permissions PIL_MAP_NO_VADDR)) {
      hyp_log (HYP_LOG_ERROR, "%s Map to intermediate VM failed", __func__);
      return 1;
    }

    if (video_prescan_seg_info (ef, vidseginfo, phNum)) {
      hyp_log (HYP_LOG_ERROR, "%s video_prescan_seg_info failed", __func__);
      return 1;
    }

    ret = 0;
    {
      size_t  i;

      for (i = 0; i < phNum; i++) {
        ElfSegment  seg;

        memcpy (&seg, &vidseginfo[i].seg, sizeof (seg));

        if (!pil_is_valid_segment (&seg) || !seg.memsz) {
          continue;
        }

        //
        // The last segment is filled with random data before the firmware
        // VM gets it.
        //
        if (i == phNum - 1) {
          if (pil_video_prng_fill (seg.paddr + diff, seg.memsz)) {
            hyp_log (HYP_LOG_ERROR, "%s PRNG fill failed", __func__);
            return 1;
          }
        }

        if (vidseginfo[i].needsMapping == 1) {
          if (pil_map_memory (&intermediateVM, num_vmids, &img_vm, num_to_VM, seg.vaddr, seg.paddr + diff, seg.memsz, elf_to_ac_permissions ((uint32_t)seg.flags) PIL_MAP_NO_VADDR)) {
            hyp_log (HYP_LOG_ERROR, "%s Map to subsys VM failed", __func__);
            return 1;
          }
        }
      }
    }

    return ret;
  }

  if (from != PIL_SUBSYS) {
    return 0;
  }

  {
    unsigned int  permissions;

    if (to == PIL_HLOS) {
      permissions = 7;
      toVM        = &hlos_vm;
    } else if (to == PIL_IMAGE) {
      permissions = 6;
      toVM        = vmids;
    } else {
      toVM        = NULL;
      permissions = 4;
    }

    if (video_prescan_seg_info (ef, vidseginfo, phNum)) {
      hyp_log (HYP_LOG_ERROR, "%s video_prescan_seg_info failed", __func__);
      return 1;
    }

    {
      size_t  i;

      for (i = 0; i < phNum; i++) {
        ElfSegment  seg;

        memcpy (&seg, &vidseginfo[i].seg, sizeof (seg));

        if ((vidseginfo[i].needsMapping == 1) && seg.memsz && pil_is_valid_segment (&seg)) {
          if (pil_map_memory (&img_vm, num_to_VM, &intermediateVM, num_vmids, seg.vaddr, seg.paddr + diff, seg.memsz, all_permissions PIL_MAP_NO_VADDR)) {
            hyp_log (HYP_LOG_ERROR, "%s Map to intermediate VM failed", __func__);
            return 1;
          }
        }
      }
    }

    ret = pil_map_memory (&intermediateVM, num_vmids, toVM, num_from_VM, start, start, end - start, permissions PIL_MAP_NO_VADDR);
    if (ret) {
      hyp_log (HYP_LOG_ERROR, "%s Map to HLOS failed", __func__);
      return 1;
    }
  }

  return ret;
 #endif
}

/**
  Forget the loaded firmware and its address ranges and halt the video core.

  Original: 0x8571f688
**/
int
video_tear_down (
  PILSubsys  *subsys
  )
{
  video_fw_loaded     = 0;
  video_va_ranges_set = 0;
  pil_video_halt ();
  secure_memset (video_vars, 0, sizeof (video_vars));

  return 0;
}

/**
  Derive the firmware virtual range from the ELF segments (it must start at
  0), seed the firmware and CPA ranges with it, and start the video core.

  @retval 0  Success, or the core failed to start (logged only, as in stock).
  @retval 1  Bad segment table or firmware addresses.

  Original: 0x8571f6c4
**/
int
video_bring_up (
  PILSubsys  *subsys
  )
{
  int            err;
  const ElfFile  *ef;
  uintnt         fw_end;
  uintnt         fw_start;
  size_t         phNum;
  ElfSegment     seg;

  fw_end   = 0;
  fw_start = (uintnt)-1;
  ef       = PILSubsys_getELF (subsys);
  phNum    = ElfFile_getSegmentCount (ef);

  {
    size_t  i;

    for (i = 0; i < phNum; i++) {
      if (ElfFile_getSegmentInfo (ef, i, &seg)) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Segment info failed", __func__);
        return 1;
      }

      if (pil_is_valid_segment (&seg) && seg.memsz) {
        uintnt  seg_end;

        if (seg.vaddr < fw_start) {
          fw_start = seg.vaddr;
        }

        seg_end = (seg.vaddr + seg.memsz + 0xFFF) & ~(uintnt)0xFFF;
        if (seg_end > fw_end) {
          fw_end = seg_end;
        }
      }
    }
  }

  if (fw_start != 0) {
    hyp_log (HYP_LOG_ERROR, "%s Invalid FW addresses", __func__);
    return 1;
  }

  video_vars[1].start = 0;
  video_vars[1].end   = fw_end;
  video_vars[0].start = 0;
  video_vars[0].end   = fw_end;
  video_vars[2].start = 0;
  video_vars[2].end   = 0;
  video_fw_loaded     = 1;

  err = video_init_and_start ();
  if (err) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Enabling processor failed", __func__);
    return 0;
  }

  return err;
}

/**
  Bring the video core out of halt: clocks on, firmware variables and secure
  SID registers programmed, then the core released.

  @retval V_SUCCESS        Started.
  @retval V_FW_NOT_LOADED  No firmware has been loaded yet.
  @retval V_ALREADY_UP     The core is not halted.

  Original: 0x8571f804
**/
video_start_state_t
video_init_and_start (
  void
  )
{
  video_start_state_t  err;

  if (!(video_fw_loaded & 1)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s FW not loaded", __func__);
    return V_FW_NOT_LOADED;
  }

  video_enable_clks ();

  if (!pil_video_is_halted ()) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Not halted", __func__);
    return V_ALREADY_UP;
  }

  video_program_vars ();
  video_program_sec_sid_registers ();
  pil_video_enable ();
  err = V_SUCCESS;

  return err;
}

/**
  Set the CPA and CP non-pixel virtual address ranges requested by HLOS and
  program them into the video core. Allowed once, after the firmware load.

  The CPA range must start at 0 and cover the firmware image; the non-pixel
  range (only checked from hardware version 0x801 on) must fit in the CPA
  range without overlapping the image.

  Original: 0x8571f884
**/
int
video_set_va_ranges (
  uintnt  cpa_start,
  uintnt  cpa_size,
  uintnt  cp_nonpixel_start,
  uintnt  cp_nonpixel_size
  )
{
  int      ret;
  uintnt   image_end;
  uintnt   cp_nonpxl_end;
  uintnt   image_start;
  uintnt   cpa_end;
  boolean  video_has_nonpxl;

  if ((video_fw_loaded != 1) || (video_va_ranges_set == 1)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s FW not loaded", __func__);
    return 1;
  }

  video_has_nonpxl = (video_get_hw_ver () >> 17) >= 0x801;
  if (!cpa_size || (!cp_nonpixel_size && video_has_nonpxl)) {
    hyp_log (HYP_LOG_ERROR, "%s CP/Nonpxl sizes invalid", __func__);
    return 1;
  }

  if (cpa_start) {
    hyp_log (HYP_LOG_ERROR, "%s CPA start invalid", __func__);
    return 1;
  }

  cp_nonpxl_end = cp_nonpixel_start + cp_nonpixel_size - 1;
  image_start   = video_vars[0].start;
  image_end     = video_vars[0].end;

  if ((cp_nonpxl_end < cp_nonpixel_start) && video_has_nonpxl) {
    hyp_log (HYP_LOG_ERROR, "%s CPA start/end invalid", __func__);
    return 1;
  }

  cpa_end = cpa_size - 1;
  if (image_end > cpa_end) {
    hyp_log (HYP_LOG_ERROR, "%s Image start/end invalid", __func__);
    return 1;
  }

  if (  video_has_nonpxl
     && (  (cp_nonpxl_end > cpa_end)
        || ((image_start <= cp_nonpixel_start) && (image_end >= cp_nonpixel_start))
        || ((image_start <= cp_nonpxl_end) && (cp_nonpxl_end <= image_end))
        || ((image_start >= cp_nonpixel_start) && (image_end <= cp_nonpxl_end))))
  {
    hyp_log (HYP_LOG_ERROR, "%s CPnonpxl check failed", __func__);
    return 1;
  }

  video_vars[1].start = 0;
  video_vars[1].end   = cpa_size;
  video_vars[2].start = cp_nonpixel_start;
  video_vars[2].end   = cp_nonpixel_start + cp_nonpixel_size;
  video_program_vars ();
  video_va_ranges_set = 1;
  ret                 = 0;

  return ret;
}

/**
  Return the video core hardware version, read once and cached.

  Also inlined into video_program_vars in stock.

  Original: 0x8571f9f8
**/
extern inline __attribute__ ((always_inline)) unsigned int
video_get_hw_ver (
  void
  )
{
  /* 0x858a9d70 HYP_ZI */
  static unsigned int  version;

  if (!version) {
    version = pil_video_read_hw_ver ();
  }

  return version;
}

/**
  Program the firmware, CPA and (from hardware version 0x801 on) non-pixel
  virtual address ranges into the video core.

  Original: 0x8571fa24
**/
void
video_program_vars (
  void
  )
{
  boolean  video_has_nonpxl;

  video_has_nonpxl = (video_get_hw_ver () >> 17) >= 0x801;
  pil_video_program_fw_vars (video_vars[0].start, video_vars[0].end);
  pil_video_program_cpa_vars (video_vars[1].start, video_vars[1].end);

  if (video_has_nonpxl) {
    pil_video_program_nonpix_vars (video_vars[2].start, video_vars[2].end);
  }
}

/**
  Return the firmware virtual range [start, end) to HLOS.

  @retval 0    rsp holds { start, end }.
  @retval -16  rsplen is below 8 bytes.

  Original: 0x8571fa88
**/
int
video_get_fw_range (
  uint32_t  *rsp,
  uint32_t  rsplen
  )
{
  if (rsplen < 2 * sizeof (uint32_t)) {
    return -16;
  }

  rsp[0] = (uint32_t)video_vars[0].start;
  rsp[1] = (uint32_t)video_vars[0].end;

  return 0;
}

/**
  Handle a video state change request from HLOS: 0 halts the core, 1 starts
  it, 2 resumes it (clocks and secure SIDs only).

  Original: 0x8571fab4
**/
int
video_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  int  rsp;

  rsp = 0;

  switch (state) {
    case 0:
      pil_video_halt ();
      break;

    case 1:
    {
      video_start_state_t  ret;

      ret = video_init_and_start ();
      if (ret > V_ALREADY_UP) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Init-and-start failed", __func__);
        rsp = 1;
      }

      break;
    }

    case 2:
      video_enable_clks ();
      video_program_sec_sid_registers ();
      break;

    default:
      HYP_LOGN (HYP_LOG_ERROR, "%s Invalid state", __func__);
      rsp = 1;
      break;
  }

  return rsp;
}
