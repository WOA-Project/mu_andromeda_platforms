/** @file

  Internal contract between the EL1 driver and the EL2 sandbox trampoline.

  The trampoline is copied into QHEE's syscall slot and is called by QHEE's
  dispatcher as a normal AArch64 function. It turns the EL2 MMU off, calls the
  body at EL2 with the MMU off, comes back, re-enables the MMU and returns to
  the dispatcher. The body saves and restores the EL2 system registers, runs
  the caller's function, restores the hijacked syscall range and clears the
  one-shot RTIC gate.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef EL2_SANDBOX_H_
#define EL2_SANDBOX_H_

#include <Uefi.h>

typedef struct {
  UINT64    Body;       // EL2 body entry, patched by EL1
  UINT64    Func;       // caller's EL2 function
  UINT64    Arg;        // argument for Func
  UINT64    Stack;      // scratch stack top
  UINT64    Magic;      // per-call value
  UINT64    Seen;       // body writes Magic here after Func returns
  UINT64    RetVal;     // Func's return value
  UINT64    StartVal;   // original hyp_syscall_start
  UINT64    EndVal;     // original hyp_syscall_end
  UINT64    Gate;       // sDTBLocationSyscallServed address
} EL2_SANDBOX_CTX;

#define EL2_CTX_BODY     0x00
#define EL2_CTX_FUNC     0x08
#define EL2_CTX_ARG      0x10
#define EL2_CTX_STACK    0x18
#define EL2_CTX_MAGIC    0x20
#define EL2_CTX_SEEN     0x28
#define EL2_CTX_RETVAL   0x30
#define EL2_CTX_STARTVAL 0x38
#define EL2_CTX_ENDVAL   0x40
#define EL2_CTX_GATE     0x48

// Offset of the ctx literal inside the copied trampoline blob.
#define EL2_BLOB_CTX_LITERAL  0x70

// Offset of the handler inside the copied trampoline blob (record size).
#define EL2_BLOB_HANDLER      0x18

#endif
