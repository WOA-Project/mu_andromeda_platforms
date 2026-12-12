/** @file
  QHYP port of core/peripherals/src/acpi/acpi.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
hyp_acpi_preprocess_image (
  PILSubsys  *subsys_info_ptr
  );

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
static XSDT_TABLE        XSDT_TABLES_INFO[6];
static XSDT_INFORMATION  XSDT_INFO;

/* 0x8575ad24 HYP_RW */
static XSDT_TABLE  XSDT_TABLES_INFO[6] = {
  { .signature = 0x54524f49 },
  { .signature = 0x43495041 },
  { .signature = 0x54525343 },
  { .signature = 0x54445447 },
  { .signature = 0x50434146 },
  { .signature = 0x4746434d }
};

/* 0x858a9d78 HYP_ZI */
static XSDT_INFORMATION  XSDT_INFO;

//
// Code
//

// Original: 0x8571fdc8
int
pil_acpi_map_memory (
  const ACVirtualMachineId  *srcVM,
  int                       num_src_vm,
  const ACVirtualMachineId  *destVM,
  int                       num_dest_vm,
  uint64_t                  inputAddr,
  uint64_t                  outputAddr,
  uint64_t                  size,
  uint32                    permissions,
  uintptr_t                 *vaddr
  )
{
  signed int                     uNumDestinationVmAndMemAttr;
  const ACVirtualMachineId       *acVirtualMachineId;
  uint64                         value;
  ACVirtualMachineId             *acVirtualMachineId2;
  const ACVirtualMachineId       *acVirtualMachineId3;
  uint32                         ret;
  ACDestinationVmAndMemAttrType  *buffer;
  int64                          value2;
  int64                          value3;
  int64                          value4;
  int64                          value5;
  ACDestinationVmAndMemAttrType  *pmem;
  int64                          value6;
  ACMemoryAttributesType         *p_eMemAttributes;
  ACVirtualMachineId             value7;
  int                            value8;
  uint32                         value9;
  int                            value10;
  int                            value11;
  ACMapAddrType                  mapping;

  uNumDestinationVmAndMemAttr = num_dest_vm;
  acVirtualMachineId          = destVM;
  if (!num_src_vm || !(_DWORD)num_dest_vm) {
    hyp_log (3u, "Invalid src/destVm", "pil_acpi_map_memory", num_dest_vm, inputAddr, outputAddr, size);
    return 1;
  }

  if (num_src_vm == (_DWORD)num_dest_vm) {
    value               = 0;
    acVirtualMachineId2 = srcVM;
    acVirtualMachineId3 = destVM;
    do {
      if (*acVirtualMachineId2 != *acVirtualMachineId3) {
        break;
      }

      ++acVirtualMachineId3;
      ++acVirtualMachineId2;
      ++value;
    } while (value < num_src_vm);

    if (value == num_src_vm) {
      return 0;
    }
  }

  mapping.uSize       = size;
  mapping.uInputAddr  = inputAddr;
  mapping.uOutputAddr = outputAddr;
  buffer              = (ACDestinationVmAndMemAttrType *)hyp_malloc (32LL * (int)num_dest_vm);
  pmem                = buffer;
  if (!buffer) {
    hyp_log (3u, "Invalid Memory attributes", "pil_acpi_map_memory");
    return 1;
  }

  if (uNumDestinationVmAndMemAttr >= 1) {
    value6           = 0;
    p_eMemAttributes = &buffer->eMemAttributes;
    do {
      value7 = *acVirtualMachineId;
      ++value6;
      *(_QWORD *)(p_eMemAttributes + 1) = 0;
      *((_DWORD *)p_eMemAttributes + 3) = 0;
      *((_DWORD *)p_eMemAttributes - 3) = value7;
      *((_DWORD *)p_eMemAttributes - 2) = permissions;
      value8                            = *acVirtualMachineId++;
      value9                            = value8 - 3;
      if (value8 == 3) {
        value10 = 0;
      } else {
        value10 = 3;
      }

      if (value9 >= 2) {
        value11 = 13;
      } else {
        value11 = 15;
      }

      *((_DWORD *)p_eMemAttributes - 1) = value10;
      *p_eMemAttributes                 = value11;
      p_eMemAttributes                 += 8;
    } while (value6 != uNumDestinationVmAndMemAttr);
  }

  if (ACMapMemoryRangeExt (buffer, uNumDestinationVmAndMemAttr, srcVM, num_src_vm, &mapping, 1u)) {
    hyp_log (3u, "ACMapMemoryRangeExt failed", "pil_acpi_map_memory");
    ret = 1;
  } else {
    ret = 0;
    if (vaddr) {
      *vaddr = mapping.uInputAddr;
    }
  }

  hyp_free (pmem);
  return ret;
}

