#include <Base.h>

// Layout offsets inside FD.SHIM

#ifndef SHIM_FD_OFFSET
#error "SHIM_FD_OFFSET must be defined by BootShimPkg.dsc"
#endif

#ifndef SHIM_CONFIG_OFFSET
#error "SHIM_CONFIG_OFFSET must be defined by BootShimPkg.dsc"
#endif

#ifdef ENABLE_HYP
  #ifndef SHIM_HYP_OFFSET
  #error "SHIM_HYP_OFFSET must be defined by BootShimPkg.dsc when ENABLE_HYP is set"
  #endif
#endif

typedef VOID (*UEFI_ENTRY_POINT)(
  IN VOID   *BootConfigBuffer,
  IN UINTN  BootConfigSize
  );

STATIC
VOID
FastCopy64 (
  OUT VOID        *Destination,
  IN  CONST VOID  *Source,
  IN  UINTN       Length
  )
{
  UINT64        *Dst = (UINT64 *)Destination;
  CONST UINT64  *Src = (CONST UINT64 *)Source;
  UINTN         Count = Length / sizeof (UINT64);

  while (Count-- > 0) {
    *Dst++ = *Src++;
  }
}

STATIC
VOID
SyncCacheAndJump (
  IN UINTN  EntryAddress,
  IN VOID   *BootConfigBuffer,
  IN UINTN  BootConfigSize
  )
{
  UEFI_ENTRY_POINT  UefiEntry = (UEFI_ENTRY_POINT)EntryAddress;

  // Ensure all stores are visible
  __asm__ __volatile__ ("dsb sy" : : : "memory");

  // Invalidate instruction cache so CPU fetches fresh instructions
  __asm__ __volatile__ ("ic iallu" : : : "memory");
  __asm__ __volatile__ ("dsb sy" : : : "memory");
  __asm__ __volatile__ ("isb" : : : "memory");

  // Jump to EFI
  UefiEntry (BootConfigBuffer, BootConfigSize);
}

STATIC
VOID
PlatformEarlyInit (
  IN VOID  *Fdt
  )
{
    
}

VOID
BootShimMain (
  IN UINTN  ShimBase,
  IN VOID   *Fdt
  )
{
  PlatformEarlyInit (Fdt);

  FastCopy64 (
    (VOID *)SHIM_FD_TARGET_ADDR,
    (CONST VOID *)(ShimBase + SHIM_FD_OFFSET),
    SHIM_FD_SIZE
    );

  FastCopy64 (
    (VOID *)SHIM_CONFIG_TARGET_ADDR,
    (CONST VOID *)(ShimBase + SHIM_CONFIG_OFFSET),
    SHIM_CONFIG_SIZE
    );

#ifdef ENABLE_HYP
  FastCopy64 (
    (VOID *)SHIM_HYP_TARGET_ADDR,
    (CONST VOID *)(ShimBase + SHIM_HYP_OFFSET),
    SHIM_HYP_SIZE
    );
#endif

  SyncCacheAndJump (SHIM_FD_TARGET_ADDR, SHIM_CONFIG_ADDR, SHIM_CONFIG_SIZE);
}
