/** @file
  State of the device's QHEE image (sde3, TZ.XF.5.2-577283) that UEFI reads or
  mirrors while it owns EL2. QHEE's image and data stay resident in the HYP
  region, so a later cancel of our launch can hand EL2 back to it; anything UEFI
  changes that QHEE tracks has to be reflected here to keep that possible.

  Names follow the symbolized TZ.XF.5.2.2 hyp.elf; the addresses are those of
  the sde3 build. They are only valid when QcQheeStateValid () returns TRUE.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_QHEE_STATE_H_
#define QC_QHEE_STATE_H_

#include <Uefi.h>
#include <Library/BaseMemoryLib.h>

// QHEE image region. secure_mor_zero never clears it.
#define QHEE_HYP_IMAGE_BASE  0x85700000ULL
#define QHEE_HYP_IMAGE_SIZE  0x00600000ULL

// QHEE's reset/entry point (hyp_main, __main). Entered by TZ at boot; also the
// resume entry. The common prologue derives the CPU index from VMPIDR_EL2 and
// sets up its stack; because QHEE already cold-booted before UEFI hijacked EL2,
// its coldBootDone flag is set, so entry here falls through to hyp_warmboot,
// which re-establishes QHEE's EL2 (it reloads TTBR0_EL2 from hyp_saved_ttbr0_el2,
// TCR_EL2 from hyp_saved_tcr_el2 and re-enables the EL2 MMU itself) and then
// ERETs to the per-CPU HLOS boot address from hyp_get_boot_addr. That boot
// address is programmed with the TZ smc_set_boot_addr syscall (0x02000111).
//
// Entry ABI (AArch64, EL2, MMU off): X0 = HLOS entry (cold path only; ignored on
// the warm path, which uses the per-CPU boot address), X1 = context id, X2 = 0 to
// let hyp_mm_warm_init run. Does not return: QHEE ERETs to EL1.
#define QHEE_RESET_ENTRY        0x85710000ULL
#define QHEE_WARMBOOT_ENTRY     0x85710178ULL
#define QHEE_SMC_SET_BOOT_ADDR  0x02000111ULL

// QHEE's saved EL2 translation state, reloaded by hyp_warmboot (UINT64 each).
#define QHEE_SAVED_TTBR0_EL2_ADDR  0x85775FD8ULL
#define QHEE_SAVED_TCR_EL2_ADDR    0x85775FD0ULL

// Per-CPU HLOS entry tables hyp_get_boot_addr returns from: ERET target QHEE
// drops to at EL1 on resume. Both are arrays of UINT64 indexed by CPU; the warm
// table is used when the per-CPU warmboot marker is set (the resume case).
// hyp_get_execution_mode reads the mode table: 0 -> AArch32, non-zero -> AArch64.
#define QHEE_HLOS_WARM_START_ADDR  0x858A5EC8ULL
#define QHEE_HLOS_COLD_START_ADDR  0x858A5E88ULL
#define QHEE_HLOS_EXEC_MODE_ADDR   0x858A5F48ULL
#define QHEE_HLOS_MAX_CPUS         8

// Build check: the log string PopulatePageTableEntriesIntoAcpiForVM prints, at
// its sde3 address. Every other address here belongs to the same build.
#define QHEE_SIGNATURE_ADDR  0x8574BDD9ULL
#define QHEE_SIGNATURE       "PopulatePageTableEntriesIntoAcpiForVM() VMId=0x%x"

// Per-VM stage-2 state: pt_context[VMID] (stride 0x170, root table VA at +0x10).
// Table VAs are PAs minus pt_mem_phys_offset.
#define QHEE_PT_CONTEXT_ADDR          0x858A8788ULL
#define QHEE_PT_CONTEXT_STRIDE        0x170
#define QHEE_PT_CONTEXT_ROOT_OFFSET   0x10
#define QHEE_PT_MEM_PHYS_OFFSET_ADDR  0x858A6748ULL

// Stage-2 table pool: g_hyp_pt_addr, g_hyp_pt_space_size (UINT64).
#define QHEE_G_HYP_PT_ADDR_ADDR        0x85775CC0ULL
#define QHEE_G_HYP_PT_SPACE_SIZE_ADDR  0x85775CC8ULL

// devcfg values hyp_mm_cold_init copies into globals (UINT32).
#define QHEE_HYP_SECURE_MOR_ENABLED_ADDR  0x858A582CULL
#define QHEE_HYP_TZ_RESERVED_START_ADDR   0x858A5994ULL
#define QHEE_HYP_TZ_RESERVED_LEN_ADDR     0x858A5998ULL

// DDR partition table hyp_mm_cold_init walks for secure MOR: ddrpartcount
// (UINT32) and ramptable, an array of { UINT64 Base; UINT64 Length; } that is
// 0x210 bytes long in hyp.elf.
#define QHEE_DDRPARTCOUNT_ADDR          0x858A59F8ULL
#define QHEE_RAMPTABLE_ADDR             0x858A5A00ULL
#define QHEE_RAMPTABLE_MAX_ENTRIES      (0x210 / 16)

// bSHMBridgeHypEnabled (UINT32): set by hyp_enable_shm_bridge once
// TZ_SHM_BRIDGE_ENABLE succeeds, and its guard against issuing it again.
#define QHEE_B_SHM_BRIDGE_HYP_ENABLED_ADDR  0x858ACBD8ULL

#define QHEE_READ32(Addr)  (*(volatile UINT32 *)(UINTN)(Addr))
#define QHEE_READ64(Addr)  (*(volatile UINT64 *)(UINTN)(Addr))

// TRUE when the resident QHEE is the sde3 build the addresses above belong to.
// The HYP region is always in the EL2 memory map, so the read is safe.
STATIC inline
BOOLEAN
QcQheeStateValid (
  VOID
  )
{
  STATIC CONST CHAR8  Signature[] = QHEE_SIGNATURE;

  return (BOOLEAN)(CompareMem ((VOID *)(UINTN)QHEE_SIGNATURE_ADDR, Signature, sizeof (Signature)) == 0);
}

#endif
