/** @file
  QHYP port of core/peripherals/src/acpi/acpi.c (SC8180X hyp.elf, TZ.XF.5.7).

  ACPI "subsystem" of the PIL: the ACPI image is a set of ELF segments,
  each an ACPI_HEADER_INFO ("ACPI", table count) followed by an
  ACPI_TABLE_INFO list locating the tables in the segment. On bring-up the
  hypervisor maps the image, fixes every table checksum, builds an XSDT
  over copies of the tables listed in XSDT_TABLES_INFO, hands the memory
  back to HLOS and asks TZ to unlock it.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#ifndef INT64_MAX
#define INT64_MAX  0x7FFFFFFFFFFFFFFFLL
#endif

#ifndef INT64_MIN
#define INT64_MIN  (-INT64_MAX - 1)
#endif

#define ACPI_SIGNATURE_32(A, B, C, D) \
  ((UINT32)(A) | ((UINT32)(B) << 8) | ((UINT32)(C) << 16) | ((UINT32)(D) << 24))

#define ACPI_HEADER_INFO_SIGNATURE  ACPI_SIGNATURE_32 ('A', 'C', 'P', 'I')
#define ACPI_CSRT_SIGNATURE         ACPI_SIGNATURE_32 ('C', 'S', 'R', 'T')
#define ACPI_MADT_SIGNATURE         ACPI_SIGNATURE_32 ('A', 'P', 'I', 'C')
#define ACPI_SDEV_SIGNATURE         ACPI_SIGNATURE_32 ('S', 'D', 'E', 'V')
#define ACPI_XSDT_SIGNATURE         ACPI_SIGNATURE_32 ('X', 'S', 'D', 'T')

//
// XSDT header contents.
//
#define ACPI_XSDT_REVISION          1
#define ACPI_XSDT_OEM_ID            "QCOM  "
#define ACPI_XSDT_OEM_TABLE_ID      0x324B44454D4F4351ULL  // "QCOMEDK2"
#define ACPI_XSDT_OEM_REVISION      0x8998
#define ACPI_XSDT_CREATOR_ID        ACPI_SIGNATURE_32 ('Q', 'C', 'O', 'M')
#define ACPI_XSDT_CREATOR_REVISION  1

//
// Image layout limits.
//
#define ACPI_ELF_MAX_SEGMENTS  66
#define ACPI_MAX_TABLES        64

//
// Access permissions for pil_acpi_map_memory.
//
#define AC_PERM_X  0x1
#define AC_PERM_W  0x2
#define AC_PERM_R  0x4

//
// TZ PIL unlock call for the ACPI image.
//
#define TZ_PIL_UNLOCK_AREA_ID  0x02000206
#define TZ_PIL_UNLOCK_AVMID    0x7FFFFFFF

//
// Local functions
//
static int
hyp_get_acpi_info (
  PILSubsys        *subsys_info_ptr,
  uint32           acpi_table_signature,
  ACPI_TABLE_INFO  **acpi_table_info,
  uint64_t         *table_addr
  );

static int
hyp_acpi_update_checksum (
  ACPI_HEADER  *acpi_header,
  UINT32       Size
  );

//
// Data
//

#if QHYP_SDM855

//
// Every table is required.
//
/* SDM855 0x85761d50 HYP_RW */
static XSDT_TABLE  XSDT_TABLES_INFO[6] = {
  { .signature = ACPI_SIGNATURE_32 ('I', 'O', 'R', 'T') },
  { .signature = ACPI_SIGNATURE_32 ('A', 'P', 'I', 'C') },
  { .signature = ACPI_SIGNATURE_32 ('C', 'S', 'R', 'T') },
  { .signature = ACPI_SIGNATURE_32 ('G', 'T', 'D', 'T') },
  { .signature = ACPI_SIGNATURE_32 ('F', 'A', 'C', 'P') },
  { .signature = ACPI_SIGNATURE_32 ('M', 'C', 'F', 'G') }
};

#else

