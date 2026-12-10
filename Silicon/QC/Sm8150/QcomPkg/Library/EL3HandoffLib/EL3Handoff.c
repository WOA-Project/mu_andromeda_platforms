/** @file
  EL2 -> EL3 for the SM8150 Surface Duo secure monitor.

  Runs entirely from non-secure EL2:

  1. One SMC id 3 (mon_dump_context) is issued with the destination aimed at
     saved_scr[]; whichever world label SCR_EL3 currently has, it ends with
     SCR_EL3.NS == 0 and a64_in_use restored to 1. From then on the secure
     dispatch (SMC ids 1..0x42) is reachable from EL2.
  2. A second id 3 writes two 1 GiB block descriptors into the EL3 L1 table:
     SPSR_EL2 lands in L1[idx-1] (RW alias of the payload's 1 GiB), ELR_EL2
     lands in L1[idx] (read-only, EL3-executable), and SP_EL2 restores L1[idx-2]
     with the original value. dest = &L1[idx] - 0x218, with idx in {2,3} so the
     memset never clobbers L1[0].
  3. SMC id 1 sub 6 (construct_lower_el_context) sets ELR_EL3/SPSR_EL3 (EL3h)/
     SCR_EL3 and ERETs to the payload at EL3. The payload writes a magic and
     ERETs back to El3Trampoline at EL2.

  Layout constants:
    L1 table               0x1c02f000 (prebuilt, L1[0]=0x1c030003)
    saved_scr[]            0x1c0290c0, a64_in_use 0x1c029130, sec_ctx 0x1c029138
    init dest              0x1c028f28 = a64_in_use - 0x208
    block RO+X (1 GiB)     BIT(30*k) | 0x795
    block RW alias         BIT(30*k) | 0x715

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/EL3HandoffLib.h>
#include <Library/DebugLib.h>
#include <Library/EL2HandoffLib.h>

#define L1_BASE        0x1c02f000ULL
#define INIT_DEST      0x1c028f28ULL
#define RESTORE_ENTRY  0x1c030003ULL
#define MAGIC          0xDEADBEEFCAFEF00DULL
#define ATTR_ROX       0x795ULL
#define ATTR_RW        0x715ULL
#define LIT_OFF        0x38U

/*
 * Two identity-mapped pages below 4 GiB, in the RTIC RAM partition between
 * the RTIC MP blob (0x89C00000) and DTB (0x8A000000) 2 MiB regions. No Boot
 * Services allocator is used, so this works in SEC/PrePi. Override on the
 * command line if the partition layout changes.
 */
#ifndef EL3_POC_PAGES_BASE
#define EL3_POC_PAGES_BASE  0x89E00000ULL
#endif

extern VOID    El2Smc3 (UINT64 Dest, UINT64 FakeSp, UINT64 ElrEl2, UINT64 SpsrEl2);
extern VOID    El3Enter (UINT64 Payload, UINT64 X2, UINT64 X3, UINT64 X4,
                         UINT64 X5, UINT64 X6);
extern VOID    El3Trampoline (VOID);

UINT64  gEl3Daif;

/* ldr x0,sp / mov sp,x0 / ldr x1,magic / ldr x2,mail / str x1,[x2]
   ldr x0,tramp / msr elr_el3,x0 / mov x0,#0x3c9 / msr spsr_el3,x0
   mov x0,#0xe01 / msr scr_el3,x0 / dsb sy / isb / eret */
STATIC CONST UINT8  mPayload[] = {
  0xc0, 0x01, 0x00, 0x58, 0x1f, 0x00, 0x00, 0x91,
  0xc1, 0x01, 0x00, 0x58, 0xe2, 0x01, 0x00, 0x58,
  0x41, 0x00, 0x00, 0xf9, 0xe0, 0x01, 0x00, 0x58,
  0x20, 0x40, 0x1e, 0xd5, 0x20, 0x79, 0x80, 0xd2,
  0x00, 0x40, 0x1e, 0xd5, 0x20, 0xc0, 0x81, 0xd2,
  0x00, 0x11, 0x1e, 0xd5, 0x9f, 0x3f, 0x03, 0xd5,
  0xdf, 0x3f, 0x03, 0xd5, 0xe0, 0x03, 0x9f, 0xd6
};

