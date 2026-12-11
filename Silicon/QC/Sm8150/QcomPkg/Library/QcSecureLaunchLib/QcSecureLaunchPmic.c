/** @file
  PMIC write for secure MOR, replayed from the SC8180X hyp.elf (TZ.XF.5.7)
  pm_app_mor_set_sdam_flag (pm_app_mor_hyp.c):

    data = pm_get_ship_mode_data ()   // ship_mode_data { SID, value, address }
    if (set == 1)
      SpmiBus_WriteLong (data->SID, 0, data->address, &data->value, 1)

  ship_mode_data is { 0x00, 0xA5, 0x0000B177 }: 0xA5 into PMIC SID 0 register
  0xB177 (an SDAM block of the primary PMIC). SC8180X and SM8150 share the
  PM8150 primary PMIC; the register is not verified on this device.

  The write goes straight to the SPMI PMIC arbiter (v5), as the SC8180X hyp's
  SPMI driver (PmicArb_FindChannel / PmicArb_ExecuteCommand) does it: the
  channel is the APID mapped to the register's peripheral, whatever EE owns it,
  and it is written through the read/write channel window ("chnls",
  0x10000 per APID) once its STATUS reports done.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "QcSecureLaunchInternal.h"

// ship_mode_data (SC8180X hyp.elf 0x857717E4).
#define QC_SL_MOR_SDAM_SID       0x00
#define QC_SL_MOR_SDAM_ADDRESS   0xB177
#define QC_SL_MOR_SDAM_VALUE     0xA5

// SM8150 SPMI PMIC arbiter v5 regions ("core", "chnls", "cnfg").
#define QC_SL_SPMI_CORE           0x0C440000UL
#define QC_SL_SPMI_CHANNELS       0x0C600000UL
#define QC_SL_SPMI_CONFIG         0x0C40A000UL
#define QC_SL_SPMI_APID_COUNT     512
#define QC_SL_SPMI_APID_MAP(n)    (QC_SL_SPMI_CORE + 0x900 + 4 * (n))     // PPID in bits 19:8
#define QC_SL_SPMI_APID_OWNER(n)  (QC_SL_SPMI_CONFIG + 0x700 + 4 * (n))   // owner EE in bits 2:0
#define QC_SL_SPMI_RW_STRIDE      0x10000
#define QC_SL_SPMI_APPS_EE        0

// Read/write channel registers.
#define QC_SL_SPMI_CMD            0x00
#define QC_SL_SPMI_STATUS         0x08
#define QC_SL_SPMI_WDATA0         0x10
#define QC_SL_SPMI_STATUS_DONE    BIT0
#define QC_SL_SPMI_STATUS_ERROR   (BIT1 | BIT2 | BIT3)
#define QC_SL_SPMI_OP_EXT_WRITEL  0

// One-byte extended register write (SpmiBus_WriteLong with a length of 1).
STATIC
EFI_STATUS
QcSlSpmiWriteByte (
  IN UINT8   Sid,
  IN UINT16  Address,
  IN UINT8   Value
  )
{
  UINT32  Ppid;
  UINT32  Apid;
  UINT32  Mapping;
  UINTN   Channel;
  UINT32  Status;
  UINTN   Attempt;

  // PmicArb_FindChannel: the channel is matched on SID and peripheral only.
  // The owner is not checked; the arbiter itself rejects a write the channel's
  // owner EE does not allow, and that shows up as an error in STATUS.
  Ppid    = ((UINT32)Sid << 8) | (Address >> 8);
  Channel = 0;
  for (Apid = 0; Apid < QC_SL_SPMI_APID_COUNT; Apid++) {
    Mapping = MmioRead32 (QC_SL_SPMI_APID_MAP (Apid));
    if ((Mapping == 0) || (((Mapping >> 8) & 0xFFF) != Ppid)) {
      continue;
    }

    Channel = QC_SL_SPMI_CHANNELS + (UINTN)QC_SL_SPMI_RW_STRIDE * Apid;
    if ((MmioRead32 (QC_SL_SPMI_APID_OWNER (Apid)) & 0x7) != QC_SL_SPMI_APPS_EE) {
      DEBUG ((DEBUG_INFO, "QcSecureLaunchLib: SPMI APID %d (PPID 0x%x) is owned by EE %d\n", Apid, Ppid, MmioRead32 (QC_SL_SPMI_APID_OWNER (Apid)) & 0x7));
    }

    break;
  }

  if (Channel == 0) {
    return EFI_NOT_FOUND;
  }

  // PmicArb_ExecuteCommand: the channel must be idle (STATUS done) first.
  if ((MmioRead32 (Channel + QC_SL_SPMI_STATUS) & QC_SL_SPMI_STATUS_DONE) == 0) {
    return EFI_NOT_READY;
  }

  MmioWrite32 (Channel + QC_SL_SPMI_WDATA0, Value);
  MmioWrite32 (Channel + QC_SL_SPMI_CMD, (QC_SL_SPMI_OP_EXT_WRITEL << 27) | ((UINT32)(Address & 0xFF) << 4));
  MemoryFence ();

  for (Attempt = 0; Attempt < 1000; Attempt++) {
    Status = MmioRead32 (Channel + QC_SL_SPMI_STATUS);
    if ((Status & QC_SL_SPMI_STATUS_DONE) != 0) {
      return ((Status & QC_SL_SPMI_STATUS_ERROR) != 0) ? EFI_DEVICE_ERROR : EFI_SUCCESS;
    }

    gBS->Stall (1);
  }

  return EFI_TIMEOUT;
}

VOID
QcSlMorSetSdamFlag (
  VOID
  )
{
  EFI_STATUS  Status;

  Status = QcSlSpmiWriteByte (QC_SL_MOR_SDAM_SID, QC_SL_MOR_SDAM_ADDRESS, QC_SL_MOR_SDAM_VALUE);
  DEBUG ((
    EFI_ERROR (Status) ? DEBUG_WARN : DEBUG_INFO,
    "QcSecureLaunchLib: secure MOR: PMIC SDAM flag (SID %d, 0x%x = 0x%x): %r\n",
    QC_SL_MOR_SDAM_SID,
    QC_SL_MOR_SDAM_ADDRESS,
    QC_SL_MOR_SDAM_VALUE,
    Status
    ));
}
