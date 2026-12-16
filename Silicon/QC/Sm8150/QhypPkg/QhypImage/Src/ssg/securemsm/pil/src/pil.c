/** @file
  QHYP port of ssg/securemsm/pil/src/pil.c (SC8180X hyp.elf, TZ.XF.5.7).

  Peripheral image loader core: copies the ELF and program headers of a
  firmware image into hypervisor memory, locates the hash segment and checks
  the memory area the image is loaded to.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// PIL error codes (stock values).
//
#define PIL_ERR_SOURCE_RANGE       0x300001
#define PIL_ERR_GET_EHDR           0x300002
#define PIL_ERR_GET_PHDRS          0x300003
#define PIL_ERR_NO_MEMORY          0x300004
#define PIL_ERR_IMAGE_TOO_BIG      0x300005
#define PIL_ERR_BAD_MEM_AREA       0x300006
#define PIL_ERR_IMAGE_OUT_OF_AREA  0x300007
#define PIL_ERR_ELF_NS             0x30000A
#define PIL_ERR_ELF_S              0x30000B
#define PIL_ERR_ELF_MISMATCH       0x30000C
#define PIL_ERR_NO_HASH_SEGMENT    0x30000D
#define PIL_ERR_GET_HASH_SEGMENT   0x30000E
#define PIL_ERR_ELF_NO_MEMORY      0x30005B

#define PIL_LOG_ERR(err)  HYP_LOGN (HYP_LOG_ERROR, "%s [%lx]\n", __func__, (err))

//
// Qualcomm program header flags: bit 20 marks a non-loadable segment,
// bits [26:24] the segment type (2 = hash) and bits [23:21] the access type
// (3 and 4 are not loaded).
//
#define MI_PBT_NOT_LOADED(f)    (((f) & 0x100000) != 0)
#define MI_PBT_SEGMENT_TYPE(f)  ((f) & 0x7000000)
#define MI_PBT_HASH_SEGMENT  0x2000000
#define MI_PBT_ACCESS_TYPE(f)  (((f) >> 21) & 7)

//
// The PIL subsystem id whose image has no entry point inside its segments.
//
#define PIL_SW_ID_NO_ENTRY_CHECK  0x24

#define PT_LOAD  1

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

//
// Code
//

/**
  a * b, saturated at SIZE_MAX. Inlined in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) size_t
satMul (
  size_t  a,
  size_t  b
  )
{
  if ((b != 0) && (a > (size_t)-1 / b)) {
    return (size_t)-1;
  }

  return a * b;
}

/**
  a + b, saturated at SIZE_MAX. Inlined in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) size_t
satAdd (
  size_t  a,
  size_t  b
  )
{
  if (a >= ~b) {
    return (size_t)-1;
  }

  return a + b;
}

/**
  Build a PILSource holding a hypervisor copy of the ELF header and program
  header table read through es; the copy is laid out at the original file
  offsets.

  Original: 0x85723e78
**/
int
PILSource_ctor (
  PILSource  *me,
  ElfFile    *ef,
  ElfSource  *es
  )
{
  int     ret;
  size_t  hdr_sz;
  void    *ptbl;
  void    *hdr;
  size_t  copy_buf_sz;
  size_t  phNum;
  size_t  ptbl_sz;
  void    *copy_buf;

  ret    = PIL_ERR_GET_EHDR;
  phNum  = ElfFile_getSegmentCount (ef);
  hdr_sz = ef->ehSize;
  ptbl   = NULL;
  hdr    = NULL;

  if (es->getData (&hdr, es, 0, hdr_sz)) {
    return ret;
  }

  ptbl_sz = satMul (ef->phentSize, phNum);
  if (es->getData (&ptbl, es, ef->phOff, ptbl_sz)) {
    return PIL_ERR_GET_PHDRS;
  }

  copy_buf_sz = satAdd (ef->phOff, satMul (ef->phentSize, phNum));
  copy_buf    = hyp_malloc (copy_buf_sz);
  if (copy_buf == NULL) {
    PIL_LOG_ERR (PIL_ERR_NO_MEMORY);
    return PIL_ERR_NO_MEMORY;
  }

  memscpy (copy_buf, copy_buf_sz, hdr, hdr_sz);
  memscpy ((uint8 *)copy_buf + ef->phOff, copy_buf_sz - ef->phOff, ptbl, ptbl_sz);
  me->ptr                = copy_buf;
  me->size               = copy_buf_sz;
  ret                    = 0;
  me->elfSource.getData  = PILSource_getData;
  me->elfSource.freeData = PILSource_freeData;

  return ret;
}

