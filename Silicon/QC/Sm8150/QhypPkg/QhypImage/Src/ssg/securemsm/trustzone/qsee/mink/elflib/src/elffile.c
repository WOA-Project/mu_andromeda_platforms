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

//
// ELF constants used by the image constructors.
//
#define EM_ARM            40    // e_machine: 32-bit ARM
#define EM_AARCH64        183   // e_machine: AArch64
#define PT_LOAD           1     // p_type: loadable segment
#define PT_DYNAMIC        2     // p_type: dynamic linking table
#define ELF_MAX_RANGES    8     // capacity of ElfImage.ranges[]

#define DT_NEEDED    1          // d_tag values consumed by popRelocInfo32/64
#define DT_PLTRELSZ  2
#define DT_HASH      4
#define DT_STRTAB    5
#define DT_SYMTAB    6
#define DT_RELA      7
#define DT_RELASZ    8
#define DT_RELAENT   9
#define DT_STRSZ     10
#define DT_REL       17
#define DT_RELSZ     18
#define DT_RELENT    19
#define DT_PLTREL    20
#define DT_JMPREL    23

/**
  Saturating size_t addition.

  Inlined into ElfImage32_ctor, ElfImage64_ctor and ElfImage_getAddr in stock (no symbol).

  @param[in] a  First operand.
  @param[in] b  Second operand.

  @return a + b, or SIZE_MAX if the sum overflows.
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
  Walk the 64-bit dynamic table of an image and populate the relocation,
  string, hash and symbol tables of the ElfImage.

  Inlined into ElfImage64_ctor in stock (no symbol).

  @param[in,out] me  Image whose dynTable/dynLen are already set.

  @return ELFFILE_SUCCESS, or ELFFILE_ERROR if a table is malformed or not mapped.
**/
static inline __attribute__ ((always_inline)) ElfStatus
popRelocInfo64 (
  ElfImage  *me
  )
{
  uint64_t   pltrelsz  = 0;
  uint64_t   pltrel    = 0;
  uint64_t   relaent   = 0;
  uint64_t   relent    = 0;
  uint64_t   strsz     = 0;
  uint64_t   relasz    = 0;
  uint64_t   relsz     = 0;
  uint64_t   hash      = 0;
  uint64_t   symtab    = 0;
  uint64_t   strtab    = 0;
  uint64_t   rela      = 0;
  uint64_t   rel       = 0;
  size_t     nbucket;
  size_t     nchain;
  size_t     hashLen;
  _Bool      isPltRela = 0;
  Elf64_Dyn  *dyns     = (Elf64_Dyn *)me->dynTable;
  uint32_t   *hashAddr;

  {
    uint64_t  i;

    for (i = 0; i < me->dynLen; i++) {
      uint64_t  val = dyns[i].d_un.d_val;

      switch (dyns[i].d_tag) {
        case DT_NEEDED:   me->libnum++;
          break;
        case DT_PLTRELSZ: pltrelsz = val;
          break;
        case DT_HASH:     hash = val;
          break;
        case DT_STRTAB:   strtab = val;
          break;
        case DT_SYMTAB:   symtab = val;
          break;
        case DT_RELA:     rela = val;
          break;
        case DT_RELASZ:   relasz = val;
          break;
        case DT_RELAENT:  relaent = val;
          break;
        case DT_STRSZ:    strsz = val;
          break;
        case DT_REL:      rel = val;
          break;
        case DT_RELSZ:    relsz = val;
          break;
        case DT_RELENT:   relent = val;
          break;
        case DT_PLTREL:   isPltRela = (val == DT_RELA);
          break;
        case DT_JMPREL:   pltrel = val;
          break;
        default:
          break;
      }
    }
  }

  if (relsz != 0) {
    if (relent != sizeof (Elf64_Rel)) {
      return ELFFILE_ERROR;
    }

    me->relTable = ElfImage_getAddr (me, rel, relsz);
    if (me->relTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->relLen = relsz / sizeof (Elf64_Rel);
  }

  if (relasz != 0) {
    if (relaent != sizeof (Elf64_Rela)) {
      return ELFFILE_ERROR;
    }

    me->relaTable = ElfImage_getAddr (me, rela, relasz);
    if (me->relaTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->relaLen = relasz / sizeof (Elf64_Rela);
  }

  if (pltrelsz != 0) {
    me->isPltRela   = isPltRela;
    me->pltrelTable = ElfImage_getAddr (me, pltrel, pltrelsz);
    if (me->pltrelTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->pltrelLen = pltrelsz / (isPltRela ? sizeof (Elf64_Rela) : sizeof (Elf64_Rel));
  }

  me->stringTable = ElfImage_getAddr (me, strtab, strsz);
  if ((strsz == 0) || (me->stringTable == NULL) || (me->stringTable[strsz - 1] != '\0')) {
    return ELFFILE_ERROR;
  }

  me->stringLen = strsz;

  hashAddr = (uint32_t *)ElfImage_getAddr (me, hash, 2 * sizeof (uint32_t));
  if (hashAddr == NULL) {
    return ELFFILE_ERROR;
  }

  nbucket       = hashAddr[0];
  nchain        = hashAddr[1];
  hashLen       = satAdd (satAdd (nbucket, nchain), 2);
  me->hashTable = (uint32_t *)ElfImage_getAddr (me, hash, satMul (hashLen, sizeof (uint32_t)));
  if (me->hashTable == NULL) {
    return ELFFILE_ERROR;
  }

  me->hashLen  = hashLen;
  me->nbucket  = nbucket;
  me->symTable = ElfImage_getAddr (me, symtab, satMul (nchain, sizeof (Elf64_Sym)));
  if (me->symTable == NULL) {
    return ELFFILE_ERROR;
  }

  me->symLen = nchain;
  return ELFFILE_SUCCESS;
}

/**
  Walk the 32-bit dynamic table of an image and populate the relocation,
  string, hash and symbol tables of the ElfImage.

  Inlined into ElfImage32_ctor in stock (no symbol).

  @param[in,out] me  Image whose dynTable/dynLen are already set.

  @return ELFFILE_SUCCESS, or ELFFILE_ERROR if a table is malformed or not mapped.
**/
static inline __attribute__ ((always_inline)) ElfStatus
popRelocInfo32 (
  ElfImage  *me
  )
{
  uint32_t   pltrelsz  = 0;
  uint32_t   pltrel    = 0;
  uint32_t   relaent   = 0;
  uint32_t   relent    = 0;
  uint32_t   strsz     = 0;
  uint32_t   relasz    = 0;
  uint32_t   relsz     = 0;
  uint32_t   hash      = 0;
  uint32_t   symtab    = 0;
  uint32_t   strtab    = 0;
  uint32_t   rela      = 0;
  uint32_t   rel       = 0;
  size_t     nbucket;
  size_t     nchain;
  size_t     hashLen;
  _Bool      isPltRela = 0;
  Elf32_Dyn  *dyns     = (Elf32_Dyn *)me->dynTable;
  uint32_t   *hashAddr;

  {
    uint32_t  i;

    for (i = 0; i < me->dynLen; i++) {
      uint32_t  val = dyns[i].d_un.d_val;

      switch (dyns[i].d_tag) {
        case DT_NEEDED:   me->libnum++;
          break;
        case DT_PLTRELSZ: pltrelsz = val;
          break;
        case DT_HASH:     hash = val;
          break;
        case DT_STRTAB:   strtab = val;
          break;
        case DT_SYMTAB:   symtab = val;
          break;
        case DT_RELA:     rela = val;
          break;
        case DT_RELASZ:   relasz = val;
          break;
        case DT_RELAENT:  relaent = val;
          break;
        case DT_STRSZ:    strsz = val;
          break;
        case DT_REL:      rel = val;
          break;
        case DT_RELSZ:    relsz = val;
          break;
        case DT_RELENT:   relent = val;
          break;
        case DT_PLTREL:   isPltRela = (val == DT_RELA);
          break;
        case DT_JMPREL:   pltrel = val;
          break;
        default:
          break;
      }
    }
  }

  if (relsz != 0) {
    if (relent != sizeof (Elf32_Rel)) {
      return ELFFILE_ERROR;
    }

    me->relTable = ElfImage_getAddr (me, rel, relsz);
    if (me->relTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->relLen = relsz / sizeof (Elf32_Rel);
  }

  if (relasz != 0) {
    if (relaent != sizeof (Elf32_Rela)) {
      return ELFFILE_ERROR;
    }

    me->relaTable = ElfImage_getAddr (me, rela, relasz);
    if (me->relaTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->relaLen = relasz / sizeof (Elf32_Rela);
  }

  if (pltrelsz != 0) {
    me->isPltRela   = isPltRela;
    me->pltrelTable = ElfImage_getAddr (me, pltrel, pltrelsz);
    if (me->pltrelTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->pltrelLen = pltrelsz / (isPltRela ? sizeof (Elf32_Rela) : sizeof (Elf32_Rel));
  }

  me->stringTable = ElfImage_getAddr (me, strtab, strsz);
  if ((strsz == 0) || (me->stringTable == NULL) || (me->stringTable[strsz - 1] != '\0')) {
    return ELFFILE_ERROR;
  }

  me->stringLen = strsz;

  hashAddr = (uint32_t *)ElfImage_getAddr (me, hash, 2 * sizeof (uint32_t));
  if (hashAddr == NULL) {
    return ELFFILE_ERROR;
  }

  nbucket       = hashAddr[0];
  nchain        = hashAddr[1];
  hashLen       = satAdd (satAdd (nbucket, nchain), 2);
  me->hashTable = (uint32_t *)ElfImage_getAddr (me, hash, satMul (hashLen, sizeof (uint32_t)));
  if (me->hashTable == NULL) {
    return ELFFILE_ERROR;
  }

  me->hashLen  = hashLen;
  me->nbucket  = nbucket;
  me->symTable = ElfImage_getAddr (me, symtab, satMul (nchain, sizeof (Elf32_Sym)));
  if (me->symTable == NULL) {
    return ELFFILE_ERROR;
  }

  me->symLen = nchain;
  return ELFFILE_SUCCESS;
}

/**
  Construct a 64-bit ElfImage over an already loaded ELF: record the PT_LOAD
  ranges, map the PT_DYNAMIC table and parse it.

  Original: 0x85739f38
**/
ElfStatus
ElfImage64_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  const Elf64_Phdr  *dynHdr = NULL;
  const Elf64_Phdr  *pht;

  if ((ef->machine != EM_AARCH64) && (ef->machine != EM_ARM)) {
    return ELFFILE_ERROR;
  }

  me->base = base;
  if (ef->phNum == 0) {
    return ELFFILE_ERROR;
  }

  pht = (const Elf64_Phdr *)ef->pht;
  {
    size_t  i;

    for (i = 0; i < ef->phNum; i++) {
      if (pht[i].p_type == PT_DYNAMIC) {
        dynHdr = &pht[i];
      } else if (pht[i].p_type == PT_LOAD) {
        uintptr_t  start;
        uintptr_t  end;

        if (me->rangeLen >= ELF_MAX_RANGES) {
          return ELFFILE_ERROR;
        }

        start                          = pht[i].p_vaddr;
        end                            = start + pht[i].p_memsz;
        me->ranges[me->rangeLen].start = start;
        me->ranges[me->rangeLen].end   = end;
        me->rangeLen++;
      }
    }
  }

  if (dynHdr == NULL) {
    return ELFFILE_ERROR;
  }

  {
    uint64_t  dynSize = dynHdr->p_filesz;

    me->dynTable = ElfImage_getAddr (me, dynHdr->p_vaddr, dynSize);
    if (me->dynTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->dynLen = dynSize / sizeof (Elf64_Dyn);
  }

  return popRelocInfo64 (me);
}

/**
  Construct a 32-bit ElfImage over an already loaded ELF: record the PT_LOAD
  ranges, map the PT_DYNAMIC table and parse it.

  Original: 0x8573a2c0
**/
ElfStatus
ElfImage32_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  const Elf32_Phdr  *dynHdr = NULL;
  const Elf32_Phdr  *pht;

  if ((ef->machine != EM_AARCH64) && (ef->machine != EM_ARM)) {
    return ELFFILE_ERROR;
  }

  me->base = base;
  if (ef->phNum == 0) {
    return ELFFILE_ERROR;
  }

  pht = (const Elf32_Phdr *)ef->pht;
  {
    size_t  i;

    for (i = 0; i < ef->phNum; i++) {
      if (pht[i].p_type == PT_DYNAMIC) {
        dynHdr = &pht[i];
      } else if (pht[i].p_type == PT_LOAD) {
        uintptr_t  start;
        uintptr_t  end;

        if (me->rangeLen >= ELF_MAX_RANGES) {
          return ELFFILE_ERROR;
        }

        start                          = pht[i].p_vaddr;
        end                            = start + pht[i].p_memsz;
        me->ranges[me->rangeLen].start = start;
        me->ranges[me->rangeLen].end   = end;
        me->rangeLen++;
      }
    }
  }

  if (dynHdr == NULL) {
    return ELFFILE_ERROR;
  }

  {
    uint32_t  dynSize = dynHdr->p_filesz;

    me->dynTable = ElfImage_getAddr (me, dynHdr->p_vaddr, dynSize);
    if (me->dynTable == NULL) {
      return ELFFILE_ERROR;
    }

    me->dynLen = dynSize / sizeof (Elf32_Dyn);
  }

  return popRelocInfo32 (me);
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

/**
  Translate an image-relative offset into a pointer, provided the whole
  [offset, offset + size) range lies inside one PT_LOAD range of the image.

  Original: 0x8573aeb8
**/
void *
ElfImage_getAddr (
  ElfImage   *me,
  uintptr_t  offset,
  size_t     size
  )
{
  uintptr_t  end = satAdd (offset, size);

  {
    size_t  i;

    for (i = 0; i < me->rangeLen; i++) {
      if ((me->ranges[i].start <= offset) && (end <= me->ranges[i].end)) {
        return (void *)(me->base + offset);
      }
    }
  }

  return NULL;
}
