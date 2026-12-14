/** @file
  QHYP port of core/peripherals/src/lpass/lpass.c (SC8180X hyp.elf, TZ.XF.5.7).

  LPASS (ADSP) PIL hooks: processor bring-up/tear-down and the memory
  ownership transfers of the ADSP image.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

/* Segment flags: bits [23:21] give the segment access type, 1 = DMA */
#define PIL_SEG_ACCESS_TYPE_MASK  0xE00000u
#define PIL_SEG_ACCESS_TYPE_DMA   0x200000u

#define PIL_PERM_RW   6u
#define PIL_PERM_RWX  7u

//
// Code
//

/**
  Points the ADSP at the image entry and releases it from reset.

  Original: 0x8571ec4c
**/
int
lpass_bring_up (
  PILSubsys  *subsys
  )
{
  const ElfFile  *ef;
  uint64_t       addr;

  ef   = PILSubsys_getELF (subsys);
  addr = ef->entry + PILSubsys_getMemOffset (subsys);

  if (!Clock_SetupProcessor (CLOCK_PROCESSOR_LPASS)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockSetup failed", "lpass_bring_up");
    return 1;
  }

  lpass_program_boot_addr (addr);

  if (!Clock_EnableProcessor (CLOCK_PROCESSOR_LPASS)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockEnable failed", "lpass_bring_up");
    return 1;
  }

  return 0;
}

/**
  Original: 0x8571ecd0
**/
int
lpass_tear_down (
  PILSubsys  *subsys
  )
{
  if (!Clock_ResetProcessor (CLOCK_PROCESSOR_LPASS)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockReset failed", "lpass_tear_down");
    return 1;
  }

  return 0;
}

