/** @file
  Builds the AArch64 bridge injected into winload's transfer-to-kernel path to
  hand EL2 back to QHEE when no hypervisor will launch.

  The bridge is appended after the existing errata transfer shellcode, which
  exits (by its own relative branch) to the instruction right after itself -
  i.e. onto this bridge - so no errata bytes are disturbed. The register state
  on entry to the bridge is exactly what the errata shellcode hands to the real
  transfer routine today, so capturing it here and restoring it unchanged
  reproduces that hand-off precisely.

  Flow (boot CPU, at EL2 when entered):
    * save winload's x0..x30 and SP, plus the transfer-routine entry and the
      hypervisor decision-byte address, into the resident gQcQheeResumeCtx;
    * call the resident QcQheeTransferHook;
    * if it returns (the hypervisor will launch) restore the saved state and
      branch to the real transfer routine - an unchanged EL2 boot;
    * otherwise it never returns: EL2 is handed back to QHEE, which drops to
      EL1 at the resume shim, which restores the same saved state and branches
      to the transfer routine at EL1.

  x16/x17 are used as scratch; their winload values are saved and restored like
  the rest. No hardcoded winload offsets: the decision byte, the transfer-
  routine entry and the resident addresses are all passed in.

  Copyright (c) 2024 DuoWoA authors
  SPDX-License-Identifier: MIT
**/
#include <Uefi.h>
#include <Library/DebugLib.h>

#include "QcQheeHandBackInternal.h"

// AArch64 encoders (64-bit forms).
STATIC UINT32 EncMovz (UINT32 Rd, UINT16 Imm, UINT32 Shift) { return 0xD2800000u | ((Shift/16) << 21) | ((UINT32)Imm << 5) | Rd; }
STATIC UINT32 EncMovk (UINT32 Rd, UINT16 Imm, UINT32 Shift) { return 0xF2800000u | ((Shift/16) << 21) | ((UINT32)Imm << 5) | Rd; }
STATIC UINT32 EncStp  (UINT32 T1, UINT32 T2, UINT32 N, INT32 Off) { return 0xA9000000u | ((((UINT32)(Off/8)) & 0x7Fu) << 15) | (T2 << 10) | (N << 5) | T1; }
STATIC UINT32 EncLdp  (UINT32 T1, UINT32 T2, UINT32 N, INT32 Off) { return 0xA9400000u | ((((UINT32)(Off/8)) & 0x7Fu) << 15) | (T2 << 10) | (N << 5) | T1; }
STATIC UINT32 EncStpPre (UINT32 T1, UINT32 T2, UINT32 N, INT32 Off) { return 0xA9800000u | ((((UINT32)(Off/8)) & 0x7Fu) << 15) | (T2 << 10) | (N << 5) | T1; }
STATIC UINT32 EncStr  (UINT32 T, UINT32 N, UINT32 Off) { return 0xF9000000u | (((Off/8) & 0xFFFu) << 10) | (N << 5) | T; }
STATIC UINT32 EncLdr  (UINT32 T, UINT32 N, UINT32 Off) { return 0xF9400000u | (((Off/8) & 0xFFFu) << 10) | (N << 5) | T; }
STATIC UINT32 EncAddImm (UINT32 Rd, UINT32 Rn, UINT32 Imm) { return 0x91000000u | ((Imm & 0xFFFu) << 10) | (Rn << 5) | Rd; }
STATIC UINT32 EncBlr  (UINT32 N) { return 0xD63F0000u | (N << 5); }
STATIC UINT32 EncB    (INT64 Rel) { return 0x14000000u | ((UINT32)((Rel / 4)) & 0x03FFFFFFu); }

// SP is register 31 in the base+offset load/store and add-immediate forms.
#define REG_SP  31

// Emit a 64-bit immediate into register Rd (movz + 3 movk).
STATIC
VOID
EmitImm64 (
  IN OUT UINT32  *Out,
  IN OUT UINTN   *Idx,
  IN UINT32      Rd,
  IN UINT64      Value
  )
{
  Out[(*Idx)++] = EncMovz (Rd, (UINT16)(Value & 0xFFFF), 0);
  Out[(*Idx)++] = EncMovk (Rd, (UINT16)((Value >> 16) & 0xFFFF), 16);
  Out[(*Idx)++] = EncMovk (Rd, (UINT16)((Value >> 32) & 0xFFFF), 32);
  Out[(*Idx)++] = EncMovk (Rd, (UINT16)((Value >> 48) & 0xFFFF), 48);
}

