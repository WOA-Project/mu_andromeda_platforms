/** @file
  QHYP port of core/kernel/mmu/src/cmmu.c (SC8180X hyp.elf, TZ.XF.5.7).

  CPU MMU contexts: the EL2 stage 1 and EL1 stage 2 translation contexts,
  attaching page tables to them and turning translation on and off.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// VTTBR_EL2.VMID: HLOS runs as VMID 3.
//
#define VTTBR_VMID_SHIFT  48

//
// TTBR base address bits [47:1] as written by CMMUAttach.
//
#define TTBR_BADDR_MASK  0xFFFFFFFFFFFFull

//
// TCR/VTCR field values: write-back write-allocate cacheable walks, inner
// shareable, 4 KB granule, start at level 1 (stage 2).
//
#define TCR_IRGN0_WBWA   1u
#define TCR_ORGN0_WBWA   1u
#define TCR_SH0_INNER    3u
#define TCR_TG0_4KB      0u
#define VTCR_SL0_LEVEL1  1u
#define TCR_T0SZ(in_bits)  (64u - (in_bits))

//
// PAR_EL1 fields.
//
#define PAR_F           0x1ull
#define PAR_SH_SHIFT    7
#define PAR_SH_MASK     0x3u
#define PAR_ATTR_SHIFT  56
#define PAR_PA_MASK     0xFFFFFFFFF000ull

//
// Local functions
//
static void
programMMU (
  CMMU_context_t  *pcmmuCtxt
  );

//
// Data
//

/* 0x85775f18 HYP_RW */
uint64_t  hyp_saved_ttbr0_el2;

/* 0x85775f10 HYP_RW */
uint64_t  hyp_saved_tcr_el2;

/* 0x8575ace0 HYP_RW */
static CMMU_context_t  cmmuCtxtEL1S2 = { .stage2Translation = TRUE };

/* 0x858a37a8 HYP_ZI */
static CMMU_context_t  cmmuCtxtEL2;

//
// Code
//

/**
  Context of the MMU translating for a VM: stage 2 for HLOS, the
  hypervisor's own stage 1 for HYP, none for anything else.

  Inlined into CMMUAttach and CMMUSetTranslationStatus in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) CMMU_context_t *
getCMMUCtxt (
  ACVirtualMachineId  vmid
  )
{
  return (vmid == AC_VM_HYP) ? &cmmuCtxtEL2 : ((vmid == AC_VM_HLOS) ? &cmmuCtxtEL1S2 : NULL);
}

/**
  Build the context's TCR (EL2) or VTCR (EL1 stage 2) from the page table
  attributes.

  Inlined into CMMUAttach in stock (no symbol).

  @retval E_INVALID_ARG  Output size has no TCR.PS encoding.
**/
static inline __attribute__ ((always_inline)) IxErrnoType
setTCR (
  CMMU_context_t  *pcmmuCtxt,
  LPAE_PT_attr_t  *pptAttr
  )
{
  unsigned int  ps_val;

  switch (pptAttr->output_bit_size) {
    case 32:
      ps_val = 0;
      break;
    case 36:
      ps_val = 1;
      break;
    case 40:
      ps_val = 2;
      break;
    case 42:
      ps_val = 3;
      break;
    case 44:
      ps_val = 4;
      break;
    case 48:
      ps_val = 5;
      break;
    default:
      return E_INVALID_ARG;
  }

  pcmmuCtxt->tcr.raw = 0;

  if (pcmmuCtxt->stage2Translation) {
    pcmmuCtxt->tcr.EL1S2.T0SZ  = TCR_T0SZ (pptAttr->input_bit_size);
    pcmmuCtxt->tcr.EL1S2.SL0   = VTCR_SL0_LEVEL1;
    pcmmuCtxt->tcr.EL1S2.IRGN0 = TCR_IRGN0_WBWA;
    pcmmuCtxt->tcr.EL1S2.ORGN0 = TCR_ORGN0_WBWA;
    pcmmuCtxt->tcr.EL1S2.SH0   = TCR_SH0_INNER;
    pcmmuCtxt->tcr.EL1S2.TG0   = TCR_TG0_4KB;
    pcmmuCtxt->tcr.EL1S2.PS    = ps_val;
    pcmmuCtxt->tcr.EL1S2.RES1  = 1;
  } else {
    pcmmuCtxt->tcr.EL2.T0SZ   = TCR_T0SZ (pptAttr->input_bit_size);
    pcmmuCtxt->tcr.EL2.IRGN0  = TCR_IRGN0_WBWA;
    pcmmuCtxt->tcr.EL2.ORGN0  = TCR_ORGN0_WBWA;
    pcmmuCtxt->tcr.EL2.SH0    = TCR_SH0_INNER;
    pcmmuCtxt->tcr.EL2.TG0    = TCR_TG0_4KB;
    pcmmuCtxt->tcr.EL2.PS     = ps_val;
    pcmmuCtxt->tcr.EL2.RES1_0 = 1;
    pcmmuCtxt->tcr.EL2.RES1_1 = 1;
  }

  return E_SUCCESS;
}

