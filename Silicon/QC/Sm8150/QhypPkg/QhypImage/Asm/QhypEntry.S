/** @file
  Qhyp EL2 assembly: entry (hyp_main), EL2 vector table, SMC/abort paths,
  TZ communicator, cache/CPU/MMU helpers.

  Generated from SC8180X hyp.elf (TZ.XF.5.7) by re/asm2s.py + re/mkentry.py:
  instruction-for-instruction copy of the stock assembly regions with symbolic
  operands. Port changes:
    - literal pools are re-emitted by the assembler (ldr xN, =sym)
    - stack / DIAG log addresses come from QhypLayout.h
    - hyp_mm_cold_init gets the PE RW base from QhypGetRwBase()
    - vector table 0x800 aligned, entries 0x80 aligned

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypLayout.h>

#if !QHYP_SDM855

  .text
  .p2align 12
  .globl _ModuleEntryPoint
  .globl hyp_main
  .globl setup_sctlr_el2
  .globl hyp_warmboot
  .globl boot_complete
  .globl Invalid_ELF_Class_Info
  .globl EL1_Is_AArch64
  .globl EL1_Is_AArch32
  .globl skip_tvm_enable
  .globl el2_sp_el0_synch
  .globl el2_sp_el2_irq
  .globl low_el_64_smc_call
  .globl no_special_smc64
  .globl allocate_dynamic_stack_smc64
  .globl smc64_non_resume
  .globl skip_dynamic_stack_acquisition_smc64
  .globl hyp_smc64_done
  .globl return_dynamic_stack_smc64
  .globl skip_dynamic_stack_return_smc64
  .globl smc64_retrieve_regs_before_return_857106c0
  .globl fast_path64_done
  .globl smc64_resume
  .globl hyp_smc64_interrupt_func
  .globl low_el_32_smc_call
  .globl no_special_smc32
  .globl allocate_dynamic_stack_smc32
  .globl smc32_non_resume
  .globl skip_dynamic_stack_acquisition_smc32
  .globl hyp_smc32_done
  .globl return_dynamic_stack_smc32
  .globl skip_dynamic_stack_return_smc32
  .globl smc32_retrieve_regs_before_return
  .globl fast_path32_done
  .globl smc32_resume
  .globl hyp_smc32_interrupt_function
  .globl low_el_sync
  .globl handle_instruction_abort
  .globl Is_a_I_Permission_Abort
  .globl Check_I_Abort_Type
  .globl hyp_backup_regs_before_loop
  .globl low_el_s_loop
  .globl handle_data_abort
  .globl Is_a_Translation_Abort
  .globl Is_a_Permission_Abort
  .globl Done_Handling_Fault
  .globl Check_Abort_Type
  .globl handle_tlb_conflict
  .globl check_tlb_abort
  .globl restore_ctx_before_backup_loop
  .globl low_el_32_irq
  .globl hyp_treat_s2_fault_as_nop
  .globl hyp_tvm_handler
  .globl hyp_psci_resume_from_fast_pc
  .globl Clear_EL1_Thumb
  .globl EL1_Is_AArch64_FastPC
  .globl EL1_Is_AArch32_FastPC
  .globl EL1_is_setup_during_FastPC
  .globl hyp_leave_cpuoff
  .globl hyp_setS2fatalflag
  .globl hyp_mutex_init
  .globl hyp_mutex_lock
  .globl hyp_mutex_unlock
  .globl hyp_perform_tlb_inval
  .globl hyp_int_disable_all
  .globl hyp_int_restore
  .globl hyp_tzComm_resume
  .globl hyp_tzComm_interruptible_call
  .globl el2_mmu_enabled_smc
  .globl smc_returned
  .globl hyp_tzComm_non_interruptible_call
  .globl SEQ1n
  .globl SEQ2n
  .globl SEQ3n
  .globl SEQ4n
  .globl SEQ5n
  .globl SEQ6n
  .globl SEQ7n
  .globl SEQ8n
  .globl SEQ9n
  .globl SEQ10n
  .globl SEQ11n
  .globl SEQ12n
  .globl SEQ13n
  .globl SEQ14n
  .globl SEQ15n
  .globl SEQ16n
  .globl el2_mmu_enabled_smc_ni
  .globl smc_returned_ni
  .globl hyp_current_cpu
  .globl hyp_memclear_cached_aligned128bytes
  .globl smc_interrupted_return_to_assembly
  .globl set_elr_el2
  .globl set_hcr_el2
  .globl get_hcr_el2
  .globl get_sctlr_el1
  .globl set_sctlr_el1
  .globl get_spsr_el2
  .globl set_spsr_el2
  .globl hyp_get_cpu_timer_phy_cnt
  .globl cache_d_disable
  .globl iterate_set_way_l2
  .globl iterate_set_way_louis
  .globl iterate_set_way_loc
  .globl iterate_set_way
  .globl clean_dcache_line
  .globl clean_and_inval_dcache_line
  .globl inval_dcache_line
  .globl cache_d_clean_all
  .globl cache_d_inval_all
  .globl cache_d_clean_and_inval_all
  .globl cache_d_clean_and_inval_all_louis
  .globl cache_d_clean_and_inval_l2
  .globl cache_flush_all
  .globl cache_i_inv_to_pou
  .globl cache_enable_branch_prediction
  .globl cache_bp_invalidate_all
  .globl cpu_exp_state_restore
  .globl cpu_exp_unmask
  .globl cpu_exp_mask
  .globl cpu_exp_get_pend_state
  .globl cpu_set_timer_cntfrq
  .globl cpu_timer_enable
  .globl cpu_timer_disable
  .globl cpu_get_timer_phy_cnt
  .globl cpu_set_timer_cmp_val
  .globl write_pmcr
  .globl read_pmcr
  .globl write_pmuserenr
  .globl read_ns_el1_cpsr
  .globl cpu_get_mpidr
  .globl cpu_get_midr
  .globl cpu_get_partnum
  .globl cpu_get_implementer
  .globl cpu_get_logical_cpu_num
  .globl cpu_mpidr_to_logical_cpu_num
  .globl cpu_get_logical_cluster_num
  .globl cpu_get_current_el
  .globl jtag_put_char
  .globl dmb
  .globl dsb
  .globl isb
  .globl sev
  .globl wfe
  .globl pimem_memzi
  .globl EL2_vector_table
  .globl el2_sp_el0_irq_loop
  .globl el2_sp_el0_fiq_loop
  .globl el2_sp_el0_error_loop
  .globl normal_low_el_64_s
  .globl CMMUS1E1R
  .globl CMMUS1E1W
  .globl CMMUS1E2R
  .globl CMMUS1E2W
  .globl CMMUS12E1R
  .globl CMMUS12E1W
  .globl CMMUEL1Enable
  .globl CMMUEL1Disable
  .globl CMMUEL2Enable
  .globl CMMUTLBIIPAS2E1
  .globl CMMUTLBIVAE2
  .globl HEADAGNOSTICTLBIALLE1ISByVMID
  .globl CMMUTLBIALLE2IS
  .globl CMMUTLBIVMALLE1IS
  .globl CMMUTLBIVMALLE1
  .globl CMMUEL1SetVMBit
  .globl hyp_execute_image
  .globl smc64_retrieve_regs_before_return_85758b58
  .globl hyp_el2_execute_image_failed

// EDK2 IMAGE_ENTRY_POINT alias of hyp_main
_ModuleEntryPoint:
hyp_main:
  bl       SEQ1_85710004
SEQ1_85710004:
  bl       SEQ2_85710008
SEQ2_85710008:
  bl       SEQ3_8571000c
SEQ3_8571000c:
  bl       SEQ4_85710010
SEQ4_85710010:
  bl       SEQ5_85710014
SEQ5_85710014:
  bl       SEQ6_85710018
SEQ6_85710018:
  bl       SEQ7_8571001c
SEQ7_8571001c:
  bl       SEQ8_85710020
SEQ8_85710020:
  bl       SEQ9_85710024
SEQ9_85710024:
  bl       SEQ10_85710028
SEQ10_85710028:
  bl       SEQ11_8571002c
SEQ11_8571002c:
  bl       SEQ12_85710030
SEQ12_85710030:
  bl       SEQ13_85710034
SEQ13_85710034:
  bl       SEQ14_85710038
SEQ14_85710038:
  bl       SEQ15_8571003c
SEQ15_8571003c:
  bl       SEQ16_85710040
SEQ16_85710040:
  nop
  ldr x4, =EL2_vector_table
  msr      vbar_el2, x4
  mrs      x3, vmpidr_el2
  and      x4, x3, #0xff00
  and      x3, x3, #0xff
  orr      x3, x3, x4, lsr #8
  ldr x4, =QHYP_STACK_BOTTOM
  mov      x5, #0x2000
  mul      x5, x5, x3
  sub      sp, x4, x5
  sub      sp, sp, #0x10
  mov      x19, x3
  mov      x20, x2
  mov      x21, x0
  mov      x22, x1
  mov      x0, x3
  bl       hyp_set_hlos_in_aarch64
  ldr x4, =0x4080cbb4fff44
  msr      mair_el2, x4
  mov      x5, #0x1000
  orr      x5, x5, #0x80000
  orr      x5, x5, #8
  orr      x5, x5, #2
  adrp     x4, hyp_saved_ttbr0_el2
  ldr      x4, [x4, :lo12:hyp_saved_ttbr0_el2]
  cbz      x4, setup_sctlr_el2
  msr      ttbr0_el2, x4
  adrp     x4, hyp_saved_tcr_el2
  ldr      x4, [x4, :lo12:hyp_saved_tcr_el2]
  msr      tcr_el2, x4
  orr      x5, x5, #4
  orr      x5, x5, #1
setup_sctlr_el2:
  tlbi     alle2
  dsb      sy
  isb
  mov      x0, x19
  bl       hyp_update_warmboot_marker
  msr      sctlr_el2, x5
  isb
  tlbi     alle2
  dsb      sy
  isb
  mov      x0, x3
  bl       hyp_log_warmboot_entry
  mov      x0, #3
  msr      cnthctl_el2, x0
  msr      cntvoff_el2, xzr
  msr      hstr_el2, xzr
  msr      hcr_el2, xzr
  msr      sctlr_el1, xzr
  mov      x0, #0x33ff
  msr      cptr_el2, x0
  mov      x0, #9
  msr      icc_sre_el2, x0
  ldr x4, =hyp_is_init
  ldrb     w5, [x4]
  cbnz     w5, hyp_warmboot
  mov      w5, #1
  strb     w5, [x4]
  ldr x4, =hyp_config_bmsk
  str      x20, [x4]
  bl       hyp_log_init
  ldr x0, =hyp_tzComm_resume
  bl       hyp_tzComm_init
  mov      x0, x19
  bl       hyp_milestone
  cbnz     x20, L_85710164
  bl       hyp_buff_region_init
  // Port: RW base is the first writable PE section (stock: Image$$HYP_RW$$Base)
  bl       QhypGetRwBase
  ldr x1, =QHYP_LOG_AREA
  bl       hyp_mm_cold_init
  bl       hypSharedMemoryBridgeInit
  bl       generate_random_canary
  bl       __init_stack_chk_guard
L_85710164:
  b        boot_complete
hyp_warmboot:
  adrp     x20, hyp_config_bmsk
  ldr      x20, [x20, :lo12:hyp_config_bmsk]
  mov      x0, xzr
  msr      sctlr_el1, x0
  ldr x4, =hyp_cpu_boot_state
  ldrb     w1, [x4, x19]
  mov      x0, x19
  bl       hyp_get_boot_addr
  mov      x21, x0
  mov      x0, x19
  bl       hyp_get_execution_mode
  mov      x22, x0
  mov      x0, x19
  bl       hyp_update_warmboot_marker
  cbnz     x20, boot_complete
  bl       hyp_mm_warm_init
boot_complete:
  msr      elr_el2, x21
  cmp      x22, #1
  b.eq     EL1_Is_AArch32
  cmp      x22, #2
  b.eq     EL1_Is_AArch64
Invalid_ELF_Class_Info:
  b        Invalid_ELF_Class_Info
EL1_Is_AArch64:
  mov      x4, #0x80000000
  mov      x5, #0x85
  b        L_857101e8
EL1_Is_AArch32:
  mrs      x0, sctlr_el1
  orr      x0, x0, #0x20
  msr      sctlr_el1, x0
  mov      x4, xzr
  mov      x5, #0x93
  tst      x21, #1
  b.eq     L_857101e8
  orr      x5, x5, #0x20
L_857101e8:
  orr      x4, x4, #0x80000
  mrs      x6, hcr_el2
  orr      x6, x6, x4
  msr      hcr_el2, x6
  msr      spsr_el2, x5
  msr      hacr_el2, xzr
  ldr x4, =hyp_cpu_boot_state
  mov      w5, #1
  strb     w5, [x4, x19]
  mov      x0, x19
  bl       hyp_log_warmboot_exit
  mrs      x6, mdcr_el2
  mov      x0, #0xfe0
  bic      x6, x6, x0
  msr      mdcr_el2, x6
  ldr x6, =hypxTrapHandler
  ldr      x0, [x6]
  cbz      x0, skip_tvm_enable
  mrs      x6, hcr_el2
  orr      x6, x6, #0x4000000
  msr      hcr_el2, x6
skip_tvm_enable:
  mov      x0, x19
  bl       hyp_update_warmboot_marker
  mov      x0, x19
  bl       hyp_get_boot_context_id
  stp      x1, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x1, x0, [sp], #0x10
  mov      x1, xzr
  mov      x2, xzr
  mov      x3, xzr
  mov      x4, xzr
  mov      x5, xzr
  mov      x6, xzr
  mov      x7, xzr
  mov      x8, xzr
  mov      x9, xzr
  mov      x10, xzr
  mov      x11, xzr
  mov      x12, xzr
  mov      x13, xzr
  mov      x14, xzr
  mov      x15, xzr
  mov      x16, xzr
  mov      x17, xzr
  mov      x18, xzr
  mov      x19, xzr
  mov      x20, xzr
  mov      x21, xzr
  mov      x22, xzr
  mov      x23, xzr
  mov      x24, xzr
  mov      x25, xzr
  mov      x26, xzr
  mov      x27, xzr
  mov      x28, xzr
  mov      x29, xzr
  mov      x30, xzr
  eret
  nop
  nop
el2_sp_el0_synch:
  stp      x29, x30, [sp, #-0x10]!
  stp      x18, x19, [sp, #-0x10]!
  stp      x16, x17, [sp, #-0x10]!
  stp      x14, x15, [sp, #-0x10]!
  stp      x12, x13, [sp, #-0x10]!
  stp      x10, x11, [sp, #-0x10]!
  stp      x8, x9, [sp, #-0x10]!
  stp      x6, x7, [sp, #-0x10]!
  stp      x4, x5, [sp, #-0x10]!
  stp      x2, x3, [sp, #-0x10]!
  stp      x0, x1, [sp, #-0x10]!
  mov      x0, #8
  mrs      x1, elr_el2
  bl       hyp_log_exception
  ldp      x0, x1, [sp], #0x10
  ldp      x2, x3, [sp], #0x10
  ldp      x4, x5, [sp], #0x10
  ldp      x6, x7, [sp], #0x10
  ldp      x8, x9, [sp], #0x10
  ldp      x10, x11, [sp], #0x10
  ldp      x12, x13, [sp], #0x10
  ldp      x14, x15, [sp], #0x10
  ldp      x16, x17, [sp], #0x10
  ldp      x18, x19, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
el2_sp_el2_irq:
  b        hyp_backup_regs_before_loop
low_el_64_smc_call:
  mov      x15, #0x8000
  movk     x15, #0x8000, lsl #16
  cmp      x0, x15
  b.eq     L_8571047c
  b        no_special_smc64
L_8571047c:
  mrs      x15, elr_el2
  add      x15, x15, #4
  msr      elr_el2, x15
  mov      x0, #0
  ldp      x16, x15, [sp], #0x10
  b        fast_path64_done
no_special_smc64:
  ldp      x16, x15, [sp], #0x10
  mov      w0, w0
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_85710540
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  mov      x1, #2
  bl       hyp_smc_log_entry
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85710544
L_85710540:
  ldp      x1, x0, [sp], #0x10
L_85710544:
  sub      sp, sp, #0x70
  stp      x0, x1, [sp]
  stp      x2, x3, [sp, #0x10]
  stp      x4, x5, [sp, #0x20]
  stp      x6, x7, [sp, #0x30]
  sub      sp, sp, #0x70
  stp      x4, x5, [sp]
  stp      x6, x7, [sp, #0x10]
  stp      x8, x9, [sp, #0x20]
  stp      x10, x11, [sp, #0x30]
  stp      x12, x13, [sp, #0x40]
  stp      x14, x15, [sp, #0x50]
  stp      x16, x17, [sp, #0x60]
  sub      sp, sp, #0x70
  stp      x18, x19, [sp]
  stp      x20, x21, [sp, #0x10]
  stp      x22, x23, [sp, #0x20]
  stp      x24, x25, [sp, #0x30]
  stp      x26, x27, [sp, #0x40]
  stp      x28, x29, [sp, #0x50]
  str      x30, [sp, #0x60]
  mov      x21, x0
  mov      x19, sp
  mov      x20, x6
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, x19
  mov      x2, sp
  ldr x3, =hyp_smc64_interrupt_func
  bl       hyp_smc_set_ctx_sp
  mov      x0, x21
  bl       hyp_is_psci_std_call
  cbz      x0, allocate_dynamic_stack_smc64
  sub      sp, sp, #0x20
  b        skip_dynamic_stack_acquisition_smc64
allocate_dynamic_stack_smc64:
  bl       hyp_tzComm_acquire_DataLock
  mov      x0, x21
  mov      x1, x20
  bl       hyp_tzComm_is_resume
  cbnz     x0, smc64_resume
smc64_non_resume:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  ldr x1, =QHYP_LOG_AREA
  mov      x2, x21
  bl       hyp_get_dynamic_stack
  mov      x1, sp
  sub      sp, x0, #0x30
  str      x1, [sp, #0x20]
  bl       hyp_tzComm_release_DataLock
skip_dynamic_stack_acquisition_smc64:
  mov      x1, #0x8000
  movk     x1, #0x8000, lsl #16
  cmp      x1, x21
  b.eq     hyp_smc64_done
  mov      x0, x19
  mov      x1, #2
  mov      x2, sp
  bl       hyp_smc_handler
hyp_smc64_done:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_percore_stack
  mov      x24, x0
  ldp      x20, x21, [sp]
  ldp      x22, x23, [sp, #0x10]
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_is_using_dynamic_stack
  cbnz     x0, return_dynamic_stack_smc64
  add      sp, sp, #0x20
  b        skip_dynamic_stack_return_smc64
return_dynamic_stack_smc64:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, sp
  mov      sp, x24
  ldr x2, =QHYP_LOG_AREA
  bl       hyp_return_dynamic_stack
skip_dynamic_stack_return_smc64:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_sid_from_per_core
  mov      x6, x0
  mov      x0, x20
  mov      x1, x21
  mov      x2, x22
  mov      x3, x23
smc64_retrieve_regs_before_return_857106c0:
  mrs      x8, elr_el2
  mrs      x7, spsr_el2
  tst      x7, #0x10
  b.ne     L_857106d8
  mov      x9, #4
  b        L_857106f0
L_857106d8:
  mrs      x7, esr_el2
  tst      x7, #0x2000000
  b.ne     L_857106ec
  mov      x9, #2
  b        L_857106f0
L_857106ec:
  mov      x9, #4
L_857106f0:
  add      x8, x8, x9
  msr      elr_el2, x8
  add      x18, sp, #0x70
  mov      x30, x6
  ldp      x4, x5, [x18]
  ldp      x6, x7, [x18, #0x10]
  ldp      x8, x9, [x18, #0x20]
  ldp      x10, x11, [x18, #0x30]
  ldp      x12, x13, [x18, #0x40]
  ldp      x14, x15, [x18, #0x50]
  ldp      x16, x17, [x18, #0x60]
  mov      x6, x30
  ldp      x18, x19, [sp]
  ldp      x20, x21, [sp, #0x10]
  ldp      x22, x23, [sp, #0x20]
  ldp      x24, x25, [sp, #0x30]
  ldp      x26, x27, [sp, #0x40]
  ldp      x28, x29, [sp, #0x50]
  ldr      x30, [sp, #0x60]
  add      sp, sp, #0x150
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_857107fc
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  mov      x1, #2
  bl       hyp_smc_log_exit
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, #0
  bl       hyp_smc_set_ctx_sp
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85710800
L_857107fc:
  ldp      x1, x0, [sp], #0x10
L_85710800:
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  isb
fast_path64_done:
  eret
smc64_resume:
  sub      sp, sp, #0x10
  mov      x0, sp
  mov      x1, x20
  bl       hyp_get_int_data
  mov      x23, x0
  ldp      x24, x25, [sp], #0x10
  bl       hyp_tzComm_release_DataLock
  mov      x0, x23
  mov      x1, x24
  blr      x25
hyp_smc64_interrupt_func:
  mov      sp, x1
  mov      x24, x2
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_sid_from_per_core
  mov      x25, x0
  ldp      x0, x1, [x24]
  ldp      x2, x3, [x24, #0x10]
  ldp      x4, x5, [x24, #0x20]
  ldp      x6, x7, [x24, #0x30]
  mov      x0, #1
  mov      x6, x25
  b        smc64_retrieve_regs_before_return_857106c0
low_el_32_smc_call:
  mov      x15, #0x8000
  movk     x15, #0x8000, lsl #16
  cmp      x0, x15
  b.eq     L_85710914
  b        no_special_smc32
L_85710914:
  mrs      x15, elr_el2
  mrs      x16, esr_el2
  tst      x16, #0x2000000
  b.ne     L_8571092c
  add      x15, x15, #2
  b        L_85710930
L_8571092c:
  add      x15, x15, #4
L_85710930:
  msr      elr_el2, x15
  mov      x0, #0
  ldp      x16, x15, [sp], #0x10
  b        fast_path32_done
no_special_smc32:
  ldp      x16, x15, [sp], #0x10
  mov      w0, w0
  mov      w1, w1
  mov      w2, w2
  mov      w3, w3
  mov      w4, w4
  mov      w5, w5
  mov      w6, w6
  mov      w7, w7
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_85710a08
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  mov      x1, #1
  bl       hyp_smc_log_entry
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85710a0c
L_85710a08:
  ldp      x1, x0, [sp], #0x10
L_85710a0c:
  sub      sp, sp, #0x70
  stp      x0, x1, [sp]
  stp      x2, x3, [sp, #0x10]
  stp      x4, x5, [sp, #0x20]
  stp      x6, x7, [sp, #0x30]
  sub      sp, sp, #0x70
  stp      x4, x5, [sp]
  stp      x6, x7, [sp, #0x10]
  stp      x8, x9, [sp, #0x20]
  stp      x10, x11, [sp, #0x30]
  stp      x12, x13, [sp, #0x40]
  stp      x14, x15, [sp, #0x50]
  stp      x16, x17, [sp, #0x60]
  sub      sp, sp, #0x70
  stp      x18, x19, [sp]
  stp      x20, x21, [sp, #0x10]
  stp      x22, x23, [sp, #0x20]
  stp      x24, x25, [sp, #0x30]
  stp      x26, x27, [sp, #0x40]
  stp      x28, x29, [sp, #0x50]
  str      x30, [sp, #0x60]
  mov      x21, x0
  mov      x19, sp
  mov      x20, x6
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, x19
  mov      x2, sp
  ldr x3, =hyp_smc32_interrupt_function
  bl       hyp_smc_set_ctx_sp
  mov      x0, x21
  bl       hyp_is_psci_std_call
  cbz      x0, allocate_dynamic_stack_smc32
  sub      sp, sp, #0x20
  b        skip_dynamic_stack_acquisition_smc32
allocate_dynamic_stack_smc32:
  bl       hyp_tzComm_acquire_DataLock
  mov      x0, x21
  mov      x1, x20
  bl       hyp_tzComm_is_resume
  cbnz     x0, smc32_resume
smc32_non_resume:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  ldr x1, =QHYP_LOG_AREA
  mov      x2, x21
  bl       hyp_get_dynamic_stack
  mov      x1, sp
  sub      sp, x0, #0x30
  str      x1, [sp, #0x20]
  bl       hyp_tzComm_release_DataLock
skip_dynamic_stack_acquisition_smc32:
  mov      x0, x19
  mov      x1, #1
  mov      x2, sp
  bl       hyp_smc_handler
hyp_smc32_done:
  ldp      x20, x21, [sp]
  ldp      x22, x23, [sp, #0x10]
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_percore_stack
  mov      x24, x0
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_is_using_dynamic_stack
  cbnz     x0, return_dynamic_stack_smc32
  add      sp, sp, #0x20
  b        skip_dynamic_stack_return_smc32
return_dynamic_stack_smc32:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, sp
  mov      sp, x24
  ldr x2, =QHYP_LOG_AREA
  bl       hyp_return_dynamic_stack
skip_dynamic_stack_return_smc32:
  mov      x0, x20
  mov      x1, x21
  mov      x2, x22
  mov      x3, x23
  add      x18, sp, #0x70
  ldp      x4, x5, [x18]
  ldp      x6, x7, [x18, #0x10]
  ldp      x8, x9, [x18, #0x20]
  ldp      x10, x11, [x18, #0x30]
  ldp      x12, x13, [x18, #0x40]
  ldp      x14, x15, [x18, #0x50]
  ldp      x16, x17, [x18, #0x60]
smc32_retrieve_regs_before_return:
  mrs      x18, elr_el2
  mrs      x20, spsr_el2
  tst      x20, #0x10
  b.ne     L_85710b98
  mov      x19, #4
  b        L_85710bb0
L_85710b98:
  mrs      x20, esr_el2
  tst      x20, #0x2000000
  b.ne     L_85710bac
  mov      x19, #2
  b        L_85710bb0
L_85710bac:
  mov      x19, #4
L_85710bb0:
  add      x18, x18, x19
  msr      elr_el2, x18
  ldp      x18, x19, [sp]
  ldp      x20, x21, [sp, #0x10]
  ldp      x22, x23, [sp, #0x20]
  ldp      x24, x25, [sp, #0x30]
  ldp      x26, x27, [sp, #0x40]
  ldp      x28, x29, [sp, #0x50]
  ldr      x30, [sp, #0x60]
  add      sp, sp, #0x70
  add      sp, sp, #0xe0
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_85710c98
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  mov      x1, #1
  bl       hyp_smc_log_exit
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, #0
  bl       hyp_smc_set_ctx_sp
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85710c9c
L_85710c98:
  ldp      x1, x0, [sp], #0x10
L_85710c9c:
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  isb
fast_path32_done:
  eret
smc32_resume:
  b        smc64_resume
hyp_smc32_interrupt_function:
  mov      sp, x1
  mov      x24, x2
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_sid_from_per_core
  mov      x25, x0
  ldp      x0, x1, [x24]
  ldp      x2, x3, [x24, #0x10]
  ldp      x4, x5, [x24, #0x20]
  ldp      x6, x7, [x24, #0x30]
  add      x18, sp, #0x70
  ldp      x4, x5, [x18]
  ldp      x6, x7, [x18, #0x10]
  ldp      x8, x9, [x18, #0x20]
  ldp      x10, x11, [x18, #0x30]
  ldp      x12, x13, [x18, #0x40]
  ldp      x14, x15, [x18, #0x50]
  ldp      x16, x17, [x18, #0x60]
  mov      x0, #1
  mov      x1, xzr
  mov      x2, xzr
  mov      x3, xzr
  mov      x6, x25
  b        smc32_retrieve_regs_before_return
low_el_sync:
  cmp      x15, #0x20
  b.eq     handle_instruction_abort
  cmp      x15, #0x24
  b.eq     handle_data_abort
  cmp      x15, #0x18
  b.eq     hyp_tvm_handler
  cmp      x15, #3
  b.eq     hyp_tvm_handler
  ldp      x16, x15, [sp], #0x10
  b        hyp_backup_regs_before_loop
handle_instruction_abort:
  ldp      x16, x15, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mrs      x5, esr_el2
  and      x8, x5, #0x3f
  cmp      x8, #0x30
  b.eq     handle_tlb_conflict
  b        Check_I_Abort_Type
Is_a_I_Permission_Abort:
  mrs      x0, far_el2
  mov      x3, #1
  ldr x5, =hypx_perm_fault_handler
  ldr      x5, [x5]
  cbz      x5, restore_ctx_before_backup_loop
  blr      x5
  cbnz     x0, restore_ctx_before_backup_loop
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  eret
Check_I_Abort_Type:
  cmp      x8, #0xd
  b.eq     Is_a_I_Permission_Abort
  cmp      x8, #0xe
  b.eq     Is_a_I_Permission_Abort
  cmp      x8, #0xf
  b.eq     Is_a_I_Permission_Abort
  b        restore_ctx_before_backup_loop
hyp_backup_regs_before_loop:
  sub      sp, sp, #0x180
  stp      x0, x1, [sp]
  stp      x2, x3, [sp, #0x10]
  stp      x4, x5, [sp, #0x20]
  stp      x6, x7, [sp, #0x30]
  stp      x8, x9, [sp, #0x40]
  stp      x10, x11, [sp, #0x50]
  stp      x12, x13, [sp, #0x60]
  stp      x14, x15, [sp, #0x70]
  stp      x16, x17, [sp, #0x80]
  stp      x18, x19, [sp, #0x90]
  stp      x20, x21, [sp, #0xa0]
  stp      x22, x23, [sp, #0xb0]
  stp      x24, x25, [sp, #0xc0]
  stp      x26, x27, [sp, #0xd0]
  stp      x28, x29, [sp, #0xe0]
  stp      x30, xzr, [sp, #0xf0]
  add      x0, sp, #0x100
  add      sp, sp, #0x180
  mov      x1, #2
  stp      x1, xzr, [x0]
  mov      x1, sp
  mrs      x2, elr_el2
  stp      xzr, xzr, [x0, #0x10]
  stp      x1, x2, [x0, #0x20]
  mrs      x1, spsr_el2
  mrs      x2, sp_el1
  stp      x1, x2, [x0, #0x30]
  mrs      x1, elr_el1
  mrs      x2, spsr_el1
  stp      x1, x2, [x0, #0x40]
  mrs      x1, sp_el0
  mrs      x2, esr_el2
  stp      x1, x2, [x0, #0x50]
  mrs      x1, far_el2
  mrs      x2, hpfar_el2
  stp      x1, x2, [x0, #0x60]
  mrs      x1, hcr_el2
  mrs      x2, hcr_el2
  stp      x1, x2, [x0, #0x70]
  sub      sp, sp, #0x180
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, sp
  bl       hyp_log_lel_s
low_el_s_loop:
  b        low_el_s_loop
handle_data_abort:
  ldp      x16, x15, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mrs      x5, esr_el2
  and      x8, x5, #0x3f
  cmp      x8, #0x30
  b.eq     handle_tlb_conflict
  b        Check_Abort_Type
Is_a_Translation_Abort:
  lsr      x7, x5, #0x18
  and      x7, x7, #1
  cbz      x7, restore_ctx_before_backup_loop
  lsr      x7, x5, #0xa
  and      x7, x7, #1
  cbnz     x7, restore_ctx_before_backup_loop
  mov      x0, sp
  add      x0, x0, #8
  mrs      x1, hpfar_el2
  and      x1, x1, #0xffffffff0
  lsl      x1, x1, #8
  mrs      x6, far_el2
  and      x6, x6, #0xfff
  orr      x1, x1, x6
  lsr      x2, x5, #0x16
  and      x2, x2, #3
  lsr      x3, x5, #0x10
  and      x3, x3, #0x1f
  lsr      x4, x5, #6
  and      x4, x4, #1
  bl       hyp_virtualization
  cbnz     x0, restore_ctx_before_backup_loop
  b        Done_Handling_Fault
Is_a_Permission_Abort:
  lsr      x7, x5, #0xa
  and      x7, x7, #1
  cbnz     x7, restore_ctx_before_backup_loop
  lsr      x4, x5, #6
  and      x4, x4, #1
  cbz      x4, restore_ctx_before_backup_loop
  mrs      x0, far_el2
  lsr      x3, x5, #0x10
  and      x3, x3, #0x1f
  lsl      x3, x3, #3
  mov      x4, sp
  add      x4, x4, #8
  add      x4, x4, x3
  ldr      x1, [x4]
  lsr      x2, x5, #0x16
  and      x2, x2, #3
  mov      x3, #0
  ldr x5, =hypx_perm_fault_handler
  ldr      x5, [x5]
  cbz      x5, restore_ctx_before_backup_loop
  blr      x5
  cbnz     x0, restore_ctx_before_backup_loop
  b        Done_Handling_Fault
Done_Handling_Fault:
  mrs      x8, elr_el2
  mrs      x7, spsr_el2
  tst      x7, #0x10
  b.ne     L_857110a0
  mov      x9, #4
  b        L_857110b8
L_857110a0:
  mrs      x7, esr_el2
  tst      x7, #0x2000000
  b.ne     L_857110b4
  mov      x9, #2
  b        L_857110b8
L_857110b4:
  mov      x9, #4
L_857110b8:
  add      x8, x8, x9
  msr      elr_el2, x8
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  eret
Check_Abort_Type:
  and      x8, x5, #0x3f
  cmp      x8, #4
  b.eq     Is_a_Translation_Abort
  cmp      x8, #5
  b.eq     Is_a_Translation_Abort
  cmp      x8, #6
  b.eq     Is_a_Translation_Abort
  cmp      x8, #7
  b.eq     Is_a_Translation_Abort
  cmp      x8, #0xd
  b.eq     Is_a_Permission_Abort
  cmp      x8, #0xe
  b.eq     Is_a_Permission_Abort
  cmp      x8, #0xf
  b.eq     Is_a_Permission_Abort
  b        restore_ctx_before_backup_loop
handle_tlb_conflict:
  ldr x0, =tlb_conflict_cnt
  ldr      x1, [x0]
  add      x1, x1, #1
  str      x1, [x0]
  tlbi     vmalls12e1is
  dsb      sy
  isb
  tlbi     alle2is
  dsb      sy
  isb
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  eret
check_tlb_abort:
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mrs      x5, esr_el2
  and      x8, x5, #0x3f
  cmp      x8, #0x30
  b.eq     handle_tlb_conflict
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        hyp_backup_regs_before_loop
restore_ctx_before_backup_loop:
  ldr x15, =hyp_s2_fatal_flag
  ldrb     w16, [x15]
  cbnz     w16, hyp_treat_s2_fault_as_nop
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        hyp_backup_regs_before_loop
low_el_32_irq:
  b        hyp_backup_regs_before_loop
Unreachable:
  b        Unreachable
hyp_treat_s2_fault_as_nop:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mrs      x1, esr_el2
  mrs      x2, far_el2
  mrs      x3, hpfar_el2
  mrs      x4, ifsr32_el2
  mrs      x5, mair_el2
  mrs      x6, vttbr_el2
  mrs      x7, hcr_el2
  bl       increment_s2_fault
  mrs      x8, elr_el2
  mrs      x7, spsr_el2
  tst      x7, #0x10
  b.ne     L_85711314
  mov      x9, #4
  b        L_8571132c
L_85711314:
  mrs      x7, esr_el2
  tst      x7, #0x2000000
  b.ne     L_85711328
  mov      x9, #2
  b        L_8571132c
L_85711328:
  mov      x9, #4
L_8571132c:
  add      x8, x8, x9
  msr      elr_el2, x8
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  eret
hyp_tvm_handler:
  ldp      x16, x15, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mrs      x0, esr_el2
  lsr      x0, x0, #5
  and      x0, x0, #0x1f
  lsl      x0, x0, #3
  mov      x2, sp
  add      x2, x2, #8
  ldr      x0, [x2, x0]
  ldr x2, =hypxTrapHandler
  ldr      x1, [x2]
  blr      x1
  mrs      x8, elr_el2
  mrs      x7, spsr_el2
  tst      x7, #0x10
  b.ne     L_85711414
  mov      x9, #4
  b        L_8571142c
L_85711414:
  mrs      x7, esr_el2
  tst      x7, #0x2000000
  b.ne     L_85711428
  mov      x9, #2
  b        L_8571142c
L_85711428:
  mov      x9, #4
L_8571142c:
  add      x8, x8, x9
  msr      elr_el2, x8
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  eret
hyp_psci_resume_from_fast_pc:
  mov      x20, x0
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x19, x0
  ldr x4, =QHYP_STACK_BOTTOM
  mov      x5, #0x2000
  mul      x5, x5, x19
  sub      sp, x4, x5
  sub      sp, sp, #0x10
  ldr x0, =hyp_cpu_boot_state
  ldrb     w1, [x0, x19]
  mov      x0, x19
  bl       hyp_get_boot_addr
  msr      elr_el2, x0
  mrs      x5, spsr_el2
  and      x0, x0, #1
  cbz      x0, Clear_EL1_Thumb
  orr      x5, x5, #0x20
  b        L_857114ec
Clear_EL1_Thumb:
  mov      x6, #0x20
  bic      x5, x5, x6
L_857114ec:
  msr      spsr_el2, x5
  bl       hyp_get_execution_mode
  cmp      x0, #1
  b.eq     EL1_Is_AArch32_FastPC
EL1_Is_AArch64_FastPC:
  mrs      x6, hcr_el2
  mov      x5, #0x80000000
  orr      x6, x6, x5
  msr      hcr_el2, x6
  mrs      x6, spsr_el2
  mov      x5, #0x1f
  bic      x6, x6, x5
  mov      x5, #0x85
  orr      x6, x6, x5
  msr      spsr_el2, x6
  b        EL1_is_setup_during_FastPC
EL1_Is_AArch32_FastPC:
  mrs      x6, hcr_el2
  mov      x5, #0x80000000
  bic      x6, x6, x5
  msr      hcr_el2, x6
  mrs      x6, spsr_el2
  mov      x5, #0x1f
  bic      x6, x6, x5
  mov      x5, #0x93
  orr      x6, x6, x5
  msr      spsr_el2, x6
EL1_is_setup_during_FastPC:
  mov      x0, x19
  bl       hyp_get_boot_context_id
  stp      x1, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #0
  mov      x7, #0
  smc      #0
  isb
  ldp      x1, x0, [sp], #0x10
  mov      x1, xzr
  mov      x2, xzr
  mov      x3, xzr
  mov      x4, xzr
  mov      x5, xzr
  mov      x6, xzr
  mov      x7, xzr
  mov      x8, xzr
  mov      x9, xzr
  mov      x10, xzr
  mov      x11, xzr
  mov      x12, xzr
  mov      x13, xzr
  mov      x14, xzr
  mov      x15, xzr
  mov      x16, xzr
  mov      x17, xzr
  mov      x18, xzr
  mov      x19, xzr
  mov      x20, xzr
  mov      x21, xzr
  mov      x22, xzr
  mov      x23, xzr
  mov      x24, xzr
  mov      x25, xzr
  mov      x26, xzr
  mov      x27, xzr
  mov      x28, xzr
  mov      x29, xzr
  mov      x30, xzr
  eret
hyp_leave_cpuoff:
  mrs      x2, sctlr_el2
  and      x2, x2, #1
  cbz      x2, hyp_main
  msr      sctlr_el1, xzr
  b        hyp_psci_resume_from_fast_pc
hyp_setS2fatalflag:
  ldr x1, =hyp_s2_fatal_flag
  strb     w0, [x1]
  ret
  nop
  nop
  nop
  nop
  nop
  nop
hyp_mutex_init:
  dmb      sy
  mov      w1, #0
  str      w1, [x0]
  mov      x0, #0
  dmb      sy
  ret
hyp_mutex_lock:
  mov      w1, #1
  prfm     pstl1keep, [x0]
Lock:
  ldaxr    w2, [x0]
  cbnz     w2, Lock
  stxr     w2, w1, [x0]
  cbnz     w2, Lock
  dmb      sy
  ret
hyp_mutex_unlock:
  dmb      sy
  stlr     wzr, [x0]
  dmb      sy
  ret
hyp_perform_tlb_inval:
  tlbi     vmalls12e1is
  dsb      sy
  isb
  tlbi     alle2is
  dsb      sy
  isb
  ret
hyp_int_disable_all:
  mrs      x1, spsr_el2
  and      x0, x1, #0x1c0
  orr      x1, x1, #0x1c0
  msr      spsr_el2, x1
  ret
hyp_int_restore:
  and      x0, x0, #0x1c0
  mrs      x1, spsr_el2
  mov      x2, #0x1c0
  bic      x1, x1, x2
  orr      x1, x1, x0
  msr      spsr_el2, x1
  ret
hyp_tzComm_resume:
  mov      sp, x1
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_857117b8
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  bl       hyp_smc_log_interruptible_smc_resume
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_857117bc
L_857117b8:
  ldp      x1, x0, [sp], #0x10
L_857117bc:
  ldp      x30, x29, [sp], #0x10
  ldp      x29, x28, [sp], #0x10
  ldp      x27, x26, [sp], #0x10
  ldp      x25, x24, [sp], #0x10
  ldp      x23, x22, [sp], #0x10
  ldp      x21, x20, [sp], #0x10
  ldp      x19, x18, [sp], #0x10
  ldp      xzr, x9, [sp], #0x10
  ldp      x8, x7, [sp], #0x10
  b        L_857117ec
hyp_tzComm_interruptible_call:
  mov      x8, x1
  mov      x9, x0
L_857117ec:
  ldp      x2, x3, [x0, #0x10]
  ldp      x4, x5, [x0, #0x20]
  ldp      x6, x7, [x0, #0x30]
  ldp      x0, x1, [x0]
  mov      x10, x0
  stp      x8, x7, [sp, #-0x10]!
  stp      xzr, x9, [sp, #-0x10]!
  ldr      w0, [x10]
  ldr      w7, [x10, #4]
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_857118b0
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  bl       hyp_smc_log_interruptible_smc_entry
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_857118b4
L_857118b0:
  ldp      x1, x0, [sp], #0x10
L_857118b4:
  stp      x1, x0, [sp, #-0x10]!
  mrs      x0, sctlr_el2
  and      x0, x0, #1
  cbnz     x0, el2_mmu_enabled_smc
  ldp      x1, x0, [sp], #0x10
  stp      xzr, x30, [sp, #-0x10]!
  smc      #0
  bl       SEQ1_857118d4
SEQ1_857118d4:
  bl       SEQ2_857118d8
SEQ2_857118d8:
  bl       SEQ3_857118dc
SEQ3_857118dc:
  bl       SEQ4_857118e0
SEQ4_857118e0:
  bl       SEQ5_857118e4
SEQ5_857118e4:
  bl       SEQ6_857118e8
SEQ6_857118e8:
  bl       SEQ7_857118ec
SEQ7_857118ec:
  bl       SEQ8_857118f0
SEQ8_857118f0:
  bl       SEQ9_857118f4
SEQ9_857118f4:
  bl       SEQ10_857118f8
SEQ10_857118f8:
  bl       SEQ11_857118fc
SEQ11_857118fc:
  bl       SEQ12_85711900
SEQ12_85711900:
  bl       SEQ13_85711904
SEQ13_85711904:
  bl       SEQ14_85711908
SEQ14_85711908:
  bl       SEQ15_8571190c
SEQ15_8571190c:
  bl       SEQ16_85711910
SEQ16_85711910:
  nop
  ldp      xzr, x30, [sp], #0x10
  b        smc_returned
el2_mmu_enabled_smc:
  ldp      x1, x0, [sp], #0x10
  smc      #0
smc_returned:
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_857119c4
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  bl       hyp_smc_log_interruptible_smc_exit
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_857119c8
L_857119c4:
  ldp      x1, x0, [sp], #0x10
L_857119c8:
  ldp      xzr, x9, [sp], #0x10
  ldp      x8, x7, [sp], #0x10
  cmp      x0, #1
  b.eq     L_857119e8
  cbz      x7, L_857119e4
  stp      x1, x2, [x7]
  str      x3, [x7, #0x10]
L_857119e4:
  ret
L_857119e8:
  stp      x8, x7, [sp, #-0x10]!
  stp      xzr, x9, [sp, #-0x10]!
  str      x6, [x9, #0x30]
  stp      x19, x18, [sp, #-0x10]!
  stp      x21, x20, [sp, #-0x10]!
  stp      x23, x22, [sp, #-0x10]!
  stp      x25, x24, [sp, #-0x10]!
  stp      x27, x26, [sp, #-0x10]!
  stp      x29, x28, [sp, #-0x10]!
  stp      x30, x29, [sp, #-0x10]!
  mov      x9, sp
  str      x9, [x8]
  b        L_857119e4
hyp_tzComm_non_interruptible_call:
  stp      x6, x7, [sp, #-0x10]!
  mov      x10, x0
  ldr      w0, [x10]
  ldr      w7, [x10, #4]
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_85711acc
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  bl       hyp_smc_log_non_interruptible_smc_entry
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85711ad0
L_85711acc:
  ldp      x1, x0, [sp], #0x10
L_85711ad0:
  stp      x1, x0, [sp, #-0x10]!
  mrs      x0, sctlr_el2
  and      x0, x0, #1
  cbnz     x0, el2_mmu_enabled_smc_ni
  ldp      x1, x0, [sp], #0x10
  stp      xzr, x30, [sp, #-0x10]!
  smc      #0
  bl       SEQ1n
SEQ1n:
  bl       SEQ2n
SEQ2n:
  bl       SEQ3n
SEQ3n:
  bl       SEQ4n
SEQ4n:
  bl       SEQ5n
SEQ5n:
  bl       SEQ6n
SEQ6n:
  bl       SEQ7n
SEQ7n:
  bl       SEQ8n
SEQ8n:
  bl       SEQ9n
SEQ9n:
  bl       SEQ10n
SEQ10n:
  bl       SEQ11n
SEQ11n:
  bl       SEQ12n
SEQ12n:
  bl       SEQ13n
SEQ13n:
  bl       SEQ14n
SEQ14n:
  bl       SEQ15n
SEQ15n:
  bl       SEQ16n
SEQ16n:
  nop
  ldp      xzr, x30, [sp], #0x10
  b        smc_returned_ni
el2_mmu_enabled_smc_ni:
  ldp      x1, x0, [sp], #0x10
  smc      #0
smc_returned_ni:
  stp      x1, x0, [sp, #-0x10]!
  ldr x0, =hyp_enable_smc_log
  ldrb     w1, [x0]
  cbz      x1, L_85711be0
  ldp      x1, x0, [sp], #0x10
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, sp
  bl       hyp_smc_log_non_interruptible_smc_exit
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  b        L_85711be4
L_85711be0:
  ldp      x1, x0, [sp], #0x10
L_85711be4:
  ldp      x6, x7, [sp], #0x10
  cbz      x7, L_85711bf4
  stp      x1, x2, [x7]
  str      x3, [x7, #0x10]
L_85711bf4:
  ret
hyp_current_cpu:
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  ret
hyp_memclear_cached_aligned128bytes:
  add      x2, x0, #0x40
clearloop:
  dc       zva, x0
  dc       zva, x2
  add      x0, x0, #0x80
  add      x2, x2, #0x80
  sub      x1, x1, #0x80
  cbnz     x1, clearloop
  dsb      sy
  isb
  ret
smc_interrupted_return_to_assembly:
  blr      x0
set_elr_el2:
  msr      elr_el2, x0
  ret
set_hcr_el2:
  msr      hcr_el2, x0
  ret
get_hcr_el2:
  mrs      x0, hcr_el2
  ret
get_sctlr_el1:
  mrs      x0, sctlr_el1
  ret
set_sctlr_el1:
  msr      sctlr_el1, x0
  ret
get_spsr_el2:
  mrs      x0, spsr_el2
  ret
set_spsr_el2:
  msr      spsr_el2, x0
  ret
hyp_get_cpu_timer_phy_cnt:
  mrs      x0, cntpct_el0
  ret
cache_d_disable:
  mrs      x2, currentel
  and      x2, x2, #0xe
  cmp      x2, #0xc
  b.ne     L_85711cac
  isb
  mrs      x0, sctlr_el3
  mov      x1, #4
  bic      x0, x0, x1
  msr      sctlr_el3, x0
  isb
  b        L_85711ccc
L_85711cac:
  cmp      x2, #4
  b.ne     L_85711ccc
  isb
  mrs      x0, sctlr_el1
  mov      x1, #4
  bic      x0, x0, x1
  msr      sctlr_el1, x0
  isb
L_85711ccc:
  ret
iterate_set_way_l2:
  mrs      x1, clidr_el1
  mov      x2, #4
  b        iterate_set_way
iterate_set_way_louis:
  mrs      x1, clidr_el1
  mov      x2, #0xe00000
  ands     x2, x2, x1
  b.eq     L_85711cf4
  lsr      x2, x2, #0x14
  b        iterate_set_way
L_85711cf4:
  ret
iterate_set_way_loc:
  mrs      x1, clidr_el1
  mov      x2, #0x7000000
  ands     x2, x2, x1
  b.eq     L_85711d10
  lsr      x2, x2, #0x17
  b        iterate_set_way
L_85711d10:
  ret
iterate_set_way:
  dsb      sy
  mov      x6, x0
  mov      x12, x30
  mov      x10, #0
L_85711d24:
  add      x8, x10, x10, lsr #1
  lsr      x3, x1, x8
  and      x3, x3, #7
  cmp      x3, #2
  b.lt     L_85711dac
  msr      csselr_el1, x10
  isb
  mrs      x3, ccsidr_el1
  and      x8, x3, #7
  add      x8, x8, #4
  ubfx     x4, x3, #3, #0xa
  clz      w5, w4
  ubfx     x7, x3, #0xd, #0xf
L_85711d58:
  mov      x9, x4
L_85711d5c:
  lsl      x0, x9, x5
  orr      x0, x0, x10
  lsl      x3, x7, x8
  orr      x0, x0, x3
  cmp      x6, #0
  b.ne     L_85711d78
  bl       clean_dcache_line
L_85711d78:
  cmp      x6, #1
  b.ne     L_85711d84
  bl       inval_dcache_line
L_85711d84:
  cmp      x6, #2
  b.ne     L_85711d90
  bl       clean_and_inval_dcache_line
L_85711d90:
  cmp      x6, #3
  b.ne     L_85711d9c
  bl       clean_and_inval_dcache_line
L_85711d9c:
  subs     x9, x9, #1
  b.ge     L_85711d5c
  subs     x7, x7, #1
  b.ge     L_85711d58
L_85711dac:
  add      x10, x10, #2
  cmp      x2, x10
  dsb      sy
  b.gt     L_85711d24
  mov      x10, #0
  msr      csselr_el1, x10
  isb
  mov      x30, x12
  ret
clean_dcache_line:
  dc       csw, x0
  ret
clean_and_inval_dcache_line:
  dc       cisw, x0
  ret
inval_dcache_line:
  dc       isw, x0
  ret
cache_d_clean_all:
  mov      x0, #0
  b        iterate_set_way_loc
cache_d_inval_all:
  mov      x0, #1
  b        iterate_set_way_loc
cache_d_clean_and_inval_all:
  mov      x0, #2
  b        iterate_set_way_loc
cache_d_clean_and_inval_all_louis:
  mov      x0, #3
  b        iterate_set_way_louis
cache_d_clean_and_inval_l2:
  mov      x0, #3
  b        iterate_set_way_l2
cache_flush_all:
  stp      x30, x29, [sp, #-0x10]!
  bl       cache_d_clean_and_inval_all
  ic       iallu
  dsb      sy
  isb
  ldp      x30, x29, [sp], #0x10
  ret
cache_i_inv_to_pou:
  ic       iallu
  dsb      sy
  isb
  ret
cache_enable_branch_prediction:
  ret
cache_bp_invalidate_all:
  ret
  nop
cpu_exp_state_restore:
  mov      x2, #0x1c0
  and      x0, x0, x2
  mrs      x1, daif
  bic      x1, x1, x2
  orr      x1, x1, x0
  msr      daif, x1
  isb
  ret
cpu_exp_unmask:
  mov      x2, #0x1c0
  and      x3, x0, x2
  mrs      x1, daif
  and      x0, x1, x2
  bic      x1, x1, x3
  msr      daif, x1
  isb
  ret
cpu_exp_mask:
  mov      x2, #0x1c0
  and      x3, x0, x2
  mrs      x1, daif
  and      x0, x1, x2
  orr      x1, x1, x3
  msr      daif, x1
  isb
  ret
cpu_exp_get_pend_state:
  mrs      x0, isr_el1
  ret
cpu_set_timer_cntfrq:
  msr      cntfrq_el0, x0
  ret
cpu_timer_enable:
  mov      x0, #1
  msr      cntps_ctl_el1, x0
  ret
cpu_timer_disable:
  mov      x0, xzr
  msr      cntps_ctl_el1, x0
  ret
cpu_get_timer_phy_cnt:
  mrs      x0, cntpct_el0
  ret
cpu_set_timer_cmp_val:
  msr      cntps_cval_el1, x0
  ret
write_pmcr:
  msr      pmcr_el0, x0
  ret
read_pmcr:
  mrs      x0, pmcr_el0
  ret
write_pmuserenr:
  msr      pmuserenr_el0, x0
  ret
read_ns_el1_cpsr:
  mrs      x0, spsr_el2
  ret
cpu_get_mpidr:
  mrs      x0, mpidr_el1
  ret
cpu_get_midr:
  mrs      x0, midr_el1
  ret
cpu_get_partnum:
  mrs      x0, midr_el1
  ubfx     w0, w0, #4, #0xc
  ret
cpu_get_implementer:
  mrs      x0, midr_el1
  lsr      w0, w0, #0x18
  ret
cpu_get_logical_cpu_num:
  mrs      x0, mpidr_el1
  and      x1, x0, #0x1000000
  cbnz     x1, L_85711f40
  ubfx     x1, x0, #0, #8
  ubfx     x0, x0, #8, #8
  b        L_85711f48
L_85711f40:
  ubfx     x1, x0, #8, #8
  ubfx     x0, x0, #0x10, #8
L_85711f48:
  add      x0, x1, x0
  ret
cpu_mpidr_to_logical_cpu_num:
  and      x1, x0, #0x1000000
  cbnz     x1, L_85711f64
  ubfx     x1, x0, #0, #8
  ubfx     x0, x0, #8, #8
  b        L_85711f6c
L_85711f64:
  ubfx     x1, x0, #8, #8
  ubfx     x0, x0, #0x10, #8
L_85711f6c:
  add      x0, x1, x0
  ret
cpu_get_logical_cluster_num:
  mrs      x0, mpidr_el1
  and      x1, x0, #0x1000000
  cbnz     x1, L_85711f88
  ubfx     x0, x0, #8, #8
  b        L_85711f8c
L_85711f88:
  ubfx     x0, x0, #0x10, #8
L_85711f8c:
  ret
cpu_get_current_el:
  mrs      x0, currentel
  and      x0, x0, #0xe
  ret
jtag_put_char:
  mov      x4, #0
L_85711fa0:
  cmp      x1, #0
  b.eq     L_85711fc0
  sub      x1, x1, #1
  mrs      x2, mdscr_el1
  and      x2, x2, #0x20000000
  cbnz     x2, L_85711fa0
  msr      dbgdtrtx_el0, x0
  b        L_85711fc4
L_85711fc0:
  mov      x4, #-1
L_85711fc4:
  mov      x0, x4
  ret
dmb:
  dmb      sy
  ret
dsb:
  dsb      sy
  ret
isb:
  isb
  ret
sev:
  sev
  ret
wfe:
  wfe
  ret
pimem_memzi:
  mrs      x4, daif
  msr      daifset, #3
  add      x2, x0, #0x40
  mov      x3, xzr
  lsr      x1, x1, #7
loop:
  dc       zva, x0
  dc       zva, x2
  add      x3, x3, #1
  add      x0, x0, #0x80
  add      x2, x2, #0x80
  cmp      x3, x1
  b.ne     loop
  msr      daif, x4
  dsb      sy
  isb
  nop
  nop
  nop
  nop
  nop
  ret
  .balign 0x800
  .balign 0x80
EL2_vector_table:
  b        el2_sp_el0_synch
  nop
  nop
  nop
  nop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #9
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
el2_sp_el0_irq_loop:
  b        el2_sp_el0_irq_loop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0xa
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
el2_sp_el0_fiq_loop:
  b        el2_sp_el0_fiq_loop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0xb
  mrs      x1, elr_el2
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
el2_sp_el0_error_loop:
  b        el2_sp_el0_error_loop
  nop
  nop
  .balign 0x80
  b        check_tlb_abort
  nop
  nop
  nop
  nop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0xd
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0xe
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x1, x0, [sp, #-0x10]!
  mov      x0, #0xf
  mrs      x1, esr_el2
  bl       hyp_log_exception
  ldp      x1, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  .balign 0x80
normal_low_el_64_s:
  stp      x16, x15, [sp, #-0x10]!
  mrs      x15, sctlr_el2
  and      x16, x15, #0xfffffffffffffffe
  msr      sctlr_el2, x16
  isb
  msr      sctlr_el2, x15
  isb
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #1
  mov      x7, #0
  smc      #0
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  .balign 0x80
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  isb
  mrs      x15, esr_el2
  lsr      x15, x15, #0x1a
  cmp      x15, #0x17
  b.eq     low_el_64_smc_call
  b        low_el_sync
  nop
  nop
  nop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x11
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x12
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x13
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        el2_sp_el2_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x16, x15, [sp, #-0x10]!
  mrs      x15, sctlr_el2
  and      x16, x15, #0xfffffffffffffffe
  msr      sctlr_el2, x16
  isb
  msr      sctlr_el2, x15
  isb
  stp      x29, x30, [sp, #-0x10]!
  stp      x27, x28, [sp, #-0x10]!
  stp      x25, x26, [sp, #-0x10]!
  stp      x23, x24, [sp, #-0x10]!
  stp      x21, x22, [sp, #-0x10]!
  stp      x19, x20, [sp, #-0x10]!
  stp      x17, x18, [sp, #-0x10]!
  stp      x15, x16, [sp, #-0x10]!
  stp      x13, x14, [sp, #-0x10]!
  stp      x11, x12, [sp, #-0x10]!
  stp      x9, x10, [sp, #-0x10]!
  stp      x7, x8, [sp, #-0x10]!
  stp      x5, x6, [sp, #-0x10]!
  stp      x3, x4, [sp, #-0x10]!
  stp      x1, x2, [sp, #-0x10]!
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x7fff
  movk     x0, #0x8000, lsl #16
  mov      x1, #1
  mov      x7, #0
  smc      #0
  ldp      x30, x0, [sp], #0x10
  ldp      x1, x2, [sp], #0x10
  ldp      x3, x4, [sp], #0x10
  ldp      x5, x6, [sp], #0x10
  .balign 0x80
  ldp      x7, x8, [sp], #0x10
  ldp      x9, x10, [sp], #0x10
  ldp      x11, x12, [sp], #0x10
  ldp      x13, x14, [sp], #0x10
  ldp      x15, x16, [sp], #0x10
  ldp      x17, x18, [sp], #0x10
  ldp      x19, x20, [sp], #0x10
  ldp      x21, x22, [sp], #0x10
  ldp      x23, x24, [sp], #0x10
  ldp      x25, x26, [sp], #0x10
  ldp      x27, x28, [sp], #0x10
  ldp      x29, x30, [sp], #0x10
  isb
  mrs      x15, esr_el2
  lsr      x15, x15, #0x1a
  cmp      x15, #0x13
  b.eq     low_el_32_smc_call
  b        low_el_sync
  nop
  nop
  nop
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x15
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        low_el_32_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x16
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        low_el_32_irq
  nop
  nop
  nop
  .balign 0x80
  stp      x30, x0, [sp, #-0x10]!
  mov      x0, #0x17
  bl       hyp_log_exception
  ldp      x30, x0, [sp], #0x10
  b        low_el_32_irq
  nop
  nop
  nop
CMMUS1E1R:
  at       s1e1r, x0
  mrs      x0, par_el1
  ret
CMMUS1E1W:
  at       s1e1w, x0
  mrs      x0, par_el1
  ret
CMMUS1E2R:
  at       s1e2r, x0
  mrs      x0, par_el1
  ret
CMMUS1E2W:
  at       s1e2w, x0
  mrs      x0, par_el1
  ret
CMMUS12E1R:
  at       s12e1r, x0
  mrs      x0, par_el1
  ret
CMMUS12E1W:
  at       s12e1w, x0
  mrs      x0, par_el1
  ret
CMMUEL1Enable:
  msr      vttbr_el2, x0
  msr      vtcr_el2, x1
  tlbi     alle1
  dsb      sy
  isb
  mrs      x0, hcr_el2
  orr      x0, x0, #1
  orr      x0, x0, #4
  msr      hcr_el2, x0
  tlbi     alle1
  dsb      sy
  isb
  ret
CMMUEL1Disable:
  mrs      x0, hcr_el2
  orr      x0, x0, #1
  eor      x0, x0, #1
  msr      hcr_el2, x0
  dsb      sy
  isb
  ret
CMMUEL2Enable:
  msr      ttbr0_el2, x0
  msr      tcr_el2, x1
  tlbi     alle2
  dsb      sy
  isb
  mov      x0, #0x100f
  mov      x1, #0x80000
  orr      x0, x0, x1
  msr      sctlr_el2, x0
  isb
  tlbi     alle2
  dsb      sy
  isb
  ret
CMMUTLBIIPAS2E1:
  lsr      x0, x0, #0xc
  tlbi     ipas2e1is, x0
  dsb      sy
  isb
  ret
CMMUTLBIVAE2:
  lsr      x0, x0, #0xc
  tlbi     vae2is, x0
  dsb      sy
  isb
  ret
HEADAGNOSTICTLBIALLE1ISByVMID:
  mrs      x1, vttbr_el2
  mov      x8, x1
  mov      x9, #0xff
  bic      x1, x1, x9, lsl #48
  orr      x1, x1, x0, lsl #48
  msr      vttbr_el2, x1
  isb
  tlbi     vmalls12e1is
  dsb      sy
  isb
  msr      vttbr_el2, x8
  isb
  ret
CMMUTLBIALLE2IS:
  tlbi     alle2is
  dsb      sy
  isb
  ret
CMMUTLBIVMALLE1IS:
  tlbi     vmalls12e1is
  dsb      sy
  tlbi     vmalle1is
  dsb      sy
  isb
  ret
CMMUTLBIVMALLE1:
  tlbi     vmalle1is
  dsb      sy
  isb
  ret
CMMUEL1SetVMBit:
  mrs      x0, hcr_el2
  orr      x0, x0, #1
  msr      hcr_el2, x0
  dsb      sy
  isb
  ret
  nop
hyp_execute_image:
  mov      x20, x0
  mov      x21, x1
  mov      x22, x2
  mov      x23, x3
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  bl       hyp_get_percore_stack
  mov      x24, x0
  mrs      x0, vmpidr_el2
  and      x1, x0, #0xff00
  and      x0, x0, #0xff
  orr      x0, x0, x1, lsr #8
  mov      x1, sp
  mov      sp, x24
  ldr x2, =QHYP_LOG_AREA
  bl       hyp_return_dynamic_stack
  mov      x0, x21
  mov      x1, x22
  mov      x2, x23
  mov      x3, x20
smc64_retrieve_regs_before_return_85758b58:
  mrs      x8, elr_el2
  mrs      x7, spsr_el2
  tst      x7, #0x10
  b.ne     L_85758b70
  mov      x9, #4
  b        L_85758b88
L_85758b70:
  mrs      x7, esr_el2
  tst      x7, #0x2000000
  b.ne     L_85758b84
  mov      x9, #2
  b        L_85758b88
L_85758b84:
  mov      x9, #4
L_85758b88:
  add      x8, x8, x9
  msr      elr_el2, x8
  add      x18, sp, #0x70
  ldp      x4, x5, [x18]
  ldp      x6, x7, [x18, #0x10]
  ldp      x8, x9, [x18, #0x20]
  ldp      x10, x11, [x18, #0x30]
  ldp      x12, x13, [x18, #0x40]
  ldp      x14, x15, [x18, #0x50]
  ldp      x16, x17, [x18, #0x60]
  ldp      x18, x19, [sp]
  ldp      x20, x21, [sp, #0x10]
  ldp      x22, x23, [sp, #0x20]
  ldp      x24, x25, [sp, #0x30]
  ldp      x26, x27, [sp, #0x40]
  ldp      x28, x29, [sp, #0x50]
  ldr      x30, [sp, #0x60]
  add      sp, sp, #0x150
  br       x3
hyp_el2_execute_image_failed:
  b        hyp_el2_execute_image_failed

  .ltorg

#endif
