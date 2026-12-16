/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_dynamic_acdata.c (SC8180X hyp.elf, TZ.XF.5.7).

  Publishes each VM's stage 2 access control view to Windows through the
  CSRT SOC data resource descriptor: one access control node per VM, each
  followed by one entry per mapped range (address, size, permissions and
  memory type).

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// SOC data vendor ID and CSRT signature.
//
#define ACPI_SOCD_VENDOR_ID_QCOM  0x4D4F4351   // "QCOM"
#define ACPI_CSRT_SIGNATURE       0x54525343   // "CSRT"

//
// ACPI_ACENTRY.ACPermissions bits.
//
#define ACPI_AC_PERM_X  0x1
#define ACPI_AC_PERM_W  0x2
#define ACPI_AC_PERM_R  0x4

//
// ACPI_ACENTRY.MemoryType values.
//
#define ACPI_AC_MEMTYPE_NORMAL  0
#define ACPI_AC_MEMTYPE_DEVICE  1

//
// Stage 2 MemAttr values and HAP bits.
//
#define S2_MEMATTR_DEVICE_MAX  1
#define S2_MEMATTR_NOCACHE     5
#define S2_MEMATTR_NORMAL_WB   0xF
#define S2_HAP_R               0x1
#define S2_HAP_W               0x2

#define ACPI_ACCESSCONTROLNODE_REVISION  1

//
// Code
//