/**
  Returns TRUE for a loadable segment marked as DMA.

  Inlined into pil_lpass_mem_assign in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
_Bool
pil_is_dma_segment (
  const ElfSegment  *e
  )
{
  return pil_is_valid_segment (e) && ((e->flags & PIL_SEG_ACCESS_TYPE_MASK) == PIL_SEG_ACCESS_TYPE_DMA);
}

/**
  Returns TRUE when every loadable segment starts where the previous one
  ended (by physical or virtual address).

  Inlined into pil_lpass_mem_assign in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
_Bool
pil_is_contiguous_elf (
  const ElfFile  *ef,
  _Bool          phys_addr
  )
{
  uint64_t  address             = 0;
  size_t    phNum               = ElfFile_getSegmentCount (ef);
  _Bool     first_segment_found = FALSE;

  {
    int  i;

    for (i = 0; i < phNum; i++) {
      ElfSegment  seg;
      uint64_t    compare_address;

      ElfFile_getSegmentInfo (ef, i, &seg);

      if (!pil_is_valid_segment (&seg)) {
        continue;
      }

      compare_address = phys_addr ? seg.paddr : seg.vaddr;
      if (first_segment_found && (compare_address != address)) {
        return FALSE;
      }

      first_segment_found = TRUE;
      address             = compare_address + seg.memsz;
    }
  }

  return TRUE;
}

/**
  Moves the ADSP image memory between its owner and the subsystem.

  A contiguous image is assigned segment by segment (DMA segments only to the
  DMA VM on the subsystem side); otherwise the whole carveout is assigned.

  Original: 0x8571ed10
**/
int
pil_lpass_mem_assign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  ACVirtualMachineId  dma_vmids[1] = { AC_VM_ADSP_Q6_ELF };
  int                 ret;
  pil_mem_owner_t     from;
  ACVirtualMachineId  hlos_vm;
  ACVirtualMachineId  img_vm;
  int                 num_vmids;
  int                 num_dma_vmids;
  unsigned int        permissions;
  int                 num_to_VM;
  int                 num_from_VM;
  const ElfFile       *ef;
  ACVirtualMachineId  *fromVM;
  ACVirtualMachineId  *toVM;
  ACVirtualMachineId  vmids[2] = { AC_VM_ADSP_Q6_ELF, AC_VM_LPASS };

  from          = PILSubsys_getMemOwner (me);
  num_vmids     = 2;
  num_dma_vmids = 1;
  hlos_vm       = AC_VM_HLOS;
  img_vm        = AC_VM_HYP;
  ef            = PILSubsys_getELF (me);

  if (to == PIL_SUBSYS) {
    if (from == PIL_HLOS) {
      fromVM = &hlos_vm;
    } else if (from == PIL_IMAGE) {
      fromVM = &img_vm;
    } else {
      fromVM = NULL;
    }

    num_from_VM = 1;
    toVM        = vmids;
    num_to_VM   = num_vmids;
  } else if (from == PIL_SUBSYS) {
    if (to == PIL_HLOS) {
      toVM = &hlos_vm;
    } else if (to == PIL_IMAGE) {
      toVM = &img_vm;
    } else {
      toVM = NULL;
    }

    num_to_VM   = 1;
    fromVM      = vmids;
    num_from_VM = num_vmids;
  } else {
    fromVM      = NULL;
    toVM        = NULL;
    num_from_VM = 0;
    num_to_VM   = 0;
  }

  permissions = (to == PIL_IMAGE) ? PIL_PERM_RW : PIL_PERM_RWX;

  if (pil_is_contiguous_elf (PILSubsys_getELF (me), FALSE)) {
    size_t     phNum;
    ptrdiff_t  diff;
    int        i;

    phNum = ElfFile_getSegmentCount (ef);
    diff  = PILSubsys_getMemOffset (me);

    for (i = 0; i < phNum; i++) {
      ElfSegment  seg;

      if (ElfFile_getSegmentInfo (ef, i, &seg) != ELFFILE_SUCCESS) {
        HYP_LOGN (HYP_LOG_ERROR, "%s Segment info failed", "pil_lpass_mem_assign");
        return 1;
      }

      if (!pil_is_valid_segment (&seg) || (seg.memsz == 0)) {
        continue;
      }

      if (pil_is_dma_segment (&seg)) {
        const ACVirtualMachineId  *src_VM;
        const ACVirtualMachineId  *dest_VM;
        int                       num_src_VM;
        int                       num_dest_VM;

        //
        // On the subsystem side DMA segments belong to the DMA VM alone.
        //
        if (fromVM == vmids) {
          src_VM      = dma_vmids;
          num_src_VM  = num_dma_vmids;
          dest_VM     = toVM;
          num_dest_VM = num_to_VM;
        } else if (toVM == vmids) {
          src_VM      = fromVM;
          num_src_VM  = num_from_VM;
          dest_VM     = dma_vmids;
          num_dest_VM = num_dma_vmids;
        } else {
          src_VM      = fromVM;
          num_src_VM  = num_from_VM;
          dest_VM     = toVM;
          num_dest_VM = num_to_VM;
        }

        if (pil_map_memory (src_VM, num_src_VM, dest_VM, num_dest_VM, seg.paddr + diff, seg.paddr + diff, seg.memsz, permissions PIL_MAP_NO_VADDR)) {
          hyp_log (HYP_LOG_ERROR, "%s Map DMA segment failed", "pil_lpass_mem_assign");
          return 1;
        }
      } else {
        ret = pil_map_memory (fromVM, num_from_VM, toVM, num_to_VM, seg.paddr + diff, seg.paddr + diff, seg.memsz, permissions PIL_MAP_NO_VADDR);
        if (ret) {
          HYP_LOGN (HYP_LOG_ERROR, "%s Map segment failed", "pil_lpass_mem_assign");
          return 1;
        }
      }
    }
  } else {
    uintptr_t  start;
    uintptr_t  end;

    start = PILSubsys_getMemStart (me);
    end   = PILSubsys_getMemEnd (me);

    ret = pil_map_memory (fromVM, num_from_VM, toVM, num_to_VM, start, start, end - start, permissions PIL_MAP_NO_VADDR);
    if (ret) {
      HYP_LOGN (HYP_LOG_ERROR, "%s Map subsys region failed", "pil_lpass_mem_assign");
      return 1;
    }
  }

  return 0;
}
