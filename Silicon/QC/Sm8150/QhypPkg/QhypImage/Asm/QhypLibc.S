/** @file
  C library subset linked into hyp.elf: memset, memcmp, memcpy, strcmp,
  strlcpy, strlen, strncmp.

  Generated from SC8180X hyp.elf (TZ.XF.5.7) by re/asm2s.py: an
  instruction-for-instruction copy of the stock routines at
  0x85758c00..0x8575936c (compiled C in stock, kept as assembly here so the
  port's compiler flags cannot change them).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

  .text
  .p2align 2
  .globl memset
  .globl memcmp
  .globl memcpy
  .globl strcmp
  .globl strlcpy
  .globl strlen
  .globl strncmp

memset:
  cbz      x2, L_85758c68
  add      x8, x0, x2
  cmp      x2, #3
  sturb    w1, [x8, #-1]
  strb     w1, [x0]
  b.lo     L_85758c68
  cmp      x2, #7
  sturb    w1, [x8, #-2]
  strb     w1, [x0, #1]
  sturb    w1, [x8, #-3]
  strb     w1, [x0, #2]
  b.lo     L_85758c68
  cmp      x2, #9
  sturb    w1, [x8, #-4]
  strb     w1, [x0, #3]
  b.lo     L_85758c68
  neg      w8, w0
  and      x9, x8, #3
  add      x8, x0, x9
  sub      x9, x2, x9
  and      x9, x9, #0xfffffffffffffffc
  neg      x9, x9
  b        L_85758c64
L_85758c5c:
  strb     w1, [x8], #1
  add      x9, x9, #1
L_85758c64:
  cbnz     x9, L_85758c5c
L_85758c68:
  ret      
memcmp:
  b        L_85758c8c
L_85758c70:
  ldrb     w8, [x0]
  ldrb     w9, [x1]
  subs     w8, w8, w9
  b.ne     L_85758c94
  sub      x2, x2, #1
  add      x0, x0, #1
  add      x1, x1, #1
L_85758c8c:
  cbnz     x2, L_85758c70
  mov      w8, wzr
L_85758c94:
  mov      w0, w8
  ret      
memcpy:
  mov      w9, #2
  sub      x12, x9, x2
  mov      w9, #1
  mov      x8, xzr
  add      x13, x2, #0xd
  sub      x15, x9, x2
  add      x17, x2, #0xe
  neg      x14, x2
  add      x16, x2, #0xf
  mvn      x18, x2
  add      x3, x2, #0x10
  mov      x9, x0
  b        L_85758d08
L_85758cd0:
  and      x4, x10, #3
  cbz      x4, L_85758d14
  ldrb     w10, [x10]
  add      x9, x9, #1
  add      x12, x12, #1
  sub      x13, x13, #1
  add      x15, x15, #1
  sub      x17, x17, #1
  strb     w10, [x0, x8]
  add      x14, x14, #1
  sub      x16, x16, #1
  add      x8, x8, #1
  add      x18, x18, #1
  sub      x3, x3, #1
L_85758d08:
  add      x10, x1, x8
  subs     x11, x2, x8
  b.ne     L_85758cd0
L_85758d14:
  add      x9, x0, x8
  and      x4, x9, #3
  cbz      x4, L_85758e00
  cmp      x11, #0x20
  b.lo     L_85758de8
  and      w18, w9, #3
  cmp      w18, #1
  b.eq     L_85758efc
  cmp      w18, #2
  b.eq     L_85758fbc
  cmp      w18, #3
  b.ne     L_85758de8
  sub      x13, x11, #1
  ldr      w12, [x1, x8]
  cmn      x14, #0x13
  mov      x11, #-0x13
  csel     x9, x14, x11, hi
  add      x9, x9, x16
  strb     w12, [x0, x8]
  and      x9, x9, #0xfffffffffffffff0
  add      x9, x0, x9
  add      x9, x9, x8
  mov      x10, xzr
  add      x9, x9, #1
  b        L_85758db8
L_85758d78:
  add      x15, x1, x10
  add      x15, x15, x8
  add      x3, x0, x10
  sub      x13, x13, #0x10
  ldp      w17, w18, [x15, #4]
  add      x10, x10, #0x10
  extr     w5, w17, w12, #8
  ldp      w4, w12, [x15, #0xc]
  add      x15, x3, x8
  extr     w17, w18, w17, #8
  extr     w18, w4, w18, #8
  stur     w5, [x15, #1]
  extr     w3, w12, w4, #8
  stur     w17, [x15, #5]
  stur     w18, [x15, #9]
  stur     w3, [x15, #0xd]
L_85758db8:
  cmp      x13, #0x13
  b.hs     L_85758d78
  cmn      x14, #0x13
  csel     x11, x14, x11, hi
  add      x11, x11, x16
  sub      x10, x2, #1
  and      x11, x11, #0xfffffffffffffff0
  sub      x10, x10, x11
  add      x12, x1, x11
  sub      x11, x10, x8
  add      x8, x12, x8
  add      x10, x8, #1
L_85758de8:
  tbnz     w11, #4, L_8575906c
L_85758dec:
  tbnz     w11, #3, L_857590fc
L_85758df0:
  tbnz     w11, #2, L_8575914c
L_85758df4:
  tbnz     w11, #1, L_8575917c
L_85758df8:
  tbnz     w11, #0, L_8575919c
  b        L_857591a4
L_85758e00:
  cmn      x18, #0x10
  mov      x9, #-0x10
  csel     x9, x18, x9, hi
  add      x9, x9, x3
  and      x9, x9, #0xfffffffffffffff0
  add      x9, x0, x9
  mov      x12, xzr
  add      x9, x9, x8
  b        L_85758e54
L_85758e24:
  add      x13, x1, x12
  ldr      w15, [x10, x12]
  add      x13, x13, x8
  add      x14, x10, x12
  add      x16, x0, x12
  ldr      w17, [x13, #4]
  add      x16, x16, x8
  ldr      w14, [x14, #8]
  add      x12, x12, #0x10
  ldr      w13, [x13, #0xc]
  stp      w15, w17, [x16]
  stp      w14, w13, [x16, #8]
L_85758e54:
  subs     x11, x11, #0x10
  b.hs     L_85758e24
  cmn      x18, #0x10
  mov      x11, #-0x10
  csel     x10, x18, x11, hi
  add      x10, x10, x3
  and      x12, x10, #0xfffffffffffffff0
  sub      x10, x2, x12
  sub      x10, x10, x8
  tbnz     w10, #3, L_85758e8c
  add      x11, x1, x12
  add      x8, x11, x8
  tbnz     w10, #2, L_85758ec0
  b        L_85758ec8
L_85758e8c:
  cmn      x18, #0x10
  csel     x9, x18, x11, hi
  add      x9, x9, x3
  and      x9, x9, #0xfffffffffffffff0
  add      x11, x1, x9
  add      x11, x11, x8
  add      x9, x0, x9
  add      x13, x9, x8
  ldp      w12, w14, [x11]
  add      x9, x13, #8
  add      x8, x11, #8
  stp      w12, w14, [x13]
  tbz      w10, #2, L_85758ec8
L_85758ec0:
  ldr      w11, [x8], #4
  str      w11, [x9], #4
L_85758ec8:
  tbnz     w10, #1, L_85758ed4
  tbnz     w10, #0, L_85758ef4
  b        L_857591a4
L_85758ed4:
  ldrb     w11, [x8]
  add      x13, x9, #2
  ldrb     w12, [x8, #1]
  add      x8, x8, #2
  strb     w11, [x9]
  strb     w12, [x9, #1]
  mov      x9, x13
  tbz      w10, #0, L_857591a4
L_85758ef4:
  ldrb     w8, [x8]
  b        L_857591a0
L_85758efc:
  ldrb     w15, [x10, #1]
  cmn      x12, #0x11
  mov      x16, #-0x11
  ldrb     w17, [x10, #2]
  csel     x16, x12, x16, hi
  ldr      w10, [x10]
  add      x16, x16, x13
  and      x16, x16, #0xfffffffffffffff0
  strb     w15, [x9, #1]
  add      x15, x0, x16
  strb     w17, [x9, #2]
  add      x15, x15, x8
  strb     w10, [x9]
  mov      x14, xzr
  sub      x11, x11, #3
  add      x9, x15, #3
  b        L_85758f80
L_85758f40:
  add      x15, x1, x14
  add      x15, x15, x8
  add      x18, x0, x14
  sub      x11, x11, #0x10
  ldp      w16, w17, [x15, #4]
  add      x14, x14, #0x10
  extr     w4, w16, w10, #0x18
  ldp      w3, w10, [x15, #0xc]
  add      x15, x18, x8
  extr     w16, w17, w16, #0x18
  extr     w17, w3, w17, #0x18
  stur     w4, [x15, #3]
  extr     w18, w10, w3, #0x18
  stur     w16, [x15, #7]
  stur     w17, [x15, #0xb]
  stur     w18, [x15, #0xf]
L_85758f80:
  cmp      x11, #0x11
  b.hs     L_85758f40
  cmn      x12, #0x11
  mov      x11, #-0x11
  csel     x11, x12, x11, hi
  add      x11, x11, x13
  sub      x10, x2, #3
  and      x11, x11, #0xfffffffffffffff0
  sub      x10, x10, x11
  add      x12, x1, x11
  sub      x11, x10, x8
  add      x8, x12, x8
  add      x10, x8, #3
  tbz      w11, #4, L_85758dec
  b        L_8575906c
L_85758fbc:
  sub      x14, x11, #2
  ldr      w13, [x10]
  cmn      x15, #0x12
  ldrb     w10, [x10, #1]
  mov      x11, #-0x12
  csel     x16, x15, x11, hi
  add      x16, x16, x17
  strb     w13, [x9]
  and      x16, x16, #0xfffffffffffffff0
  strb     w10, [x9, #1]
  add      x16, x0, x16
  add      x16, x16, x8
  mov      x12, xzr
  add      x9, x16, #2
  b        L_85759038
L_85758ff8:
  add      x10, x1, x12
  add      x10, x10, x8
  add      x3, x0, x12
  sub      x14, x14, #0x10
  ldp      w16, w18, [x10, #4]
  add      x12, x12, #0x10
  extr     w5, w16, w13, #0x10
  ldp      w4, w13, [x10, #0xc]
  add      x10, x3, x8
  extr     w16, w18, w16, #0x10
  extr     w18, w4, w18, #0x10
  stur     w5, [x10, #2]
  extr     w3, w13, w4, #0x10
  stur     w16, [x10, #6]
  stur     w18, [x10, #0xa]
  stur     w3, [x10, #0xe]
L_85759038:
  cmp      x14, #0x12
  b.hs     L_85758ff8
  cmn      x15, #0x12
  csel     x11, x15, x11, hi
  add      x11, x11, x17
  sub      x10, x2, #2
  and      x11, x11, #0xfffffffffffffff0
  sub      x10, x10, x11
  add      x12, x1, x11
  sub      x11, x10, x8
  add      x8, x12, x8
  add      x10, x8, #2
  tbz      w11, #4, L_85758dec
L_8575906c:
  ldrb     w8, [x10]
  ldrb     w12, [x10, #1]
  ldrb     w13, [x10, #2]
  ldrb     w14, [x10, #3]
  strb     w8, [x9]
  ldrb     w8, [x10, #4]
  strb     w12, [x9, #1]
  strb     w13, [x9, #2]
  strb     w14, [x9, #3]
  ldrb     w12, [x10, #5]
  ldrb     w13, [x10, #6]
  ldrb     w14, [x10, #7]
  strb     w8, [x9, #4]
  ldrb     w8, [x10, #8]
  strb     w12, [x9, #5]
  strb     w13, [x9, #6]
  strb     w14, [x9, #7]
  ldrb     w12, [x10, #9]
  ldrb     w13, [x10, #0xa]
  ldrb     w14, [x10, #0xb]
  strb     w8, [x9, #8]
  ldrb     w8, [x10, #0xc]
  strb     w12, [x9, #9]
  strb     w13, [x9, #0xa]
  strb     w14, [x9, #0xb]
  ldrb     w12, [x10, #0xd]
  ldrb     w13, [x10, #0xe]
  ldrb     w14, [x10, #0xf]
  add      x10, x10, #0x10
  strb     w8, [x9, #0xc]
  add      x8, x9, #0x10
  strb     w12, [x9, #0xd]
  strb     w13, [x9, #0xe]
  strb     w14, [x9, #0xf]
  mov      x9, x8
  tbz      w11, #3, L_85758df0
L_857590fc:
  ldrb     w8, [x10]
  ldrb     w12, [x10, #1]
  ldrb     w13, [x10, #2]
  ldrb     w14, [x10, #3]
  strb     w8, [x9]
  ldrb     w8, [x10, #4]
  strb     w12, [x9, #1]
  strb     w13, [x9, #2]
  strb     w14, [x9, #3]
  ldrb     w12, [x10, #5]
  ldrb     w13, [x10, #6]
  ldrb     w14, [x10, #7]
  add      x10, x10, #8
  strb     w8, [x9, #4]
  add      x8, x9, #8
  strb     w12, [x9, #5]
  strb     w13, [x9, #6]
  strb     w14, [x9, #7]
  mov      x9, x8
  tbz      w11, #2, L_85758df4
L_8575914c:
  ldrb     w8, [x10]
  ldrb     w12, [x10, #1]
  ldrb     w13, [x10, #2]
  ldrb     w14, [x10, #3]
  add      x10, x10, #4
  strb     w8, [x9]
  add      x8, x9, #4
  strb     w12, [x9, #1]
  strb     w13, [x9, #2]
  strb     w14, [x9, #3]
  mov      x9, x8
  tbz      w11, #1, L_85758df8
L_8575917c:
  ldrb     w8, [x10]
  add      x13, x9, #2
  ldrb     w12, [x10, #1]
  add      x10, x10, #2
  strb     w8, [x9]
  strb     w12, [x9, #1]
  mov      x9, x13
  tbz      w11, #0, L_857591a4
L_8575919c:
  ldrb     w8, [x10]
L_857591a0:
  strb     w8, [x9]
L_857591a4:
  ret      
strcmp:
  b        L_857591b4
L_857591ac:
  add      x0, x0, #1
  add      x1, x1, #1
L_857591b4:
  ldrb     w8, [x0]
  ldrb     w9, [x1]
  cmp      w8, #0
  ccmp     w8, w9, #0, ne
  b.eq     L_857591ac
  sub      w0, w8, w9
  ret      
strlcpy:
  cbz      x2, L_857591f0
  sub      x9, x2, #1
  eor      w8, w1, w0
  tst      x8, #7
  b.eq     L_857591f8
  mov      x8, x9
  mov      x9, x0
  b        L_857592b0
L_857591f0:
  mov      x9, x0
  b        L_857592b8
L_857591f8:
  mov      x11, xzr
  b        L_85759204
L_85759200:
  add      x11, x11, #1
L_85759204:
  add      x10, x1, x11
  subs     x8, x9, x11
  b.eq     L_85759228
  and      x12, x10, #7
  cbz      x12, L_85759228
  ldrb     w12, [x10]
  strb     w12, [x0, x11]
  cbnz     w12, L_85759200
  b        L_85759230
L_85759228:
  cmp      x9, x11
  b.eq     L_85759288
L_85759230:
  ldrb     w12, [x10]
  add      x9, x0, x11
  cbz      w12, L_85759290
  mov      x13, #-0x101010101010102
  mov      x12, xzr
  movk     x13, #0xfeff
  b        L_85759274
L_8575924c:
  add      x15, x1, x12
  ldr      x15, [x15, x11]
  add      x16, x15, x13
  bic      x16, x16, x15
  tst      x16, #-0x7f7f7f7f7f7f7f80
  b.ne     L_8575927c
  add      x16, x0, x12
  add      x12, x12, #8
  mov      x8, x14
  str      x15, [x16, x11]
L_85759274:
  subs     x14, x8, #8
  b.hs     L_8575924c
L_8575927c:
  add      x9, x9, x12
  add      x1, x10, x12
  b        L_857592b0
L_85759288:
  mov      x8, xzr
  add      x9, x0, x11
L_85759290:
  mov      x1, x10
  b        L_857592b0
L_85759298:
  ldrb     w10, [x1]
  strb     w10, [x9]
  cbz      w10, L_857592b4
  sub      x8, x8, #1
  add      x1, x1, #1
  add      x9, x9, #1
L_857592b0:
  cbnz     x8, L_85759298
L_857592b4:
  strb     wzr, [x9]
L_857592b8:
  stp      x19, x30, [sp, #-0x10]!
  sub      x19, x9, x0
  mov      x0, x1
  bl       strlen
  add      x0, x19, x0
  ldp      x19, x30, [sp], #0x10
  ret      
strlen:
  mov      x8, x0
  b        L_857592e8
L_857592dc:
  ldrb     w9, [x8]
  cbz      w9, L_8575931c
  add      x8, x8, #1
L_857592e8:
  tst      x8, #7
  b.ne     L_857592dc
  mov      x9, #-0x101010101010102
  sub      x8, x8, #9
  movk     x9, #0xfeff
L_857592fc:
  ldur     x10, [x8, #9]
  add      x8, x8, #8
  add      x11, x10, x9
  bic      x10, x11, x10
  tst      x10, #-0x7f7f7f7f7f7f7f80
  b.eq     L_857592fc
L_85759314:
  ldrb     w9, [x8, #1]!
  cbnz     w9, L_85759314
L_8575931c:
  sub      x0, x8, x0
  ret      
strncmp:
  cbz      x2, L_85759364
  mov      w8, #1
  sub      x8, x8, x2
  b        L_85759350
L_85759334:
  cmp      w10, w9
  b.ne     L_8575935c
  cbz      x8, L_8575935c
  cbz      w9, L_8575935c
  add      x0, x0, #1
  add      x1, x1, #1
  add      x8, x8, #1
L_85759350:
  ldrb     w10, [x0]
  ldrb     w9, [x1]
  cbnz     w10, L_85759334
L_8575935c:
  sub      w0, w10, w9
  ret      
L_85759364:
  mov      w0, wzr
  ret