/**
  Load the context into the MMU: VTTBR/VTCR (stage 2, enabled or disabled)
  or TTBR0_EL2/TCR_EL2 (EL2, enable only). The EL2 values are also saved for
  the warm boot path.

  Original: 0x8571ab64
**/
static void
programMMU (
  CMMU_context_t  *pcmmuCtxt
  )
{
  if (pcmmuCtxt->stage2Translation) {
    if (pcmmuCtxt->enabled) {
      uint64_t  t;

      t               = (uint64_t)pcmmuCtxt->ttbr;
      t              |= (uint64_t)AC_VM_HLOS << VTTBR_VMID_SHIFT;
      pcmmuCtxt->ttbr = (void *)t;
      CMMUEL1Enable (t, pcmmuCtxt->tcr.raw);
    } else {
      CMMUEL1Disable ();
    }
  } else {
    if (pcmmuCtxt->enabled) {
      hyp_saved_ttbr0_el2 = (uint64_t)pcmmuCtxt->ttbr;
      hyp_saved_tcr_el2   = pcmmuCtxt->tcr.raw;
      CMMUEL2Enable (hyp_saved_ttbr0_el2, hyp_saved_tcr_el2);
    }
  }
}

/**
  Turn the context's translation on or off if it changes.

  Inlined into CMMUAttach and CMMUSetTranslationStatus in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
setEnabled (
  CMMU_context_t  *pcmmuCtxt,
  boolean         enabled
  )
{
  if (pcmmuCtxt->enabled != enabled) {
    pcmmuCtxt->enabled = enabled;
    programMMU (pcmmuCtxt);
  }
}

/**
  Program the HLOS stage 2 MMU (disabled until CMMUAttach enables it).

  Original: 0x8571ab44
**/
IxErrnoType
CMMUManagerInit (
  boolean  primaryCpuColdBoot
  )
{
  programMMU (&cmmuCtxtEL1S2);
  return E_SUCCESS;
}

/**
  Attach a VM's page table to its MMU: register the TLB maintenance hooks
  with LPAE, set the translation table base and TCR, then turn translation
  on or off.

  @retval E_NOT_SUPPORTED  The VM has no MMU here.
  @retval E_INVALID_ARG    Unsupported output address size.

  Original: 0x8571abb4
**/
IxErrnoType
CMMUAttach (
  ACVirtualMachineId  vmid,
  boolean             enabled
  )
{
  CMMU_context_t   *pcmmuCtxt;
  LPAE_PT_attr_t   ptAttr;
  IxErrnoType      ret;
  LPAE_MMU_attr_t  ptUserCtxt = { 0 };
  uint64_t         t;

  pcmmuCtxt = getCMMUCtxt (vmid);
  if (pcmmuCtxt == NULL) {
    return E_NOT_SUPPORTED;
  }

  ret = LPAE_GetPTAttr (vmid, &ptAttr);
  if (ret != E_SUCCESS) {
    return ret;
  }

  if (pcmmuCtxt->stage2Translation) {
    ptUserCtxt.post_update = (LPAE_pt_update_t)CMMUTLBIVMALLE1IS;
  } else {
    ptUserCtxt.tlb_inval   = (LPAE_tlb_inval_by_addr_t)CMMUTLBIVAE2;
    ptUserCtxt.post_update = (LPAE_pt_update_t)CMMUTLBIALLE2IS;
  }

  ret = LPAE_RegisterMMU (vmid, &ptUserCtxt);
  if (ret != E_SUCCESS) {
    return ret;
  }

  //
  // As in stock, the new base is ORed into the previous TTBR value.
  //
  t               = (uint64_t)pcmmuCtxt->ttbr;
  t              |= PT_VA2PA ((uint64_t)ptAttr.pt_base) & TTBR_BADDR_MASK;
  pcmmuCtxt->ttbr = (void *)t;

  ret = setTCR (pcmmuCtxt, &ptAttr);
  if (ret != E_SUCCESS) {
    return ret;
  }

  setEnabled (pcmmuCtxt, enabled);

  return E_SUCCESS;
}

/**
  Turn a VM's translation on or off. The hypervisor's own MMU can't be
  turned off.

  @retval E_NOT_SUPPORTED  The VM has no MMU here.
  @retval E_NOT_ALLOWED    Disabling the EL2 MMU.

  Original: 0x8571ad30
**/
IxErrnoType
CMMUSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             enabled
  )
{
  CMMU_context_t  *pcmmuCtxt;

  pcmmuCtxt = getCMMUCtxt (vmid);
  if (pcmmuCtxt == NULL) {
    return E_NOT_SUPPORTED;
  }

  if (!enabled && (pcmmuCtxt == &cmmuCtxtEL2)) {
    return E_NOT_ALLOWED;
  }

  setEnabled (pcmmuCtxt, enabled);

  return E_SUCCESS;
}

/**
  Translate an address with the AT instruction of the VM's regime (stage 1
  EL2 for HYP, stages 1+2 EL1 for HLOS).

  @retval E_NOT_SUPPORTED  The VM has no MMU here.

  Original: 0x8571ada4
**/
IxErrnoType
CMMUGetTranslationResult (
  ACVirtualMachineId   vmid,
  uint64_t             virtAddr,
  boolean              write,
  TranslationResult_t  *pResult
  )
{
  uint64_t  par;

  switch (vmid) {
    case AC_VM_HYP:
      if (write) {
        par = CMMUS1E2W (virtAddr);
      } else {
        par = CMMUS1E2R (virtAddr);
      }

      break;

    case AC_VM_HLOS:
      if (write) {
        par = CMMUS12E1W (virtAddr);
      } else {
        par = CMMUS12E1R (virtAddr);
      }

      break;

    default:
      return E_NOT_SUPPORTED;
  }

  if ((par & PAR_F) != 0) {
    pResult->mapped = FALSE;
  } else {
    pResult->mapped    = TRUE;
    pResult->shareAttr = ((uint32)par >> PAR_SH_SHIFT) & PAR_SH_MASK;
    pResult->memAttr   = (uint8)(par >> PAR_ATTR_SHIFT);
    pResult->phyAddr   = par & PAR_PA_MASK;
  }

  return E_SUCCESS;
}