//
// SDEV is optional: an image without it gets an XSDT without it.
//
/* 0x8575ad24 HYP_RW */
static XSDT_TABLE  XSDT_TABLES_INFO[7] = {
  { .signature = ACPI_SIGNATURE_32 ('I', 'O', 'R', 'T') },
  { .signature = ACPI_SIGNATURE_32 ('A', 'P', 'I', 'C') },
  { .signature = ACPI_SIGNATURE_32 ('C', 'S', 'R', 'T') },
  { .signature = ACPI_SDEV_SIGNATURE },
  { .signature = ACPI_SIGNATURE_32 ('G', 'T', 'D', 'T') },
  { .signature = ACPI_SIGNATURE_32 ('F', 'A', 'C', 'P') },
  { .signature = ACPI_SIGNATURE_32 ('M', 'C', 'F', 'G') }
};

#endif

/* 0x858a9d78 HYP_ZI */
static XSDT_INFORMATION  XSDT_INFO;

//
// Code
//

#if !QHYP_SDM855

/**
  Hand [inputAddr, inputAddr + size) from the srcVM VMs to the destVM VMs
  (HLOS memory non-shareable, others inner-shareable; HLOS and HYP
  write-back cached). Nothing to do if both lists are the same. On success
  *vaddr (if given) receives the mapped address.

  Original: 0x8571fdc8
**/
int
pil_acpi_map_memory (
  const ACVirtualMachineId  *srcVM,
  int                       num_src_vm,
  const ACVirtualMachineId  *destVM,
  int                       num_dest_vm,
  uint64_t                  inputAddr,
  uint64_t                  outputAddr,
  uint64_t                  size,
  unsigned int              permissions,
  uintptr_t                 *vaddr
  )
{
  int                            ret;
  ACDestinationVmAndMemAttrType  *mem_attr;

  if ((num_src_vm == 0) || (num_dest_vm == 0)) {
    hyp_log (HYP_LOG_ERROR, "Invalid src/destVm", __func__);
    ret = 1;
  } else {
    ACMapAddrType  mapping;

    if (num_src_vm == num_dest_vm) {
      size_t  i;

      for (i = 0; i < num_src_vm; i++) {
        if (srcVM[i] != destVM[i]) {
          break;
        }
      }

      if (i == num_src_vm) {
        return 0;
      }
    }

    mapping.uSize       = size;
    mapping.uInputAddr  = inputAddr;
    mapping.uOutputAddr = outputAddr;

    mem_attr = (ACDestinationVmAndMemAttrType *)hyp_malloc (
                                                  num_dest_vm * sizeof (ACDestinationVmAndMemAttrType)
                                                  );
    if (mem_attr == NULL) {
      hyp_log (HYP_LOG_ERROR, "Invalid Memory attributes", __func__);
      return 1;
    }

    {
      int  i;

      for (i = 0; i < num_dest_vm; i++) {
        mem_attr[i].eDestinationVm = destVM[i];
        mem_attr[i].uPermissions   = permissions;
        mem_attr[i].ctx            = 0;
        mem_attr[i].uCtxSize       = 0;
        mem_attr[i].eShareability  = (destVM[i] == AC_VM_HLOS) ?
                                     AC_MEMORY_SHAREABLE_NONE : AC_MEMORY_SHAREABLE_INNER;
        mem_attr[i].eMemAttributes = ((destVM[i] == AC_VM_HLOS) || (destVM[i] == AC_VM_HYP)) ?
                                     AC_CACHE_OUTER_WB_INNER_WB : AC_CACHE_OUTER_WB_INNER_NC;
      }
    }

    ret = ACMapMemoryRangeExt (mem_attr, num_dest_vm, (ACVirtualMachineId *)srcVM, num_src_vm, &mapping, 1);
    if (ret != 0) {
      hyp_log (HYP_LOG_ERROR, "ACMapMemoryRangeExt failed", __func__);
      ret = 1;
    } else if (vaddr != NULL) {
      *vaddr = mapping.uInputAddr;
    }

    hyp_free (mem_attr);
  }

  return ret;
}

#endif

