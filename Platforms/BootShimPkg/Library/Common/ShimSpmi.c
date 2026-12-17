/** @file
  Polling SPMI register reads through the APPS observer channels of the
  Qualcomm PMIC arbiter v5 (linux/drivers/spmi/spmi-pmic-arb.c layout).

  Each PMIC peripheral (PPID) is mapped to an arbiter channel; the observer
  window of that channel performs reads for the APPS execution environment.
  Writes are never issued.

  Included by the ShimMenuButtonsLib<Soc> instances. SHIM_SPMI_SM8350 selects
  the wider SM8350 owner field.

  SPDX-License-Identifier: MIT
**/

#include <Library/IoLib.h>
#include <Library/TimerLib.h>

#include "ShimSpmi.h"

//
// Arbiter core: version and the PPID of each channel.
//
#define SPMI_CORE_BASE           0x0C440000u
#define SPMI_CORE_VERSION        0x0000
#define SPMI_CORE_VERSION_MAJOR(Version)  ((Version) >> 28)
#define SPMI_CORE_CHANNEL(n)     (0x0900 + 4 * (n))
#define SPMI_CHANNEL_PPID(Map)   (((Map) >> 8) & 0x0FFFu)

//
// Arbiter configuration: owner execution environment of each channel. The
// APPS EE is 0.
//
#define SPMI_CONFIG_BASE         0x0C40A000u
#define SPMI_CONFIG_OWNER(n)     (0x0700 + 4 * (n))
#ifdef SHIM_SPMI_SM8350
#define SPMI_OWNER_MASK          0xFu
#else
#define SPMI_OWNER_MASK          0x7u
#endif
#define SPMI_OWNER_APPS          0u

//
// Observer channels.
//
#define SPMI_OBSERVER_BASE       0x0E600000u
#define SPMI_OBSERVER_STRIDE     0x80u
#define SPMI_CHANNEL_COUNT       512u

#define SPMI_CMD                 0x00
#define SPMI_CMD_OPCODE_READ     (1u << 27)
#define SPMI_CMD_ADDRESS(Reg)    ((UINT32)(Reg) << 4)   // byte count - 1 = 0
#define SPMI_STATUS              0x08
#define SPMI_STATUS_DONE         BIT0
#define SPMI_STATUS_FAILURE      BIT1
#define SPMI_STATUS_DENIED       BIT2
#define SPMI_STATUS_DROPPED      BIT3
#define SPMI_RDATA0              0x18

#define SPMI_READ_TIMEOUT_US     1000

EFI_STATUS
ShimSpmiInitialize (
  VOID
  )
{
  if (SPMI_CORE_VERSION_MAJOR (MmioRead32 (SPMI_CORE_BASE + SPMI_CORE_VERSION)) != 5) {
    return EFI_UNSUPPORTED;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
ShimSpmiFindChannel (
  IN  UINT16  Ppid,
  OUT UINTN   *Channel
  )
{
  UINTN   Index;
  UINTN   Found;
  UINT32  Map;

  if (Channel == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  //
  // Prefer the channel owned by APPS; otherwise use the first channel of
  // the peripheral (observer reads do not need ownership).
  //
  Found = SPMI_CHANNEL_COUNT;
  for (Index = 0; Index < SPMI_CHANNEL_COUNT; Index++) {
    Map = MmioRead32 (SPMI_CORE_BASE + SPMI_CORE_CHANNEL (Index));
    if ((Map == 0) || (SPMI_CHANNEL_PPID (Map) != Ppid)) {
      continue;
    }

    if ((MmioRead32 (SPMI_CONFIG_BASE + SPMI_CONFIG_OWNER (Index)) & SPMI_OWNER_MASK) == SPMI_OWNER_APPS) {
      Found = Index;
      break;
    }

    if (Found == SPMI_CHANNEL_COUNT) {
      Found = Index;
    }
  }

  if (Found == SPMI_CHANNEL_COUNT) {
    return EFI_NOT_FOUND;
  }

  *Channel = SPMI_OBSERVER_BASE + SPMI_OBSERVER_STRIDE * Found;
  return EFI_SUCCESS;
}

EFI_STATUS
ShimSpmiRead (
  IN  UINTN  Channel,
  IN  UINT8  Register,
  OUT UINT8  *Value
  )
{
  UINT32  Status;
  UINTN   Elapsed;

  if ((Value == NULL) ||
      (Channel < SPMI_OBSERVER_BASE) ||
      (Channel >= SPMI_OBSERVER_BASE + SPMI_OBSERVER_STRIDE * SPMI_CHANNEL_COUNT) ||
      (((Channel - SPMI_OBSERVER_BASE) % SPMI_OBSERVER_STRIDE) != 0))
  {
    return EFI_INVALID_PARAMETER;
  }

  MmioWrite32 (Channel + SPMI_CMD, SPMI_CMD_OPCODE_READ | SPMI_CMD_ADDRESS (Register));

  for (Elapsed = 0; Elapsed < SPMI_READ_TIMEOUT_US; Elapsed++) {
    Status = MmioRead32 (Channel + SPMI_STATUS);
    if ((Status & SPMI_STATUS_DROPPED) != 0) {
      return EFI_DEVICE_ERROR;
    }

    if ((Status & SPMI_STATUS_DONE) != 0) {
      if ((Status & (SPMI_STATUS_FAILURE | SPMI_STATUS_DENIED)) != 0) {
        return EFI_DEVICE_ERROR;
      }

      *Value = (UINT8)MmioRead32 (Channel + SPMI_RDATA0);
      return EFI_SUCCESS;
    }

    MicroSecondDelay (1);
  }

  return EFI_TIMEOUT;
}
