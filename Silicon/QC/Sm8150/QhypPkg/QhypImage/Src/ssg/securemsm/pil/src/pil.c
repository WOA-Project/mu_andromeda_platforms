/** @file
  QHYP port of ssg/securemsm/pil/src/pil.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int32_t
PILSource_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  );

static void
PILSource_freeData (
  ElfSource   *me,
  const void  *ptr
  );

static int
PIL_validateMemoryRange (
  _PIL       *me,
  uintptr_t  start,
  uintptr_t  end,
  uintptr_t  *p_paddr_start,
  uintptr_t  *p_paddr_end
  );

//
// Code
//

// Original: 0x85723e78
int
PILSource_ctor (
  PILSource  *me,
  ElfFile    *ef,
  ElfSource  *es
  )
{
  int     ret;
  size_t  SegmentCount;
  size_t  ehSize;
  size_t  size2;

  int32_t  (*getData)(
    void **,
    ElfSource *,
    size_t,
    size_t
    );
  size_t    phentSize;
  size_t    srcSize;
  uint64_t  phOff;
  size_t    phentSize2;
  int64     value;
  uint64_t  value2;
  size_t    size3;
  size_t    dwSize;
  char      *buffer;
  char      *ptr2;
  void      *src2;
  void      *src;

  ret          = 3145730;
  SegmentCount = ElfFile_getSegmentCount (ef);
  ehSize       = ef->ehSize;
  size2        = SegmentCount;
  getData      = es->getData;
  src2         = 0;
  src          = 0;
  if (!getData (&src, es, 0, ehSize)) {
    phentSize = ef->phentSize;
    if (!size2 || (srcSize = -1, (0xFFFFFFFFFFFFFFFFLL / size2 >= phentSize))) {
      srcSize = phentSize * size2;
    }

    if (es->getData (&src2, es, ef->phOff, srcSize)) {
      return 3145731;
    } else {
      phentSize2 = ef->phentSize;
      phOff      = ef->phOff;
      if (!size2 || (value = -1, (0xFFFFFFFFFFFFFFFFLL / size2 >= phentSize2))) {
        value = phentSize2 * size2;
      }

      value2 = ~value;
      size3  = value + phOff;
      if (phOff >= value2) {
        dwSize = -1;
      } else {
        dwSize = size3;
      }

      buffer = (char *)hyp_malloc (dwSize);
      ptr2   = buffer;
      if (buffer) {
        memscpy (buffer, dwSize, src, ehSize);
        memscpy (&ptr2[ef->phOff], dwSize - ef->phOff, src2, srcSize);
        me->ptr                = ptr2;
        me->size               = dwSize;
        ret                    = 0;
        me->elfSource.getData  = PILSource_getData;
        me->elfSource.freeData = PILSource_freeData;
      } else {
        hyp_log (3u, "%s [%lx]\n", "PILSource_ctor", 3145732);
        return 3145732;
      }
    }
  }

  return ret;
}

// Original: 0x85724008
int32_t
PILSource_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  )
{
  int32_t    ret;
  PILSource  *me = (PILSource *)e;

  if ((~offset < size) || (offset + size > ~(uintptr_t)me->ptr)) {
    ret = 3145729;
    hyp_log (3u, "%s [%lx]\n", "PILSource_getData", 3145729);
    return ret;
  }

  *meOut = (char *)me->ptr + offset;
  return 0;
}

// Original: 0x8572407c
void
PILSource_dtor (
  PILSource  *me
  )
{
  void  *ptr;

  ptr = me->ptr;
  if (ptr) {
    hyp_free (ptr);
    me->ptr = 0;
  }
}

// Original: 0x857240a8
_Bool
pil_is_valid_segment (
  const ElfSegment  *e
  )
{
  uint64_t  flags;
  bool      result;

  result = 0;
  if (e->type == 1) {
    flags = e->flags;
    if (((flags & 0x100000) == 0) && ((e->flags & 0x7000000) != 0x2000000) && (((flags >> 21) & 7) - 3 > 1)) {
      return 1;
    }
  }

  return result;
}

// Original: 0x857240ec
void
PIL_getImageRange (
  _PIL       *me,
  uintptr_t  *start,
  uintptr_t  *end
  )
{
  ElfFile     *p_ef;
  size_t      SegmentCount;
  size_t      ndx;
  uint64_t    value;
  uint64_t    paddr;
  ElfSegment  seg;

  p_ef         = &me->state_vars.ef;
  SegmentCount = ElfFile_getSegmentCount (&me->state_vars.ef);
  if (SegmentCount) {
    ndx   = 0;
    value = 0;
    paddr = -1;
    do {
      ElfFile_getSegmentInfo (p_ef, ndx, &seg);
      if (pil_is_valid_segment (&seg)) {
        if (seg.paddr < paddr) {
          paddr = seg.paddr;
        }

        if (seg.memsz + seg.paddr > value) {
          value = seg.memsz + seg.paddr;
        }
      }

      ++ndx;
    } while (SegmentCount > ndx);
  } else {
    value = 0;
    paddr = -1;
  }

  *start = paddr & 0xFFFFFFFFFFFFF000LL;
  *end   = (value + 4095) & 0xFFFFFFFFFFFFF000LL;
}

// Original: 0x857241d4
int
PIL_ctor (
  _PIL  *me
  )
{
  secure_memset (me, 0, 0x98u);
  return 0;
}

// Original: 0x857241f4
int
PIL_dtor (
  _PIL  *me
  )
{
  void  *ptr;

  ElfFile_dtor (&me->state_vars.ef);
  ptr = me->state_vars.es.ptr;
  if (ptr) {
    hyp_free (ptr);
    me->state_vars.es.ptr = 0;
  }

  pil_env_state_vars_dtor (&me->state_vars.env_state);
  secure_memset (me, 0, 0x98u);
  return 0;
}

// Original: 0x85724244
int
PIL_parseMetadata (
  _PIL        *me,
  const void  *fw_metadata,
  ElfSource   *esNS,
  void        **pp_hash_seg,
  size_t      *p_hash_seg_sz
  )
{
  ElfStatus   status;
  int         result;
  ElfStatus   status2;
  size_t      SegmentCount;
  size_t      elfFileS;
  size_t      ndx;
  size_t      ehSize;
  size_t      phentSize;
  int64       value;
  size_t      size;
  size_t      size2;
  size_t      size3;
  uint64_t    filesz;
  void        *p_hash_seg;
  ElfSegment  seg;
  ElfFile     ef;

  memset (&ef, 0, sizeof (ef));
  p_hash_seg = 0;
  status     = ElfFile_ctor (&ef, esNS);
  if (status) {
    if (status == ELFFILE_MALLOC_FAILURE) {
LABEL_3:
      hyp_log (3u, "%s [%lx]\n", "PIL_parseMetadata", 3145819);
      return 3145819;
    }

    hyp_log (3u, "%s [%lx]\n", "PIL_parseMetadata", 3145738);
    return 3145738;
  } else {
    result = PILSource_ctor (&me->state_vars.es, &ef, esNS);
    if (!result) {
      status2 = ElfFile_ctor (&me->state_vars.ef, &me->state_vars.es.elfSource);
      if (status2) {
        if (status2 == ELFFILE_MALLOC_FAILURE) {
          goto LABEL_3;
        }

        hyp_log (3u, "%s [%lx]\n", "PIL_parseMetadata", 3145739);
        return 3145739;
      } else if (ElfFile_compare (&ef, &me->state_vars.ef)) {
        hyp_log (3u, "%s [%lx]\n", "PIL_parseMetadata", 3145740);
        return 3145740;
      } else {
        SegmentCount = ElfFile_getSegmentCount (&me->state_vars.ef);
        elfFileS     = ElfFile_getSegmentCount (&me->state_vars.ef);
        if (elfFileS) {
          ndx = 0;
          while (  ElfFile_getSegmentInfo (&me->state_vars.ef, ndx, &seg) == ELFFILE_SUCCESS
                && (seg.flags & 0x7000000) != 0x2000000)
          {
            if (++ndx >= elfFileS) {
              goto LABEL_17;
            }
          }

          ehSize    = me->state_vars.ef.ehSize;
          phentSize = me->state_vars.ef.phentSize;
          if (!SegmentCount || (value = -1, (0xFFFFFFFFFFFFFFFFLL / SegmentCount >= phentSize))) {
            value = phentSize * SegmentCount;
          }

          size  = ~value;
          size2 = value + ehSize;
          if (ehSize >= size) {
            size3 = -1;
          } else {
            size3 = size2;
          }

          result = esNS->getData (&p_hash_seg, esNS, size3, seg.filesz);
          if (result) {
            return 3145742;
          } else {
            filesz         = seg.filesz;
            *pp_hash_seg   = p_hash_seg;
            *p_hash_seg_sz = filesz;
          }
        } else {
LABEL_17:
          hyp_log (3u, "%s [%lx]\n", "PIL_parseMetadata", 3145741);
          return 3145741;
        }
      }
    }
  }

  return result;
}

// Original: 0x85724494
int
PIL_setMemArea (
  _PIL       *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  int        ret;
  uintptr_t  fw_end;
  uintptr_t  uintptr;
  uint64_t   entry;
  uintptr_t  end2;
  uintptr_t  fw_start;

  ret = 3145733;
  PIL_getImageRange (me, &fw_start, &end2);
  fw_end  = end2;
  uintptr = end2 - fw_start;
  if (end2 - fw_start <= end - start) {
    if ((end <= start) || ((start & 0xFFFFFFFFFFFFF000LL) != start) || (((end + 4095) & 0xFFFFFFFFFFFFF000LL) != end)) {
      hyp_log (3u, "%s [%lx]\n", "PIL_validateMemoryRange", 3145734);
      return 3145734;
    }

    if (me->cfg.sw_id == 36) {
      if (uintptr > ~start) {
LABEL_15:
        hyp_log (3u, "%s [%lx]\n", "PIL_validateMemoryRange", 3145735);
        return 3145735;
      }
    } else {
      if (uintptr > ~start) {
        goto LABEL_15;
      }

      entry = me->state_vars.ef.entry;
      if ((entry < fw_start) || (entry > end2)) {
        goto LABEL_15;
      }
    }

    ret                        = 0;
    me->state_vars.paddr_start = fw_start;
    me->state_vars.paddr_end   = fw_end;
    me->state_vars.mem.start   = start;
    me->state_vars.mem.end     = end;
    return ret;
  }

  hyp_log (3u, "%s [%lx]\n", "PIL_validateMemoryRange", 3145733);
  return ret;
}

// Original: 0x857245ec
void
pil_init (
  void
  )
{
  int  err;

  err = PILSubsys_init ();
  if (err) {
    hyp_log (3u, "%s [%lx]\n", "pil_init", err);
    while (1) {
    }
  }
}

// Original: 0x85724078
void
PILSource_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
}