/**
  TRUE if si_a + si_b overflows.
  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) _Bool
signed_64_bit_add_overflow (
  int64_t  si_a,
  int64_t  si_b
  )
{
  return (((si_a > 0) && (si_b > (INT64_MAX - si_a))) ||
          ((si_a < 0) && (si_b < (INT64_MIN - si_a))));
}

/**
  Find the table with signature acpi_table_signature in the ACPI image:
  its address and its ACPI_TABLE_INFO entry. 0 if found. As in stock, a
  loaded segment that is not an ACPI container fails the search.

  Original: 0x8572072c
**/
static int
hyp_get_acpi_info (
  PILSubsys        *subsys_info_ptr,
  uint32           acpi_table_signature,
  ACPI_TABLE_INFO  **acpi_table_info,
  uint64_t         *table_addr
  )
{
  uint64_t          seg_start_addr;
  int               ret;
  const ElfFile     *elf_info;
  size_t            phNum;
  ElfSegment        seg;
  ACPI_HEADER_INFO  *acpi_header_info;
  ACPI_HEADER       *acpi_header;
  ACPI_TABLE_INFO   *acpi_table_info_list;

  ret = 1;

  if ((subsys_info_ptr == NULL) || (acpi_table_info == NULL) || (table_addr == NULL)) {
    return ret;
  }

  elf_info = PILSubsys_getELF (subsys_info_ptr);
  if (elf_info == NULL) {
    return 1;
  }

  phNum = ElfFile_getSegmentCount (elf_info);
  if ((phNum == 0) || (phNum > ACPI_ELF_MAX_SEGMENTS)) {
    return 1;
  }

  {
    size_t  i;

    for (i = 0; i < phNum; i++) {
      if (ElfFile_getSegmentInfo (elf_info, i, &seg) != ELFFILE_SUCCESS) {
        return 1;
      }

      if (pil_is_valid_segment (&seg) && (seg.memsz != 0)) {
        seg_start_addr = seg.paddr;
        if (signed_64_bit_add_overflow (PILSubsys_getMemOffset (subsys_info_ptr), seg_start_addr)) {
          return 1;
        }

        seg_start_addr = seg.paddr + PILSubsys_getMemOffset (subsys_info_ptr);

        if (seg.memsz < sizeof (ACPI_HEADER_INFO)) {
          return 1;
        }

        acpi_header_info     = (ACPI_HEADER_INFO *)seg_start_addr;
        acpi_table_info_list = (ACPI_TABLE_INFO *)(seg_start_addr + sizeof (ACPI_HEADER_INFO));

        if (acpi_header_info->signature != ACPI_HEADER_INFO_SIGNATURE) {
          return 1;
        }

        if ((acpi_header_info->number_of_tables == 0) ||
            (acpi_header_info->number_of_tables > ACPI_MAX_TABLES))
        {
          return 1;
        }

        if (signed_64_bit_add_overflow (seg.memsz, seg_start_addr)) {
          return 1;
        }

        {
          unsigned int  j;

          for (j = 0; j < acpi_header_info->number_of_tables; j++) {
            if (signed_64_bit_add_overflow (acpi_table_info_list[j].offset, seg_start_addr)) {
              return 1;
            }

            if ((seg_start_addr + acpi_table_info_list[j].offset) >= (seg_start_addr + seg.memsz)) {
              return 1;
            }

            acpi_header = (ACPI_HEADER *)(seg_start_addr + acpi_table_info_list[j].offset);
            if (acpi_header->Signature == acpi_table_signature) {
              ret              = 0;
              *table_addr      = (uint64_t)acpi_header;
              *acpi_table_info = &acpi_table_info_list[j];
              return ret;
            }
          }
        }
      }
    }
  }

  return ret;
}

