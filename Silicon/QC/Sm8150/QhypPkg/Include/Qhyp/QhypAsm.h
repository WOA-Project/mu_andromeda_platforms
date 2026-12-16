/** @file
  Prototypes of the Qhyp assembly helpers (QhypImage/Asm).

  Signatures were derived from the disassembly of the stock hyp.elf
  (TZ.XF.5.7, SC8180X); register usage is noted where it is not obvious.
**/

#ifndef QHYP_ASM_H_
#define QHYP_ASM_H_

//
// Entry / exception flow (QhypEntry.S)
//
QHYP_NORETURN void
hyp_main (
  uint64  el1_boot_addr,
  uint64  el1_mode,
  uint64  config_bmsk
  );

QHYP_NORETURN void
hyp_smc32_interrupt_function (
  void
  );

QHYP_NORETURN void
hyp_psci_resume_from_fast_pc (
  void
  );

QHYP_NORETURN void
hyp_leave_cpuoff (
  void
  );

void
hyp_setS2fatalflag (
  uint8  flag
  );

void
hyp_tzComm_resume (
  void
  );

//
// Branches to x0 (resume continuation) with x1/x2 passed through.
//
void
smc_interrupted_return_to_assembly (
  uint64  continuation,
  uint64  a1,
  uint64  a2
  );

//
// Restores the lower EL context from the current SMC frame and branches to
// image_entry(a1, a2, a3) at EL2 on the per-core stack.
//
void
hyp_execute_image (
  uint64  image_entry,
  uint64  a1,
  uint64  a2,
  uint64  a3
  );

//
// Spinlocks (32-bit lock word)
//
uint64
hyp_mutex_init (
  void  *lock
  );

void
hyp_mutex_lock (
  void  *lock
  );

void
hyp_mutex_unlock (
  void  *lock
  );

//
// SPSR_EL2.{A,I,F} save/restore. Returns the previous DAIF bits (mask 0x1C0).
//
uint64
hyp_int_disable_all (
  void
  );

void
hyp_int_restore (
  uint64  flags
  );

void
hyp_perform_tlb_inval (
  void
  );

//
// TZ communication. block = { tracker, x1..x6, rsp }; on an interrupted call
// (x0 == 1) the returned x6 is stored at block[6] and the frame is saved.
//
uint64
hyp_tzComm_interruptible_call (
  uint64  *block,
  uint64  *dynamic_sp_out
  );

uint64
hyp_tzComm_non_interruptible_call (
  hyp_msg_tracker_t  *tracker,
  uint64             x1,
  uint64             x2,
  uint64             x3,
  uint64             x4,
  uint64             x5,
  uint64             x6,
  hyp_smc_rsp_t      *rsp
  );

//
// Misc CPU helpers (QhypCpu.S)
//
uint64
hyp_current_cpu (
  void
  );

#if QHYP_SDM855
uint32
hyp_cpu_get_implementer (
  void
  );

uint32
hyp_cpu_get_partnum (
  void
  );

uint64
hyp_cpu_get_id_aa64isar1 (
  void
  );

uint64
hyp_cpu_get_partnum_bit0 (
  void
  );

#endif

void
hyp_memclear_cached_aligned128bytes (
  void    *addr,
  uint64  size
  );

void
pimem_memzi (
  void    *addr,
  uint64  size
  );

void
set_elr_el2 (
  uint64  val
  );

void
set_hcr_el2 (
  uint64  val
  );

uint64
get_hcr_el2 (
  void
  );

uint64
get_sctlr_el1 (
  void
  );

void
set_sctlr_el1 (
  uint64  val
  );

uint64
get_spsr_el2 (
  void
  );

void
set_spsr_el2 (
  uint64  val
  );

uint64
hyp_get_cpu_timer_phy_cnt (
  void
  );

void
cache_d_disable (
  void
  );

void
iterate_set_way_l2 (
  uint64  op
  );

void
iterate_set_way_louis (
  uint64  op
  );

void
iterate_set_way_loc (
  uint64  op
  );

void
clean_dcache_line (
  uint64  set_way
  );

void
clean_and_inval_dcache_line (
  uint64  set_way
  );

void
inval_dcache_line (
  uint64  set_way
  );

void
cache_d_clean_all (
  void
  );

void
cache_d_inval_all (
  void
  );

void
cache_d_clean_and_inval_all (
  void
  );

void
cache_d_clean_and_inval_all_louis (
  void
  );

void
cache_d_clean_and_inval_l2 (
  void
  );

void
cache_flush_all (
  void
  );

void
cache_i_inv_to_pou (
  void
  );

void
cache_enable_branch_prediction (
  void
  );

void
cache_bp_invalidate_all (
  void
  );

void
cpu_exp_state_restore (
  uint64  flags
  );

uint64
cpu_exp_unmask (
  uint64  flags
  );

uint64
cpu_exp_mask (
  uint64  flags
  );

uint64
cpu_exp_get_pend_state (
  void
  );

void
cpu_set_timer_cntfrq (
  uint64  val
  );

void
cpu_timer_enable (
  void
  );

void
cpu_timer_disable (
  void
  );

uint64
cpu_get_timer_phy_cnt (
  void
  );

void
cpu_set_timer_cmp_val (
  uint64  val
  );

void
write_pmcr (
  uint64  val
  );

uint64
read_pmcr (
  void
  );

void
write_pmuserenr (
  uint64  val
  );

uint64
read_ns_el1_cpsr (
  void
  );

uint64
cpu_get_mpidr (
  void
  );

uint64
cpu_get_midr (
  void
  );

uint32
cpu_get_partnum (
  void
  );

uint32
cpu_get_implementer (
  void
  );

uint64
cpu_get_logical_cpu_num (
  void
  );

uint64
cpu_mpidr_to_logical_cpu_num (
  uint64  mpidr
  );

uint64
cpu_get_logical_cluster_num (
  void
  );

uint64
cpu_get_current_el (
  void
  );

int64
jtag_put_char (
  uint64  ch,
  uint64  timeout
  );

void
dmb (
  void
  );

void
dsb (
  void
  );

void
isb (
  void
  );

void
sev (
  void
  );

void
wfe (
  void
  );

//
// MMU helpers (QhypMmu.S). Address-translation helpers return PAR_EL1.
//
uint64
CMMUS1E1R (
  uint64  va
  );

uint64
CMMUS1E1W (
  uint64  va
  );

uint64
CMMUS1E2R (
  uint64  va
  );

uint64
CMMUS1E2W (
  uint64  va
  );

uint64
CMMUS12E1R (
  uint64  va
  );

uint64
CMMUS12E1W (
  uint64  va
  );

void
CMMUEL1Enable (
  uint64  vttbr,
  uint64  vtcr
  );

void
CMMUEL1Disable (
  void
  );

void
CMMUEL2Enable (
  uint64  ttbr0,
  uint64  tcr
  );

void
CMMUTLBIIPAS2E1 (
  uint64  ipa
  );

void
CMMUTLBIVAE2 (
  uint64  va
  );

void
HEADAGNOSTICTLBIALLE1ISByVMID (
  uint64  vmid
  );

void
CMMUTLBIALLE2IS (
  void
  );

void
CMMUTLBIVMALLE1IS (
  void
  );

void
CMMUTLBIVMALLE1 (
  void
  );

void
CMMUEL1SetVMBit (
  void
  );

#endif
