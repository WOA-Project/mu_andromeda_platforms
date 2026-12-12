/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_dynamic_acdata.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static IxErrnoType
Acpi_LogACNode (
  AC_NODE_ENTRY  *pAddACEntry
  );

static IxErrnoType
Acpi_AddACNode (
  void           *pAcpiContext,
  AC_NODE_ENTRY  *pAddACEntry
  );

//
// Code
//

// Original: 0x8571a350
IxErrnoType
AddToAcpi_ACConfigNodes_RD (
  ACPI_RESOURCEDESCRIPTOR_RD  *pSocTable
  )
{
  uint32              value;
  uint32              value2;
  int                 value3;
  IxErrnoType         status;
  uint8               *ptr;
  uint64              lobyte;
  uint64              value4;
  uint64              value5;
  _QWORD              *SharedMemoryTable;
  int64               value6;
  uint64_t            size2;
  uint64_t            outputAddr;
  short               value7;
  uint16_t            raw2;
  int64               value8;
  int                 value9;
  uint32              acTypeIs;
  uint64              value10;
  uint8               *ptr2;
  ACVirtualMachineId  eVm;
  UINT32              *p_NumACConfigNodes;
  int                 value11;
  ACEntryContext      AcEntryCtxt;
  AC_NODE_ENTRY       pAddACEntry;

  if (pSocTable) {
    value  = 0;
    value2 = 0;
    value3 = 0;
    status = E_FAILURE;
    ptr    = (uint8 *)pSocTable
             + (LOBYTE (pSocTable->ACConfigNodesOffset)
                | (uint64)(uint16)(BYTE1 (pSocTable->ACConfigNodesOffset) << 8)
                | ((uint64)(uint16)(BYTE2 (pSocTable->ACConfigNodesOffset)
                                    | (HIBYTE (pSocTable->ACConfigNodesOffset) << 8)) << 16));
    lobyte = LOBYTE (pSocTable->NumACConfigNodes)
             | (uint64)(uint16)(BYTE1 (pSocTable->NumACConfigNodes) << 8)
             | ((uint64)(uint16)(BYTE2 (pSocTable->NumACConfigNodes)
                                 | (HIBYTE (pSocTable->NumACConfigNodes) << 8)) << 16);
    while (1) {
      eVm = value;
      if (value > 0x2F) {
        break;
      }

      value = 5;
      if (eVm != AC_VM_HYP) {
        //
        // Fix: the decompiled port split AcEntryCtxt (DWARF: ACEntryContext,
        // 0x18 bytes) into an int64, a never-read int64 and a dead pointer.
        // Acpi_AddACNode wrote u32ErrorEntry and pACEntry past the int64, and
        // the "mem constraints" log read the copy it never wrote.
        //
        AcEntryCtxt.u32Current    = 0;
        AcEntryCtxt.u32Max        = 0;
        AcEntryCtxt.u32ErrorEntry = 0;
        value4                    = value2 + 20LL;
        value5                    = ((uint64)((uint32)lobyte - value2) - 20) / 0x18;
        AcEntryCtxt.pACEntry      = (ACPI_ACENTRY *)(ptr + 20);
        if (value4 > lobyte) {
          LODWORD (value5) = 0;
        }

        AcEntryCtxt.u32Max = (UINT32)value5;
        if (ACTypeIs (eVm, AC_MASTER_XPU)) {
          if (ACTypeIs (eVm, AC_MASTER_XPU)) {
            SharedMemoryTable = ACSmmuGetSharedMemoryTable ();
            if (SharedMemoryTable) {
              value11 = value3;
              value6  = 1 << eVm;
              while (1) {
                if (((SharedMemoryTable[3] & value6) != 0) && *((_DWORD *)SharedMemoryTable + 13)) {
                  size2                                        = SharedMemoryTable[1];
                  outputAddr                                   = SharedMemoryTable[2];
                  value7                                       = pAddACEntry.lpae_attrib.lower_block_attr.raw & 0xFFC0;
                  raw2                                         = pAddACEntry.lpae_attrib.lower_block_attr.raw & 0xFFC0 | 0xF;
                  pAddACEntry.lpae_attrib.lower_block_attr.raw = raw2;
                  value8                                       = SharedMemoryTable[4];
                  pAddACEntry.vm_id                            = eVm;
                  pAddACEntry.lpae_attrib.output_addr          = outputAddr;
                  pAddACEntry.lpae_attrib.size                 = size2;
                  if ((value8 & value6) != 0) {
                    raw2                                         = value7 | 0x1F;
                    pAddACEntry.lpae_attrib.lower_block_attr.raw = value7 | 0x1F;
                  }

                  if ((SharedMemoryTable[5] & value6) != 0) {
                    pAddACEntry.lpae_attrib.lower_block_attr.raw = raw2 | 0x20;
                  }

                  status = Acpi_AddACNode (&AcEntryCtxt, &pAddACEntry);
                  if (status) {
                    break;
                  }
                }

                SharedMemoryTable = (_QWORD *)SharedMemoryTable[8];
                if (!SharedMemoryTable) {
                  status = E_SUCCESS;
                  break;
                }
              }

              value3 = value11;
            } else {
              status = E_SUCCESS;
            }
          } else {
            status = E_INVALID_ARG;
          }
        } else {
          status = PopulatePageTableEntriesIntoAcpiForVM (eVm, Acpi_AddACNode, &AcEntryCtxt);
        }

        if (AcEntryCtxt.u32ErrorEntry) {
          hyp_log (4u, "AddToAcpi_ACConfigNodes_RD():Cannot accomodate entry due to mem constraints in ACPI");
        }

        value9 = AcEntryCtxt.u32Current;
        if (AcEntryCtxt.u32Current) {
          if (value4 > lobyte) {
            hyp_log (4u, "Memory constraints crash. Filled(0x%x)+size(0x%x) Total(0x%x) ", value2, 20, lobyte);
            value9 = AcEntryCtxt.u32Current;
          }

          ptr[5]         = 0;
          ptr[4]         = 1;
          ptr[7]         = 0;
          ptr[6]         = 0;
          ptr[11]        = 0;
          *(_DWORD *)ptr = 24 * value9 + 20;
          ptr[12]        = value9;
          ptr[15]        = HIBYTE (value9);
          ptr[10]        = 0;
          ptr[14]        = BYTE2 (value9);
          ptr[13]        = BYTE1 (value9);
          ptr[8]         = eVm;
          acTypeIs       = ACTypeIs (eVm, AC_MASTER_XPU);
          ++value3;
          value10 = *ptr
                    | (uint64)(uint16)(ptr[1] << 8)
                    | ((uint64)(uint16)(ptr[2] | (ptr[3] << 8)) << 16);
          value2 += *ptr | (uint16)(ptr[1] << 8) | ((uint16)(ptr[2] | (ptr[3] << 8)) << 16);
          ptr[16] = 20;
          ptr2    = ptr + 16;
          ptr[9]  = acTypeIs != 0;
          ptr[17] = 0;
          ptr    += value10;
          ptr2[3] = 0;
          ptr2[2] = 0;
        }

        value = eVm + 1;
      }
    }

    LOBYTE (pSocTable->NumACConfigNodes) = value3;
    p_NumACConfigNodes                   = &pSocTable->NumACConfigNodes;
    *((_BYTE *)p_NumACConfigNodes + 3)   = 0;
    *((_BYTE *)p_NumACConfigNodes + 2)   = 0;
    *((_BYTE *)p_NumACConfigNodes + 1)   = 0;
  } else {
    hyp_log (3u, "AddToAcpi_ACConfigNodes_RD pSocTable = NULL");
    return E_INVALID_ARG;
  }

  return status;
}

