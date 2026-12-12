/** @file
  QHYP port of core/peripherals/src/video/video.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
pil_video_prng_fill (
  uintptr_t  addr,
  size_t     sz
  );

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
static uint32            video_get_hw_ver_version;

/* 0x858a9d40 HYP_ZI */
static video_va_range_t  video_vars[3];

/* 0x858a9d70 HYP_ZI */
static uint32  video_get_hw_ver_version;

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

// Original: 0x8571f05c
int
video_prescan_seg_info (
  const ElfFile     *pEf,
  video_seg_info_t  *vidseginfo,
  size_t            segCount
  )
{
  size_t            ndx;
  video_seg_info_t  *d;
  int64             value;
  int64             value2;
  int               value3;
  video_seg_info_t  *i;
  int64             value4;
  video_seg_info_t  *pPrevSeg;
  uint64_t          *p_memsz;
  uint64_t          value5;
  uint64_t          memsz;
  uint64_t          value6;
  uint64_t          paddr;
  ElfSegment        seg;

  __builtin_memset (&seg, 0, sizeof (seg));
  if (!pEf) {
    hyp_log (3u, "%s ElfFile pointer is NULL", "video_prescan_seg_info");
    return 1;
  }

  if (!segCount) {
    return 0;
  }

  ndx = 0;
  d   = vidseginfo;
  do {
    if (ElfFile_getSegmentInfo (pEf, ndx, &seg)) {
      hyp_log (3u, "%s ElfFile_getSegmentInfo failed", "video_prescan_seg_info");
      return 1;
    }

    __builtin_memcpy ((void *)d, &seg, 64);
    ++ndx;
    d->needsMapping = 0;
    ++d;
  } while (ndx < segCount);

  value  = 0;
  value2 = 0;
  value3 = -1;
  for (i = vidseginfo; ; ++i) {
    value4 = value2;
    value2 = value;
    if (!pil_is_valid_segment (&i->seg) || !i->seg.memsz) {
      goto LABEL_24;
    }

    if (value3 == -1) {
      break;
    }

    if (  !pil_is_valid_segment (&vidseginfo[value4].seg)
       || !vidseginfo[value4].seg.memsz
       || (i->seg.flags != vidseginfo[value4].seg.flags))
    {
      if ((i->seg.paddr & 0xFFF) != 0) {
        hyp_log (3u, "%s Segment is not 4K aligned, returning failure", "video_prescan_seg_info");
        return 1;
      }

      goto LABEL_23;
    }

    pPrevSeg = &vidseginfo[value3];
    memsz    = pPrevSeg->seg.memsz;
    p_memsz  = &pPrevSeg->seg.memsz;
    value5   = memsz;
    value6   = i->seg.memsz;
    paddr    = i->seg.paddr;
    if ((int)((*((_DWORD *)p_memsz + 4) + memsz + value6 + 4095) & 0xFFFFF000) < (int)paddr + (int)value6) {
      if ((paddr & 0xFFF) != 0) {
        hyp_log (3u, "%s Invalid segment", "video_prescan_seg_info");
        return 1;
      }

      goto LABEL_23;
    }

    *p_memsz        = value6 + value5;
    i->needsMapping = 0;
LABEL_24:
    value = value2 + 1;
    if (value2 + 1 >= segCount) {
      return 0;
    }
  }

  if ((i->seg.paddr & 0xFFF) == 0) {
LABEL_23:
    value3          = value2;
    i->needsMapping = 1;
    goto LABEL_24;
  }

  hyp_log (3u, "%s first segment is not 4K aligned", "video_prescan_seg_info");
  return 1;
}

