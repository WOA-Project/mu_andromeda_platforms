/** @file
  QHYP port of core/pmic/spmi/src/platform/os/bare/SpmiOsImage.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI OS layer for the hypervisor: waits, time ticks, allocation, error
  handling and clock state queries, on bare metal.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Return the SPMI bus description set up by the platform configuration.

  Original: 0x85731024
**/
Spmi_Result
SpmiOs_Init (
  SpmiInfo  **ppSpmiInfo
  )
{
  Spmi_Result  ret;

  if (!pSpmiBlockInfo) {
    return SPMI_FAILURE_INIT_FAILED;
  }

  ret         = SPMI_SUCCESS;
  *ppSpmiInfo = pSpmiBlockInfo;
  return ret;
}

/**
  Transaction errors are not retried in this environment.

  Original: 0x85731048
**/
boolean
SpmiOs_HandleTransactionError (
  SpmiDevInfo  *pDev,
  Spmi_Result  *rslt,
  PmicArbCmd   cmd,
  uint8        slaveId,
  uint16       address,
  uint8        tries
  )
{
  return FALSE;
}

/**
  Busy-waits us microseconds.

  Original: 0x85731050
**/
void
SpmiOs_Wait (
  uint32  us
  )
{
  busywait (us);
}

/**
  No heap in this environment.

  Original: 0x85731054
**/
Spmi_Result
SpmiOs_Malloc (
  uint32  size,
  void    **buf
  )
{
  return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
}

/**
  No heap in this environment.

  Original: 0x8573105c
**/
Spmi_Result
SpmiOs_Free (
  void  *buf
  )
{
  return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
}

/**
  Interrupts are not used in this environment.

  Original: 0x85731064
**/
Spmi_Result
SpmiOs_RegisterISR (
  SpmiDevInfo    *pDev,
  SpmiOs_IsrPtr  isr
  )
{
  return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
}

/**
  No time base in this environment.

  Original: 0x8573106c
**/
uint64
SpmiOs_GetTimeTick (
  void
  )
{
  return 0;
}

/**
  Clock state queries are not supported in this environment.

  Original: 0x85731074
**/
SpmiOs_ClkStatus
SpmiOs_GetSerialClkState (
  SpmiDevInfo  *pDev
  )
{
  return SPMI_CLK_STATUS_NOT_SUPPORTED;
}

/**
  Clock state queries are not supported in this environment.

  Original: 0x8573107c
**/
SpmiOs_ClkStatus
SpmiOs_GetAhbClkState (
  SpmiDevInfo  *pDev
  )
{
  return SPMI_CLK_STATUS_NOT_SUPPORTED;
}

/**
  The status-read workaround is not needed on this target.

  Original: 0x85731084
**/
boolean
SpmiOs_UseStatusReadWA (
  void
  )
{
  return FALSE;
}
