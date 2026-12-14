/** @file
  Fixed memory layout of the Qhyp image inside the hypervisor carve-out.

  Shared by C and assembly (Asm/QhypEntry.S), so keep it to plain #defines
  outside the __ASSEMBLER__ guard.

  Stock SC8180X hyp.elf (TZ.XF.5.7) layout, all within the 6 MiB carve-out
  0x85700000..0x85D00000 that the image unmaps from HLOS stage 2. The SM8150
  build (TZ.XF.5.2.2) has HYP_RW at 0x85760000 and every region from the
  stacks on 0x4000 lower (stacks 0x858bd000, log 0x858df000, allocator
  0x858e1000..0x85961000):

    0x85710000  Image$$HYP_CODE_1$$Base, entry point (hyp_main)
    0x8575a000  Image$$HYP_RW$$Base (hyp_cpu_boot_state)
    0x858c1000  hyp_stack_top        per-CPU stacks, 8 x 0x2000 (grow down)
    0x858d1000  hyp_stack_bottom / hyp_stack_dynamic_top
                dynamic SMC stacks, 9 x 0x2000, top of stack N is
                hyp_log_area - N * 0x2000 (see hyp_get_dynamic_stack_base)
    0x858e3000  Image$$HYP_RW$$Limit / hyp_stack_dynamic_bottom / hyp_log_area
                DIAG log, 0x2000, mapped non-cacheable, address published
                in shared IMEM at 0x146BFB30
    0x858e5000  Image$$_hyp_buff_alloc$$Base, page allocator, 0x80000
    0x85965000  Image$$_hyp_buff_alloc$$Limit

  Port layout: the PE/COFF image (headers, .text, .rdata, then the writable
  sections) is loaded at QHYP_IMAGE_BASE. A trampoline alone in the page at
  QHYP_ENTRY_ADDR keeps the stock entry address valid: TZ warm-boots CPUs
  into it. The PE image is about as large as the stock HYP_CODE..HYP_ZI span
  (0x1B1000), so it must end below QHYP_STACK_TOP (QHYP_IMAGE_MAX_SIZE).
  The stack/log/allocator regions stay at their stock fixed addresses,
  outside the PE image, so that the
  contiguity hyp relies on (stacks directly below the log area) holds and
  initHypPT's split still works: RX = [QHYP_ENTRY_ADDR, first writable PE
  section), RW = [first writable PE section, QHYP_LOG_AREA).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_LAYOUT_H_
#define QHYP_LAYOUT_H_

#include <Qhyp/QhypSoc.h>

#define QHYP_CARVEOUT_BASE         0x85700000
#define QHYP_CARVEOUT_SIZE         0x00600000

#define QHYP_ENTRY_ADDR            0x85710000
#define QHYP_IMAGE_BASE            0x85711000
#define QHYP_IMAGE_MAX_SIZE        (QHYP_STACK_TOP - QHYP_IMAGE_BASE)

#define QHYP_MAX_CPUS              8
#define QHYP_STACK_SIZE            0x2000
#if QHYP_SDM855
#define QHYP_STACK_TOP     0x858BD000
#define QHYP_STACK_BOTTOM  0x858CD000
#else
#define QHYP_STACK_TOP             0x858C1000
#define QHYP_STACK_BOTTOM          0x858D1000
#endif
#define QHYP_DYN_STACK_COUNT       9
#if QHYP_SDM855
#define QHYP_LOG_AREA  0x858DF000
#else
#define QHYP_LOG_AREA              0x858E3000
#endif
#define QHYP_LOG_AREA_SIZE         0x2000
#if QHYP_SDM855
#define QHYP_BUFF_ALLOC_BASE  0x858E1000
#else
#define QHYP_BUFF_ALLOC_BASE       0x858E5000
#endif
#define QHYP_BUFF_ALLOC_SIZE       0x80000

//
// OEM devcfg.mbn segment, loaded by the boot loader inside the carve-out.
//
#define QHYP_DEVCFG_OEM_BASE       0x85CFD000

#ifndef __ASSEMBLER__

_Static_assert (QHYP_STACK_TOP + QHYP_MAX_CPUS * QHYP_STACK_SIZE == QHYP_STACK_BOTTOM, "per-CPU stacks");
_Static_assert (QHYP_STACK_BOTTOM + QHYP_DYN_STACK_COUNT * QHYP_STACK_SIZE == QHYP_LOG_AREA, "dynamic stacks");
_Static_assert (QHYP_LOG_AREA + QHYP_LOG_AREA_SIZE == QHYP_BUFF_ALLOC_BASE, "log area");
_Static_assert (QHYP_BUFF_ALLOC_BASE + QHYP_BUFF_ALLOC_SIZE <= QHYP_CARVEOUT_BASE + QHYP_CARVEOUT_SIZE, "carve-out");

#endif

#endif
