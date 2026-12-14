/** @file
  QHYP port of ssg/securemsm/trustzone/qsee/mink/elflib/src/elffile.c (SC8180X hyp.elf, TZ.XF.5.7).

  ELF parser for PIL: 32 and 64-bit file and image objects, segment
  information, relocations and symbol lookup.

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
// Local definitions
//
#define ELF_CLASS_32         1   // e_ident[EI_CLASS]: ELFCLASS32
#define ELF_CLASS_64         2   // e_ident[EI_CLASS]: ELFCLASS64
#define ELF_EI_CLASS         4   // e_ident index of the class byte
#define ELF_EV_CURRENT       1   // e_version
#define ELFSOURCE_ENOMEMORY  (-97)

#define EM_ARM          40      // e_machine: 32-bit ARM
#define EM_AARCH64      183     // e_machine: AArch64
#define PT_LOAD         1       // p_type: loadable segment
#define PT_DYNAMIC      2       // p_type: dynamic linking table
#define ELF_MAX_RANGES  8       // capacity of ElfImage.ranges[]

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

#define SHN_UNDEF   0           // st_shndx: undefined symbol
#define SHN_ABS     0xFFF1      // st_shndx: absolute symbol, not relocated
#define STT_OBJECT  1           // ELF_ST_TYPE: data object
#define STT_FUNC    2           // ELF_ST_TYPE: function
#define STB_WEAK    2           // ELF_ST_BIND: weak symbol

#define ELF_ST_BIND(i)   ((uint8_t)(i) >> 4)
#define ELF_ST_TYPE(i)   ((i) & 0xF)
#define ELF64_R_SYM(i)   ((uint32_t)((i) >> 32))
#define ELF64_R_TYPE(i)  ((uint32_t)(i))
#define ELF32_R_SYM(i)   ((i) >> 8)
#define ELF32_R_TYPE(i)  ((uint8_t)(i))

#define R_ARM_ABS32          2
#define R_ARM_GLOB_DAT       21
#define R_ARM_JUMP_SLOT      22
#define R_ARM_RELATIVE       23
#define R_AARCH64_ABS64      257
#define R_AARCH64_GLOB_DAT   1025
#define R_AARCH64_JUMP_SLOT  1026
#define R_AARCH64_RELATIVE   1027

//
// Code
//

/**
  Fetch a range of the ELF file through the ElfSource callbacks.

  Inlined into the ElfFile constructors in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) ElfStatus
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

  return (ret == ELFSOURCE_ENOMEMORY) ? ELFFILE_MALLOC_FAILURE : ELFFILE_ERROR;
}

/**
  Release a range obtained with ElfSource_getData.

  Inlined into the ElfFile constructors and ElfFile_dtor in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
ElfSource_freeData (
  ElfSource   *me,
  const void  *ptr
  )
{
  if (me != NULL) {
    me->freeData (me, ptr);
  }
}

/**
  Read and validate the ELF identification, then run the class constructor.

  Original: 0x857398ac
**/
ElfStatus
ElfFile_ctor (
  ElfFile    *me,
  ElfSource  *source
  )
{
  ElfStatus  retval;
  ElfMagic   magic;
  uint8_t    cls;

  //
  // As in stock, the clear stops at source (0x48 bytes), which is set next.
  //
  memset (me, 0, OFFSET_OF (ElfFile, source));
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

  cls = (uint8_t)magic.ident[ELF_EI_CLASS];

  if (  (strncmp (magic.ident, "\x7f" "ELF", 4) != 0)
     || ((cls != ELF_CLASS_32) && (cls != ELF_CLASS_64)))
  {
    return ELFFILE_ERROR;
  }

  me->is64 = (cls == ELF_CLASS_64);

  return (me->is64 ? ElfFile64_ctor : ElfFile32_ctor)(me, source);
}

