/** @file
  BootShim memory access.

  The MMU is off, so every access is to Device-nGnRnE memory and must be
  aligned (-mstrict-align). The copies go through volatile pointers so the
  compiler does not turn them into library calls.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "BootShim.h"

//
// Little-endian field readers. The PE headers sit at arbitrary offsets in
// Device memory, so read them a byte at a time.
//
UINT32
Read16 (
  IN UINTN  Address
  )
{
  volatile CONST UINT8  *Byte = (volatile CONST UINT8 *)Address;

  return (UINT32)Byte[0] | ((UINT32)Byte[1] << 8);
}

UINT32
Read32 (
  IN UINTN  Address
  )
{
  return Read16 (Address) | (Read16 (Address + 2) << 16);
}

UINT64
Read64 (
  IN UINTN  Address
  )
{
  return (UINT64)Read32 (Address) | ((UINT64)Read32 (Address + 4) << 32);
}

VOID
Write32 (
  IN UINTN   Address,
  IN UINT32  Value
  )
{
  if ((Address & 3) == 0) {
    *(volatile UINT32 *)Address = Value;
  } else {
    *(volatile UINT8 *)(Address + 0) = (UINT8)Value;
    *(volatile UINT8 *)(Address + 1) = (UINT8)(Value >> 8);
    *(volatile UINT8 *)(Address + 2) = (UINT8)(Value >> 16);
    *(volatile UINT8 *)(Address + 3) = (UINT8)(Value >> 24);
  }
}

VOID
Write64 (
  IN UINTN   Address,
  IN UINT64  Value
  )
{
  if ((Address & 7) == 0) {
    *(volatile UINT64 *)Address = Value;
  } else {
    *(volatile UINT8 *)(Address + 0) = (UINT8)Value;
    *(volatile UINT8 *)(Address + 1) = (UINT8)(Value >> 8);
    *(volatile UINT8 *)(Address + 2) = (UINT8)(Value >> 16);
    *(volatile UINT8 *)(Address + 3) = (UINT8)(Value >> 24);
    *(volatile UINT8 *)(Address + 4) = (UINT8)(Value >> 32);
    *(volatile UINT8 *)(Address + 5) = (UINT8)(Value >> 40);
    *(volatile UINT8 *)(Address + 6) = (UINT8)(Value >> 48);
    *(volatile UINT8 *)(Address + 7) = (UINT8)(Value >> 56);
  }
}

/**
  Copy Length bytes, 8 at a time when both ends allow it.
**/
VOID
CopyBytes (
  IN UINTN  Destination,
  IN UINTN  Source,
  IN UINTN  Length
  )
{
  if (((Destination | Source | Length) & 7) == 0) {
    for ( ; Length != 0; Length -= 8, Destination += 8, Source += 8) {
      *(volatile UINT64 *)Destination = *(volatile CONST UINT64 *)Source;
    }
  } else {
    for ( ; Length != 0; Length--, Destination++, Source++) {
      *(volatile UINT8 *)Destination = *(volatile CONST UINT8 *)Source;
    }
  }
}

/**
  Zero Length bytes, 8 at a time when the range allows it.
**/
VOID
ZeroBytes (
  IN UINTN  Destination,
  IN UINTN  Length
  )
{
  if (((Destination | Length) & 7) == 0) {
    for ( ; Length != 0; Length -= 8, Destination += 8) {
      *(volatile UINT64 *)Destination = 0;
    }
  } else {
    for ( ; Length != 0; Length--, Destination++) {
      *(volatile UINT8 *)Destination = 0;
    }
  }
}
