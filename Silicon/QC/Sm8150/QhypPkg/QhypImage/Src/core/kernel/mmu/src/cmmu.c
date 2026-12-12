/** @file
  QHYP port of core/kernel/mmu/src/cmmu.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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
static CMMU_context_t  cmmuCtxtEL1S2;
static CMMU_context_t  cmmuCtxtEL2;

/* 0x8575ace0 HYP_RW */
static CMMU_context_t  cmmuCtxtEL1S2 = { .stage2Translation = 1 };

/* 0x85775f10 HYP_RW */
uint64_t  hyp_saved_tcr_el2;

/* 0x85775f18 HYP_RW */
uint64_t  hyp_saved_ttbr0_el2;

/* 0x858a37a8 HYP_ZI */
static CMMU_context_t  cmmuCtxtEL2;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x857434d0 */
// TCR.PS encodings indexed by (output_bit_size - 32) / 2
static const uint32  cmmu_tcr_ps_table[9] = { 0x0, 0x0, 0x10000, 0x0, 0x20000, 0x30000, 0x40000, 0x0, 0x50000 };

//
// Code
//

// Original: 0x8571ab44
IxErrnoType
CMMUManagerInit (
  boolean  primaryCpuColdBoot
  )
{
  programMMU (&cmmuCtxtEL1S2);
  return E_SUCCESS;
}

// Original: 0x8571ab64
void
programMMU (
  CMMU_context_t  *pcmmuCtxt
  )
{
  uint64  ttbr;

  if (pcmmuCtxt->stage2Translation) {
    if (pcmmuCtxt->enabled) {
      ttbr            = (uint64)pcmmuCtxt->ttbr | 0x3000000000000LL;
      pcmmuCtxt->ttbr = (void *)ttbr;
      CMMUEL1Enable (ttbr, pcmmuCtxt->tcr.raw);
    } else {
      CMMUEL1Disable ();
    }
  } else if (pcmmuCtxt->enabled) {
    hyp_saved_ttbr0_el2 = (uint64_t)pcmmuCtxt->ttbr;
    hyp_saved_tcr_el2   = pcmmuCtxt->tcr.raw;
    CMMUEL2Enable (hyp_saved_ttbr0_el2, hyp_saved_tcr_el2);
  }
}

// Original: 0x8571abb4
IxErrnoType
CMMUAttach (
  ACVirtualMachineId  vmid,
  boolean             enabled
  )
{
  CMMU_context_t  *cmmuContext;
  CMMU_context_t  *pcmmuCtxt;
  IxErrnoType     result;
  int             stage2Translation;
  bool            flag;

  void  (*tlbInval)(
    uint64_t,
    void *
    );
  void  (*postUpdate)(
    void *
    );
  uint64           ttbr;
  uint64_t         ptVA2PA;
  uint32_t         value;
  uint32           value2;
  uint64           value3;
  int              value4;
  int              value5;
  int              enabled2;
  LPAE_MMU_attr_t  p_mmu_attr;
  LPAE_PT_attr_t   p_pt_attr;

  cmmuContext = &cmmuCtxtEL1S2;
  if (vmid != AC_VM_HLOS) {
    cmmuContext = 0;
  }

  if (vmid == AC_VM_HYP) {
    pcmmuCtxt = &cmmuCtxtEL2;
  } else {
    pcmmuCtxt = cmmuContext;
  }

  if (!pcmmuCtxt) {
    return E_NOT_SUPPORTED;
  }

  result = LPAE_GetPTAttr (vmid, &p_pt_attr);
  if (result == E_SUCCESS) {
    stage2Translation = pcmmuCtxt->stage2Translation;
    __builtin_memset (&p_mmu_attr.post_update, 0, 24);
    flag                   = stage2Translation == 0;
    tlbInval               = stage2Translation ? 0LL : (void (*)(uint64_t, void *)) CMMUTLBIVAE2;
    postUpdate             = (void (*)(void *))(flag ? CMMUTLBIALLE2IS : CMMUTLBIVMALLE1IS);
    p_mmu_attr.tlb_inval   = tlbInval;
    p_mmu_attr.pre_update  = 0;
    p_mmu_attr.post_update = postUpdate;
    result                 = LPAE_RegisterMMU (vmid, &p_mmu_attr);
    if (result == E_SUCCESS) {
      ttbr             = (uint64)pcmmuCtxt->ttbr;
      ptVA2PA          = PT_VA2PA ((uint64_t)p_pt_attr.pt_base);
      value            = p_pt_attr.output_bit_size - 32;
      pcmmuCtxt->ttbr  = (void *)(ptVA2PA & 0xFFFFFFFFFFFFLL | ttbr);
      HIDWORD (value3) = value;
      LODWORD (value3) = value;
      value2           = value3 >> 1;
      if ((value2 <= 8) && (((0x175u >> (value >> 1)) & 1) != 0)) {
        result = E_SUCCESS;
        value4 = cmmu_tcr_ps_table[(int)value2];
        if (pcmmuCtxt->stage2Translation) {
          value5 = 13632;
        } else {
          value5 = 8402176;
        }

        enabled2           = pcmmuCtxt->enabled;
        pcmmuCtxt->tcr.raw = value4 | -p_pt_attr.input_bit_size & 0x3F | value5 | 0x80000000;
        if (enabled2 != enabled) {
          pcmmuCtxt->enabled = enabled;
          programMMU (pcmmuCtxt);
          return E_SUCCESS;
        }
      } else {
        return E_INVALID_ARG;
      }
    }
  }

  return result;
}

// Original: 0x8571ad30
IxErrnoType
CMMUSetTranslationStatus (
  ACVirtualMachineId  vmid,
  boolean             enabled
  )
{
  CMMU_context_t  *cmmuContext;
  CMMU_context_t  *pcmmuCtxt;

  if (vmid == AC_VM_HLOS) {
    cmmuContext = &cmmuCtxtEL1S2;
  } else {
    cmmuContext = 0;
  }

  if (vmid == AC_VM_HYP) {
    pcmmuCtxt = &cmmuCtxtEL2;
  } else {
    pcmmuCtxt = cmmuContext;
  }

  if (!pcmmuCtxt) {
    return E_NOT_SUPPORTED;
  }

  if (!enabled && (pcmmuCtxt == &cmmuCtxtEL2)) {
    return E_NOT_ALLOWED;
  }

  if (pcmmuCtxt->enabled != enabled) {
    pcmmuCtxt->enabled = enabled;
    programMMU (pcmmuCtxt);
  }

  return E_SUCCESS;
}

// Original: 0x8571ada4
IxErrnoType
CMMUGetTranslationResult (
  ACVirtualMachineId   vmid,
  uint64_t             virtAddr,
  boolean              write,
  TranslationResult_t  *pResult
  )
{
  uint64       par;
  IxErrnoType  ret;

  if (vmid == AC_VM_HLOS) {
    if (write) {
      par = CMMUS12E1W (virtAddr);
    } else {
      par = CMMUS12E1R (virtAddr);
    }
  } else {
    if (vmid != AC_VM_HYP) {
      return E_NOT_SUPPORTED;
    }

    if (write) {
      par = CMMUS1E2W (virtAddr);
    } else {
      par = CMMUS1E2R (virtAddr);
    }
  }

  ret = E_SUCCESS;
  if ((par & 1) != 0) {
    pResult->mapped = 0;
  } else {
    pResult->mapped    = 1;
    pResult->shareAttr = ((uint32)par >> 7) & 3;
    pResult->memAttr   = HIBYTE (par);
    pResult->phyAddr   = par & 0xFFFFFFFFF000LL;
  }

  return ret;
}