/**
  Log an AC entry that is neither normal memory nor HLOS device memory.

  As in stock, szType is never initialized and the type names are copied
  without their terminator, so the log shows whatever the stack held past
  them (e.g. "Devicee" after "NoCache").

  Inlined into Acpi_AddACNode in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
Acpi_LogACNode (
  AC_NODE_ENTRY  *pAddACEntry
  )
{
  char         szPerm[4];
  char         szType[8];
  int          iLen;
  IxErrnoType  ret;

  ret  = E_SUCCESS;
  iLen = 0;

  if (pAddACEntry->lpae_attrib.lower_block_attr.S2.HAP & S2_HAP_R) {
    szPerm[iLen++] = 'R';
  }

  if (pAddACEntry->lpae_attrib.lower_block_attr.S2.HAP & S2_HAP_W) {
    szPerm[iLen++] = 'W';
  }

  if (!pAddACEntry->lpae_attrib.upper_block_attr.S2.XN) {
    szPerm[iLen++] = 'X';
  }

  szPerm[iLen] = '\0';

  if (pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr == S2_MEMATTR_NORMAL_WB) {
    __builtin_memcpy (szType, "Normal", 6);
  } else if (pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr <= S2_MEMATTR_DEVICE_MAX) {
    __builtin_memcpy (szType, "Device", 6);
  } else if (pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr == S2_MEMATTR_NOCACHE) {
    __builtin_memcpy (szType, "NoCache", 7);
  }

  if (pAddACEntry->lpae_attrib.lower_block_attr.S2.SH != 0) {
    HYP_LOGN (
      HYP_LOG_ERROR,
      "Acpi_LogACNode():share type SH 0x%x MemAttr 0x%x",
      (uint16_t)pAddACEntry->lpae_attrib.lower_block_attr.S2.SH,
      pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr
      );
  }

  HYP_LOGN (
    HYP_LOG_ERROR,
    "IPA [0x%x]  PA [0x%x] Size[0x%x] Permission [%s] Type[%s]",
    pAddACEntry->lpae_attrib.input_addr,
    pAddACEntry->lpae_attrib.output_addr,
    pAddACEntry->lpae_attrib.size,
    szPerm,
    szType
    );

  return ret;
}

#if !QHYP_SDM855

/**
  TRUE when a range overlaps the PCIe eDMA window that is kept out of the
  ACPI AC data (hyp_socdata_exclude_range[0] is the start, [1] the end).

  Inlined into Acpi_AddACNode in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) int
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

#endif

/**
  Append one stage 2 mapping to the current access control node.

  On SDM1000 ranges in the excluded window are skipped. When the node is full the
  entry is counted in u32ErrorEntry and dropped.

  @param[in] pAcpiContext  ACEntryContext of the node being filled.
  @param[in] pAddACEntry   Mapping to add.

  @return E_SUCCESS, E_FAILURE when the node is full, or E_INVALID_ARG.

  Original: 0x8571a690
**/
static IxErrnoType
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

 #if !QHYP_SDM855
  if (IsMarkedForExclude (pAddACEntry->lpae_attrib.output_addr, pAddACEntry->lpae_attrib.size)) {
    return E_SUCCESS;
  }

 #endif
  if (pAcEntryCtxt->u32Current < pAcEntryCtxt->u32Max) {
    pAcEntryCtxt->pACEntry->PhysicalAddress = pAddACEntry->lpae_attrib.output_addr;
    pAcEntryCtxt->pACEntry->Size            = pAddACEntry->lpae_attrib.size;
    pAcEntryCtxt->pACEntry->ACPermissions   = 0;
    pAcEntryCtxt->pACEntry->Reserved1       = 0;
    pAcEntryCtxt->pACEntry->Reserved2       = 0;

    if (pAddACEntry->lpae_attrib.lower_block_attr.S2.HAP & S2_HAP_R) {
      pAcEntryCtxt->pACEntry->ACPermissions = ACPI_AC_PERM_R;
    }

    if (pAddACEntry->lpae_attrib.lower_block_attr.S2.HAP & S2_HAP_W) {
      pAcEntryCtxt->pACEntry->ACPermissions |= ACPI_AC_PERM_W;
    }

    if (!pAddACEntry->lpae_attrib.upper_block_attr.S2.XN) {
      pAcEntryCtxt->pACEntry->ACPermissions |= ACPI_AC_PERM_X;
    }

    if (pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr == S2_MEMATTR_NORMAL_WB) {
      pAcEntryCtxt->pACEntry->MemoryType = ACPI_AC_MEMTYPE_NORMAL;
    } else if (  (pAddACEntry->lpae_attrib.lower_block_attr.S2.MemAttr <= S2_MEMATTR_DEVICE_MAX)
              && (pAddACEntry->vm_id == AC_VM_HLOS))
    {
      pAcEntryCtxt->pACEntry->MemoryType = ACPI_AC_MEMTYPE_DEVICE;
    } else {
      pAcEntryCtxt->pACEntry->MemoryType = ACPI_AC_MEMTYPE_NORMAL;
      Acpi_LogACNode (pAddACEntry);
    }

    pAcEntryCtxt->u32Current++;
    pAcEntryCtxt->pACEntry++;
    ret = E_SUCCESS;
  } else {
    pAcEntryCtxt->u32ErrorEntry++;
    HYP_LOGN (
      HYP_LOG_FATAL,
      "Acpi_AddACNode():Cannot accomodate entry. Current(0x%x) >= Max(0x%x) ",
      pAcEntryCtxt->u32Current,
      pAcEntryCtxt->u32Max
      );
    ret = E_FAILURE;
  }

  return ret;
}