// Original: 0x8571f260
int
pil_video_mem_assign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  pil_mem_owner_t                MemOwner;
  const ElfFile                  *ELF;
  size_t                         SegmentCount;
  uint64_t                       MemStart;
  uintptr_t                      MemEnd;
  ptrdiff_t                      MemOffset;
  int                            *srcVM2;
  uint32                         permissions;
  int                            *destVM2;
  int64                          value;
  video_seg_info_t               *i;
  uint64_t                       memsz;
  uint64_t                       value2;
  int                            result;
  size_t                         size;
  video_seg_info_t               *s;
  ElfSegment                     e;
  ACVirtualMachineId             destVM;
  int                            value3;
  int                            value4;
  ACDestinationVmAndMemAttrType  pACDestinationVmAndMemAttrList;
  ACMapAddrType                  pMappings;
  ACVirtualMachineId             pSourceVmList;
  ACVirtualMachineId             pSourceVmList2;
  ACVirtualMachineId             srcVM;
  video_seg_info_t               vidseginfo[32];

  MemOwner = PILSubsys_getMemOwner (me);
  memset (vidseginfo, 0, sizeof (vidseginfo));
  srcVM        = AC_VM_VIDEO_FW;
  value3       = 4;
  value4       = 3;
  destVM       = AC_VM_HLOS_UNMAPPED;
  ELF          = PILSubsys_getELF (me);
  SegmentCount = ElfFile_getSegmentCount (ELF);
  MemStart     = PILSubsys_getMemStart (me);
  MemEnd       = PILSubsys_getMemEnd (me);
  MemOffset    = PILSubsys_getMemOffset (me);
  if (SegmentCount >= 0x21) {
    hyp_log (
      3u,
      "%s Segment list count (0x%0x) is greater than SEG_LIST_SIZE (0x%0x)",
      "pil_video_mem_assign",
      SegmentCount,
      32
      );
    return 1;
  }

  if (to == PIL_SUBSYS) {
    if (MemOwner) {
      if (MemOwner == PIL_IMAGE) {
        srcVM2 = &value3;
      } else {
        srcVM2 = 0;
      }
    } else {
      srcVM2 = &value4;
    }

    if ((uint32)pil_map_memory (
                  (ACVirtualMachineId *)srcVM2,
                  1,
                  &destVM,
                  1,
                  MemStart,
                  MemStart,
                  MemEnd - MemStart,
                  7u,
                  0
                  ))
    {
      goto LABEL_14;
    }

    if (!video_prescan_seg_info (ELF, vidseginfo, SegmentCount)) {
      if (SegmentCount) {
        value = 0;
        for (i = vidseginfo; ; ++i) {
          memcpy ((int64)&e, (int64)i, sizeof (e));
          if (pil_is_valid_segment (&e)) {
            memsz = e.memsz;
            if (e.memsz) {
              if (SegmentCount - 1 == value) {
                pACDestinationVmAndMemAttrList.ctx                         = 0;
                *(_QWORD *) &pACDestinationVmAndMemAttrList.uCtxSize       = 0;
                pSourceVmList2                                             = AC_VM_HYP;
                value2                                                     = e.paddr + MemOffset;
                pSourceVmList                                              = AC_VM_HLOS_UNMAPPED;
                pMappings.uSize                                            = e.memsz;
                pMappings.uInputAddr                                       = e.paddr + MemOffset;
                pMappings.uOutputAddr                                      = e.paddr + MemOffset;
                *(_QWORD *) &pACDestinationVmAndMemAttrList.eDestinationVm = 0x600000004LL;
                *(_QWORD *) &pACDestinationVmAndMemAttrList.eShareability  = 0x500000003LL;
                if (ACMapMemoryRangeExt (&pACDestinationVmAndMemAttrList, 1u, &pSourceVmList, 1u, &pMappings, 1u)) {
                  hyp_log (3u, "%s Map to Hyp failed", "pil_video_prng_fill");
                  goto LABEL_48;
                }

                if (hyp_make_smc (0x2000A02u, 0x22u, 0x7FFFFFFFu, 1u, 0, value2, memsz)) {
                  hyp_log (3u, "%s PRNG generation failed", "pil_video_prng_fill");
                  goto LABEL_48;
                }

                pACDestinationVmAndMemAttrList.eDestinationVm = pSourceVmList;
                pACDestinationVmAndMemAttrList.uPermissions   = 7;
                if (ACMapMemoryRangeExt (&pACDestinationVmAndMemAttrList, 1u, &pSourceVmList2, 1u, &pMappings, 1u)) {
                  hyp_log (3u, "%s Unmap from Hyp failed", "pil_video_prng_fill");
LABEL_48:
                  hyp_log (3u, "%s PRNG fill failed", "pil_video_mem_assign");
                  return 1;
                }
              }

              if (  (i->needsMapping == 1)
                 && (uint32)pil_map_memory (
                              &destVM,
                              1,
                              &srcVM,
                              1,
                              e.vaddr,
                              e.paddr + MemOffset,
                              e.memsz,
                              e.flags & 7,
                              0
                              ))
              {
                hyp_log (3u, "%s Map to subsys VM failed", "pil_video_mem_assign");
                return 1;
              }
            }
          }

          result = 0;
          if (++value >= SegmentCount) {
            return result;
          }
        }
      }

      return 0;
    }

    goto LABEL_32;
  }

  if (MemOwner != PIL_SUBSYS) {
    return 0;
  }

  if (to) {
    if (to == PIL_IMAGE) {
      permissions = 6;
      destVM2     = &value3;
    } else {
      destVM2     = 0;
      permissions = 4;
    }
  } else {
    permissions = 7;
    destVM2     = &value4;
  }

  if (video_prescan_seg_info (ELF, vidseginfo, SegmentCount)) {
LABEL_32:
    hyp_log (3u, "%s video_prescan_seg_info failed", "pil_video_mem_assign");
    return 1;
  }

  if (SegmentCount) {
    size = 0;
    s    = vidseginfo;
    while (1) {
      memcpy ((int64)&e, (int64)s, sizeof (e));
      if (  (s->needsMapping == 1)
         && e.memsz
         && pil_is_valid_segment (&e)
         && (uint32)pil_map_memory (&srcVM, 1, &destVM, 1, e.vaddr, e.paddr + MemOffset, e.memsz, 7u, 0))
      {
        break;
      }

      ++size;
      ++s;
      if (size >= SegmentCount) {
        goto LABEL_42;
      }
    }

LABEL_14:
    hyp_log (3u, "%s Map to intermediate VM failed", "pil_video_mem_assign");
    return 1;
  }

