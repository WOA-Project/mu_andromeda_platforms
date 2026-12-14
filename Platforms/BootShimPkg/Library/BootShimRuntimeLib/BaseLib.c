/** @file
  BaseLib functions used in BootShim.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Base.h>
#include <Library/BaseLib.h>

VOID
EFIAPI
CpuDeadLoop (
  VOID
  )
{
  volatile UINTN  Index;

  for (Index = 0; Index == 0;) {
    __asm__ __volatile__ ("wfe" ::: "memory");
  }
}

VOID
EFIAPI
MemoryFence (
  VOID
  )
{
  __asm__ __volatile__ ("dsb sy" ::: "memory");
}

UINTN
EFIAPI
AsciiStrLen (
  IN CONST CHAR8  *String
  )
{
  UINTN  Length;

  for (Length = 0; String[Length] != '\0'; Length++) {
  }

  return Length;
}

UINTN
EFIAPI
StrLen (
  IN CONST CHAR16  *String
  )
{
  UINTN  Length;

  for (Length = 0; String[Length] != L'\0'; Length++) {
  }

  return Length;
}

INTN
EFIAPI
AsciiStrnCmp (
  IN CONST CHAR8  *FirstString,
  IN CONST CHAR8  *SecondString,
  IN UINTN        Length
  )
{
  for ( ; Length != 0; Length--, FirstString++, SecondString++) {
    if ((*FirstString != *SecondString) || (*FirstString == '\0')) {
      return (INTN)(UINT8)*FirstString - (INTN)(UINT8)*SecondString;
    }
  }

  return 0;
}