/**
  ElfSource getData for a PILSource: return a pointer into the copy. The
  range must not overflow and must end within the copy. SDM855 only checks
  for overflow.

  Original: 0x85724008
**/
int32_t
PILSource_getData (
  void       **meOut,
  ElfSource  *e,
  size_t     offset,
  size_t     size
  )
{
  int32_t    ret;
  PILSource  *me;

  me  = (PILSource *)e;
  ret = 0;
  {
    uintptr_t  base;
    uintptr_t  offset_addr;

    base = (uintptr_t)me->ptr;
 #if QHYP_SDM855
    if ((size > ~offset) || (offset + size > ~base)) {
 #else
    if (  (size > ~offset) || (offset + size > ~base)
       || (base + offset + size > base + me->size))
    {
 #endif
      ret = PIL_ERR_SOURCE_RANGE;
      PIL_LOG_ERR (ret);

      return ret;
    }

    offset_addr = base + offset;
    *meOut      = (void *)offset_addr;
  }

  return ret;
}

/**
  ElfSource freeData for a PILSource: the copy is released by PILSource_dtor.

  Original: 0x85724078
**/
void
PILSource_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
}

/**
  Free the header copy of a PILSource.

  Also inlined into PIL_dtor in stock.

  Original: 0x8572407c
**/
extern inline __attribute__ ((always_inline)) void
PILSource_dtor (
  PILSource  *me
  )
{
  if (me->ptr) {
    hyp_free (me->ptr);
    me->ptr = NULL;
  }
}

/**
  TRUE for a loadable segment that is not the hash segment.

  Original: 0x857240a8
**/
_Bool
pil_is_valid_segment (
  const ElfSegment  *e
  )
{
  return (e->type == PT_LOAD)
         && !MI_PBT_NOT_LOADED (e->flags)
         && (MI_PBT_SEGMENT_TYPE (e->flags) != MI_PBT_HASH_SEGMENT)
         && (MI_PBT_ACCESS_TYPE (e->flags) - 3 > 1);
}

/**
  Physical range [start, end) covered by the valid segments, widened to 4 KB
  pages.

  Original: 0x857240ec
**/
void
PIL_getImageRange (
  _PIL       *me,
  uintptr_t  *start,
  uintptr_t  *end
  )
{
  const ElfFile  *ef;
  uintptr_t      high_addr;
  uintptr_t      low_addr;
  size_t         phNum;
  uintptr_t      seg_start;
  uintptr_t      seg_end;

  ef        = &me->state_vars.ef;
  phNum     = ElfFile_getSegmentCount (ef);
  high_addr = 0;
  low_addr  = (uintptr_t)-1;

  {
    int  i;

    for (i = 0; (size_t)i < phNum; i++) {
      ElfSegment  seg;

      ElfFile_getSegmentInfo (ef, i, &seg);

      if (pil_is_valid_segment (&seg)) {
        seg_start = seg.paddr;
        seg_end   = seg.paddr + seg.memsz;

        if (seg_start < low_addr) {
          low_addr = seg_start;
        }

        if (seg_end > high_addr) {
          high_addr = seg_end;
        }
      }
    }
  }

  *start = low_addr & ~(uintptr_t)0xFFF;
  *end   = (high_addr + 0xFFF) & ~(uintptr_t)0xFFF;
}

/**
  Original: 0x857241d4
**/
int
PIL_ctor (
  _PIL  *me
  )
{
  secure_memset (&me->state_vars, 0, sizeof (me->state_vars));
  return 0;
}

/**
  Release the ELF file, the header copy and the environment state.

  Original: 0x857241f4
**/
int
PIL_dtor (
  _PIL  *me
  )
{
  ElfFile_dtor (&me->state_vars.ef);
  PILSource_dtor (&me->state_vars.es);
  pil_env_state_vars_dtor (&me->state_vars.env_state);
  secure_memset (&me->state_vars, 0, sizeof (me->state_vars));

  return 0;
}