STATIC
VOID
CleanForEl3 (
  IN UINTN  Base,
  IN UINTN  Len
  )
{
  UINTN  A;

  for (A = Base & ~(UINTN)63; A < Base + Len; A += 64) {
    __asm__ volatile ("dc civac, %0" :: "r" (A) : "memory");
  }

  __asm__ volatile ("dsb sy\n ic iallu\n dsb sy\n isb" ::: "memory");
}

/**
  Returns the two fixed, identity-mapped pages used for the payload. The
  address must resolve inside the 0x80000000..0xFFFFFFFF 1 GiB block.
**/
STATIC
EFI_STATUS
GetEl3Pages (
  OUT UINT64  *Pa
  )
{
  UINT64  Base = EL3_POC_PAGES_BASE;

  if (((Base & 0xFFF) != 0) ||
      (Base < 0x80000000ULL) ||
      (Base + 0x2000 > 0x100000000ULL)) {
    return EFI_INVALID_PARAMETER;
  }

  *Pa = Base;
  return EFI_SUCCESS;
}

/**
  Execute one payload at EL3 and return. TRUE if the payload ran.
**/
BOOLEAN
El3Run (
  VOID
  )
{
  EFI_STATUS  Status;
  UINT64      Pa;
  UINT64      AliasBase;
  UINT64      AliasPa;
  UINT64      MailPa;
  UINT64      Idx;
  UINT64      Dest;
  UINT8       *Page;

  Status = GetEl3Pages (&Pa);
  if (EFI_ERROR (Status)) {
    return FALSE;
  }

  Page    = (UINT8 *)(UINTN)Pa;
  Idx     = Pa >> 30;
  AliasBase = (Idx - 1) << 30;
  AliasPa   = AliasBase + (Pa - (Idx << 30));
  MailPa    = AliasPa + 0x1400;

  ZeroMem (Page, 0x2000);
  *(volatile UINT8 *)(Page + 0x100) = 0x5A;
  if (*(volatile UINT8 *)(Page + 0x100) != 0x5A) {
    return FALSE;
  }

  CopyMem (Page, mPayload, sizeof (mPayload));

  *(UINT64 *)(Page + LIT_OFF + 0x00) = AliasPa + 0x1800;         /* sp */
  *(UINT64 *)(Page + LIT_OFF + 0x08) = MAGIC;                    /* value */
  *(UINT64 *)(Page + LIT_OFF + 0x10) = MailPa;                   /* mailbox */
  *(UINT64 *)(Page + LIT_OFF + 0x18) = (UINT64)(UINTN)El3Trampoline;

  CleanForEl3 ((UINTN)Pa, 0x2000);

  DEBUG ((DEBUG_INFO, "El3Run\n"));

  /* 1: force SEC.NS=0 (and a64_in_use=1) regardless of current world label. */
  DEBUG ((DEBUG_INFO, "El3Run: INIT_DEST\n"));
  El2Smc3 (INIT_DEST, 1, 0, 0);
  DEBUG ((DEBUG_INFO, "El3Run: INIT_DEST returned\n"));

  /* 2: install RO+X payload block, RW alias block, restore the eaten entry. */
  Dest = L1_BASE + (Idx * 8) - 0x218;

  DEBUG ((DEBUG_INFO, "El3Run: L1 map dest %lx\n", Dest));
  El2Smc3 (Dest,
           RESTORE_ENTRY,
           (Idx << 30) | ATTR_ROX,
           (Idx << 30) | ATTR_RW);

  DEBUG ((DEBUG_INFO, "El3Run: L1 map returned\n"));

  /* 3: construct an EL3h frame and ERET to the payload. */
  DEBUG ((DEBUG_INFO, "El3Run: El3Enter payload %lx\n", Pa));
  El3Enter (Pa, 0, 0, 0, 0, 0);

  DEBUG ((DEBUG_INFO, "El3Run: back at EL2\n"));

  CleanForEl3 ((UINTN)Pa, 0x2000);

  /* Read the mailbox through the identity mapping that EL2 already has. */
  return (*(volatile UINT64 *)(Page + 0x1400) == MAGIC);
}