LABEL_42:
  result = pil_map_memory (&destVM, 1, (const ACVirtualMachineId *)destVM2, 1, MemStart, MemStart, MemEnd - MemStart, permissions, 0);
  if (result) {
    hyp_log (3u, "%s Map to HLOS failed", "pil_video_mem_assign");
    return 1;
  }

  return result;
}

// Original: 0x8571f688
int
video_tear_down (
  PILSubsys  *subsys
  )
{
  video_fw_loaded     = 0;
  video_va_ranges_set = 0;
  pil_video_halt ();
  secure_memset (video_vars, 0, 0x30u);
  return 0;
}

// Original: 0x8571f6c4
int
video_bring_up (
  PILSubsys  *subsys
  )
{
  const ElfFile  *ELF;
  size_t         SegmentCount;
  size_t         phNum;
  uintnt         seg_end;
  uint64_t       vaddr;
  int            result;
  ElfSegment     seg;

  ELF          = PILSubsys_getELF (subsys);
  SegmentCount = ElfFile_getSegmentCount (ELF);
  if (SegmentCount) {
    phNum   = 0;
    seg_end = 0;
    vaddr   = -1;
    do {
      if (ElfFile_getSegmentInfo (ELF, phNum, &seg)) {
        hyp_log (3u, "%s Segment info failed", "video_bring_up");
        return 1;
      }

      if (pil_is_valid_segment (&seg) && seg.memsz) {
        if (vaddr > seg.vaddr) {
          vaddr = seg.vaddr;
        }

        if (seg_end < ((seg.memsz + seg.vaddr + 4095) & 0xFFFFFFFFFFFFF000LL)) {
          seg_end = (seg.memsz + seg.vaddr + 4095) & 0xFFFFFFFFFFFFF000LL;
        }
      }

      ++phNum;
    } while (phNum < SegmentCount);

    if (vaddr) {
      goto LABEL_12;
    }

    video_vars[1].start = 0;
    video_vars[1].end   = seg_end;
    video_vars[0].start = 0;
    video_vars[0].end   = seg_end;
    video_vars[2].start = 0;
    video_vars[2].end   = 0;
    video_fw_loaded     = 1;
    result              = video_init_and_start ();
    if (result) {
      hyp_log (3u, "%s Enabling processor failed", "video_bring_up");
      return 0;
    }
  } else {
LABEL_12:
    hyp_log (3u, "%s Invalid FW addresses", "video_bring_up");
    return 1;
  }

  return result;
}

// Original: 0x8571f804
video_start_state_t
video_init_and_start (
  void
  )
{
  if ((video_fw_loaded & 1) != 0) {
    pil_video_enable_clocks ();
    busywait (1u);
    if (pil_video_is_halted ()) {
      video_program_vars ();
      video_program_sec_sid_registers ();
      pil_video_enable ();
      return V_SUCCESS;
    } else {
      hyp_log (3u, "%s Not halted", "video_init_and_start");
      return V_ALREADY_UP;
    }
  } else {
    hyp_log (3u, "%s FW not loaded", "video_init_and_start");
    return V_FW_NOT_LOADED;
  }
}