/**
  Find the hash segment of ef.

  A failing segment lookup also ends the search with TRUE (the status is
  returned through the _Bool), as in stock.

  Inlined into PIL_parseMetadata in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) _Bool
find_hash_segment (
  const ElfFile  *ef,
  ElfSegment     *hash_seg
  )
{
  size_t  ii;
  size_t  phNum;

  phNum = ElfFile_getSegmentCount (ef);
  for (ii = 0; ii < phNum; ii++) {
    int  _st;

    _st = ElfFile_getSegmentInfo (ef, ii, hash_seg);
    if (_st != ELFFILE_SUCCESS) {
      return _st;
    }

    if (MI_PBT_SEGMENT_TYPE (hash_seg->flags) == MI_PBT_HASH_SEGMENT) {
      return TRUE;
    }
  }

  return FALSE;
}

/**
  Parse the firmware metadata (ELF header, program headers and hash segment)
  read from the non-secure source esNS, keep a hypervisor copy of the headers
  and return the hash segment.

  Original: 0x85724244
**/
int
PIL_parseMetadata (
  _PIL        *me,
  const void  *fw_metadata,
  ElfSource   *esNS,
  void        **pp_hash_seg,
  size_t      *p_hash_seg_sz
  )
{
  ElfFile     elfFileNS;
  int         ret;
  void        *p_hash_seg;
  size_t      hash_seg_offset;
  PILSource   *pes;
  ElfFile     *elfFileS;
  size_t      phNum;
  ElfSegment  hash_seg;
  ElfSource   *esS;

  memset (&elfFileNS, 0, sizeof (elfFileNS));
  p_hash_seg = NULL;

  ret = ElfFile_ctor (&elfFileNS, esNS);
  if (ret != ELFFILE_SUCCESS) {
    if (ret == ELFFILE_MALLOC_FAILURE) {
      PIL_LOG_ERR (PIL_ERR_ELF_NO_MEMORY);
      return PIL_ERR_ELF_NO_MEMORY;
    }

    PIL_LOG_ERR (PIL_ERR_ELF_NS);

    return PIL_ERR_ELF_NS;
  }

  pes = &me->state_vars.es;
  ret = PILSource_ctor (pes, &elfFileNS, esNS);
  if (ret) {
    return ret;
  }

  elfFileS = &me->state_vars.ef;
  esS      = &pes->elfSource;
  ret      = ElfFile_ctor (elfFileS, esS);
  if (ret != ELFFILE_SUCCESS) {
    if (ret == ELFFILE_MALLOC_FAILURE) {
      PIL_LOG_ERR (PIL_ERR_ELF_NO_MEMORY);
      return PIL_ERR_ELF_NO_MEMORY;
    }

    PIL_LOG_ERR (PIL_ERR_ELF_S);

    return PIL_ERR_ELF_S;
  }

  if (ElfFile_compare (&elfFileNS, elfFileS)) {
    PIL_LOG_ERR (PIL_ERR_ELF_MISMATCH);
    return PIL_ERR_ELF_MISMATCH;
  }

  phNum = ElfFile_getSegmentCount (elfFileS);

  if (!find_hash_segment (elfFileS, &hash_seg)) {
    PIL_LOG_ERR (PIL_ERR_NO_HASH_SEGMENT);
    return PIL_ERR_NO_HASH_SEGMENT;
  }

  //
  // The hash segment follows the program header table in the metadata.
  //
  hash_seg_offset = satAdd (elfFileS->ehSize, satMul (elfFileS->phentSize, phNum));
  ret             = esNS->getData (&p_hash_seg, esNS, hash_seg_offset, hash_seg.filesz);
  if (ret) {
    return PIL_ERR_GET_HASH_SEGMENT;
  }

  *pp_hash_seg   = p_hash_seg;
  *p_hash_seg_sz = hash_seg.filesz;
  return ret;
}

/**
  Check that the image fits page-aligned [start, end) and that its entry
  point lies inside it; return the image range.

  Inlined into PIL_setMemArea in stock (no out-of-line copy).
**/
static inline __attribute__ ((always_inline)) int
PIL_validateMemoryRange (
  _PIL       *me,
  uintptr_t  start,
  uintptr_t  end,
  uintptr_t  *p_paddr_start,
  uintptr_t  *p_paddr_end
  )
{
  int            ret;
  uintptr_t      fw_end;
  uintptr_t      fw_start;
  const ElfFile  *ef;

  ret = PIL_ERR_IMAGE_TOO_BIG;
  PIL_getImageRange (me, &fw_start, &fw_end);

  if (fw_end - fw_start > end - start) {
    PIL_LOG_ERR (ret);
    return ret;
  }

  if ((end <= start) || ((start & ~(uintptr_t)0xFFF) != start) || (((end + 0xFFF) & ~(uintptr_t)0xFFF) != end)) {
    PIL_LOG_ERR (PIL_ERR_BAD_MEM_AREA);
    return PIL_ERR_BAD_MEM_AREA;
  }

  ef = &me->state_vars.ef;

  if (me->cfg.sw_id == PIL_SW_ID_NO_ENTRY_CHECK) {
    if (fw_end - fw_start > ~start) {
      PIL_LOG_ERR (PIL_ERR_IMAGE_OUT_OF_AREA);
      return PIL_ERR_IMAGE_OUT_OF_AREA;
    }
  } else if ((fw_end - fw_start > ~start) || (ef->entry < fw_start) || (ef->entry > fw_end)) {
    PIL_LOG_ERR (PIL_ERR_IMAGE_OUT_OF_AREA);
    return PIL_ERR_IMAGE_OUT_OF_AREA;
  }

  ret            = 0;
  *p_paddr_start = fw_start;
  *p_paddr_end   = fw_end;
  return ret;
}

/**
  Set the memory area the image is loaded to, after validating it.

  Original: 0x85724494
**/
int
PIL_setMemArea (
  _PIL       *me,
  uintptr_t  start,
  uintptr_t  end
  )
{
  int        ret;
  uintptr_t  paddr_end;
  uintptr_t  paddr_start;

  ret = PIL_validateMemoryRange (me, start, end, &paddr_start, &paddr_end);
  if (ret == 0) {
    me->state_vars.paddr_start = paddr_start;
    me->state_vars.paddr_end   = paddr_end;
    me->state_vars.mem.start   = start;
    me->state_vars.mem.end     = end;
  }

  return ret;
}

/**
  Initialise the PIL subsystems; a failure is fatal.

  Original: 0x857245ec
**/
void
pil_init (
  void
  )
{
  int32_t  err;

  err = PILSubsys_init ();
  if (err) {
    PIL_LOG_ERR (err);

    while (1) {
    }
  }
}
