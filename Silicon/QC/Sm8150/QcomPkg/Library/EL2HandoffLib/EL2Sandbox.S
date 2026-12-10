/*
 * EL2 sandbox trampoline and body for QHEE.
 *
 * The trampoline blob is copied into the QHEE syscall slot, after a 24-byte
 * fake syscall record that points at El2SandboxHandler. QHEE resolves the
 * trigger id against that record and calls the handler at EL2.
 *
 * The handler disables the EL2 MMU, switches to the caller supplied stack,
 * calls the body, then re-enables the MMU and returns to QHEE's dispatcher.
 * The body snapshots the EL2 system registers, runs the caller's function,
 * restores everything, puts back hyp_syscall_start/end, clears the one-shot
 * RTIC notify gate, and returns.
 *
 * These functions run from DRAM with the MMU off, so they only use
 * PC-relative addressing and constants.
 *
 * SPDX-License-Identifier: BSD-2-Clause-Patent
 */

        .arch armv8-a

/* ------------------------------------------------------------------ */
/* Copied trampoline blob.                                            */
/*                                                                    */
/* Record layout expected by tzbsp_syscall_lookup:                    */
/*   +0x00 u32 owner                                                  */
/*   +0x04 u32 id & mask   (0x02000601)                               */
/*   +0x08 u32 parameter count (must equal the caller's x1)           */
/*   +0x0c u32 flags                                                  */
/*   +0x10 u64 handler, patched to slot + 0x18                        */
/*   +0x18 u64 end-of-record pad                                      */
/* ------------------------------------------------------------------ */
        .pushsection .rodata.El2SandboxBlob, "a"
        .balign 8
        .globl  El2SandboxBlobBegin
El2SandboxBlobBegin:
        .word   0
        .word   0x02000601
        .word   1
        .word   0
        .quad   0                       /* patched: slot + 0x18 */

        .globl  El2SandboxHandler