/**
  Saturating size_t multiplication.

  Inlined into the ElfFile constructors in stock (no symbol).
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
  Parse a 64-bit ELF header and map its program header table.

  Original: 0x85739a30
**/
static ElfStatus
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

  if (  (ehdr.e_version != ELF_EV_CURRENT)
     || (ehdr.e_ehsize != sizeof (Elf64_Ehdr))
     || (ehdr.e_phentsize != sizeof (Elf64_Phdr)))
  {
    return ELFFILE_ERROR;
  }

  me->entry     = ehdr.e_entry;
  me->machine   = ehdr.e_machine;
  me->flags     = ehdr.e_flags;
  me->ehSize    = ehdr.e_ehsize;
  me->phentSize = ehdr.e_phentsize;
  me->phOff     = ehdr.e_phoff;

  phtSize = satMul (ehdr.e_phnum, ehdr.e_phentsize);
  retval  = ElfSource_getData ((void **)&me->pht, source, me->phOff, phtSize);
  if (retval != ELFFILE_SUCCESS) {
    return retval;
  }

  if (me->pht == NULL) {
    return ELFFILE_ERROR;
  }

  me->phNum = ehdr.e_phnum;

  return ELFFILE_SUCCESS;
}

/**
  Parse a 32-bit ELF header and map its program header table.

  Original: 0x85739b7c
**/
static ElfStatus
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

  if (  (ehdr.e_version != ELF_EV_CURRENT)
     || (ehdr.e_ehsize != sizeof (Elf32_Ehdr))
     || (ehdr.e_phentsize != sizeof (Elf32_Phdr)))
  {
    return ELFFILE_ERROR;
  }

  me->entry     = ehdr.e_entry;
  me->machine   = ehdr.e_machine;
  me->flags     = ehdr.e_flags;
  me->ehSize    = ehdr.e_ehsize;
  me->phentSize = ehdr.e_phentsize;
  me->phOff     = ehdr.e_phoff;

  phtSize = satMul (ehdr.e_phnum, ehdr.e_phentsize);
  retval  = ElfSource_getData ((void **)&me->pht, source, me->phOff, phtSize);
  if (retval != ELFFILE_SUCCESS) {
    return retval;
  }

  if (me->pht == NULL) {
    return ELFFILE_ERROR;
  }

  me->phNum = ehdr.e_phnum;

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x85739cc8
**/
size_t
ElfFile_getSegmentCount (
  const ElfFile  *me
  )
{
  return me->phNum;
}

/**
  Original: 0x85739cd0
**/
ElfStatus
ElfFile_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  return (me->is64 ? ElfFile64_getSegmentInfo : ElfFile32_getSegmentInfo)(me, ndx, seg);
}

/**
  Original: 0x85739cf0
**/
static ElfStatus
ElfFile64_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  const Elf64_Phdr  *phdr;

  if (ndx >= me->phNum) {
    return ELFFILE_ERROR;
  }

  phdr = &((const Elf64_Phdr *)me->pht)[ndx];

  seg->type   = phdr->p_type;
  seg->offset = phdr->p_offset;
  seg->vaddr  = phdr->p_vaddr;
  seg->paddr  = phdr->p_paddr;
  seg->filesz = phdr->p_filesz;
  seg->memsz  = phdr->p_memsz;
  seg->flags  = phdr->p_flags;
  seg->align  = phdr->p_align;

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x85739d48
**/
static ElfStatus
ElfFile32_getSegmentInfo (
  const ElfFile  *me,
  size_t         ndx,
  ElfSegment     *seg
  )
{
  const Elf32_Phdr  *phdr;

  if (ndx >= me->phNum) {
    return ELFFILE_ERROR;
  }

  phdr = &((const Elf32_Phdr *)me->pht)[ndx];

  seg->type   = phdr->p_type;
  seg->offset = phdr->p_offset;
  seg->vaddr  = phdr->p_vaddr;
  seg->paddr  = phdr->p_paddr;
  seg->filesz = phdr->p_filesz;
  seg->memsz  = phdr->p_memsz;
  seg->flags  = phdr->p_flags;
  seg->align  = phdr->p_align;

  return ELFFILE_SUCCESS;
}