UINTN
EFIAPI
OslBuildQheeBridge (
  OUT UINT32  *Out,
  IN  UINTN   MaxWords,
  IN  UINT64  CtxAddr,
  IN  UINT64  HookAddr,
  IN  UINT64  TargetAddr,
  IN  UINT64  FlagAddr,
  IN  UINT64  BridgeAddr
  )
{
  UINTN   i = 0;
  INT64   Rel;

  if ((Out == NULL) || (MaxWords < QHEE_BRIDGE_WORDS)) {
    return 0;
  }

  // --- save winload register state into gQcQheeResumeCtx ---
  Out[i++] = EncStpPre (16, 17, REG_SP, -16);  // free x16/x17 as scratch
  EmitImm64 (Out, &i, 16, CtxAddr);            // x16 = &ctx

  Out[i++] = EncStp (0,  1,  16, 0);
  Out[i++] = EncStp (2,  3,  16, 16);
  Out[i++] = EncStp (4,  5,  16, 32);
  Out[i++] = EncStp (6,  7,  16, 48);
  Out[i++] = EncStp (8,  9,  16, 64);
  Out[i++] = EncStp (10, 11, 16, 80);
  Out[i++] = EncStp (12, 13, 16, 96);
  Out[i++] = EncStp (14, 15, 16, 112);
  Out[i++] = EncStp (18, 19, 16, 144);
  Out[i++] = EncStp (20, 21, 16, 160);
  Out[i++] = EncStp (22, 23, 16, 176);
  Out[i++] = EncStp (24, 25, 16, 192);
  Out[i++] = EncStp (26, 27, 16, 208);
  Out[i++] = EncStp (28, 29, 16, 224);
  Out[i++] = EncStr (30, 16, 240);

  // original x16/x17 from the stack slot, into their context positions
  Out[i++] = EncLdr (17, REG_SP, 0);           // orig x16
  Out[i++] = EncStr (17, 16, 128);
  Out[i++] = EncLdr (17, REG_SP, 8);           // orig x17
  Out[i++] = EncStr (17, 16, 136);
  Out[i++] = EncAddImm (REG_SP, REG_SP, 16);   // pop: SP back to winload's

  Out[i++] = EncAddImm (17, REG_SP, 0);        // mov x17, sp
  Out[i++] = EncStr (17, 16, QC_QHEE_RESUME_CTX_SP_OFFSET);

  EmitImm64 (Out, &i, 17, TargetAddr);         // ctx.Target
  Out[i++] = EncStr (17, 16, QC_QHEE_RESUME_CTX_TARGET_OFFSET);

  EmitImm64 (Out, &i, 17, FlagAddr);           // ctx.Flag
  Out[i++] = EncStr (17, 16, QC_QHEE_RESUME_CTX_FLAG_OFFSET);

  // --- call the resident hook; returns only if the hypervisor will launch ---
  EmitImm64 (Out, &i, 17, HookAddr);
  Out[i++] = EncBlr (17);

  // --- hypervisor-will-launch path: restore winload state, branch to Target ---
  EmitImm64 (Out, &i, 16, CtxAddr);            // rebuild x16 (hook clobbered it)
  Out[i++] = EncLdr (17, 16, QC_QHEE_RESUME_CTX_SP_OFFSET);
  Out[i++] = EncAddImm (REG_SP, 17, 0);        // mov sp, x17

  Out[i++] = EncLdp (0,  1,  16, 0);
  Out[i++] = EncLdp (2,  3,  16, 16);
  Out[i++] = EncLdp (4,  5,  16, 32);
  Out[i++] = EncLdp (6,  7,  16, 48);
  Out[i++] = EncLdp (8,  9,  16, 64);
  Out[i++] = EncLdp (10, 11, 16, 80);
  Out[i++] = EncLdp (12, 13, 16, 96);
  Out[i++] = EncLdp (14, 15, 16, 112);
  Out[i++] = EncLdp (18, 19, 16, 144);
  Out[i++] = EncLdp (20, 21, 16, 160);
  Out[i++] = EncLdp (22, 23, 16, 176);
  Out[i++] = EncLdp (24, 25, 16, 192);
  Out[i++] = EncLdp (26, 27, 16, 208);
  Out[i++] = EncLdp (28, 29, 16, 224);
  Out[i++] = EncLdr (30, 16, 240);
  Out[i++] = EncLdr (17, 16, 136);             // winload x17
  Out[i++] = EncLdr (16, 16, 128);             // winload x16 (base last)

  // b Target
  Rel      = (INT64)TargetAddr - (INT64)(BridgeAddr + i * sizeof (UINT32));
  Out[i++] = EncB (Rel);

  ASSERT (i == QHEE_BRIDGE_WORDS);
  return i;
}