/**
  Add an AC entry for every in-use shared memory region shared with a
  master XPU VM. All entries are normal memory, readable and writable as the
  region's read/write VM masks say.

  As in stock, the entry is not initialized: input_addr and the attribute
  bits other than MemAttr and HAP keep whatever the stack held.

  Inlined into AddToAcpi_ACConfigNodes_RD in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
PopulateSharedXPURegionForVM (
  ACVirtualMachineId  VMId,
  ACEntryContext      *acContext
  )
{
  IxErrnoType       status;
  ACMemoryInfoType  *pSharedMem;
  AC_NODE_ENTRY     acEntry;

  status = E_SUCCESS;

  if (!ACTypeIs (VMId, AC_MASTER_XPU)) {
    return E_INVALID_ARG;
  }

  pSharedMem = (ACMemoryInfoType *)ACSmmuGetSharedMemoryTable ();
  while (pSharedMem != NULL) {
    if ((pSharedMem->uSharedVmMask & (1 << VMId)) && pSharedMem->uInUse) {
      acEntry.vm_id                                   = VMId;
      acEntry.lpae_attrib.output_addr                 = pSharedMem->uMemoryStart;
      acEntry.lpae_attrib.size                        = pSharedMem->uSize;
      acEntry.lpae_attrib.lower_block_attr.S2.MemAttr = S2_MEMATTR_NORMAL_WB;
      acEntry.lpae_attrib.lower_block_attr.S2.HAP     = 0;

      if (pSharedMem->uReadVmMask & (1 << VMId)) {
        acEntry.lpae_attrib.lower_block_attr.S2.HAP = S2_HAP_R;
      }

      if (pSharedMem->uWriteVmMask & (1 << VMId)) {
        acEntry.lpae_attrib.lower_block_attr.S2.HAP |= S2_HAP_W;
      }

      status = Acpi_AddACNode (acContext, &acEntry);
      if (status != E_SUCCESS) {
        break;
      }
    }

    pSharedMem = pSharedMem->pNext;
  }

  return status;
}

/**
  Fill the access control nodes of a SOC data resource descriptor.

  On entry NumACConfigNodes holds the size of the node buffer at
  ACConfigNodesOffset; on exit it holds the number of nodes written. Every
  VM but the hypervisor gets a node: master XPU VMs list their shared
  memory regions, the others their stage 2 page tables. VMs with no entries
  get no node.

  @param[in,out] pSocTable  Resource descriptor to fill.

  @return E_SUCCESS, or the error of the last VM processed.

  Original: 0x8571a350
**/
IxErrnoType
AddToAcpi_ACConfigNodes_RD (
  ACPI_RESOURCEDESCRIPTOR_RD  *pSocTable
  )
{
  UINT8                   u8TotalVMs;
  UINT32                  u32ACConfigNodesBufferLengthFilled;
  UINT32                  u32ACConfigNodesBufferLengthTotal;
  UINT32                  u32VMId;
  IxErrnoType             ret;
  ACPI_ACCESSCONTROLNODE  *pAccessControlNode;

  u8TotalVMs                         = 0;
  u32ACConfigNodesBufferLengthFilled = 0;
  ret                                = E_FAILURE;

  if (pSocTable == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_RD pSocTable = NULL");
    return E_INVALID_ARG;
  }

  u32ACConfigNodesBufferLengthTotal = pSocTable->NumACConfigNodes;
  pAccessControlNode                = (ACPI_ACCESSCONTROLNODE *)((UINT8 *)pSocTable + pSocTable->ACConfigNodesOffset);

  for (u32VMId = 0; u32VMId < AC_VM_LAST; u32VMId++) {
    ACEntryContext  AcEntryCtxt = { 0 };

    if (u32VMId == AC_VM_HYP) {
      continue;
    }

    if (u32ACConfigNodesBufferLengthFilled + sizeof (ACPI_ACCESSCONTROLNODE) > u32ACConfigNodesBufferLengthTotal) {
      AcEntryCtxt.u32Max = 0;
    } else {
      AcEntryCtxt.u32Max = (u32ACConfigNodesBufferLengthTotal - u32ACConfigNodesBufferLengthFilled - sizeof (ACPI_ACCESSCONTROLNODE)) / sizeof (ACPI_ACENTRY);
    }

    AcEntryCtxt.pACEntry = (ACPI_ACENTRY *)((UINT8 *)pAccessControlNode + sizeof (ACPI_ACCESSCONTROLNODE));

    if (ACTypeIs ((ACVirtualMachineId)u32VMId, AC_MASTER_XPU)) {
      ret = PopulateSharedXPURegionForVM ((ACVirtualMachineId)u32VMId, &AcEntryCtxt);
    } else {
      ret = PopulatePageTableEntriesIntoAcpiForVM ((ACVirtualMachineId)u32VMId, Acpi_AddACNode, &AcEntryCtxt);
    }

    if (AcEntryCtxt.u32ErrorEntry != 0) {
      HYP_LOGN (HYP_LOG_FATAL, "AddToAcpi_ACConfigNodes_RD():Cannot accomodate entry due to mem constraints in ACPI");
    }

    if (AcEntryCtxt.u32Current != 0) {
      //
      // As in stock, an overflowing node is only logged; it is still
      // written below.
      //
      if (u32ACConfigNodesBufferLengthFilled + sizeof (ACPI_ACCESSCONTROLNODE) > u32ACConfigNodesBufferLengthTotal) {
        HYP_LOGN (
          HYP_LOG_FATAL,
          "Memory constraints crash. Filled(0x%x)+size(0x%x) Total(0x%x) ",
          u32ACConfigNodesBufferLengthFilled,
          sizeof (ACPI_ACCESSCONTROLNODE),
          u32ACConfigNodesBufferLengthTotal
          );
      }

      pAccessControlNode->ACNodeSize          = sizeof (ACPI_ACCESSCONTROLNODE) + AcEntryCtxt.u32Current * sizeof (ACPI_ACENTRY);
      pAccessControlNode->Revision            = ACPI_ACCESSCONTROLNODE_REVISION;
      pAccessControlNode->Reserved0           = 0;
      pAccessControlNode->Reserved2           = 0;
      pAccessControlNode->ACEntriesValidCount = AcEntryCtxt.u32Current;
      pAccessControlNode->Vmid                = (UINT8)u32VMId;
      pAccessControlNode->VmType              = ACTypeIs ((ACVirtualMachineId)u32VMId, AC_MASTER_XPU) ? 1 : 0;
      pAccessControlNode->ACEntriesOffset     = sizeof (ACPI_ACCESSCONTROLNODE);

      u32ACConfigNodesBufferLengthFilled += pAccessControlNode->ACNodeSize;
      pAccessControlNode                  = (ACPI_ACCESSCONTROLNODE *)((UINT8 *)pAccessControlNode + pAccessControlNode->ACNodeSize);
      u8TotalVMs++;
    }
  }

  pSocTable->NumACConfigNodes = u8TotalVMs;

  return ret;
}