El2SandboxHandler:
        stp     x29, x30, [sp, #-0x20]!
        mrs     x20, daif
        msr     daifset, #0xf

        /* Turn the EL2 MMU off. Keep the original SCTLR in the frame. */
        mrs     x21, sctlr_el2
        str     x21, [sp, #0x10]
        bic     x21, x21, #1
        bic     x21, x21, #4
        bic     x21, x21, #0x1000
        msr     sctlr_el2, x21
        isb

        /* The body is outside the slot, so pass its context explicitly. */
        ldr     x0, El2SandboxCtxLiteral
        ldr     x9, [x0, #0x00]         /* EL2_CTX_BODY */
        blr     x9

        /* MMU back on. The slot page is mapped by QHEE's stage 1. */
        ldr     x21, [sp, #0x10]
        msr     sctlr_el2, x21
        isb
        tlbi    alle2
        dsb     sy
        isb

        msr     daif, x20
        ldp     x29, x30, [sp], #0x20
        ret

        .balign 8
El2SandboxCtxLiteral:
        .quad   0                       /* patched: &EL2_SANDBOX_CTX */
        .globl  El2SandboxBlobEnd
El2SandboxBlobEnd:
        .popsection

/* ------------------------------------------------------------------ */
/* EL2 body. Runs with the MMU off, from the firmware image.          */
/* x0 = EL2_SANDBOX_CTX.                                              */
/* ------------------------------------------------------------------ */
        .text
        .balign 16
        .globl  El2SandboxBody
El2SandboxBody:
        stp     x29, x30, [sp, #-0x80]!
        stp     x19, x20, [sp, #0x10]
        stp     x21, x22, [sp, #0x20]
        stp     x23, x24, [sp, #0x30]
        stp     x25, x26, [sp, #0x40]
        stp     x27, x28, [sp, #0x50]

        mov     x19, x0
        adrp    x20, mEl2SaveState
        add     x20, x20, :lo12:mEl2SaveState

        /* Snapshot every EL2 system register the user code can disturb. */
        mrs     x9, hcr_el2
        str     x9, [x20, #0x00]
        mrs     x9, vbar_el2
        str     x9, [x20, #0x08]
        mrs     x9, ttbr0_el2
        str     x9, [x20, #0x10]
        mrs     x9, tcr_el2
        str     x9, [x20, #0x20]
        mrs     x9, mair_el2
        str     x9, [x20, #0x28]
        mrs     x9, amair_el2
        str     x9, [x20, #0x30]
        mrs     x9, vtcr_el2
        str     x9, [x20, #0x38]
        mrs     x9, vttbr_el2
        str     x9, [x20, #0x40]
        mrs     x9, hstr_el2
        str     x9, [x20, #0x48]
        mrs     x9, cptr_el2
        str     x9, [x20, #0x50]
        mrs     x9, mdcr_el2
        str     x9, [x20, #0x58]
        mrs     x9, tpidr_el2
        str     x9, [x20, #0x60]
        mrs     x9, cnthp_ctl_el2
        str     x9, [x20, #0x68]
        mrs     x9, cnthp_cval_el2
        str     x9, [x20, #0x70]
        mrs     x9, cntvoff_el2
        str     x9, [x20, #0x78]
        mrs     x9, ich_hcr_el2
        str     x9, [x20, #0x80]
        mrs     x9, esr_el2
        str     x9, [x20, #0x88]
        mrs     x9, far_el2
        str     x9, [x20, #0x90]
        mrs     x9, elr_el2
        str     x9, [x20, #0x98]
        mrs     x9, spsr_el2
        str     x9, [x20, #0xa0]
        mrs     x9, sp_el1
        str     x9, [x20, #0xa8]
        mrs     x9, sp_el0
        str     x9, [x20, #0xb0]

        /* Run the caller's code on the caller supplied stack. */
        mov     x21, sp
        ldr     x9, [x19, #0x18]        /* EL2_CTX_STACK */
        mov     sp, x9
        ldr     x0, [x19, #0x10]        /* EL2_CTX_ARG */
        ldr     x9, [x19, #0x08]        /* EL2_CTX_FUNC */
        blr     x9
        mov     sp, x21

        str     x0, [x19, #0x30]        /* EL2_CTX_RETVAL */
        ldr     x9, [x19, #0x20]        /* EL2_CTX_MAGIC */
        str     x9, [x19, #0x28]        /* EL2_CTX_SEEN */

        /* Put back hyp_syscall_start / hyp_syscall_end. */
        movz    x10, #0x0c10
        movk    x10, #0x8576, lsl #16
        ldr     x9, [x19, #0x38]        /* EL2_CTX_STARTVAL */
        str     x9, [x10]
        ldr     x9, [x19, #0x40]        /* EL2_CTX_ENDVAL */
        str     x9, [x10, #8]

        /* Clear sDTBLocationSyscallServed so the RTIC notify can run again. */
        ldr     x9, [x19, #0x48]        /* EL2_CTX_GATE */
        str     wzr, [x9]

        /* Restore every saved register. The handler restores SCTLR. */
        ldr     x9, [x20, #0x00]
        msr     hcr_el2, x9
        ldr     x9, [x20, #0x08]
        msr     vbar_el2, x9
        ldr     x9, [x20, #0x10]
        msr     ttbr0_el2, x9
        ldr     x9, [x20, #0x20]
        msr     tcr_el2, x9
        ldr     x9, [x20, #0x28]
        msr     mair_el2, x9
        ldr     x9, [x20, #0x30]
        msr     amair_el2, x9
        ldr     x9, [x20, #0x38]
        msr     vtcr_el2, x9
        ldr     x9, [x20, #0x40]
        msr     vttbr_el2, x9
        ldr     x9, [x20, #0x48]
        msr     hstr_el2, x9
        ldr     x9, [x20, #0x50]
        msr     cptr_el2, x9
        ldr     x9, [x20, #0x58]
        msr     mdcr_el2, x9
        ldr     x9, [x20, #0x60]
        msr     tpidr_el2, x9
        ldr     x9, [x20, #0x68]
        msr     cnthp_ctl_el2, x9
        ldr     x9, [x20, #0x70]
        msr     cnthp_cval_el2, x9
        ldr     x9, [x20, #0x78]
        msr     cntvoff_el2, x9
        ldr     x9, [x20, #0x80]
        msr     ich_hcr_el2, x9
        ldr     x9, [x20, #0x88]
        msr     esr_el2, x9
        ldr     x9, [x20, #0x90]
        msr     far_el2, x9
        ldr     x9, [x20, #0x98]
        msr     elr_el2, x9
        ldr     x9, [x20, #0xa0]
        msr     spsr_el2, x9
        ldr     x9, [x20, #0xa8]
        msr     sp_el1, x9
        ldr     x9, [x20, #0xb0]
        msr     sp_el0, x9
        dsb     sy

        ldp     x27, x28, [sp, #0x50]
        ldp     x25, x26, [sp, #0x40]
        ldp     x23, x24, [sp, #0x30]
        ldp     x21, x22, [sp, #0x20]
        ldp     x19, x20, [sp, #0x10]
        ldp     x29, x30, [sp], #0x80
        mov     x0, #0
        ret

        .bss
        .balign 16
mEl2SaveState:
        .space  0x100