/**
  Compare the headers of two ELF files.

  @return ELFFILE_SUCCESS if they match, ELFFILE_ERROR otherwise.

  Original: 0x85739d9c
**/
ElfStatus
ElfFile_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  if (  (me->ehSize != other->ehSize)
     || (me->entry != other->entry)
     || (me->flags != other->flags)
     || (me->phOff != other->phOff)
     || (me->phentSize != other->phentSize))
  {
    return ELFFILE_ERROR;
  }

  return (me->is64 ? ElfFile64_compare : ElfFile32_compare)(me, other);
}

/**
  Original: 0x85739e14
**/
static ElfStatus
ElfFile64_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  size_t  phtSize;

  if ((me->is64 != other->is64) || (me->phNum != other->phNum)) {
    return ELFFILE_ERROR;
  }

  phtSize = me->phNum * sizeof (Elf64_Phdr);
  if (memcmp (me->pht, other->pht, phtSize) != 0) {
    return ELFFILE_ERROR;
  }

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x85739e68
**/
static ElfStatus
ElfFile32_compare (
  const ElfFile  *me,
  const ElfFile  *other
  )
{
  size_t  phtSize;

  if ((me->is64 != other->is64) || (me->phNum != other->phNum)) {
    return ELFFILE_ERROR;
  }

  phtSize = me->phNum * sizeof (Elf32_Phdr);
  if (memcmp (me->pht, other->pht, phtSize) != 0) {
    return ELFFILE_ERROR;
  }

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x85739eb8
**/
void
ElfFile_dtor (
  ElfFile  *me
  )
{
  ElfSource_freeData (me->source, me->pht);
}

/**
  Build the runtime view of a loaded image from its ELF file.

  Original: 0x85739ed4
**/
ElfStatus
ElfImage_ctor (
  ElfImage   *me,
  ElfFile    *ef,
  uintptr_t  base
  )
{
  memset (me, 0, sizeof (ElfImage));
  me->is64 = ef->is64;

  return (me->is64 ? ElfImage64_ctor : ElfImage32_ctor)(me, ef, base);
}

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
  uint64_t   pltrelsz = 0;
  uint64_t   pltrel   = 0;
  uint64_t   relaent  = 0;
  uint64_t   relent   = 0;
  uint64_t   strsz    = 0;
  uint64_t   relasz   = 0;
  uint64_t   relsz    = 0;
  uint64_t   hash     = 0;
  uint64_t   symtab   = 0;
  uint64_t   strtab   = 0;
  uint64_t   rela     = 0;
  uint64_t   rel      = 0;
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
  uint32_t   pltrelsz = 0;
  uint32_t   pltrel   = 0;
  uint32_t   relaent  = 0;
  uint32_t   relent   = 0;
  uint32_t   strsz    = 0;
  uint32_t   relasz   = 0;
  uint32_t   relsz    = 0;
  uint32_t   hash     = 0;
  uint32_t   symtab   = 0;
  uint32_t   strtab   = 0;
  uint32_t   rela     = 0;
  uint32_t   rel      = 0;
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
static ElfStatus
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
static ElfStatus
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

/**
  Original: 0x8573a648
**/
void
ElfImage_dtor (
  ElfImage  *me
  )
{
  memset (me, 0, sizeof (ElfImage));
}

/**
  Original: 0x8573a654
**/
uint64_t
ElfImage_getLibraryCount (
  ElfImage  *me
  )
{
  return me->libnum;
}

/**
  Return the name of the ndx-th DT_NEEDED library.

  Original: 0x8573a65c
**/
ElfStatus
ElfImage_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **nameOut
  )
{
  return (me->is64 ? ElfImage64_getLibraryName : ElfImage32_getLibraryName)(me, ndx, nameOut);
}

/**
  Original: 0x8573a67c
**/
static ElfStatus
ElfImage64_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  )
{
  int        cur_ndx = 0;
  Elf64_Dyn  *dyns   = (Elf64_Dyn *)me->dynTable;

  {
    uint32_t  i;

    for (i = 0; i < me->dynLen; i++) {
      if (dyns[i].d_tag == DT_NEEDED) {
        if (cur_ndx == ndx) {
          uint64_t  offset = dyns[i].d_un.d_val;

          if (offset >= me->stringLen) {
            return ELFFILE_ERROR;
          }

          *name = &me->stringTable[offset];
          return ELFFILE_SUCCESS;
        }

        cur_ndx++;
      }
    }
  }

  return ELFFILE_ERROR;
}