// Original: 0x8571ff88
int
hyp_get_xsdt_table_info (
  XSDT_INFORMATION  **xsdt_information
  )
{
  int  result;

  result = 1;
  if (xsdt_information) {
    if (XSDT_INFO.BaseAddress) {
      *xsdt_information = &XSDT_INFO;
      return 0;
    }
  }

  return result;
}

// Original: 0x8571ffb0
int
acpi_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t            MemStart;
  uintptr_t           MemEnd;
  ACVirtualMachineId  *VMs;
  uint64_t            size;
  int                 num_VMs;
  int                 smc;
  const ElfFile       *ELF;
  const ElfFile       *elf_info;
  size_t              SegmentCount;
  size_t              ndx;
  int                 value;
  bool                is_valid_segment;
  int64        paddr;
  ptrdiff_t           MemOffset;
  uint64_t            paddr2;
  ptrdiff_t           pILSubsysGetMemOffset;
  uint8               *ptr;
  uint32              value2;
  uint8               *ptr2;
  uint64              value3;
  bool                flag;
  int64               acpi_header_info;
  uint64              value4;
  bool                flag2;
  bool                flag3;
  uint64              value5;
  int64               value6;
  UINT32              *p_filesize;
  uint64_t            value7;
  uint64_t            value8;
  char                bYTE2;
  UINT32              *uINT32;
  _BYTE               *offset;
  UINT32              *uINT322;
  char                byteValue;
  uint8               byteValue2;
  uint8               byteValue3;
  uint8               byteValue4;
  UINT32              *uINT323;
  char                byteValue5;
  uint32              xsdt_table_size;
  ACPI_HEADER         *buffer;
  ACPI_HEADER         *acpi_header;
  UINT32              number_of_xsdt_tables;
  uint32              value9;
  uint64              dst;
  uint8               *subsys_info_ptr;
  uint8               byteValue6;
  const void          *src;
  int64               value10;
  XSDT_TABLE          *xsdt_table_start_addr;
  uint8               *p_memsize;
  uint8               memsize;
  size_t              dstSize;
  int64               value11;
  UINT32              number_of_tables;
  uint64              hibyte;
  uint32              smc_param_id;
  tz_pil_proc_e_type  ImageID;
  ElfSegment          acpi_table_info;
  uint64_t            table_addr;
  ACVirtualMachineId  destVM;

  MemStart = PILSubsys_getMemStart (subsys);
  MemEnd   = PILSubsys_getMemEnd (subsys);
  VMs      = (ACVirtualMachineId *)subsys->cfg.VMs;
  size     = MemEnd - MemStart;
  num_VMs  = subsys->cfg.num_VMs;
  destVM   = AC_VM_HYP;
  smc      = pil_acpi_map_memory (VMs, num_VMs, &destVM, 1, MemStart, MemStart, MemEnd - MemStart, 6u, 0);
  if (smc) {
    hyp_log (3u, "Failure mapping memory from HLOS to HYP VM in %s.", "acpi_bring_up");
    return smc;
  }

  acpi_table_info.offset = 0;
  table_addr             = 0;
  if (hyp_get_acpi_info (subsys, 0x54525343u, (ACPI_TABLE_INFO **)&acpi_table_info, &table_addr)) {
    hyp_log (3u, "%s failure updating soc data", "hyp_acpi_preprocess_image");
LABEL_45:
    hyp_log (3u, "Failure preprocessing ACPI table.");
    return 1;
  }

  acpi_table_info.offset = 0;
  table_addr             = 0;
  if (hyp_get_acpi_info (subsys, 0x43495041u, (ACPI_TABLE_INFO **)&acpi_table_info, &table_addr)) {
    hyp_log (3u, "%s failure updating MADT ACPI table", "hyp_acpi_preprocess_image");
    goto LABEL_45;
  }

  ELF      = PILSubsys_getELF (subsys);
  elf_info = ELF;
  if (!ELF) {
    goto LABEL_44;
  }

  SegmentCount = ElfFile_getSegmentCount (ELF);
  if (SegmentCount - 1 > 0x41) {
    goto LABEL_44;
  }

  ndx   = 0;
  value = 1;
  do {
    if (ElfFile_getSegmentInfo (elf_info, ndx, &acpi_table_info)) {
      goto LABEL_44;
    }

    is_valid_segment = pil_is_valid_segment (&acpi_table_info);
    if (acpi_table_info.memsz && is_valid_segment) {
      paddr     = acpi_table_info.paddr;
      MemOffset = PILSubsys_getMemOffset (subsys);
      if (MemOffset < 1) {
        if (MemOffset && ((int64)(0x8000000000000000LL - MemOffset) > paddr)) {
          goto LABEL_44;
        }
      } else if (0x7FFFFFFFFFFFFFFFLL - MemOffset < paddr) {
        goto LABEL_44;
      }

      paddr2                = acpi_table_info.paddr;
      pILSubsysGetMemOffset = PILSubsys_getMemOffset (subsys);
      if (acpi_table_info.memsz < 8) {
        goto LABEL_44;
      }

      ptr = (uint8 *)(pILSubsysGetMemOffset + paddr2);
      if (  (((uint16)(*(uint8 *)(pILSubsysGetMemOffset + paddr2) | (*(uint8 *)(pILSubsysGetMemOffset + paddr2 + 1) << 8))
              | ((uint16)(*(uint8 *)(pILSubsysGetMemOffset + paddr2 + 2) | (*(uint8 *)(pILSubsysGetMemOffset + paddr2 + 3) << 8)) << 16)) != 0x49504341)
         || (((uint16)(ptr[4] | (ptr[5] << 8)) | ((uint16)(ptr[6] | (ptr[7] << 8)) << 16)) - 1 > 0x3Fu))
      {
        goto LABEL_44;
      }

      if ((int64)acpi_table_info.memsz < 1) {
        if ((int64)(0x8000000000000000LL - acpi_table_info.memsz) > (int64)ptr) {
          goto LABEL_44;
        }
      } else if ((int64)(0x7FFFFFFFFFFFFFFFLL - acpi_table_info.memsz) < (int64)ptr) {
        goto LABEL_44;
      }

      value2 = 0;
      do {
        ptr2   = &ptr[12 * value2 + 8];
        value3 = *ptr2
                 | (uint64)(uint16)(ptr2[1] << 8)
                 | ((uint64)(uint16)(ptr2[2] | (ptr2[3] << 8)) << 16);
        if ((_DWORD)value3) {
          flag = (int64)(value3 ^ 0x7FFFFFFFFFFFFFFFLL) < (int64)ptr;
        } else {
          flag = 0;
        }

        if (flag) {
          goto LABEL_44;
        }

        acpi_header_info = (int64)&ptr[value3];
        if (&ptr[value3] >= &ptr[acpi_table_info.memsz]) {
          goto LABEL_44;
        }

        value4 = *(uint8 *)(acpi_header_info + 4)
                 | (uint64)(uint16)(*(uint8 *)(acpi_header_info + 5) << 8)
                 | ((uint64)(uint16)(*(uint8 *)(acpi_header_info + 6) | (*(uint8 *)(acpi_header_info + 7) << 8)) << 16);
        flag2 = *(uint8 *)(acpi_header_info + 4)
                | (uint16)(*(uint8 *)(acpi_header_info + 5) << 8)
                | ((uint16)(*(uint8 *)(acpi_header_info + 6) | (*(uint8 *)(acpi_header_info + 7) << 8)) << 16)
                && (int64)(value4 ^ 0x7FFFFFFFFFFFFFFFLL) < acpi_header_info;
        flag3 = flag2 || acpi_header_info + value4 >= (uint64)&ptr[acpi_table_info.memsz];
        if (  flag3
           || hyp_acpi_update_checksum (
                (ACPI_HEADER *)acpi_header_info,
                *(uint8 *)(acpi_header_info + 4)
                | (uint16)(*(uint8 *)(acpi_header_info + 5) << 8)
                | ((uint16)(*(uint8 *)(acpi_header_info + 6) | (*(uint8 *)(acpi_header_info + 7) << 8)) << 16)
                ))
        {
          goto LABEL_44;
        }

        ++value2;
      } while (value2 < ((uint16)(ptr[4] | (ptr[5] << 8)) | ((uint16)(ptr[6] | (ptr[7] << 8)) << 16)));

      value = 0;
    }

    ++ndx;
  } while (SegmentCount > ndx);

  if (value) {
LABEL_44:
    hyp_log (3u, "%s updating checksum of ACPI tables failed", "hyp_acpi_preprocess_image");
    goto LABEL_45;
  }

  acpi_table_info.offset = 0;
  table_addr             = 0;
  value5                 = 0;
  value6                 = 0;
  p_filesize             = &XSDT_TABLES_INFO[0].filesize;
  do {
    if (hyp_get_acpi_info (
          subsys,
          (uint16)(*((uint8 *)p_filesize - 12) | (*((uint8 *)p_filesize - 11) << 8))
          | ((uint16)(*((uint8 *)p_filesize - 10) | (*((uint8 *)p_filesize - 9) << 8)) << 16),
          (ACPI_TABLE_INFO **)&acpi_table_info,
          &table_addr
          ))
    {
      goto LABEL_60;
    }

    value7 = table_addr;
    ++value5;
    value8                     = table_addr >> 40;
    bYTE2                      = BYTE2 (table_addr);
    *((_BYTE *)p_filesize - 8) = table_addr;
    uINT32                     = p_filesize - 2;
    *((_BYTE *)p_filesize - 3) = value8;
    *((_BYTE *)uINT32 + 2)     = bYTE2;
    offset                     = (_BYTE *)acpi_table_info.offset;
    *((_BYTE *)uINT32 + 3)     = BYTE3 (value7);
    *((_BYTE *)uINT32 + 4)     = BYTE4 (value7);
    uINT322                    = p_filesize - 1;
    *((_BYTE *)p_filesize - 7) = BYTE1 (value7);
    *((_BYTE *)uINT322 + 3)    = HIBYTE (value7);
    *((_BYTE *)uINT322 + 2)    = BYTE6 (value7);
    byteValue                  = offset[4];
    offset                    += 4;
    LOBYTE (value7)            = byteValue;
    byteValue2                 = offset[4];
    offset                    += 4;
    LOBYTE (value8)            = offset[1];
    *((_BYTE *)p_filesize + 5) = value8;
    byteValue3                 = offset[2];
    byteValue4                 = offset[3];
    value6                    += byteValue2
                                 | (uint64)(uint16)((uint8)value8 << 8)
                                 | ((uint64)(uint16)(byteValue3 | (byteValue4 << 8)) << 16);
    *((_BYTE *)p_filesize + 4) = byteValue2;
    uINT323                    = p_filesize + 1;
    *((_BYTE *)p_filesize + 6) = byteValue3;
    LOBYTE (value8)            = *(offset - 1);
    byteValue5                 = *(offset - 2);
    LOBYTE (offset)            = *(offset - 3);
    *((_BYTE *)p_filesize + 3) = value8;
    *((_BYTE *)p_filesize + 2) = byteValue5;
    *((_BYTE *)p_filesize + 1) = (_BYTE)offset;
    *(_BYTE *)p_filesize       = value7;
    p_filesize                += 5;
    *((_BYTE *)uINT323 + 3)    = byteValue4;
  } while (value5 < 6);

  xsdt_table_size            = value6 + 84;
  XSDT_INFO.number_of_tables = 6;
  XSDT_INFO.xsdt_table_size  = value6 + 84;
  if (XSDT_INFO.BaseAddress) {
    hyp_free (XSDT_INFO.BaseAddress);
    xsdt_table_size       = XSDT_INFO.xsdt_table_size;
    XSDT_INFO.BaseAddress = 0;
  }

  buffer                = (ACPI_HEADER *)hyp_malloc (xsdt_table_size);
  acpi_header           = buffer;
  XSDT_INFO.BaseAddress = buffer;
  if (!buffer) {
    goto LABEL_60;
  }

  BYTE2 (buffer->Signature)    = 68;
  BYTE1 (buffer->Signature)    = 83;
  LOBYTE (buffer->Signature)   = 88;
  number_of_xsdt_tables        = 8 * XSDT_INFO.number_of_tables + 36;
  LOBYTE (buffer->Length)      = number_of_xsdt_tables;
  HIBYTE (buffer->Length)      = HIBYTE (number_of_xsdt_tables);
  BYTE2 (buffer->Length)       = BYTE2 (number_of_xsdt_tables);
  HIBYTE (buffer->Signature)   = 84;
  BYTE1 (buffer->Length)       = BYTE1 (number_of_xsdt_tables);
  LOBYTE (buffer->OEMRevision) = -104;
  buffer->Revision             = 1;
  buffer->Checksum             = 0;
  BYTE1 (buffer->OEMRevision)  = -119;
  HIBYTE (buffer->OEMRevision) = 0;
  BYTE2 (buffer->OEMRevision)  = 0;
  LOBYTE (buffer->CreatorID)       = 81;
  BYTE1 (buffer->CreatorID)        = 67;
  HIBYTE (buffer->CreatorID)       = 77;
  BYTE2 (buffer->CreatorID)        = 79;
  LOBYTE (buffer->CreatorRevision) = 1;
  HIBYTE (buffer->CreatorRevision) = 0;
  BYTE2 (buffer->CreatorRevision)  = 0;
  BYTE1 (buffer->CreatorRevision)  = 0;
  qmemcpy (buffer->OEMID, "QCOM  QCOMEDK2", 14);
  if (XSDT_INFO.number_of_tables) {
    value9 = 0;
    dst    = (uint64)&buffer[1] + 8 * XSDT_INFO.number_of_tables;
    while (1) {
      subsys_info_ptr  = (uint8 *)&XSDT_TABLES_INFO[value9];
      byteValue6       = subsys_info_ptr[4];
      subsys_info_ptr += 4;
      src              = (const void *)(byteValue6
                                        | (uint16)(subsys_info_ptr[1] << 8)
                                        | ((uint16)(subsys_info_ptr[2] | (subsys_info_ptr[3] << 8)) << 16)
                                        | ((uint64)((uint16)(subsys_info_ptr[4] | (subsys_info_ptr[5] << 8))
                                                    | ((uint16)(subsys_info_ptr[6] | (subsys_info_ptr[7] << 8)) << 16)) << 32));
      if (!src) {
        goto LABEL_60;
      }

      value10               = value9;
      xsdt_table_start_addr = &XSDT_TABLES_INFO[value9];
      memsize               = xsdt_table_start_addr->memsize;
      p_memsize             = (uint8 *)&xsdt_table_start_addr->memsize;
      dstSize               = memsize
                              | (uint64)(uint16)(p_memsize[1] << 8)
                              | ((uint64)(uint16)(p_memsize[2] | (p_memsize[3] << 8)) << 16);
      if (!(memsize
            | (uint16)(p_memsize[1] << 8)
            | ((uint16)(p_memsize[2] | (p_memsize[3] << 8)) << 16)))
      {
        goto LABEL_60;
      }

      memscpy ((void *)dst, dstSize, src, dstSize);
      value11                 = (int64)&acpi_header[1] + 8 * value10;
      *(_BYTE *)(value11 + 5) = BYTE5 (dst);
      *(_BYTE *)(value11 + 3) = BYTE3 (dst);
      *(_WORD *)value11       = dst;
      *(_BYTE *)(value11 + 2) = BYTE2 (dst);
      *(_BYTE *)(value11 + 4) = BYTE4 (dst);
      value11                += 4;
      *(_BYTE *)(value11 + 2) = BYTE6 (dst);
      value9                  = value10 + 1;
      number_of_tables        = XSDT_INFO.number_of_tables;
      hibyte                  = HIBYTE (dst);
      dst                    += *p_memsize
                                | (uint64)(uint16)(p_memsize[1] << 8)
                                | ((uint64)(uint16)(p_memsize[2] | (p_memsize[3] << 8)) << 16);
      *(_BYTE *)(value11 + 3) = hibyte;
      if ((int)value10 + 1 >= number_of_tables) {
        number_of_xsdt_tables = (uint16)(LOBYTE (acpi_header->Length) | (BYTE1 (acpi_header->Length) << 8))
                                | ((uint16)(BYTE2 (acpi_header->Length) | (HIBYTE (acpi_header->Length) << 8)) << 16);
        break;
      }
    }
  }

  if (hyp_acpi_update_checksum (acpi_header, number_of_xsdt_tables)) {
LABEL_60:
    hyp_log (3u, "%s failure updating XSDT info", "hyp_acpi_preprocess_image");
    goto LABEL_45;
  }

  smc = pil_acpi_map_memory (
          &destVM,
          1,
          subsys->cfg.VMs,
          (uint32)subsys->cfg.num_VMs,
          MemStart,
          MemStart,
          size,
          7u,
          0
          );
  if (smc) {
    hyp_log (3u, "Failure unmapping memory from HYP to HLOS VM in %s.", "acpi_bring_up");
  } else {
    smc_param_id = hyp_create_smc_param_id (1u, 0);
    ImageID      = PILSubsys_getImageID (subsys);
    smc          = hyp_make_smc (0x2000206u, smc_param_id, 0x7FFFFFFFu, 1u, 0, (uint32)ImageID);
    if (smc) {
      hyp_log (3u, "Failure unlocking ACPI in %s", "acpi_bring_up");
    }
  }

  return smc;
}

