/** @file
  ShimUfsLib: polling UFS host controller access, to reinitialize UFS for
  UEFI and to read it from the boot menu. One instance per SoC
  (Library/ShimUfsLib<Soc>).

  Runs in BootShim: MMU and D-cache off, no constructors, at EL2 or EL1.
  DMA buffers come from MemoryAllocationLib (BootShim scratch memory).

  SPDX-License-Identifier: MIT
**/

#ifndef SHIM_UFS_LIB_H_
#define SHIM_UFS_LIB_H_

#include <Uefi.h>

/**
  Use the controller and link the boot loader left up, without resetting
  them.
**/
EFI_STATUS
ShimUfsPrepareInherited (
  VOID
  );

/**
  Reset and fully reinitialize the controller, PHY, link and device.
**/
EFI_STATUS
ShimUfsReinitialize (
  VOID
  );

/**
  Stop DMA and check the controller is ready for the next stage.
**/
EFI_STATUS
ShimUfsFinish (
  VOID
  );

//
// Polling transport for a single serialized read-only session.
//
EFI_STATUS ShimUfsTransportOpen (VOID);
EFI_STATUS ShimUfsTransportClose (VOID);
EFI_STATUS ShimUfsTransportDescriptor (IN UINT8 Idn, IN UINT8 Index, OUT UINT8 *Descriptor);
EFI_STATUS ShimUfsTransportReadBlock (
  IN UINT8   Lun,
  IN UINT64  Lba,
  IN UINT32  BlockSize,
  OUT VOID   *DmaBuffer
  );

#endif
