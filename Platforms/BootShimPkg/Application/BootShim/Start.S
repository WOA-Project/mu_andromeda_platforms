.section .text.startup, "ax"
.global _Start
.type _Start, %function

_Start:
    // Save arguments from ARM64 Linux Header:
    // x0 = FDT pointer from ABL
    // x1 = Runtime base address of FD.SHIM
    mov     x19, x0
    mov     x20, x1

    // Mask interrupts (DAIF)
    msr     daifset, #0xf

    // Set up temporary stack using PC-relative address
    adrp    x2, __stack_top
    add     x2, x2, :lo12:__stack_top
    mov     sp, x2

    // Zero .bss section
    adrp    x2, __bss_start
    add     x2, x2, :lo12:__bss_start
    adrp    x3, __bss_end
    add     x3, x3, :lo12:__bss_end
zero_bss_loop:
    cmp     x2, x3
    b.hs    zero_bss_done
    str     xzr, [x2], #8
    b       zero_bss_loop
zero_bss_done:

    // Call C Entry: VOID BootShimMain (UINTN ShimBase, VOID *Fdt)
    mov     x0, x20
    mov     x1, x19
    bl      BootShimMain

    // Should never return; halt if it does
halt:
    wfe
    b       halt