/**
  Fill the AC nodes of a Qualcomm SOC data table.

  @return E_SUCCESS, E_NOT_ALLOWED for a non-Qualcomm table, or an error.

  Original: 0x8571a9b4
**/
IxErrnoType
AddToAcpi_ACConfigNodes_SOCD (
  ACPI_SOCDTABLE_SOCD  *pSocD
  )
{
  IxErrnoType  ret;

  HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_SOCD function Entry  pSocD=0x%x ", pSocD);

  if (pSocD == NULL) {
    ret = E_INVALID_ARG;
  } else if (pSocD->VendorId == ACPI_SOCD_VENDOR_ID_QCOM) {
    ret = AddToAcpi_ACConfigNodes_RD (&pSocD->ResourceDescriptors_rd);
  } else {
    ret = E_NOT_ALLOWED;
  }

  HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_SOCD function Exit ret = 0x%x", ret);

  return ret;
}

/**
  Fill the AC nodes of the SOC data in the CSRT.

  @return E_SUCCESS, E_NOT_ALLOWED for a table that is not a CSRT, or an
          error.

  Original: 0x8571aa4c
**/
IxErrnoType
AddToAcpi_ACConfigNodes_CSRT (
  ACPI_SOCD_CSRT_TABLE  *pCSRTTable
  )
{
  IxErrnoType  ret;

  HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_CSRT function Entry  pCSRTTable=0x%x ", pCSRTTable);

  if (pCSRTTable == NULL) {
    ret = E_INVALID_ARG;
  } else if (pCSRTTable->CsrtHeader.Signature == ACPI_CSRT_SIGNATURE) {
    HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_CSRT function SocData offset = 0x%x", __builtin_offsetof (ACPI_SOCD_CSRT_TABLE, SocData));
    ret = AddToAcpi_ACConfigNodes_SOCD (&pCSRTTable->SocData);
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_CSRT Signature Failure 0x%x", pCSRTTable->CsrtHeader.Signature);
    ret = E_NOT_ALLOWED;
  }

  HYP_LOGN (HYP_LOG_ERROR, "AddToAcpi_ACConfigNodes_CSRT function Exit ret = 0x%x", ret);

  return ret;
}
