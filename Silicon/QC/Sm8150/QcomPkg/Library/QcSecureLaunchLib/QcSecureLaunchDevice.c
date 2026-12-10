/** @file
  On-device inputs for the Secure Launch memory derivation: the RAM partition
  table.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Base.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/EFIRamPartition.h>

#include "QcSecureLaunchConstants.h"
#include "QcSecureLaunchInternal.h"

// Reads and logs the RAM partition count at ReadyToBoot. The table is not kept:
// the memory list is currently static and nothing consumes it. A missing RAM
// partition protocol is logged, not fatal.
VOID
QcSlReadDeviceInputs (
  VOID
  )
{
  EFI_RAMPARTITION_PROTOCOL  *RamPartition;
  RamPartitionEntry          *Partitions;
  UINT32                     Count;
  EFI_STATUS                 Status;

  Status = gBS->LocateProtocol (&gEfiRamPartitionProtocolGuid, NULL, (VOID **)&RamPartition);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RAM partition protocol unavailable (%r)\n", Status));
    return;
  }

  Count  = 0;
  Status = RamPartition->GetRamPartitions (RamPartition, NULL, &Count);
  if ((Status != EFI_BUFFER_TOO_SMALL) || (Count == 0)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RAM partition count unavailable (%r)\n", Status));
    return;
  }

  Partitions = AllocatePool ((UINTN)Count * sizeof (RamPartitionEntry));
  if (Partitions == NULL) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RAM partition buffer allocation failed\n"));
    return;
  }

  Status = RamPartition->GetRamPartitions (RamPartition, Partitions, &Count);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "QcSecureLaunchLib: RAM partition read failed (%r)\n", Status));
  } else {
    DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: %d RAM partitions\n", Count));
  }

  FreePool (Partitions);
}