/**
  Original: 0x8573a6f8
**/
static ElfStatus
ElfImage32_getLibraryName (
  ElfImage    *me,
  int         ndx,
  const char  **name
  )
{
  int        cur_ndx = 0;
  Elf32_Dyn  *dyns   = (Elf32_Dyn *)me->dynTable;

  {
    uint32_t  i;

    for (i = 0; i < me->dynLen; i++) {
      if (dyns[i].d_tag == DT_NEEDED) {
        if (cur_ndx == ndx) {
          uint32_t  offset = dyns[i].d_un.d_val;

          if (offset >= me->stringLen) {
            return ELFFILE_ERROR;
          }

          *name = &me->stringTable[offset];
          return ELFFILE_SUCCESS;
        }

        cur_ndx++;
      }
    }
  }

  return ELFFILE_ERROR;
}

/**
  Apply the image relocations, stopping at the first symbol that needs an
  external lookup. Call again after resolving symInOut to resume.

  @return ELFFILE_SUCCESS when all relocations are applied, ELFFILE_LOOKUP
          when symInOut must be resolved, or an error.

  Original: 0x8573a774
**/
ElfStatus
ElfImage_relocate (
  ElfImage   *me,
  uintptr_t  base,
  ElfSymbol  *symInOut
  )
{
  ElfStatus  status;

  for ( ; ;) {
    size_t  ndx;

    if (me->relIndex != 0) {
      int  _st = (me->is64 ? ElfImage64_updateRel : ElfImage32_updateRel)(me, base, &me->relInfo, symInOut);

      if (_st != ELFFILE_SUCCESS) {
        return _st;
      }
    }

    ndx    = ++me->relIndex;
    status = (me->is64 ? ElfImage64_getRelInfo : ElfImage32_getRelInfo)(me, ndx, &me->relInfo);
    if (status != ELFFILE_SUCCESS) {
      break;
    }

    {
      int  _st = (me->is64 ? ElfImage64_getSymbol : ElfImage32_getSymbol)(me, me->relInfo.symIndex, symInOut);

      if (_st != ELFFILE_SUCCESS) {
        return _st;
      }
    }

    if ((me->relInfo.symIndex != 0) && symInOut->needsLookup) {
      return ELFFILE_LOOKUP;
    }
  }

  return (status == ELFFILE_RELOC_OUT_OF_RANGE) ? ELFFILE_SUCCESS : status;
}

/**
  Apply one 64-bit relocation (AArch64 ABS64, GLOB_DAT, JUMP_SLOT, RELATIVE).

  Original: 0x8573a880
**/
static ElfStatus
ElfImage64_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  )
{
  uint64_t   B;
  Elf64_Rel  *rel;
  uint64_t   T;
  uint64_t   S;
  uint64_t   A;
  uint32_t   rtype;
  uint64_t   place_val;
  uint64_t   *place;

  rel   = (Elf64_Rel *)relInfo->ptr;
  place = (uint64_t *)ElfImage_getAddr (me, rel->r_offset, sizeof (uint64_t));
  if (place == NULL) {
    return ELFFILE_ERROR;
  }

  rtype = ELF64_R_TYPE (rel->r_info);
  B     = base;
  S     = sym->value;

  memscpy (&place_val, sizeof (place_val), place, sizeof (place_val));
  A = relInfo->isRela ? (uint64_t)((Elf64_Rela *)rel)->r_addend : place_val;

  //
  // Thumb bit of a function symbol.
  //
  T = (sym->type == STT_FUNC) ? (S & 1) : 0;
  if (T != 0) {
    //
    // As in stock, ~1u is a 32-bit mask, so this also clears the upper
    // half of S.
    //
    S &= ~1u;
  }

  switch (rtype) {
    case R_AARCH64_RELATIVE:
      place_val = B + A;
      break;

    case R_AARCH64_ABS64:
      place_val = S + A;
      break;

    case R_AARCH64_GLOB_DAT:
    case R_AARCH64_JUMP_SLOT:
      place_val = (S + A) | T;
      break;

    default:
      return ELFFILE_ERROR;
  }

  memscpy (place, sizeof (place_val), &place_val, sizeof (place_val));

  return ELFFILE_SUCCESS;
}

