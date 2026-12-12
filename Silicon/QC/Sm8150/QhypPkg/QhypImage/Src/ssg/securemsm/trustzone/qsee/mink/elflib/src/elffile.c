/** @file
  QHYP port of ssg/securemsm/trustzone/qsee/mink/elflib/src/elffile.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static ElfStatus
ElfFile64_ctor (
  ElfFile    *me,
  ElfSource  *source
  );

static ElfStatus
ElfFile32_ctor (
  ElfFile    *me,
  ElfSource  *source
  );

static ElfStatus
ElfFile64_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  );

static ElfStatus
ElfFile32_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  );

static ElfStatus
ElfFile64_compare (
  const ElfFile  *me,
  const ElfFile  *other
  );

static ElfStatus
ElfFile32_compare (
  const ElfFile  *me,
  const ElfFile  *other
  );

static ElfStatus
ElfImage64_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  );

static ElfStatus
ElfImage32_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  );

static ElfStatus
ElfImage64_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  );

static ElfStatus
ElfImage32_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  );

static ElfStatus
ElfImage64_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  );

static ElfStatus
ElfImage32_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  );

static ElfStatus
ElfImage64_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  );

static ElfStatus
ElfImage32_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  );

static ElfStatus
ElfImage64_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  );

static ElfStatus
ElfImage32_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  );

static void *
ElfImage_getAddr (
  ElfImage   *me,
  uintptr_t  offset,
  size_t     size
  );

//
// Data without debug information (types and values recovered from the image)
//

//
// Code
//

// Inlined into ElfFile_ctor in stock (no symbol).
static ElfStatus
ElfSource_getData (
  void       **meOut,
  ElfSource  *me,
  size_t     offset,
  size_t     size
  )
{
  int32_t  ret;

  ret = me->getData (meOut, me, offset, size);
  if (ret == 0) {
    return ELFFILE_SUCCESS;
  }

  return (ret == -97) ? ELFFILE_MALLOC_FAILURE : ELFFILE_ERROR;
}

// Inlined into ElfFile_ctor in stock (no symbol).
static void
ElfSource_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
  if (me) {
    me->freeData (me, ptr);
  }
}

// Original: 0x857398ac
ElfStatus
ElfFile_ctor (
  ElfFile    *me,
  ElfSource  *source
  )
{
  ElfStatus  retval;
  ElfMagic   magic;
  uint8_t    cls;

  memset (me, 0, 0x48u);
  me->source = source;
  {
    const ElfMagic  *pm = NULL;

    retval = ElfSource_getData ((void **)&pm, source, 0, sizeof (ElfMagic));
    if (retval != ELFFILE_SUCCESS) {
      return retval;
    }

    if (pm == NULL) {
      return ELFFILE_ERROR;
    }

    magic = *pm;
    ElfSource_freeData (source, pm);
  }

  if (strncmp (magic.ident, "\x7f" "ELF", 4) != 0) {
    return ELFFILE_ERROR;
  }

  cls = (uint8_t)magic.ident[4];
  if ((cls != 1) && (cls != 2)) {
    return ELFFILE_ERROR;
  }

  me->is64 = (cls == 2);
  return ((cls == 2) ? ElfFile64_ctor : ElfFile32_ctor)(me, source);
}

// Inlined into the ElfFile constructors in stock (no symbol).
static size_t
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

// Original: 0x85739a30
ElfStatus
ElfFile64_ctor (
  ElfFile    *me,
  ElfSource  *source
  )
{
  ElfStatus   retval;
  Elf64_Ehdr  ehdr;
  size_t      phtSize;

  {
    const Elf64_Ehdr  *pehdr = NULL;

    retval = ElfSource_getData ((void **)&pehdr, source, 0, sizeof (Elf64_Ehdr));
    if (retval != ELFFILE_SUCCESS) {
      return retval;
    }

    if (pehdr == NULL) {
      return ELFFILE_ERROR;
    }

    ehdr = *pehdr;
    ElfSource_freeData (me->source, pehdr);
  }

  if (  (ehdr.e_version != 1)
     || (ehdr.e_ehsize != sizeof (Elf64_Ehdr))
     || (ehdr.e_phentsize != sizeof (Elf64_Phdr)))
  {
    return ELFFILE_ERROR;
  }

  me->ehSize    = ehdr.e_ehsize;
  me->machine   = ehdr.e_machine;
  me->entry     = ehdr.e_entry;
  me->flags     = ehdr.e_flags;
  me->phentSize = ehdr.e_phentsize;
  me->phOff     = ehdr.e_phoff;
  phtSize       = satMul (ehdr.e_phnum, ehdr.e_phentsize);
  retval        = ElfSource_getData ((void **)&me->pht, source, me->phOff, phtSize);
  if (retval != ELFFILE_SUCCESS) {
    return retval;
  }

  if (me->pht == NULL) {
    return ELFFILE_ERROR;
  }

  me->phNum = ehdr.e_phnum;
  return ELFFILE_SUCCESS;
}

// Original: 0x85739b7c
ElfStatus
ElfFile32_ctor (
  ElfFile    *me,
  ElfSource  *source
  )
{
  ElfStatus   retval;
  Elf32_Ehdr  ehdr;
  size_t      phtSize;

  {
    const Elf32_Ehdr  *pehdr = NULL;

    retval = ElfSource_getData ((void **)&pehdr, source, 0, sizeof (Elf32_Ehdr));
    if (retval != ELFFILE_SUCCESS) {
      return retval;
    }

    if (pehdr == NULL) {
      return ELFFILE_ERROR;
    }

    ehdr = *pehdr;
    ElfSource_freeData (me->source, pehdr);
  }

  if (  (ehdr.e_version != 1)
     || (ehdr.e_ehsize != sizeof (Elf32_Ehdr))
     || (ehdr.e_phentsize != sizeof (Elf32_Phdr)))
  {
    return ELFFILE_ERROR;
  }

  me->ehSize    = ehdr.e_ehsize;
  me->machine   = ehdr.e_machine;
  me->entry     = ehdr.e_entry;
  me->flags     = ehdr.e_flags;
  me->phentSize = ehdr.e_phentsize;
  me->phOff     = ehdr.e_phoff;
  phtSize       = satMul (ehdr.e_phnum, ehdr.e_phentsize);
  retval        = ElfSource_getData ((void **)&me->pht, source, me->phOff, phtSize);
  if (retval != ELFFILE_SUCCESS) {
    return retval;
  }

  if (me->pht == NULL) {
    return ELFFILE_ERROR;
  }

  me->phNum = ehdr.e_phnum;
  return ELFFILE_SUCCESS;
}

// Original: 0x85739cc8
size_t
ElfFile_getSegmentCount (
  const ElfFile  *me
  )
{
  return me->phNum;
}

// Original: 0x85739cd0
ElfStatus
ElfFile_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  ElfStatus  (*value)(
    void
    );

  if (me->is64) {
    value = (ElfStatus (*)(void)) ElfFile64_getSegmentInfo;
  } else {
    value = (ElfStatus (*)(void)) ElfFile32_getSegmentInfo;
  }

  return value ();
}

// Original: 0x85739cf0
ElfStatus
ElfFile64_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  char      *str;
  uint64_t  flags2;
  uint64_t  offset2;
  uint64_t  vaddr2;
  uint64_t  paddr2;
  uint64_t  filesz2;
  uint64_t  memsz2;
  uint64_t  align2;

  if (me->phNum <= ndx) {
    return ELFFILE_ERROR;
  }

  str         = (char *)me->pht + 56 * ndx;
  flags2      = *((uint32 *)str + 1);
  offset2     = *((_QWORD *)str + 1);
  vaddr2      = *((_QWORD *)str + 2);
  seg->type   = *(_DWORD *)str;
  seg->offset = offset2;
  paddr2      = *((_QWORD *)str + 3);
  filesz2     = *((_QWORD *)str + 4);
  seg->vaddr  = vaddr2;
  memsz2      = *((_QWORD *)str + 5);
  seg->paddr  = paddr2;
  align2      = *((_QWORD *)str + 6);
  seg->filesz = filesz2;
  seg->memsz  = memsz2;
  seg->flags  = flags2;
  seg->align  = align2;
  return ELFFILE_SUCCESS;
}

// Original: 0x85739d48
ElfStatus
ElfFile32_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  uint32_t  *uint322;
  uint64_t  offset2;
  uint64_t  vaddr2;
  uint64_t  paddr2;
  uint64_t  filesz2;
  uint64_t  memsz2;
  uint64_t  align2;
  uint64_t  flags2;

  if (me->phNum <= ndx) {
    return ELFFILE_ERROR;
  }

  uint322     = (uint32_t *)((char *)me->pht + 32 * ndx);
  offset2     = uint322[1];
  vaddr2      = uint322[2];
  seg->type   = *uint322;
  paddr2      = uint322[3];
  seg->offset = offset2;
  seg->vaddr  = vaddr2;
  filesz2     = uint322[4];
  memsz2      = uint322[5];
  seg->paddr  = paddr2;
  flags2      = uint322[6];
  align2      = uint322[7];
  seg->filesz = filesz2;
  seg->memsz  = memsz2;
  seg->flags  = flags2;
  seg->align  = align2;
  return ELFFILE_SUCCESS;
}

// Original: 0x85739d9c
ElfStatus
ElfFile_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  ElfStatus  (*value)(
    void
    );

  if (  (me->ehSize != other->ehSize)
     || (me->entry != other->entry)
     || (me->flags != other->flags)
     || (me->phOff != other->phOff)
     || (me->phentSize != other->phentSize))
  {
    return ELFFILE_ERROR;
  }

  if (me->is64) {
    value = (ElfStatus (*)(void)) ElfFile64_compare;
  } else {
    value = (ElfStatus (*)(void)) ElfFile32_compare;
  }

  return value ();
}

// Original: 0x85739e14
ElfStatus
ElfFile64_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  size_t  phNum;

  if ((me->is64 == other->is64) && (phNum = me->phNum, (phNum == other->phNum))) {
    return memcmp ((uint8 *)me->pht, (uint8 *)other->pht, 56 * phNum) != 0;
  } else {
    return ELFFILE_ERROR;
  }
}

// Original: 0x85739e68
ElfStatus
ElfFile32_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  size_t  phNum;

  if ((me->is64 == other->is64) && (phNum = me->phNum, (phNum == other->phNum))) {
    return memcmp ((uint8 *)me->pht, (uint8 *)other->pht, 32 * phNum) != 0;
  } else {
    return ELFFILE_ERROR;
  }
}

// Original: 0x85739eb8
void
ElfFile_dtor (
  ElfFile  *me
  )
{
  ElfSource_freeData (me->source, me->pht);
}

// Original: 0x85739ed4
ElfStatus
ElfImage_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  _BOOL4  is64;

  ElfStatus  (*elfImage64Ctor)(
    ElfImage *,
    ElfFile *,
    uintptr_t
    );

  memset (me, 0, sizeof (ElfImage));
  is64     = ef->is64;
  me->is64 = is64;
  if (is64) {
    elfImage64Ctor = ElfImage64_ctor;
  } else {
    elfImage64Ctor = ElfImage32_ctor;
  }

  return elfImage64Ctor (me, ef, base);
}

// Original: 0x85739f38
ElfStatus
ElfImage64_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  uint32_t    machine;
  size_t      phNum;
  _QWORD      *pht;
  _QWORD      *ptr;
  size_t      i;
  size_t      rangeLen;
  uintptr_t   start2;
  int64       value;
  size_t      rangeLen2;
  size_t      size;
  size_t      *Addr;
  uintptr_t   offset;
  uintptr_t   offset2;
  uintptr_t   offset3;
  size_t      size2;
  int64       value2;
  uintptr_t   offset4;
  bool        isPltRela2;
  size_t      size3;
  uintptr_t   offset5;
  size_t      size4;
  size_t      size5;
  size_t      size6;
  size_t      size7;
  size_t      size8;
  size_t      *size9;
  size_t      size10;
  size_t      size11;
  uintptr_t   uintptr;
  uintptr_t   uintptr2;
  uintptr_t   uintptr3;
  bool        flag;
  size_t      size12;
  void        *elfImageGetAddr;
  size_t      size13;
  void        *elfImageGetAddr2;
  uintptr_t   offset6;
  void        *elfImageGetAddr3;
  size_t      pltrel;
  const char  *elfImageGetAddr4;
  ElfStatus   result;
  uint32      *elfImageGetAddr5;
  size_t      symLen2;
  size_t      nbucket2;
  size_t      hash;
  uint32_t    *elfImageGetAddr6;
  void        *elfImageGetAddr7;
  uintptr_t   uintptr4;
  size_t      dynSize;

  machine = ef->machine;
  if ((machine != 183) && (machine != 40)) {
    return ELFFILE_ERROR;
  }

  phNum    = ef->phNum;
  me->base = base;
  if (!phNum) {
    return ELFFILE_ERROR;
  }

  pht = ef->pht;
  ptr = 0;
  for (i = 0; i < phNum; ++i) {
    if (*(_DWORD *)pht == 2) {
      ptr = pht;
    } else if (*(_DWORD *)pht == 1) {
      rangeLen = me->rangeLen;
      if (rangeLen > 7) {
        return ELFFILE_ERROR;
      }

      start2                     = pht[2];
      value                      = pht[5];
      me->ranges[rangeLen].start = start2;
      rangeLen2                  = me->rangeLen;
      me->ranges[rangeLen2].end  = value + start2;
      me->rangeLen               = rangeLen2 + 1;
    }

    pht += 7;
  }

  if (!ptr) {
    return ELFFILE_ERROR;
  }

  size         = ptr[4];
  Addr         = (size_t *)ElfImage_getAddr (me, ptr[2], size);
  me->dynTable = Addr;
  if (!Addr) {
    return ELFFILE_ERROR;
  }

  me->dynLen = size >> 4;
  if (!(size >> 4)) {
    offset3 = 0;
    offset6 = 0;
    offset4 = 0;
    size6   = 0;
    goto LABEL_45;
  }

  offset     = 0;
  offset2    = 0;
  offset3    = 0;
  size2      = 0;
  value2     = 0;
  offset4    = 0;
  isPltRela2 = 0;
  size3      = 0;
  offset5    = 0;
  size4      = 0;
  size5      = 0;
  size6      = 0;
  size7      = 0;
  size8      = 0;
  size9      = Addr + 1;
  do {
    switch (*(size9 - 1)) {
      case 1uLL:
        ++me->libnum;
        break;
      case 2uLL:
        size3 = *size9;
        break;
      case 4uLL:
        offset4 = *size9;
        break;
      case 5uLL:
        offset3 = *size9;
        break;
      case 6uLL:
        size2 = *size9;
        break;
      case 7uLL:
        offset2 = *size9;
        break;
      case 8uLL:
        size7 = *size9;
        break;
      case 9uLL:
        size4 = *size9;
        break;
      case 0xAuLL:
        size6 = *size9;
        break;
      case 0x11uLL:
        offset = *size9;
        break;
      case 0x12uLL:
        size8 = *size9;
        break;
      case 0x13uLL:
        size5 = *size9;
        break;
      case 0x14uLL:
        isPltRela2 = *size9 == 7;
        break;
      case 0x17uLL:
        offset5 = *size9;
        break;
      default:
        break;
    }

    ++value2;
    size9 += 2;
  } while (value2 != size >> 4);

  if (size8) {
    if (size5 != 16) {
      return ELFFILE_ERROR;
    }

    uintptr4        = offset3;
    dynSize         = size4;
    size10          = size7;
    size11          = size3;
    uintptr         = offset2;
    uintptr2        = offset5;
    uintptr3        = offset4;
    flag            = isPltRela2;
    size12          = size2;
    elfImageGetAddr = ElfImage_getAddr (me, offset, size8);
    me->relTable    = elfImageGetAddr;
    if (!elfImageGetAddr) {
      return ELFFILE_ERROR;
    }

    offset2    = uintptr;
    me->relLen = size8 >> 4;
    size3      = size11;
    size7      = size10;
    offset3    = uintptr4;
    size4      = dynSize;
    size2      = size12;
    isPltRela2 = flag;
    offset4    = uintptr3;
    offset5    = uintptr2;
  }

  if (size7) {
    if (size4 != 24) {
      return ELFFILE_ERROR;
    }

    size13           = size2;
    elfImageGetAddr2 = ElfImage_getAddr (me, offset2, size7);
    me->relaTable    = elfImageGetAddr2;
    if (!elfImageGetAddr2) {
      return ELFFILE_ERROR;
    }

    size2       = size13;
    me->relaLen = size7 / 0x18;
  }

  offset6 = size2;
  if (!size3) {
    goto LABEL_45;
  }

  me->isPltRela    = isPltRela2;
  elfImageGetAddr3 = ElfImage_getAddr (me, offset5, size3);
  me->pltrelTable  = elfImageGetAddr3;
  if (!elfImageGetAddr3) {
    return ELFFILE_ERROR;
  }

  pltrel = size3 / 0x18;
  if (!isPltRela2) {
    pltrel = size3 >> 4;
  }

  me->pltrelLen = pltrel;
LABEL_45:
  elfImageGetAddr4 = (const char *)ElfImage_getAddr (me, offset3, size6);
  result           = ELFFILE_ERROR;
  me->stringTable  = elfImageGetAddr4;
  if (size6 && elfImageGetAddr4) {
    if (!elfImageGetAddr4[size6 - 1]) {
      me->stringLen    = size6;
      elfImageGetAddr5 = (uint32 *)ElfImage_getAddr (me, offset4, 8u);
      if (elfImageGetAddr5) {
        nbucket2         = *elfImageGetAddr5;
        symLen2          = elfImageGetAddr5[1];
        hash             = nbucket2 + symLen2 + 2;
        elfImageGetAddr6 = (uint32_t *)ElfImage_getAddr (me, offset4, 4 * hash);
        me->hashTable    = elfImageGetAddr6;
        if (elfImageGetAddr6) {
          me->hashLen      = hash;
          me->nbucket      = nbucket2;
          elfImageGetAddr7 = ElfImage_getAddr (me, offset6, 24 * symLen2);
          me->symTable     = elfImageGetAddr7;
          if (elfImageGetAddr7) {
            me->symLen = symLen2;
            return ELFFILE_SUCCESS;
          }
        }
      }
    }

    return ELFFILE_ERROR;
  }

  return result;
}

// Original: 0x8573a2c0
ElfStatus
ElfImage32_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  uint32_t    machine;
  size_t      phNum;
  _DWORD      *pht;
  _DWORD      *ptr;
  size_t      i;
  size_t      rangeLen;
  uintptr_t   start2;
  int64       value;
  size_t      rangeLen2;
  uint32      size;
  uint32      *Addr;
  size_t      dynHdr;
  int64       value2;
  uint32      offset;
  uint32      offset2;
  uint32      offset3;
  uint32      value3;
  uint32      offset4;
  bool        isPltRela2;
  uint32      size2;
  uint32      offset5;
  uint32      value4;
  uint32      value5;
  uint32      size3;
  uint32      size4;
  uint32      dynSize;
  uint32      *ptr2;
  uint32      value6;
  uint32      value7;
  uint32      value8;
  uint32      value9;
  bool        flag;
  uint32      value10;
  void        *elfImageGetAddr;
  uint32      value11;
  void        *elfImageGetAddr2;
  uint32      offset6;
  void        *elfImageGetAddr3;
  size_t      pltrelLen2;
  const char  *elfImageGetAddr4;
  ElfStatus   result;
  uint32      *elfImageGetAddr5;
  size_t      symLen2;
  size_t      nbucket2;
  size_t      hashLen2;
  uint32_t    *elfImageGetAddr6;
  void        *elfImageGetAddr7;
  uint32      value12;

  machine = ef->machine;
  if ((machine != 183) && (machine != 40)) {
    return ELFFILE_ERROR;
  }

  phNum    = ef->phNum;
  me->base = base;
  if (!phNum) {
    return ELFFILE_ERROR;
  }

  pht = ef->pht;
  ptr = 0;
  for (i = 0; i < phNum; ++i) {
    if (*pht == 2) {
      ptr = pht;
    } else if (*pht == 1) {
      rangeLen = me->rangeLen;
      if (rangeLen > 7) {
        return ELFFILE_ERROR;
      }

      start2                     = (uint32)pht[2];
      value                      = (uint32)pht[5];
      me->ranges[rangeLen].start = start2;
      rangeLen2                  = me->rangeLen;
      me->ranges[rangeLen2].end  = value + start2;
      me->rangeLen               = rangeLen2 + 1;
    }

    pht += 8;
  }

  if (!ptr) {
    return ELFFILE_ERROR;
  }

  size         = ptr[4];
  Addr         = (uint32 *)ElfImage_getAddr (me, (uint32)ptr[2], size);
  me->dynTable = Addr;
  if (!Addr) {
    return ELFFILE_ERROR;
  }

  dynHdr     = size >> 3;
  me->dynLen = dynHdr;
  if (!(_DWORD)dynHdr) {
    offset3 = 0;
    offset6 = 0;
    offset4 = 0;
    size3   = 0;
    goto LABEL_46;
  }

  value2     = 0;
  offset     = 0;
  offset2    = 0;
  offset3    = 0;
  value3     = 0;
  offset4    = 0;
  isPltRela2 = 0;
  size2      = 0;
  offset5    = 0;
  value4     = 0;
  value5     = 0;
  size3      = 0;
  size4      = 0;
  dynSize    = 0;
  ptr2       = Addr + 1;
  do {
    switch (*(ptr2 - 1)) {
      case 1u:
        ++me->libnum;
        break;
      case 2u:
        size2 = *ptr2;
        break;
      case 4u:
        offset4 = *ptr2;
        break;
      case 5u:
        offset3 = *ptr2;
        break;
      case 6u:
        value3 = *ptr2;
        break;
      case 7u:
        offset2 = *ptr2;
        break;
      case 8u:
        size4 = *ptr2;
        break;
      case 9u:
        value4 = *ptr2;
        break;
      case 0xAu:
        size3 = *ptr2;
        break;
      case 0x11u:
        offset = *ptr2;
        break;
      case 0x12u:
        dynSize = *ptr2;
        break;
      case 0x13u:
        value5 = *ptr2;
        break;
      case 0x14u:
        isPltRela2 = *ptr2 == 7;
        break;
      case 0x17u:
        offset5 = *ptr2;
        break;
      default:
        break;
    }

    ++value2;
    ptr2 += 2;
  } while (value2 != dynHdr);

  if (dynSize) {
    if (value5 != 8) {
      return ELFFILE_ERROR;
    }

    value12         = offset3;
    value6          = size4;
    value7          = size2;
    value8          = value4;
    value9          = offset4;
    flag            = isPltRela2;
    value10         = value3;
    elfImageGetAddr = ElfImage_getAddr (me, offset, dynSize);
    me->relTable    = elfImageGetAddr;
    if (!elfImageGetAddr) {
      return ELFFILE_ERROR;
    }

    value4     = value8;
    me->relLen = dynSize >> 3;
    size2      = value7;
    size4      = value6;
    offset3    = value12;
    value3     = value10;
    isPltRela2 = flag;
    offset4    = value9;
  }

  if (size4) {
    if (value4 != 12) {
      return ELFFILE_ERROR;
    }

    value11          = value3;
    elfImageGetAddr2 = ElfImage_getAddr (me, offset2, size4);
    me->relaTable    = elfImageGetAddr2;
    if (!elfImageGetAddr2) {
      return ELFFILE_ERROR;
    }

    value3      = value11;
    me->relaLen = size4 / 0xCuLL;
  }

  offset6 = value3;
  if (!size2) {
    goto LABEL_46;
  }

  me->isPltRela    = isPltRela2;
  elfImageGetAddr3 = ElfImage_getAddr (me, offset5, size2);
  me->pltrelTable  = elfImageGetAddr3;
  if (!elfImageGetAddr3) {
    return ELFFILE_ERROR;
  }

  LODWORD (pltrelLen2) = size2 / 0xC;
  if (isPltRela2) {
    pltrelLen2 = (uint32)pltrelLen2;
  } else {
    pltrelLen2 = size2 >> 3;
  }

  me->pltrelLen = pltrelLen2;
LABEL_46:
  elfImageGetAddr4 = (const char *)ElfImage_getAddr (me, offset3, size3);
  result           = ELFFILE_ERROR;
  me->stringTable  = elfImageGetAddr4;
  if (size3 && elfImageGetAddr4) {
    if (!elfImageGetAddr4[size3 - 1]) {
      me->stringLen    = size3;
      elfImageGetAddr5 = (uint32 *)ElfImage_getAddr (me, offset4, 8u);
      if (elfImageGetAddr5) {
        nbucket2         = *elfImageGetAddr5;
        symLen2          = elfImageGetAddr5[1];
        hashLen2         = nbucket2 + symLen2 + 2;
        elfImageGetAddr6 = (uint32_t *)ElfImage_getAddr (me, offset4, 4 * hashLen2);
        me->hashTable    = elfImageGetAddr6;
        if (elfImageGetAddr6) {
          me->hashLen      = hashLen2;
          me->nbucket      = nbucket2;
          elfImageGetAddr7 = ElfImage_getAddr (me, offset6, 16 * symLen2);
          me->symTable     = elfImageGetAddr7;
          if (elfImageGetAddr7) {
            me->symLen = symLen2;
            return ELFFILE_SUCCESS;
          }
        }
      }
    }

    return ELFFILE_ERROR;
  }

  return result;
}

// Original: 0x8573a648
void
ElfImage_dtor (
  ElfImage  *me
  )
{
  memset (me, 0, sizeof (ElfImage));
}

// Original: 0x8573a654
uint64_t
ElfImage_getLibraryCount (
  ElfImage  *me
  )
{
  return me->libnum;
}

// Original: 0x8573a65c
ElfStatus
ElfImage_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **nameOut
  )
{
  ElfStatus  (*value)(
    void
    );

  if (me->is64) {
    value = (ElfStatus (*)(void)) ElfImage64_getLibraryName;
  } else {
    value = (ElfStatus (*)(void)) ElfImage32_getLibraryName;
  }

  return value ();
}

// Original: 0x8573a67c
ElfStatus
ElfImage64_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  )
{
  size_t      dynLen;
  _QWORD      *dynTable;
  int64       dyns;
  int         cur_ndx;
  uint32      value;
  size_t      offset;
  const char  *stringTable;

  dynLen = me->dynLen;
  if (!dynLen) {
    return ELFFILE_ERROR;
  }

  dynTable = me->dynTable;
  dyns     = 0;
  cur_ndx  = 0;
  value    = 1;
  while (dynTable[2 * dyns] != 1) {
LABEL_6:
    dyns = value;
    if (dynLen <= value++) {
      return ELFFILE_ERROR;
    }
  }

  if (cur_ndx != ndx) {
    ++cur_ndx;
    goto LABEL_6;
  }

  offset = dynTable[2 * dyns + 1];
  if (offset < me->stringLen) {
    stringTable = me->stringTable;
    *name       = &stringTable[offset];
    return ELFFILE_SUCCESS;
  }

  return ELFFILE_ERROR;
}

// Original: 0x8573a6f8
ElfStatus
ElfImage32_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  )
{
  size_t      dynLen;
  _DWORD      *dynTable;
  int64       value;
  int         cur_ndx;
  uint32      offset;
  size_t      size;
  const char  *stringTable;

  dynLen = me->dynLen;
  if (!dynLen) {
    return ELFFILE_ERROR;
  }

  dynTable = me->dynTable;
  value    = 0;
  cur_ndx  = 0;
  offset   = 1;
  while (dynTable[2 * value] != 1) {
LABEL_6:
    value = offset;
    if (dynLen <= offset++) {
      return ELFFILE_ERROR;
    }
  }

  if (cur_ndx != ndx) {
    ++cur_ndx;
    goto LABEL_6;
  }

  size = (uint32)dynTable[2 * value + 1];
  if (me->stringLen > size) {
    stringTable = me->stringTable;
    *name       = &stringTable[size];
    return ELFFILE_SUCCESS;
  }

  return ELFFILE_ERROR;
}

// Original: 0x8573a774
ElfStatus
ElfImage_relocate (
  ElfImage   *me,
  uintptr_t  base,
  ElfSymbol  *symInOut
  )
{
  ElfStatus  status;

  for ( ; ;) {
    if (me->relIndex != 0) {
      int  _st = (me->is64 ? ElfImage64_updateRel : ElfImage32_updateRel)(me, base, &me->relInfo, symInOut);

      if (_st) {
        return _st;
      }
    }

    status = (me->is64 ? ElfImage64_getRelInfo : ElfImage32_getRelInfo)(me, ++me->relIndex, &me->relInfo);
    if (status != ELFFILE_SUCCESS) {
      break;
    }

    {
      int  _st = (me->is64 ? ElfImage64_getSymbol : ElfImage32_getSymbol)(me, me->relInfo.symIndex, symInOut);

      if (_st) {
        return _st;
      }
    }

    if ((me->relInfo.symIndex != 0) && symInOut->needsLookup) {
      return ELFFILE_LOOKUP;
    }
  }

  return (status == ELFFILE_RELOC_OUT_OF_RANGE) ? ELFFILE_SUCCESS : status;
}

// Original: 0x8573a880
ElfStatus
ElfImage64_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  )
{
  char       *ptr;
  void       *Addr;
  int        rtype;
  uint64_t   value;
  uint32_t   type;
  uintptr_t  *place;
  bool       flag;
  uint64_t   value2;
  uintptr_t  uintptr;
  uint64_t   value3;
  uintptr_t  dst;

  ptr  = relInfo->ptr;
  Addr = ElfImage_getAddr (me, *(_QWORD *)relInfo->ptr, 8u);
  if (!Addr) {
    return ELFFILE_ERROR;
  }

  rtype = *((_DWORD *)ptr + 2);
  value = sym->value;
  memscpy (&dst, 8u, Addr, 8u);
  type = sym->type;
  if (relInfo->isRela) {
    place = (uintptr_t *)(ptr + 16);
  } else {
    place = &dst;
  }

  flag    = type != 2 || (value & 1) == 0;
  value2  = (uint32)value & 0xFFFFFFFE;
  uintptr = *place;
  if (flag) {
    value2 = value;
  }

  if ((uint32)(rtype - 1025) < 2) {
    value3 = (value2 + uintptr) | (uint8)value & (type == 2);
    goto LABEL_17;
  }

  if (rtype == 257) {
    value3 = value2 + uintptr;
    goto LABEL_17;
  }

  if (rtype != 1027) {
    return ELFFILE_ERROR;
  }

  value3 = uintptr + base;
LABEL_17:
  dst = value3;
  memscpy (Addr, 8u, &dst, 8u);
  return ELFFILE_SUCCESS;
}

// Original: 0x8573a9b0
ElfStatus
ElfImage32_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  )
{
  int       value2;
  char      *ptr;
  void      *Addr;
  uint32    value;
  int       value3;
  uint32_t  type;
  int       *p_dst;
  bool      flag;
  uint32    value4;
  int       value5;
  int       value6;
  int       dst;

  value2 = base;
  ptr    = relInfo->ptr;
  Addr   = ElfImage_getAddr (me, *(uint32 *)relInfo->ptr, 4u);
  if (!Addr) {
    return ELFFILE_ERROR;
  }

  value  = sym->value;
  value3 = (uint8)ptr[4];
  memscpy (&dst, 4u, Addr, 4u);
  type = sym->type;
  if (relInfo->isRela) {
    p_dst = (int *)(ptr + 8);
  } else {
    p_dst = &dst;
  }

  flag   = type != 2 || (value & 1) == 0;
  value4 = value & 0xFFFFFFFE;
  value5 = *p_dst;
  if (flag) {
    value4 = value;
  }

  if ((uint32)(value3 - 21) < 2) {
    value6 = (value4 + value5) | (uint8)value & (type == 2);
    goto LABEL_17;
  }

  if (value3 == 2) {
    value6 = value4 + value5;
    goto LABEL_17;
  }

  if (value3 != 23) {
    return ELFFILE_ERROR;
  }

  value6 = value5 + value2;
LABEL_17:
  dst = value6;
  memscpy (Addr, 4u, &dst, 4u);
  return ELFFILE_SUCCESS;
}

// Original: 0x8573aae0
ElfStatus
ElfImage64_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  )
{
  size_t  relLen;
  bool    flag;
  size_t  size;
  char    *relTable;
  char    *ptr2;
  size_t  relaLen;
  size_t  size2;
  int64   value;

  relLen = me->relLen;
  flag   = globalIndex - 1 >= relLen;
  size   = globalIndex - 1 - relLen;
  if (!flag) {
    relTable        = (char *)me->relTable;
    infoOut->isRela = 0;
    ptr2            = &relTable[16 * globalIndex - 16];
LABEL_9:
    infoOut->ptr      = ptr2;
    infoOut->symIndex = *((uint32 *)ptr2 + 3);
    return ELFFILE_SUCCESS;
  }

  relaLen = me->relaLen;
  flag    = size >= relaLen;
  size2   = size - relaLen;
  if (!flag) {
    ptr2            = (char *)me->relaTable + 24 * size;
    infoOut->isRela = 1;
    goto LABEL_9;
  }

  if (size2 < me->pltrelLen) {
    value = 24;
    if (!me->isPltRela) {
      value = 16;
    }

    ptr2 = (char *)me->pltrelTable + value * size2;
    goto LABEL_9;
  }

  infoOut->ptr = 0;
  return ELFFILE_RELOC_OUT_OF_RANGE;
}

// Original: 0x8573ab6c
ElfStatus
ElfImage32_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  )
{
  size_t  relLen;
  bool    flag;
  size_t  size;
  char    *relTable;
  char    *ptr2;
  size_t  relaLen;
  size_t  size2;
  int64   value;

  relLen = me->relLen;
  flag   = globalIndex - 1 >= relLen;
  size   = globalIndex - 1 - relLen;
  if (!flag) {
    relTable        = (char *)me->relTable;
    infoOut->isRela = 0;
    ptr2            = &relTable[8 * globalIndex - 8];
LABEL_9:
    infoOut->ptr      = ptr2;
    infoOut->symIndex = *((_DWORD *)ptr2 + 1) >> 8;
    return ELFFILE_SUCCESS;
  }

  relaLen = me->relaLen;
  flag    = size >= relaLen;
  size2   = size - relaLen;
  if (!flag) {
    ptr2            = (char *)me->relaTable + 12 * size;
    infoOut->isRela = 1;
    goto LABEL_9;
  }

  if (size2 < me->pltrelLen) {
    value = 12;
    if (!me->isPltRela) {
      value = 8;
    }

    ptr2 = (char *)me->pltrelTable + value * size2;
    goto LABEL_9;
  }

  infoOut->ptr = 0;
  return ELFFILE_RELOC_OUT_OF_RANGE;
}

// Original: 0x8573abfc
ElfStatus
ElfImage64_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  )
{
  _QWORD     *symTable;
  size_t     lodword;
  int        hiword;
  _QWORD     *ptr;
  uintptr_t  base;
  ElfStatus  result;
  uint32     bYTE4;
  uint64_t   value2;
  bool       needsLookup2;
  size_t     size2;

  if (me->symLen <= symIndex) {
    return ELFFILE_ERROR;
  }

  symTable = me->symTable;
  lodword  = LODWORD (symTable[3 * symIndex]);
  if (me->stringLen <= lodword) {
    return ELFFILE_ERROR;
  }

  hiword       = HIWORD (symTable[3 * symIndex]);
  symOut->name = &me->stringTable[lodword];
  ptr          = &symTable[3 * symIndex];
  if (hiword) {
    if (hiword == 65521) {
      base = 0;
    } else {
      base = me->base;
    }

    value2 = base + ptr[1];
    bYTE4  = BYTE4 (symTable[3 * symIndex]);
  } else {
    bYTE4 = *((uint8 *)ptr + 4);
    if ((bYTE4 & 0xF0) != 0x20) {
      needsLookup2 = 1;
      goto LABEL_12;
    }

    value2 = symTable[3 * symIndex + 1];
  }

  needsLookup2  = 0;
  symOut->value = value2;
LABEL_12:
  symOut->needsLookup = needsLookup2;
  result              = ELFFILE_SUCCESS;
  size2               = symTable[3 * symIndex + 2];
  symOut->type        = bYTE4 & 0xF;
  symOut->binding     = bYTE4 >> 4;
  if ((bYTE4 & 0xF) != 1) {
    size2 = 0;
  }

  symOut->size = size2;
  return result;
}

// Original: 0x8573acd8
ElfStatus
ElfImage32_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  )
{
  uint32     *symTable;
  size_t     size2;
  uint32     *ptr;
  int        value2;
  uintptr_t  base;
  ElfStatus  result;
  uint32     value3;
  uint64_t   value4;
  bool       needsLookup2;
  size_t     size3;
  uint32_t   type2;
  uint32_t   binding2;

  if (me->symLen <= symIndex) {
    return ELFFILE_ERROR;
  }

  symTable = (uint32 *)me->symTable;
  size2    = symTable[4 * symIndex];
  if (me->stringLen <= size2) {
    return ELFFILE_ERROR;
  }

  ptr          = &symTable[4 * symIndex];
  value2       = *((uint16 *)ptr + 7);
  symOut->name = &me->stringTable[size2];
  if (value2) {
    if (value2 == 65521) {
      base = 0;
    } else {
      base = me->base;
    }

    value3 = *((uint8 *)ptr + 12);
    value4 = base + ptr[1];
  } else {
    value3 = *((uint8 *)ptr + 12);
    if ((value3 & 0xF0) != 0x20) {
      needsLookup2 = 1;
      goto LABEL_12;
    }

    value4 = ptr[1];
  }

  needsLookup2  = 0;
  symOut->value = value4;
LABEL_12:
  size3               = ptr[2];
  type2               = value3 & 0xF;
  symOut->needsLookup = needsLookup2;
  result              = ELFFILE_SUCCESS;
  binding2            = value3 >> 4;
  if (type2 != 1) {
    size3 = 0;
  }

  symOut->type    = type2;
  symOut->binding = binding2;
  symOut->size    = size3;
  return result;
}

// Inlined into ElfImage_findSymbol in stock (no symbol).
static uint32_t
elfHash (
  const char  *name
  )
{
  uint32_t  h;
  uint32_t  g;

  h = 0;
  while (*name) {
    h = (h << 4) + (uint8)*name++;
    g = h & 0xF0000000;
    if (g) {
      h ^= g >> 24;
    }

    h &= ~g;
  }

  return h;
}

// Original: 0x8573ad8c
ElfStatus
ElfImage_findSymbol (
  ElfImage    *me,
  const char  *name,
  ElfSymbol   *symOut
  )
{
  size_t  hashIndex;

  if (me->nbucket != 0) {
    size_t  limit;

    hashIndex = elfHash (name) % me->nbucket + 2;
    for (limit = me->symLen; limit != 0; limit--) {
      uint32_t  symIndex;

      if (hashIndex >= me->hashLen) {
        break;
      }

      symIndex = me->hashTable[hashIndex];
      if (symIndex == 0) {
        break;
      }

      {
        int  _st = (me->is64 ? ElfImage64_getSymbol : ElfImage32_getSymbol)(me, symIndex, symOut);

        if (_st) {
          return _st;
        }
      }

      if ((strcmp (symOut->name, name) == 0) && !symOut->needsLookup && (symOut->binding != 0)) {
        return ELFFILE_SUCCESS;
      }

      hashIndex = symIndex + me->nbucket + 2;
    }
  }

  return ELFFILE_ERROR;
}

// Original: 0x8573aeb8
void *
ElfImage_getAddr (
  ElfImage   *me,
  uintptr_t  offset,
  size_t     size
  )
{
  size_t     rangeLen;
  size_t     size2;
  int64      value;
  uintptr_t  *i;

  rangeLen = me->rangeLen;
  if (~size <= offset) {
    size2 = -1;
  } else {
    size2 = size + offset;
  }

  if (!rangeLen) {
    return 0;
  }

  value = 0;
  for (i = &me->ranges[0].end; *(i - 1) > offset || size2 > *i; i += 2) {
    if (++value >= rangeLen) {
      return 0;
    }
  }

  return (void *)(me->base + offset);
}