// Original: 0x85720724
int
acpi_tear_down (
  PILSubsys  *subsys
  )
{
  return 0;
}

// Original: 0x8572072c
int
hyp_get_acpi_info (
  PILSubsys        *subsys_info_ptr,
  uint32           acpi_table_signature,
  ACPI_TABLE_INFO  **acpi_table_info,
  uint64_t         *table_addr
  )
{
  int              result;
  const ElfFile    *ELF;
  const ElfFile    *elf_info;
  size_t           SegmentCount;
  size_t           ndx;
  bool             is_valid_segment;
  int64     paddr;
  ptrdiff_t        MemOffset;
  uint64_t         paddr2;
  ptrdiff_t        p_ilsubsys_get_mem_offset;
  uint8            *ptr;
  uint32           value;
  uint32           value2;
  ACPI_TABLE_INFO  *acpi_table_info_list;
  uint64           lobyte;
  uint8            *ptr2;
  ElfSegment       seg;

  result = 1;
  if (subsys_info_ptr && acpi_table_info && table_addr) {
    ELF      = PILSubsys_getELF (subsys_info_ptr);
    elf_info = ELF;
    if (ELF) {
      SegmentCount = ElfFile_getSegmentCount (ELF);
      if (SegmentCount - 1 <= 0x41) {
        ndx = 0;
        while (ElfFile_getSegmentInfo (elf_info, ndx, &seg) == ELFFILE_SUCCESS) {
          is_valid_segment = pil_is_valid_segment (&seg);
          if (seg.memsz && is_valid_segment) {
            paddr     = seg.paddr;
            MemOffset = PILSubsys_getMemOffset (subsys_info_ptr);
            if (MemOffset < 1) {
              if (MemOffset && ((int64)(0x8000000000000000LL - MemOffset) > paddr)) {
                return 1;
              }
            } else if (0x7FFFFFFFFFFFFFFFLL - MemOffset < paddr) {
              return 1;
            }

            paddr2                    = seg.paddr;
            p_ilsubsys_get_mem_offset = PILSubsys_getMemOffset (subsys_info_ptr);
            if (seg.memsz >= 8) {
              ptr = (uint8 *)(p_ilsubsys_get_mem_offset + paddr2);
              if (((uint16)(*(uint8 *)(p_ilsubsys_get_mem_offset + paddr2) | (*(uint8 *)(p_ilsubsys_get_mem_offset + paddr2 + 1) << 8))
                   | ((uint16)(*(uint8 *)(p_ilsubsys_get_mem_offset + paddr2 + 2) | (*(uint8 *)(p_ilsubsys_get_mem_offset + paddr2 + 3) << 8)) << 16)) == 0x49504341)
              {
                value = (uint16)(ptr[4] | (ptr[5] << 8)) | ((uint16)(ptr[6] | (ptr[7] << 8)) << 16);
                if (value - 1 <= 0x3F) {
                  if ((int64)seg.memsz < 1) {
                    if ((int64)(0x8000000000000000LL - seg.memsz) > (int64)ptr) {
                      return 1;
                    }
                  } else if ((int64)(0x7FFFFFFFFFFFFFFFLL - seg.memsz) < (int64)ptr) {
                    return 1;
                  }

                  value2               = 0;
                  acpi_table_info_list = (ACPI_TABLE_INFO *)(ptr + 8);
                  while (1) {
                    lobyte = LOBYTE (acpi_table_info_list->offset)
                             | (uint64)(uint16)(BYTE1 (acpi_table_info_list->offset) << 8)
                             | ((uint64)(uint16)(BYTE2 (acpi_table_info_list->offset) | (HIBYTE (acpi_table_info_list->offset) << 8)) << 16);
                    if (  LOBYTE (acpi_table_info_list->offset)
                          | (uint16)(BYTE1 (acpi_table_info_list->offset) << 8)
                          | ((uint16)(BYTE2 (acpi_table_info_list->offset) | (HIBYTE (acpi_table_info_list->offset) << 8)) << 16)
                       && ((int64)(lobyte ^ 0x7FFFFFFFFFFFFFFFLL) < (int64)ptr))
                    {
                      break;
                    }

                    ptr2 = &ptr[lobyte];
                    if (ptr2 >= &ptr[seg.memsz]) {
                      break;
                    }

                    if (((uint16)(*ptr2 | (ptr2[1] << 8)) | ((uint16)(ptr2[2] | (ptr2[3] << 8)) << 16)) == acpi_table_signature) {
                      *table_addr      = (uint64_t)ptr2;
                      *acpi_table_info = acpi_table_info_list;
                      return 0;
                    }

                    ++value2;
                    ++acpi_table_info_list;
                    if (value2 >= value) {
                      goto LABEL_30;
                    }
                  }
                }
              }
            }

            return 1;
          }

LABEL_30:
          ++ndx;
          result = 1;
          if (ndx >= SegmentCount) {
            return result;
          }
        }
      }
    }

    return 1;
  }

  return result;
}

// Original: 0x8572097c
int
hyp_acpi_update_checksum (
  ACPI_HEADER  *acpi_header,
  UINT32       Size
  )
{
  int64        value;
  char         byte_value;
  ACPI_HEADER  *acpi_header2;
  char         Signature;
  int          ret;
  UINT8        checksum;

  if (!acpi_header) {
    return 1;
  }

  acpi_header->Checksum = 0;
  if (Size) {
    value        = 0;
    byte_value   = 0;
    acpi_header2 = acpi_header;
    do {
      Signature    = acpi_header2->Signature;
      acpi_header2 = (ACPI_HEADER *)((char *)acpi_header2 + 1);
      byte_value  += Signature;
      ++value;
    } while (value != Size);
  } else {
    byte_value = 0;
  }

  checksum              = -byte_value;
  ret                   = 0;
  acpi_header->Checksum = checksum;
  return ret;
}
