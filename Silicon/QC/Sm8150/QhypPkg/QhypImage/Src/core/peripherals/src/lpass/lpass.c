/** @file
  QHYP port of core/peripherals/src/lpass/lpass.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8571ec4c
int
lpass_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t   entry;
  ptrdiff_t  MemOffset;
  int        ret;
  int        result;

  entry     = PILSubsys_getELF (subsys)->entry;
  MemOffset = PILSubsys_getMemOffset (subsys);
  if (Clock_SetupProcessor (CLOCK_PROCESSOR_LPASS)) {
    lpass_program_boot_addr (MemOffset + entry);
    ret    = Clock_EnableProcessor (CLOCK_PROCESSOR_LPASS);
    result = 0;
    if (ret) {
      return result;
    }

    hyp_log (3u, "%s ClockEnable failed", "lpass_bring_up");
  } else {
    hyp_log (3u, "%s ClockSetup failed", "lpass_bring_up");
  }

  return 1;
}

// Original: 0x8571ecd0
int
lpass_tear_down (
  PILSubsys  *subsys
  )
{
  int  ret;
  int  result;

  ret    = Clock_ResetProcessor (CLOCK_PROCESSOR_LPASS);
  result = 0;
  if (!ret) {
    hyp_log (3u, "%s ClockReset failed", "lpass_tear_down");
    return 1;
  }

  return result;
}

// Original: 0x8571ed10
int
pil_lpass_mem_assign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  pil_mem_owner_t           MemOwner;
  const ElfFile             *ELF;
  int                       *destVM;
  uint32                    permissions;
  const ElfFile             *ef;
  size_t                    SegmentCount;
  size_t                    ndx;
  uint64_t                  value;
  char                      byteValue;
  uint64_t                  vaddr;
  size_t                    elfFileGetSegmentCount;
  ptrdiff_t                 MemOffset;
  ACVirtualMachineId        *acVirtualMachineId;
  int                       value2;
  size_t                    ndx2;
  ACVirtualMachineId        *src_VM;
  const ACVirtualMachineId  *dest_VM;
  signed int                numSrcVm;
  int                       num_vmids;
  bool                      is_valid_segment;
  bool                      pilIsValidSegment;
  uint64_t                  inputAddr;
  uint64_t                  MemStart;
  uintptr_t                 MemEnd;
  int                       result;
  int                       num_dest_VM;
  signed int                numSrcVm2;
  int                       *srcVM;
  int                       value3;
  int                       value4;
  int64                     value5;
  ElfSegment                seg;
  ACVirtualMachineId        dma_vmids[1];

  MemOwner     = PILSubsys_getMemOwner (me);
  value5       = 0x1600000006LL;
  dma_vmids[0] = AC_VM_ADSP_Q6_ELF;
  value3       = 4;
  value4       = 3;
  ELF          = PILSubsys_getELF (me);
  if (to == PIL_SUBSYS) {
    if (MemOwner) {
      if (MemOwner == PIL_IMAGE) {
        srcVM = &value3;
      } else {
        srcVM = 0;
      }
    } else {
      srcVM = &value4;
    }

    destVM      = (int *)&value5;
    numSrcVm2   = 1;
    num_dest_VM = 2;
  } else if (MemOwner == PIL_SUBSYS) {
    if (to) {
      if (to == PIL_IMAGE) {
        destVM = &value3;
      } else {
        destVM = 0;
      }
    } else {
      destVM = &value4;
    }

    numSrcVm2   = 2;
    num_dest_VM = 1;
    srcVM       = (int *)&value5;
  } else {
    num_dest_VM = 0;
    numSrcVm2   = 0;
    destVM      = 0;
    srcVM       = 0;
  }

  if (to == PIL_IMAGE) {
    permissions = 6;
  } else {
    permissions = 7;
  }

  ef           = PILSubsys_getELF (me);
  SegmentCount = ElfFile_getSegmentCount (ef);
  if (SegmentCount) {
    ndx       = 0;
    value     = 0;
    byteValue = 0;
    do {
      ElfFile_getSegmentInfo (ef, ndx, &seg);
      if (pil_is_valid_segment (&seg)) {
        vaddr = seg.vaddr;
        if ((byteValue & 1) != 0) {
          vaddr = value;
          if (seg.vaddr != value) {
            MemStart = PILSubsys_getMemStart (me);
            MemEnd   = PILSubsys_getMemEnd (me);
            result   = pil_map_memory (
                         (ACVirtualMachineId *)srcVM,
                         numSrcVm2,
                         (const ACVirtualMachineId *)destVM,
                         num_dest_VM,
                         MemStart,
                         MemStart,
                         MemEnd - MemStart,
                         permissions,
                         0
                         );
            if (result) {
              hyp_log (3u, "%s Map subsys region failed", "pil_lpass_mem_assign");
              return 1;
            }

            return result;
          }
        }

        byteValue = 1;
        value     = seg.memsz + vaddr;
      }

      ++ndx;
    } while (SegmentCount > ndx);
  }

  elfFileGetSegmentCount = ElfFile_getSegmentCount (ELF);
  MemOffset              = PILSubsys_getMemOffset (me);
  if (!elfFileGetSegmentCount) {
    return 0;
  }

  if (destVM == (int *)&value5) {
    acVirtualMachineId = dma_vmids;
  } else {
    acVirtualMachineId = (ACVirtualMachineId *)destVM;
  }

  if (destVM == (int *)&value5) {
    value2 = 1;
  } else {
    value2 = num_dest_VM;
  }

  ndx2 = 0;
  if (srcVM == (int *)&value5) {
    src_VM = dma_vmids;
  } else {
    src_VM = (ACVirtualMachineId *)srcVM;
  }

  if (srcVM == (int *)&value5) {
    dest_VM = (const ACVirtualMachineId *)destVM;
  } else {
    dest_VM = acVirtualMachineId;
  }

  if (srcVM == (int *)&value5) {
    numSrcVm = 1;
  } else {
    numSrcVm = numSrcVm2;
  }

  if (srcVM == (int *)&value5) {
    num_vmids = num_dest_VM;
  } else {
    num_vmids = value2;
  }

  while (1) {
    if (ElfFile_getSegmentInfo (ELF, ndx2, &seg)) {
      hyp_log (3u, "%s Segment info failed", "pil_lpass_mem_assign");
      return 1;
    }

    is_valid_segment = pil_is_valid_segment (&seg);
    if (seg.memsz) {
      if (is_valid_segment) {
        break;
      }
    }

LABEL_54:
    if (elfFileGetSegmentCount <= ++ndx2) {
      return 0;
    }
  }

  pilIsValidSegment = pil_is_valid_segment (&seg);
  inputAddr         = seg.paddr + MemOffset;
  if (pilIsValidSegment && ((seg.flags & 0xE00000) == 0x200000)) {
    if ((uint32)pil_map_memory (src_VM, numSrcVm, dest_VM, num_vmids, inputAddr, seg.paddr + MemOffset, seg.memsz, permissions, 0)) {
      hyp_log (3u, "%s Map DMA segment failed", "pil_lpass_mem_assign");
      return 1;
    }

    goto LABEL_54;
  }

  if (!(uint32)pil_map_memory (
                 (ACVirtualMachineId *)srcVM,
                 numSrcVm2,
                 (const ACVirtualMachineId *)destVM,
                 num_dest_VM,
                 inputAddr,
                 seg.paddr + MemOffset,
                 seg.memsz,
                 permissions,
                 0
                 ))
  {
    goto LABEL_54;
  }

  hyp_log (3u, "%s Map segment failed", "pil_lpass_mem_assign");
  return 1;
}