// Inlined into Acpi_AddACNode in stock (no symbol).
static IxErrnoType
Acpi_LogACNode (
  AC_NODE_ENTRY  *pAddACEntry
  )
{
  IxErrnoType  ret;
  char         szPerm[4];
  char         szType[8];
  int          iLen;
  uint16_t     attr;

  ret  = E_SUCCESS;
  iLen = 0;
  attr = pAddACEntry->lpae_attrib.lower_block_attr.raw;
  if ((attr & 0x10) != 0) {
    szPerm[iLen++] = 'R';
  }

  if ((attr & 0x20) != 0) {
    szPerm[iLen++] = 'W';
  }

  if ((pAddACEntry->lpae_attrib.upper_block_attr.raw & 2) == 0) {
    szPerm[iLen++] = 'X';
  }

  szPerm[iLen] = '\0';

  //
  // szType is never initialised and the names are copied without their
  // terminator, as in stock: the log shows whatever the stack held before
  // (e.g. "Devicee" after "NoCache").
  //
  if ((attr & 0xF) < 2) {
    __builtin_memcpy (szType, "Device", 6);
  } else if ((attr & 0xF) == 5) {
    __builtin_memcpy (szType, "NoCache", 7);
  } else if ((attr & 0xF) == 0xF) {
    __builtin_memcpy (szType, "Normal", 6);
  }

  if (((attr >> 6) & 3) != 0) {
    hyp_log (3u, "Acpi_LogACNode():share type SH 0x%x MemAttr 0x%x", (uint16_t)((attr >> 6) & 3), attr & 0xF);
  }

  hyp_log (
    3u,
    "IPA [0x%x]  PA [0x%x] Size[0x%x] Permission [%s] Type[%s]",
    pAddACEntry->lpae_attrib.input_addr,
    pAddACEntry->lpae_attrib.output_addr,
    pAddACEntry->lpae_attrib.size,
    szPerm,
    szType
    );
  return ret;
}