/**
  Locate the CSRT. Nothing is patched in it on this target.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_acpi_update_soc_data (
  PILSubsys  *subsys_info_ptr
  )
{
  int              ret;
  ACPI_TABLE_INFO  *acpi_table_info;
  UINT64           table_addr;

  acpi_table_info = NULL;
  table_addr      = 0;

  ret = hyp_get_acpi_info (subsys_info_ptr, ACPI_CSRT_SIGNATURE, &acpi_table_info, &table_addr);

  return ret;
}

/**
  Locate the MADT. Nothing is patched in it on this target.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_acpi_update_madt (
  PILSubsys  *subsys_info_ptr
  )
{
  int              ret;
  ACPI_TABLE_INFO  *acpi_table_info;
  UINT64           table_addr;

  acpi_table_info = NULL;
  table_addr      = 0;

  ret = hyp_get_acpi_info (subsys_info_ptr, ACPI_MADT_SIGNATURE, &acpi_table_info, &table_addr);

  return ret;
}

/**
  Byte that makes Buffer[0..Size) sum to 0.
  Inlined into hyp_acpi_update_checksum in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_acpi_calculate_checksum8 (
  UINT8   *Buffer,
  UINT32  Size,
  UINT8   *Checksum
  )
{
  UINT8   Sum;
  UINT32  Index;
  int     ret;

  ret = 0;
  Sum = 0;

  for (Index = 0; Index < Size; Index++) {
    Sum = (UINT8)(Sum + Buffer[Index]);
  }

  *Checksum = (UINT8)(0x100 - Sum);

  return ret;
}

/**
  Recompute the checksum of an ACPI table of Size bytes.

  Original: 0x8572097c
**/
static int
hyp_acpi_update_checksum (
  ACPI_HEADER  *acpi_header,
  UINT32       Size
  )
{
  int    ret;
  UINT8  checksum;

  if (acpi_header == NULL) {
    return 1;
  }

  acpi_header->Checksum = 0;
  ret                   = hyp_acpi_calculate_checksum8 ((UINT8 *)acpi_header, Size, &checksum);
  if (ret == 0) {
    acpi_header->Checksum = checksum;
  }

  return ret;
}

