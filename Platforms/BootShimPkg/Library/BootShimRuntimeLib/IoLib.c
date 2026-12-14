/** @file
  IoLib MMIO functions for BootShim: naturally aligned volatile accesses,
  each write followed by a full barrier so register writes complete in
  program order.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/IoLib.h>

#define MMIO_BARRIER()  __asm__ __volatile__ ("dsb sy" ::: "memory")

UINT8
EFIAPI
MmioRead8 (
  IN UINTN  Address
  )
{
  return *(volatile CONST UINT8 *)Address;
}

UINT8
EFIAPI
MmioWrite8 (
  IN UINTN  Address,
  IN UINT8  Value
  )
{
  *(volatile UINT8 *)Address = Value;
  MMIO_BARRIER ();
  return Value;
}

UINT16
EFIAPI
MmioRead16 (
  IN UINTN  Address
  )
{
  return *(volatile CONST UINT16 *)Address;
}

UINT16
EFIAPI
MmioWrite16 (
  IN UINTN   Address,
  IN UINT16  Value
  )
{
  *(volatile UINT16 *)Address = Value;
  MMIO_BARRIER ();
  return Value;
}

UINT32
EFIAPI
MmioRead32 (
  IN UINTN  Address
  )
{
  return *(volatile CONST UINT32 *)Address;
}

UINT32
EFIAPI
MmioWrite32 (
  IN UINTN   Address,
  IN UINT32  Value
  )
{
  *(volatile UINT32 *)Address = Value;
  MMIO_BARRIER ();
  return Value;
}

UINT32
EFIAPI
MmioOr32 (
  IN UINTN   Address,
  IN UINT32  OrData
  )
{
  return MmioWrite32 (Address, MmioRead32 (Address) | OrData);
}

UINT32
EFIAPI
MmioAnd32 (
  IN UINTN   Address,
  IN UINT32  AndData
  )
{
  return MmioWrite32 (Address, MmioRead32 (Address) & AndData);
}

UINT32
EFIAPI
MmioAndThenOr32 (
  IN UINTN   Address,
  IN UINT32  AndData,
  IN UINT32  OrData
  )
{
  return MmioWrite32 (Address, (MmioRead32 (Address) & AndData) | OrData);
}

UINT64
EFIAPI
MmioRead64 (
  IN UINTN  Address
  )
{
  return *(volatile CONST UINT64 *)Address;
}

UINT64
EFIAPI
MmioWrite64 (
  IN UINTN   Address,
  IN UINT64  Value
  )
{
  *(volatile UINT64 *)Address = Value;
  MMIO_BARRIER ();
  return Value;
}