// Inlined into Acpi_AddACNode in stock (no symbol).
static int
IsMarkedForExclude (
  uint64_t  base,
  uint64_t  size
  )
{
  uint64_t  pcie_edma_start;
  uint64_t  pcie_edma_end;

  pcie_edma_start = hyp_socdata_exclude_range[0][0] | ((uint64_t)hyp_socdata_exclude_range[0][1] << 32);
  pcie_edma_end   = hyp_socdata_exclude_range[1][0] | ((uint64_t)hyp_socdata_exclude_range[1][1] << 32);

  if ((base >= pcie_edma_start) && (base < pcie_edma_end)) {
    return 1;
  }

  if ((base + size > pcie_edma_start) && (base + size <= pcie_edma_end)) {
    return 1;
  }

  if ((base < pcie_edma_start) && (base + size >= pcie_edma_end)) {
    return 1;
  }

  return 0;
}

// Original: 0x8571a690
IxErrnoType
Acpi_AddACNode (
  void           *pAcpiContext,
  AC_NODE_ENTRY  *pAddACEntry
  )
{
  IxErrnoType     ret;
  ACEntryContext  *pAcEntryCtxt;

  ret          = E_INVALID_ARG;
  pAcEntryCtxt = (ACEntryContext *)pAcpiContext;
  if ((pAcEntryCtxt == NULL) || (pAddACEntry == NULL)) {
    return ret;
  }

  if (IsMarkedForExclude (pAddACEntry->lpae_attrib.output_addr, pAddACEntry->lpae_attrib.size)) {
    return E_SUCCESS;
  }

  if (pAcEntryCtxt->u32Current >= pAcEntryCtxt->u32Max) {
    pAcEntryCtxt->u32ErrorEntry++;
    hyp_log (4u, "Acpi_AddACNode():Cannot accomodate entry. Current(0x%x) >= Max(0x%x) ", pAcEntryCtxt->u32Current, pAcEntryCtxt->u32Max);
    return E_FAILURE;
  }

  pAcEntryCtxt->pACEntry->PhysicalAddress = pAddACEntry->lpae_attrib.output_addr;
  pAcEntryCtxt->pACEntry->Size            = pAddACEntry->lpae_attrib.size;
  pAcEntryCtxt->pACEntry->ACPermissions   = 0;
  pAcEntryCtxt->pACEntry->Reserved1       = 0;
  pAcEntryCtxt->pACEntry->Reserved2       = 0;
  if ((pAddACEntry->lpae_attrib.lower_block_attr.raw & 0x10) != 0) {
    pAcEntryCtxt->pACEntry->ACPermissions = 4;
  }

  if ((pAddACEntry->lpae_attrib.lower_block_attr.raw & 0x20) != 0) {
    pAcEntryCtxt->pACEntry->ACPermissions |= 2;
  }

  if ((pAddACEntry->lpae_attrib.upper_block_attr.raw & 2) == 0) {
    pAcEntryCtxt->pACEntry->ACPermissions |= 1;
  }

  if ((pAddACEntry->lpae_attrib.lower_block_attr.raw & 0xF) == 0xF) {
    pAcEntryCtxt->pACEntry->MemoryType = 0;
  } else if (((pAddACEntry->lpae_attrib.lower_block_attr.raw & 0xF) <= 1) && (pAddACEntry->vm_id == AC_VM_HLOS)) {
    pAcEntryCtxt->pACEntry->MemoryType = 1;
  } else {
    pAcEntryCtxt->pACEntry->MemoryType = 0;
    Acpi_LogACNode (pAddACEntry);
  }

  pAcEntryCtxt->u32Current++;
  pAcEntryCtxt->pACEntry++;
  ret = E_SUCCESS;
  return ret;
}

