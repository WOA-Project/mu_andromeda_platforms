/** @file
  The EL2 system-register context QHEE held, captured the instant before UEFI
  overwrites it during the EL1 -> EL2 handoff (HypEl2Setup).

  These are the registers HypEl2Setup resets to UEFI's own clean EL2 state. To
  hand EL2 back to the resident QHEE later, UEFI must put QHEE's exact values
  back; they are snapshotted at the handoff, published in this HOB, and written
  back by RestoreEl2Context ().

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef EL2_SAVED_CONTEXT_H_
#define EL2_SAVED_CONTEXT_H_

#define EL2_SAVED_CONTEXT_HOB_GUID \
  { 0x5c1d8f3a, 0x9b47, 0x4e2d, { 0x8f, 0x6c, 0x21, 0xa0, 0x7e, 0x55, 0x3b, 0x94 } }

extern EFI_GUID  gEl2SavedContextHobGuid;

// Set in the Signature field once the handoff capture has run. Any other value
// means EL2 was not entered through HypEl2Setup, so the snapshot is not valid.
#define EL2_SAVED_CONTEXT_SIGNATURE  SIGNATURE_64 ('E', 'L', '2', 'C', 'T', 'X', '0', '1')

//
// Every field is UINT64 so the C layout matches the fixed byte offsets the
// HypEl2Setup capture stores to (Signature at +0x00, then +0x08 upward). Keep
// the order and the offsets in EL2Handoff.c and RestoreEl2Context () in step.
//
#pragma pack (1)
typedef struct {
  UINT64    Signature;       // +0x00
  UINT64    HcrEl2;          // +0x08
  UINT64    CptrEl2;         // +0x10
  UINT64    MdcrEl2;         // +0x18
  UINT64    SctlrEl2;        // +0x20
  UINT64    TcrEl2;          // +0x28
  UINT64    VtcrEl2;         // +0x30
  UINT64    HstrEl2;         // +0x38
  UINT64    VttbrEl2;        // +0x40
  UINT64    Ttbr0El2;        // +0x48
  UINT64    MairEl2;         // +0x50
  UINT64    AmairEl2;        // +0x58
  UINT64    CntvoffEl2;      // +0x60
  UINT64    CnthpCtlEl2;     // +0x68
  UINT64    CnthpCvalEl2;    // +0x70
  UINT64    IchHcrEl2;       // +0x78
} EL2_SAVED_CONTEXT;
#pragma pack ()

#endif