/**
  Record the address and sizes of every XSDT_TABLES_INFO table found, and
  the size of the XSDT to build over copies of them. On SDM1000 a missing
  SDEV is skipped; any other missing table is an error.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_get_xsdt_info (
  PILSubsys  *subsys_info_ptr
  )
{
  int              ret;
  size_t           xsdt_table_size;
  ACPI_TABLE_INFO  *acpi_table_info;
  UINT64           table_addr;

  ret             = 0;
  xsdt_table_size = 0;
  acpi_table_info = NULL;
  table_addr      = 0;

 #if QHYP_SDM855
  {
    unsigned int  i;

    for (i = 0; i < ARRAY_SIZE (XSDT_TABLES_INFO); i++) {
      ret = hyp_get_acpi_info (subsys_info_ptr, XSDT_TABLES_INFO[i].signature, &acpi_table_info, &table_addr);
      if (ret != 0) {
        return ret;
      }

      XSDT_TABLES_INFO[i].baseAddress = table_addr;
      XSDT_TABLES_INFO[i].memsize     = acpi_table_info->memsize;
      XSDT_TABLES_INFO[i].filesize    = acpi_table_info->filesize;
      xsdt_table_size                += acpi_table_info->memsize;
    }
  }

  XSDT_INFO.number_of_tables = ARRAY_SIZE (XSDT_TABLES_INFO);
 #else
  XSDT_INFO.number_of_tables = 0;

  {
    unsigned int  i;

    for (i = 0; i < ARRAY_SIZE (XSDT_TABLES_INFO); i++) {
      ret = hyp_get_acpi_info (subsys_info_ptr, XSDT_TABLES_INFO[i].signature, &acpi_table_info, &table_addr);
      if (ret != 0) {
        if (XSDT_TABLES_INFO[i].signature == ACPI_SDEV_SIGNATURE) {
          continue;
        }

        return ret;
      }

      XSDT_TABLES_INFO[i].baseAddress = table_addr;
      XSDT_TABLES_INFO[i].memsize     = acpi_table_info->memsize;
      XSDT_TABLES_INFO[i].filesize    = acpi_table_info->filesize;
      xsdt_table_size                += acpi_table_info->memsize;
      XSDT_INFO.number_of_tables++;
    }
  }
 #endif

  //
  // As in stock, ret is that of the last table looked up.
  //
  if (ret != 0) {
    return ret;
  }

  XSDT_INFO.xsdt_table_size = xsdt_table_size + sizeof (ACPI_HEADER) + (XSDT_INFO.number_of_tables * sizeof (UINT64));

  return ret;
}

/**
  Build the XSDT: header, then the table pointers, then copies of the
  tables they point to.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_acpi_build_xsdt (
  PILSubsys  *subsys_info_ptr
  )
{
  int              ret;
  uint64_t         addr;
  UINT64           *xsdt_table_start_addr;
  XSDT_ACPI_TABLE  *xsdt_acpi_table;
  ACPI_HEADER      *xsdt_header;

  ret = hyp_get_xsdt_info (subsys_info_ptr);
  if (ret != 0) {
    return ret;
  }

  if (XSDT_INFO.BaseAddress != NULL) {
    hyp_free (XSDT_INFO.BaseAddress);
    XSDT_INFO.BaseAddress = NULL;
  }

  //
  // As in stock, the size is truncated to 32 bits.
  //
  XSDT_INFO.BaseAddress = hyp_malloc ((UINT32)XSDT_INFO.xsdt_table_size);
  if (XSDT_INFO.BaseAddress == NULL) {
    return 1;
  }

  xsdt_acpi_table = (XSDT_ACPI_TABLE *)XSDT_INFO.BaseAddress;
  xsdt_header     = &xsdt_acpi_table->header;

  xsdt_header->Signature       = ACPI_XSDT_SIGNATURE;
  xsdt_header->Length          = sizeof (ACPI_HEADER) + (XSDT_INFO.number_of_tables * sizeof (UINT64));
  xsdt_header->Revision        = ACPI_XSDT_REVISION;
  xsdt_header->Checksum        = 0;
  xsdt_header->OEMTableID      = ACPI_XSDT_OEM_TABLE_ID;
  xsdt_header->OEMRevision     = ACPI_XSDT_OEM_REVISION;
  xsdt_header->CreatorID       = ACPI_XSDT_CREATOR_ID;
  xsdt_header->CreatorRevision = ACPI_XSDT_CREATOR_REVISION;
  memcpy (xsdt_header->OEMID, ACPI_XSDT_OEM_ID, sizeof (xsdt_header->OEMID));

  xsdt_table_start_addr = (UINT64 *)&xsdt_acpi_table->description_header[0];

  //
  // The table copies follow the pointer list.
  //
  addr = (uint64_t)(xsdt_table_start_addr + XSDT_INFO.number_of_tables);

 #if QHYP_SDM855
  {
    unsigned int  i;

    for (i = 0; i < XSDT_INFO.number_of_tables; i++) {
      if ((XSDT_TABLES_INFO[i].baseAddress == 0) ||
          (XSDT_TABLES_INFO[i].memsize == 0))
      {
        return 1;
      }

      memscpy (
        (void *)addr,
        XSDT_TABLES_INFO[i].memsize,
        (void *)XSDT_TABLES_INFO[i].baseAddress,
        XSDT_TABLES_INFO[i].memsize
        );

      xsdt_acpi_table->description_header[i] = (UINT64 *)addr;

      addr += XSDT_TABLES_INFO[i].memsize;
    }
  }
 #else
  //
  // i walks XSDT_TABLES_INFO, j the XSDT entries. As in stock, an SDEV
  // entry recorded by an earlier bring-up keeps its address.
  //
  {
    unsigned int  i;
    unsigned int  j;

    j = 0;

    for (i = 0; i < ARRAY_SIZE (XSDT_TABLES_INFO); i++) {
      if (XSDT_TABLES_INFO[i].baseAddress == 0) {
        if (XSDT_TABLES_INFO[i].signature != ACPI_SDEV_SIGNATURE) {
          return 1;
        }

        continue;
      }

      if (XSDT_TABLES_INFO[i].memsize == 0) {
        return 1;
      }

      memscpy (
        (void *)addr,
        XSDT_TABLES_INFO[i].memsize,
        (void *)XSDT_TABLES_INFO[i].baseAddress,
        XSDT_TABLES_INFO[i].memsize
        );

      xsdt_acpi_table->description_header[j++] = (UINT64 *)addr;

      addr += XSDT_TABLES_INFO[i].memsize;
    }
  }
 #endif

  ret = hyp_acpi_update_checksum (xsdt_header, xsdt_header->Length);

  return ret;
}

/**
  Recompute the checksum of every table in the ACPI image. As in stock, a
  loaded segment that is not an ACPI container is an error, and so is a
  table ending exactly at the end of its segment.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_update_elf_acpi_checksum (
  PILSubsys  *subsys_info_ptr
  )
{
  int               ret;
  uint64_t          seg_start_addr;
  const ElfFile     *elf_info;
  size_t            phNum;
  ElfSegment        seg;
  ACPI_HEADER_INFO  *acpi_header_info;
  ACPI_HEADER       *acpi_header;
  ACPI_TABLE_INFO   *acpi_table_info_list;

  ret = 1;

  elf_info = PILSubsys_getELF (subsys_info_ptr);
  if (elf_info == NULL) {
    return ret;
  }

  phNum = ElfFile_getSegmentCount (elf_info);
  if ((phNum == 0) || (phNum > ACPI_ELF_MAX_SEGMENTS)) {
    return ret;
  }

  {
    int  i;

    for (i = 0; i < phNum; i++) {
      if (ElfFile_getSegmentInfo (elf_info, i, &seg) != ELFFILE_SUCCESS) {
        return 1;
      }

      if (pil_is_valid_segment (&seg) && (seg.memsz != 0)) {
        seg_start_addr = seg.paddr;
        if (signed_64_bit_add_overflow (PILSubsys_getMemOffset (subsys_info_ptr), seg_start_addr)) {
          return 1;
        }

        seg_start_addr = seg.paddr + PILSubsys_getMemOffset (subsys_info_ptr);

        if (seg.memsz < sizeof (ACPI_HEADER_INFO)) {
          return 1;
        }

        acpi_header_info     = (ACPI_HEADER_INFO *)seg_start_addr;
        acpi_table_info_list = (ACPI_TABLE_INFO *)(seg_start_addr + sizeof (ACPI_HEADER_INFO));

        if (acpi_header_info->signature != ACPI_HEADER_INFO_SIGNATURE) {
          return 1;
        }

        if ((acpi_header_info->number_of_tables == 0) ||
            (acpi_header_info->number_of_tables > ACPI_MAX_TABLES))
        {
          return 1;
        }

        if (signed_64_bit_add_overflow (seg.memsz, seg_start_addr)) {
          return 1;
        }

        {
          unsigned int  j;

          for (j = 0; j < acpi_header_info->number_of_tables; j++) {
            if (signed_64_bit_add_overflow (acpi_table_info_list[j].offset, seg_start_addr)) {
              return 1;
            }

            if ((seg_start_addr + acpi_table_info_list[j].offset) >= (seg_start_addr + seg.memsz)) {
              return 1;
            }

            acpi_header = (ACPI_HEADER *)(seg_start_addr + acpi_table_info_list[j].offset);
            if (signed_64_bit_add_overflow (acpi_header->Length, (int64_t)acpi_header)) {
              return 1;
            }

            if (((uint64_t)acpi_header + acpi_header->Length) >= (seg_start_addr + seg.memsz)) {
              return 1;
            }

            ret = hyp_acpi_update_checksum (acpi_header, acpi_header->Length);
            if (ret != 0) {
              return ret;
            }
          }
        }
      }
    }
  }

  return ret;
}

/**
  XSDT built by the last ACPI bring-up. 0 if there is one.

  Original: 0x8571ff88
**/
int
hyp_get_xsdt_table_info (
  XSDT_INFORMATION  **xsdt_information
  )
{
  int  status;

  status = 1;

  if (xsdt_information != NULL) {
    if (XSDT_INFO.BaseAddress != NULL) {
      *xsdt_information = &XSDT_INFO;
      status            = 0;
    }
  }

  return status;
}

