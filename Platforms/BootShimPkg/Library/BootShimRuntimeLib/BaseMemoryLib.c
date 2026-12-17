/** @file
  BaseMemoryLib for BootShim.

  With the MMU off all memory is Device memory: no unaligned accesses and no
  DC ZVA. Buffers are copied or filled 8 bytes at a time when both sides
  are 8-byte aligned (the framebuffer is copied this way), byte by byte
  otherwise.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/BaseMemoryLib.h>

VOID *
EFIAPI
CopyMem (
  OUT VOID       *DestinationBuffer,
  IN CONST VOID  *SourceBuffer,
  IN UINTN       Length
  )
{
  volatile UINT8        *Destination8;
  CONST volatile UINT8  *Source8;
  volatile UINT64       *Destination64;
  CONST volatile UINT64 *Source64;

  if ((Length == 0) || (DestinationBuffer == SourceBuffer)) {
    return DestinationBuffer;
  }

  Destination8 = (volatile UINT8 *)DestinationBuffer;
  Source8      = (CONST volatile UINT8 *)SourceBuffer;

  if ((Destination8 > Source8) && (Destination8 < Source8 + Length)) {
    //
    // Overlapping, destination above the source: copy backwards.
    //
    while (Length-- != 0) {
      Destination8[Length] = Source8[Length];
    }

    return DestinationBuffer;
  }

  if ((((UINTN)Destination8 | (UINTN)Source8) & 7) == 0) {
    Destination64 = (volatile UINT64 *)Destination8;
    Source64      = (CONST volatile UINT64 *)Source8;
    for ( ; Length >= 8; Length -= 8) {
      *Destination64++ = *Source64++;
    }

    Destination8 = (volatile UINT8 *)Destination64;
    Source8      = (CONST volatile UINT8 *)Source64;
  }

  while (Length-- != 0) {
    *Destination8++ = *Source8++;
  }

  return DestinationBuffer;
}

VOID *
EFIAPI
SetMem (
  OUT VOID  *Buffer,
  IN UINTN  Length,
  IN UINT8  Value
  )
{
  volatile UINT8   *Buffer8;
  volatile UINT64  *Buffer64;
  UINT64           Value64;

  Buffer8 = (volatile UINT8 *)Buffer;

  if (((UINTN)Buffer8 & 7) == 0) {
    Value64  = Value * 0x0101010101010101ULL;
    Buffer64 = (volatile UINT64 *)Buffer8;
    for ( ; Length >= 8; Length -= 8) {
      *Buffer64++ = Value64;
    }

    Buffer8 = (volatile UINT8 *)Buffer64;
  }

  while (Length-- != 0) {
    *Buffer8++ = Value;
  }

  return Buffer;
}

VOID *
EFIAPI
ZeroMem (
  OUT VOID  *Buffer,
  IN UINTN  Length
  )
{
  return SetMem (Buffer, Length, 0);
}

INTN
EFIAPI
CompareMem (
  IN CONST VOID  *DestinationBuffer,
  IN CONST VOID  *SourceBuffer,
  IN UINTN       Length
  )
{
  CONST UINT8  *Destination8;
  CONST UINT8  *Source8;

  Destination8 = (CONST UINT8 *)DestinationBuffer;
  Source8      = (CONST UINT8 *)SourceBuffer;
  for ( ; Length != 0; Length--, Destination8++, Source8++) {
    if (*Destination8 != *Source8) {
      return (INTN)*Destination8 - (INTN)*Source8;
    }
  }

  return 0;
}