// Original: 0x8571a9b4
IxErrnoType
AddToAcpi_ACConfigNodes_SOCD (
  ACPI_SOCDTABLE_SOCD  *pSocD
  )
{
  IxErrnoType  status;

  hyp_log (3u, "AddToAcpi_ACConfigNodes_SOCD function Entry  pSocD=0x%x ", (_DWORD)pSocD);
  if (pSocD) {
    if (((uint16)(LOBYTE (pSocD->VendorId) | (BYTE1 (pSocD->VendorId) << 8))
         | ((uint16)(BYTE2 (pSocD->VendorId) | (HIBYTE (pSocD->VendorId) << 8)) << 16)) == 0x4D4F4351)
    {
      status = AddToAcpi_ACConfigNodes_RD (&pSocD->ResourceDescriptors_rd);
    } else {
      status = E_NOT_ALLOWED;
    }
  } else {
    status = E_INVALID_ARG;
  }

  hyp_log (3u, "AddToAcpi_ACConfigNodes_SOCD function Exit ret = 0x%x", status);
  return status;
}

// Original: 0x8571aa4c
IxErrnoType
AddToAcpi_ACConfigNodes_CSRT (
  ACPI_SOCD_CSRT_TABLE  *pCSRTTable
  )
{
  int          ret;
  IxErrnoType  status;

  hyp_log (3u, "AddToAcpi_ACConfigNodes_CSRT function Entry  pCSRTTable=0x%x ", (_DWORD)pCSRTTable);
  if (pCSRTTable) {
    ret = (uint16)(LOBYTE (pCSRTTable->CsrtHeader.Signature) | (BYTE1 (pCSRTTable->CsrtHeader.Signature) << 8))
          | ((uint16)(BYTE2 (pCSRTTable->CsrtHeader.Signature) | (HIBYTE (pCSRTTable->CsrtHeader.Signature) << 8)) << 16);
    if (ret == 1414681411) {
      hyp_log (3u, "AddToAcpi_ACConfigNodes_CSRT function SocData offset = 0x%x", 92);
      status = AddToAcpi_ACConfigNodes_SOCD ((ACPI_SOCDTABLE_SOCD *)((uint8 *)pCSRTTable + __builtin_offsetof (ACPI_SOCD_CSRT_TABLE, SocData)));
    } else {
      hyp_log (3u, "AddToAcpi_ACConfigNodes_CSRT Signature Failure 0x%x", ret);
      status = E_NOT_ALLOWED;
    }
  } else {
    status = E_INVALID_ARG;
  }

  hyp_log (3u, "AddToAcpi_ACConfigNodes_CSRT function Exit ret = 0x%x", status);
  return status;
}