/**
  Check the CSRT and MADT, fix the table checksums and build the XSDT.
  Inlined into acpi_bring_up in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
hyp_acpi_preprocess_image (
  PILSubsys  *subsys_info_ptr
  )
{
  int  ret;

  ret = hyp_acpi_update_soc_data (subsys_info_ptr);
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "%s failure updating soc data", __func__);
    return ret;
  }

  ret = hyp_acpi_update_madt (subsys_info_ptr);
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "%s failure updating MADT ACPI table", __func__);
    return ret;
  }

  ret = hyp_update_elf_acpi_checksum (subsys_info_ptr);
  if (ret != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "%s updating checksum of ACPI tables failed", __func__);
    return ret;
  }

  ret = hyp_acpi_build_xsdt (subsys_info_ptr);
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "%s failure updating XSDT info", __func__);
    return ret;
  }

  return ret;
}

/**
  PIL bring-up hook of the ACPI image: map it to the hypervisor, process
  it, hand it back to its VMs and have TZ unlock it.

  Original: 0x8571ffb0
**/
int
acpi_bring_up (
  PILSubsys  *subsys
  )
{
  ACVirtualMachineId  dstVmid[1];
  int                 ret;
  uintptr_t           start;
  uintptr_t           end;
  int                 numDstvmid;

  start      = PILSubsys_getMemStart (subsys);
  end        = PILSubsys_getMemEnd (subsys);
  dstVmid[0] = AC_VM_HYP;
  numDstvmid = ARRAY_SIZE (dstVmid);

 #if QHYP_SDM855
  ret = pil_map_memory (
          subsys->cfg.VMs,
          subsys->cfg.num_VMs,
          dstVmid,
          numDstvmid,
          start,
          start,
          end - start,
          AC_PERM_R | AC_PERM_W
          );
  if (ret != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failure mapping memory from HLOS to VM in %s.", __func__);
    return ret;
  }

 #else
  ret = pil_acpi_map_memory (
          subsys->cfg.VMs,
          subsys->cfg.num_VMs,
          dstVmid,
          numDstvmid,
          start,
          start,
          end - start,
          AC_PERM_R | AC_PERM_W,
          NULL
          );
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "Failure mapping memory from HLOS to HYP VM in %s.", __func__);
    return ret;
  }

 #endif

  if (hyp_acpi_preprocess_image (subsys) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failure preprocessing ACPI table.");
    return 1;
  }

 #if QHYP_SDM855
  ret = pil_map_memory (
          dstVmid,
          numDstvmid,
          subsys->cfg.VMs,
          subsys->cfg.num_VMs,
          start,
          start,
          end - start,
          AC_PERM_R | AC_PERM_W | AC_PERM_X
          );
  if (ret != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Failure unmapping memory from HYP to HLOS VM in %s.", __func__);
  }

  return ret;
 #else
  ret = pil_acpi_map_memory (
          dstVmid,
          numDstvmid,
          subsys->cfg.VMs,
          subsys->cfg.num_VMs,
          start,
          start,
          end - start,
          AC_PERM_R | AC_PERM_W | AC_PERM_X,
          NULL
          );
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "Failure unmapping memory from HYP to HLOS VM in %s.", __func__);
    return ret;
  }

  ret = hyp_make_smc (
          TZ_PIL_UNLOCK_AREA_ID,
          hyp_create_smc_param_id (1u, 0),
          TZ_PIL_UNLOCK_AVMID,
          1u,
          0,
          (uint32)PILSubsys_getImageID (subsys)
          );
  if (ret != 0) {
    hyp_log (HYP_LOG_ERROR, "Failure unlocking ACPI in %s", __func__);
  }

  return ret;
 #endif
}

/**
  PIL tear-down hook of the ACPI image: nothing to do.

  Original: 0x85720724
**/
int
acpi_tear_down (
  PILSubsys  *subsys
  )
{
  int  ret;

  ret = 0;

  return ret;
}