// Original: 0x8571f884
int
video_set_va_ranges (
  uintnt  cpa_start,
  uintnt  cpa_size,
  uintnt  cp_nonpixel_start,
  uintnt  cp_nonpixel_size
  )
{
  uint32_t  hw_ver;
  uintnt    value;

  if ((video_fw_loaded != 1) || (video_va_ranges_set == 1)) {
    hyp_log (3u, "%s FW not loaded", "video_set_va_ranges");
    return 1;
  }

  hw_ver = video_get_hw_ver_version;
  if (!video_get_hw_ver_version) {
    hw_ver                   = pil_video_read_hw_ver ();
    video_get_hw_ver_version = hw_ver;
    if (cpa_size) {
      goto LABEL_7;
    }

LABEL_12:
    hyp_log (3u, "%s CP/Nonpxl sizes invalid", "video_set_va_ranges");
    return 1;
  }

  if (!cpa_size) {
    goto LABEL_12;
  }

LABEL_7:
  if (!cp_nonpixel_size && (hw_ver >> 17 >= 0x801)) {
    goto LABEL_12;
  }

  if (cpa_start) {
    hyp_log (3u, "%s CPA start invalid", "video_set_va_ranges");
    return 1;
  }

  value = cp_nonpixel_size + cp_nonpixel_start - 1;
  if ((value < cp_nonpixel_start) && (hw_ver >> 17 >= 0x801)) {
    hyp_log (3u, "%s CPA start/end invalid", "video_set_va_ranges");
    return 1;
  }

  if (video_vars[0].end > cpa_size - 1) {
    hyp_log (3u, "%s Image start/end invalid", "video_set_va_ranges");
    return 1;
  }

  if (  (hw_ver >> 17 >= 0x801)
     && (  (value > cpa_size - 1)
        || (video_vars[0].start <= cp_nonpixel_start) && (video_vars[0].end >= cp_nonpixel_start)
        || (video_vars[0].start <= value) && (value <= video_vars[0].end)
        || (video_vars[0].start >= cp_nonpixel_start) && (video_vars[0].end <= value)))
  {
    hyp_log (3u, "%s CPnonpxl check failed", "video_set_va_ranges");
    return 1;
  }

  video_vars[1].start = 0;
  video_vars[1].end   = cpa_size;
  video_vars[2].start = cp_nonpixel_start;
  video_vars[2].end   = cp_nonpixel_size + cp_nonpixel_start;
  video_program_vars ();
  video_va_ranges_set = 1;
  return 0;
}

// Original: 0x8571f9f8
uint32
video_get_hw_ver (
  void
  )
{
  uint32  result;

  result = video_get_hw_ver_version;
  if (!video_get_hw_ver_version) {
    result                   = pil_video_read_hw_ver ();
    video_get_hw_ver_version = result;
  }

  return result;
}

// Original: 0x8571fa24
void
video_program_vars (
  void
  )
{
  uint32_t  hw_ver;

  hw_ver = video_get_hw_ver_version;
  if (!video_get_hw_ver_version) {
    hw_ver                   = pil_video_read_hw_ver ();
    video_get_hw_ver_version = hw_ver;
  }

  pil_video_program_fw_vars (video_vars[0].start, video_vars[0].end);
  pil_video_program_cpa_vars (video_vars[1].start, video_vars[1].end);
  if (hw_ver >> 17 >= 0x801) {
    pil_video_program_nonpix_vars (video_vars[2].start, video_vars[2].end);
  }
}

// Original: 0x8571fa88
int
video_get_fw_range (
  uint32_t  *rsp,
  uint32_t  rsplen
  )
{
  uint32_t  end;

  if (rsplen < 8) {
    return -16;
  }

  end    = video_vars[0].end;
  *rsp   = video_vars[0].start;
  rsp[1] = end;
  return 0;
}

// Original: 0x8571fab4
int
video_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  switch (state) {
    case 2u:
      pil_video_enable_clocks ();
      busywait (1u);
      video_program_sec_sid_registers ();
      return 0;
    case 1u:
      if ((uint32)video_init_and_start () < (V_ALREADY_UP|V_FW_NOT_LOADED)) {
        return 0;
      }

      hyp_log (3u, "%s Init-and-start failed", "video_set_state");
      break;
    case 0u:
      pil_video_halt ();
      return 0;
    default:
      hyp_log (3u, "%s Invalid state", "video_set_state");
      break;
  }

  return 1;
}