/**
  Apply one 32-bit relocation (ARM ABS32, GLOB_DAT, JUMP_SLOT, RELATIVE).

  Original: 0x8573a9b0
**/
static ElfStatus
ElfImage32_updateRel (
  ElfImage    *me,
  uintptr_t   base,
  ElfRelInfo  *relInfo,
  ElfSymbol   *sym
  )
{
  Elf32_Rel  *rel;
  uint32_t   T;
  uint32_t   S;
  uint32_t   A;
  uint32_t   B;
  uint32_t   place_val;
  uint32_t   *place;
  uint32_t   rtype;

  rel   = (Elf32_Rel *)relInfo->ptr;
  place = (uint32_t *)ElfImage_getAddr (me, rel->r_offset, sizeof (uint32_t));
  if (place == NULL) {
    return ELFFILE_ERROR;
  }

  rtype = ELF32_R_TYPE (rel->r_info);
  B     = (uint32_t)base;
  S     = (uint32_t)sym->value;

  memscpy (&place_val, sizeof (place_val), place, sizeof (place_val));
  A = relInfo->isRela ? (uint32_t)((Elf32_Rela *)rel)->r_addend : place_val;

  //
  // Thumb bit of a function symbol.
  //
  T = (sym->type == STT_FUNC) ? (S & 1) : 0;
  if (T != 0) {
    S &= ~1u;
  }

  switch (rtype) {
    case R_ARM_RELATIVE:
      place_val = B + A;
      break;

    case R_ARM_ABS32:
      place_val = S + A;
      break;

    case R_ARM_GLOB_DAT:
    case R_ARM_JUMP_SLOT:
      place_val = (S + A) | T;
      break;

    default:
      return ELFFILE_ERROR;
  }

  memscpy (place, sizeof (place_val), &place_val, sizeof (place_val));

  return ELFFILE_SUCCESS;
}

