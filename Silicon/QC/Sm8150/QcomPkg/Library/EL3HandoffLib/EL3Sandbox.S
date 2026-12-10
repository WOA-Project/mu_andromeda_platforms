/*
 * EL2 -> EL3 stubs for the Surface Duo SM8150 monitor.
 *
 * El2Smc3: call secure monitor service 3 (mon_dump_context) with a caller
 * supplied destination VA, while ELR_EL2/SPSR_EL2/SP_EL2 are set to caller
 * supplied values. The forced SP_EL2 value is used by the handler as data.
 *
 * The secure monitor returns a *secure-routed* SMC by restoring the last
 * saved NWD context (nsec_ctx), not the live caller context. Once the NS
 * label has been forced to 0 (the point of service 3), the next SMC would
 * therefore eret to the return point saved by the previous one. El2Smc3
 * seeds nsec_ctx.elr_el3/spsr_el3/scr_el3 with the current return before the
 * SMC, so a secure return lands after this SMC. GPRs are restored from that
 * same (now current) context, so the frame pointer is also kept in a static
 * slot and the real GPRs are reloaded from the frame after the SMC.
 *
 * El3Enter: SMC id 1, sub 6 (construct_lower_el_context) with ELR_EL3/SPSR_EL3/
 * SCR_EL3 taken from the caller. It does not return: the monitor ERETs to the
 * EL3 payload, whose own ERET lands on El3Trampoline at EL2.
 *
 * El3Trampoline: restore DAIF and return through the saved frame.
 *
 * Frame: [sp]=x29 [sp+8]=x30 [sp+0x10]=x19 [sp+0x18]=x20
 *        [sp+0x20..0x50]=x21..x28 [sp+0x60]=x18
 */
        .text
        .arch armv8-a

        .globl  El2Smc3
El2Smc3:
        stp     x29, x30, [sp, #-0x70]!
        stp     x19, x20, [sp, #0x10]
        stp     x21, x22, [sp, #0x20]
        stp     x23, x24, [sp, #0x30]
        stp     x25, x26, [sp, #0x40]
        stp     x27, x28, [sp, #0x50]
        str     x18, [sp, #0x60]
        mov     x19, sp
        mrs     x20, daif
        msr     daifset, #0xf
        mov     x4, x0                  /* dest */
        mov     x5, x1                  /* forced SP_EL2 value */

        /* Keep the frame for the post-SMC recovery: the monitor restores
           GPRs from nsec_ctx, so no register survives the SMC. */
        adrp    x0, gEl2Frame
        str     x19, [x0]

        /*
         * Seed the NWD return context. nsec_ctx = 0x1c029738 + cpu * 0x200,
         * cpu = MPIDR Aff0 + Aff1 (or Aff1 + Aff2 when bit24 is set), as in
         * the monitor's ctx_get_ctx(3). Offsets are the AArch64 sys_regs
         * slots: +0x1b8 elr_el3, +0x1c0 scr_el3, +0x1c8 spsr_el3.
         */
        mrs     x16, mpidr_el1
        tbnz    x16, #24, .Lctx_aff2
        and     x17, x16, #0xff
        ubfx    x16, x16, #8, #8
        add     x17, x17, x16
        b       .Lctx_cpu
.Lctx_aff2:
        ubfx    x17, x16, #8, #8
        ubfx    x16, x16, #16, #8
        add     x17, x17, x16
.Lctx_cpu:
        lsl     x17, x17, #9
        movz    x16, #0x9738
        movk    x16, #0x1c02, lsl #16
        add     x16, x16, x17
        adr     x17, .Lsmc_done
        str     x17, [x16, #0x1b8]      /* elr_el3 = after the SMC */
        movz    x17, #0x3c9
        str     x17, [x16, #0x1c8]      /* spsr_el3 = EL2h, DAIF masked */
        movz    x17, #0x200
        str     x17, [x16, #0x1c0]      /* scr_el3 = NS=0, RW=1 */

        mov     x0, #3
        mov     x1, x4
        msr     sp_el2, x5
        msr     elr_el2, x2
        msr     spsr_el2, x3
        /* If this SMC is still routed to the TEE (world label was NS=1),
           keep the 8 declared parameter registers defined. */
        mov     x4, xzr
        mov     x5, xzr
        mov     x6, xzr
        mov     x7, xzr
        mov     x8, xzr
        mov     x9, xzr
        smc     #0

.Lsmc_done:
        adrp    x0, gEl2Frame
        ldr     x0, [x0]
        msr     sp_el2, x0
        msr     daifset, #0xf
        ldr     x18, [sp, #0x60]
        ldp     x19, x20, [sp, #0x10]
        ldp     x21, x22, [sp, #0x20]
        ldp     x23, x24, [sp, #0x30]
        ldp     x25, x26, [sp, #0x40]
        ldp     x27, x28, [sp, #0x50]
        ldp     x29, x30, [sp], #0x70
        ret

/* Arguments: x0=payload_va x1..x5 = construct x2..x6 */
        .globl  El3Enter
El3Enter:
        stp     x29, x30, [sp, #-0x30]!
        stp     x19, x20, [sp, #0x10]
        mrs     x20, daif
        adrp    x19, gEl3Daif
        add     x19, x19, :lo12:gEl3Daif
        str     x20, [x19]

        mov     x19, x0                 /* payload */
        mov     x0, x1                  /* a1 -> x2 */
        mov     x1, x2                  /* a2 -> x3 */
        mov     x2, x3                  /* a3 -> x4 */
        mov     x3, x4                  /* a4 -> x5 */
        mov     x4, x5                  /* a5 -> x6 */
        mov     x6, x4
        mov     x5, x3
        mov     x4, x2
        mov     x3, x1
        mov     x2, x0
        mov     x7, x19
        mov     x0, #1
        mov     x1, #0x86
        mov     x8, #1
        movz    x9, #0x3cd
        movz    x10, #0xe01
        mov     x11, xzr
        mov     x12, xzr
        msr     daifset, #0xf
        smc     #0

        /* Returned normally (unexpected): restore and return. */
        msr     daif, x20
        ldp     x19, x20, [sp, #0x10]
        ldp     x29, x30, [sp], #0x30
        ret

        .globl  El3Trampoline
El3Trampoline:
        adrp    x0, gEl3Daif
        add     x0, x0, :lo12:gEl3Daif
        ldr     x1, [x0]
        msr     daif, x1
        ldr     x30, [sp, #8]
        ldp     x19, x20, [sp, #0x10]
        ldr     x29, [sp], #0x30
        ret

        .bss
        .balign 8
gEl2Frame:
        .space  8
