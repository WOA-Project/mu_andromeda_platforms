/** @file
  Helpers shared by the QHYP C sources: fixed-width aliases, system register
  access, barriers and byte/word extraction, written in portable GNU C for
  AArch64 (clang or gcc).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_COMPAT_H_
#define QHYP_COMPAT_H_

//
// The decompiler expresses device-register accesses through computed base
// pointers as plain _DWORD/_QWORD dereferences. They are volatile-qualified so
// every such access is emitted exactly as written (no merging or elision);
// for ordinary memory this only costs optimisation, never correctness.
//
typedef volatile unsigned char       _BYTE;
typedef volatile unsigned short      _WORD;
typedef volatile unsigned int        _DWORD;
typedef volatile unsigned long long  _QWORD;
typedef unsigned char                _BOOL1;
typedef unsigned int                 _BOOL4;
typedef unsigned long long           _BOOL8;
typedef __uint128_t                  _OWORD;

typedef _Bool bool;

#define QHYP_NORETURN  __attribute__((noreturn))
#define QHYP_UNUSED    __attribute__((unused))

//
// Memory mapped I/O.
//
#define QHYP_MMIO8(a)   (*(volatile unsigned char *)(unsigned long)(a))
#define QHYP_MMIO16(a)  (*(volatile unsigned short *)(unsigned long)(a))
#define QHYP_MMIO32(a)  (*(volatile unsigned int *)(unsigned long)(a))
#define QHYP_MMIO64(a)  (*(volatile unsigned long long *)(unsigned long)(a))

//
// System registers. The register name is passed through to the assembler.
//
#define _ReadStatusReg(r)                                         \
  ({ unsigned long long __v;                                      \
     __asm__ volatile ("mrs %0, " #r : "=r" (__v) :: "memory");   \
     __v; })
#define _WriteStatusReg(r, v)                                     \
  do { unsigned long long __v = (unsigned long long)(v);          \
       __asm__ volatile ("msr " #r ", %0" :: "r" (__v) : "memory"); \
  } while (0)

//
// Barriers. The argument is the CRm option field (0xF = SY, 0xB = ISH...).
//
#define __qhyp_barrier(insn, opt)                                 \
  do {                                                            \
    switch (opt) {                                                \
      case 0xF: __asm__ volatile (insn " sy" ::: "memory"); break;  \
      case 0xE: __asm__ volatile (insn " st" ::: "memory"); break;  \
      case 0xD: __asm__ volatile (insn " ld" ::: "memory"); break;  \
      case 0xB: __asm__ volatile (insn " ish" ::: "memory"); break; \
      case 0xA: __asm__ volatile (insn " ishst" ::: "memory"); break; \
      case 0x9: __asm__ volatile (insn " ishld" ::: "memory"); break; \
      case 0x7: __asm__ volatile (insn " nsh" ::: "memory"); break; \
      case 0x3: __asm__ volatile (insn " osh" ::: "memory"); break; \
      default:  __asm__ volatile (insn " sy" ::: "memory"); break;  \
    }                                                             \
  } while (0)
#define __dsb(o)  __qhyp_barrier ("dsb", (o))
#define __dmb(o)  __qhyp_barrier ("dmb", (o))
#define __isb(o)  __asm__ volatile ("isb" ::: "memory")

#define __clz(x)  ((x) ? __builtin_clz ((unsigned int)(x)) : 32)

static inline unsigned int
__ldaxr (
  volatile unsigned int  *p
  )
{
  unsigned int  v;

  __asm__ volatile ("ldaxr %w0, [%1]" : "=r" (v) : "r" (p) : "memory");
  return v;
}

static inline unsigned int
__stlxr (
  unsigned int           v,
  volatile unsigned int  *p
  )
{
  unsigned int  r;

  __asm__ volatile ("stlxr %w0, %w1, [%2]" : "=&r" (r) : "r" (v), "r" (p) : "memory");
  return r;
}

//
// Partial access to scalars (little endian).
//
#define LOBYTE(x)    (*((_BYTE *)&(x)))
#define LOWORD(x)    (*((_WORD *)&(x)))
#define LODWORD(x)   (*((_DWORD *)&(x)))
#define HIBYTE(x)    (*((_BYTE *)&(x) + sizeof (x) - 1))
#define HIWORD(x)    (*((_WORD *)&(x) + sizeof (x) / 2 - 1))
#define HIDWORD(x)   (*((_DWORD *)&(x) + 1))
#define BYTEn(x, n)  (*((_BYTE *)&(x) + (n)))
#define WORDn(x, n)  (*((_WORD *)&(x) + (n)))
#define BYTE1(x)     BYTEn (x, 1)
#define BYTE2(x)     BYTEn (x, 2)
#define BYTE3(x)     BYTEn (x, 3)
#define BYTE4(x)     BYTEn (x, 4)
#define BYTE5(x)     BYTEn (x, 5)
#define BYTE6(x)     BYTEn (x, 6)
#define WORD1(x)     WORDn (x, 1)
#define WORD2(x)     WORDn (x, 2)
#define SBYTE1(x)    (*((signed char *)&(x) + 1))
#define SHIDWORD(x)  (*((int *)&(x) + 1))
#define SLODWORD(x)  (*((int *)&(x)))
#define SLOBYTE(x)   (*((signed char *)&(x)))
#define SLOWORD(x)   (*((short *)&(x)))

#define qmemcpy(d, s, n)  memcpy ((d), (s), (n))

#define __PAIR64__(hi, lo)  (((unsigned long long)(unsigned int)(hi) << 32) | (unsigned int)(lo))

// Carry out of an unsigned addition.
#define __CFADD__(x, y)  ((__typeof__ (x))((x) + (y)) < (x))

// Signed overflow of a subtraction.
#define __OFSUB__(x, y)  ({ __typeof__ (x) __r; __builtin_sub_overflow ((x), (y), &__r); })

#endif