/**
  Locate relocation globalIndex (1-based) across the REL, RELA and PLT
  tables, in that order.

  Original: 0x8573aae0
**/
static ElfStatus
ElfImage64_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  )
{
  size_t  index = globalIndex - 1;

  if (index < me->relLen) {
    infoOut->ptr    = (char *)&((Elf64_Rel *)me->relTable)[index];
    infoOut->isRela = FALSE;
  } else {
    index -= me->relLen;
    if (index < me->relaLen) {
      infoOut->ptr    = (char *)&((Elf64_Rela *)me->relaTable)[index];
      infoOut->isRela = TRUE;
    } else {
      index -= me->relaLen;
      if (index >= me->pltrelLen) {
        infoOut->ptr = NULL;
        return ELFFILE_RELOC_OUT_OF_RANGE;
      }

      //
      // As in stock, isRela is left as it was for PLT relocations.
      //
      infoOut->ptr = (char *)me->pltrelTable +
                     index * (me->isPltRela ? sizeof (Elf64_Rela) : sizeof (Elf64_Rel));
    }
  }

  infoOut->symIndex = ELF64_R_SYM (((Elf64_Rel *)infoOut->ptr)->r_info);

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x8573ab6c
**/
static ElfStatus
ElfImage32_getRelInfo (
  ElfImage    *me,
  size_t      globalIndex,
  ElfRelInfo  *infoOut
  )
{
  size_t  index = globalIndex - 1;

  if (index < me->relLen) {
    infoOut->ptr    = (char *)&((Elf32_Rel *)me->relTable)[index];
    infoOut->isRela = FALSE;
  } else {
    index -= me->relLen;
    if (index < me->relaLen) {
      infoOut->ptr    = (char *)&((Elf32_Rela *)me->relaTable)[index];
      infoOut->isRela = TRUE;
    } else {
      index -= me->relaLen;
      if (index >= me->pltrelLen) {
        infoOut->ptr = NULL;
        return ELFFILE_RELOC_OUT_OF_RANGE;
      }

      //
      // As in stock, isRela is left as it was for PLT relocations.
      //
      infoOut->ptr = (char *)me->pltrelTable +
                     index * (me->isPltRela ? sizeof (Elf32_Rela) : sizeof (Elf32_Rel));
    }
  }

  infoOut->symIndex = ELF32_R_SYM (((Elf32_Rel *)infoOut->ptr)->r_info);

  return ELFFILE_SUCCESS;
}

/**
  Read symbol symIndex. Defined symbols are relocated by the image base
  (SHN_ABS ones are not); undefined non-weak symbols need a lookup.

  Original: 0x8573abfc
**/
static ElfStatus
ElfImage64_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  )
{
  const char  *name;
  Elf64_Sym   *sym;

  if (symIndex >= me->symLen) {
    return ELFFILE_ERROR;
  }

  sym = &((Elf64_Sym *)me->symTable)[symIndex];
  if (sym->st_name >= me->stringLen) {
    return ELFFILE_ERROR;
  }

  name         = &me->stringTable[sym->st_name];
  symOut->name = name;

  if (sym->st_shndx != SHN_UNDEF) {
    symOut->value       = sym->st_value + ((sym->st_shndx == SHN_ABS) ? 0 : me->base);
    symOut->needsLookup = FALSE;
  } else if (ELF_ST_BIND (sym->st_info) == STB_WEAK) {
    symOut->value       = sym->st_value;
    symOut->needsLookup = FALSE;
  } else {
    symOut->needsLookup = TRUE;
  }

  symOut->type    = ELF_ST_TYPE (sym->st_info);
  symOut->binding = ELF_ST_BIND (sym->st_info);
  symOut->size    = (ELF_ST_TYPE (sym->st_info) == STT_OBJECT) ? sym->st_size : 0;

  return ELFFILE_SUCCESS;
}

/**
  Original: 0x8573acd8
**/
static ElfStatus
ElfImage32_getSymbol (
  ElfImage   *me,
  size_t     symIndex,
  ElfSymbol  *symOut
  )
{
  const char  *name;
  Elf32_Sym   *sym;

  if (symIndex >= me->symLen) {
    return ELFFILE_ERROR;
  }

  sym = &((Elf32_Sym *)me->symTable)[symIndex];
  if (sym->st_name >= me->stringLen) {
    return ELFFILE_ERROR;
  }

  name         = &me->stringTable[sym->st_name];
  symOut->name = name;

  if (sym->st_shndx != SHN_UNDEF) {
    symOut->value       = sym->st_value + ((sym->st_shndx == SHN_ABS) ? 0 : me->base);
    symOut->needsLookup = FALSE;
  } else if (ELF_ST_BIND (sym->st_info) == STB_WEAK) {
    symOut->value       = sym->st_value;
    symOut->needsLookup = FALSE;
  } else {
    symOut->needsLookup = TRUE;
  }

  symOut->type    = ELF_ST_TYPE (sym->st_info);
  symOut->binding = ELF_ST_BIND (sym->st_info);
  symOut->size    = (ELF_ST_TYPE (sym->st_info) == STT_OBJECT) ? sym->st_size : 0;

  return ELFFILE_SUCCESS;
}

/**
  SysV ELF hash of a symbol name.

  Inlined into ElfImage_findSymbol in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32_t
elfHash (
  const char  *name
  )
{
  uint32_t  h;
  uint32_t  g;

  h = 0;

  while (*name != '\0') {
    h = (h << 4) + (uint8)*name++;
    g = h & 0xF0000000u;
    if (g != 0) {
      h ^= g >> 24;
    }

    h &= ~g;
  }

  return h;
}

/**
  Look a symbol up by name through the DT_HASH table.

  @return ELFFILE_SUCCESS if a defined, non-local symbol is found.

  Original: 0x8573ad8c
**/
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

        if (_st != ELFFILE_SUCCESS) {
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
static void *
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
