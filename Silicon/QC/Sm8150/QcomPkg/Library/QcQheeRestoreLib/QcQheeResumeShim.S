/*
 * EL1 resume shim for the QHEE hand-back.
 *
 * QcQheeResumeQheeAtEl2 programs QHEE's per-CPU HLOS boot address to this label
 * and enters QHEE's warm reset. QHEE re-establishes its own EL2 and ERETs here,
 * at EL1, with QHEE's (not winload's) register state and interrupts masked.
 *
 * This shim:
 *   1. switches to a private resident stack (the SP inherited from QHEE is not
 *      ours to trust),
 *   2. replays the restore journal through the now-live QHEE at EL1 (the SMCs
 *      it issues trap EL1 -> EL2 into QHEE, exactly as a normal HLOS caller),
 *   3. restores winload's full register state (x0..x30, SP) saved by the
 *      injected bridge in gQcQheeResumeCtx, and
 *   4. branches to winload's transfer-to-kernel routine, which now runs at EL1.
 *      Entered at EL1 with its target EL already EL1, that routine performs no
 *      EL transition and proceeds to the kernel - the same state winload's own
 *      EL1 drop would have produced, but with QHEE owning EL2.
 *
 * x16/x17 (IP0/IP1) are intentionally NOT restored to winload's values: the
 * transfer routine is normally reached by a BL, so IP0/IP1 are caller-clobbered
 * and dead at its entry. They are used here as the scratch base/branch holder.
 *
 * Offsets below must match QC_QHEE_RESUME_CTX in QcQheeRestoreLib.h; the C side
 * static-asserts them.
 *
 * SPDX-License-Identifier: BSD-2-Clause-Patent
 */

        .arch armv8-a

        .globl  QcQheeResumeShim

        /* QC_QHEE_RESUME_CTX layout */
        .set    CTX_SP,      248       /* x31 slot: winload SP          */
        .set    CTX_TARGET,  256       /* transfer routine to re-enter  */

        .text
QcQheeResumeShim:
        /* 1. private stack for the replay call */
        adrp    x0, gQcQheeResumeShimStackTop
        add     x0, x0, :lo12:gQcQheeResumeShimStackTop
        ldr     x0, [x0]
        mov     sp, x0

        /* 2. replay the journal through live QHEE (returns normally) */
        bl      QcQheeReplayAfterRestore

        /* 3. restore winload's register state from the resident context */
        adrp    x16, gQcQheeResumeCtx
        add     x16, x16, :lo12:gQcQheeResumeCtx

        ldr     x17, [x16, #CTX_SP]       /* winload SP */
        mov     sp, x17
        ldr     x17, [x16, #CTX_TARGET]   /* transfer routine (branch holder) */

        ldp     x0,  x1,  [x16, #0]
        ldp     x2,  x3,  [x16, #16]
        ldp     x4,  x5,  [x16, #32]
        ldp     x6,  x7,  [x16, #48]
        ldp     x8,  x9,  [x16, #64]
        ldp     x10, x11, [x16, #80]
        ldp     x12, x13, [x16, #96]
        ldp     x14, x15, [x16, #112]
        ldp     x18, x19, [x16, #144]
        ldp     x20, x21, [x16, #160]
        ldp     x22, x23, [x16, #176]
        ldp     x24, x25, [x16, #192]
        ldp     x26, x27, [x16, #208]
        ldp     x28, x29, [x16, #224]
        ldr     x30,      [x16, #240]

        /* 4. re-enter winload's transfer routine at EL1 */
        br      x17
