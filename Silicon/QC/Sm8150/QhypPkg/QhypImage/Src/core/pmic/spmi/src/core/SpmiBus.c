/** @file
  QHYP port of core/pmic/spmi/src/core/SpmiBus.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI bus driver: register access by virtual slave ID (bus << 4 | slave),
  with retries and a debug record of every transaction, and peripheral
  interrupt dispatch through the PMIC arbiter interrupt controller (PIC).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define SPMI_BUS_DBG_SIZE    10
#define SPMI_ERROR_DBG_SIZE  5
#define SPMI_ISR_DBG_SIZE    10

#define SPMI_BITS_PER_ACC_STATUS_REG  32

//
// PIC registers, as offsets from the SPMI base address.
//
#define SPMI_HWIO_IN(Addr)        (*(volatile uint32 *)(Addr))
#define SPMI_HWIO_OUT(Addr, Val)  (*(volatile uint32 *)(Addr) = (Val))

#define HWIO_SPMI_PIC_OWNERm_ACC_STATUSn_ADDR(b, m, n)  ((b) + 0x03700000 + (0x10000u * (m)) + (4u * (n)))
#define HWIO_SPMI_PIC_ACC_ENABLEn_ADDR(b, n)            ((b) + 0x01600100 + (0x10000u * (n)))
#define HWIO_SPMI_PIC_IRQ_STATUSn_ADDR(b, n)            ((b) + 0x01600104 + (0x10000u * (n)))
#define HWIO_SPMI_PIC_IRQ_CLEARn_ADDR(b, n)             ((b) + 0x01600108 + (0x10000u * (n)))

#define SPMI_PIC_ACC_ENABLE_BMSK  0x1
#define SPMI_PIC_IRQ_BMSK         0xFF

//
// Data
//

/* 0x858be838 HYP_ZI */
SpmiDrv  spmiDrv;

/* 0x858beca8 HYP_ZI */
boolean  freeIsrNodes;

//
// Code
//

/**
  Split a virtual slave ID into bus and slave IDs.
  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
spmiDecodeVSid (
  uint8  vSlaveId,
  uint8  *busId,
  uint8  *slaveId
  )
{
  if (busId != NULL) {
    *busId = (vSlaveId >> 4) & 0xF;
  }

  if (slaveId != NULL) {
    *slaveId = vSlaveId & 0xF;
  }
}

/**
  Start a record in the bus transaction ring.
  Inlined into debugExecute in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
debugTransStart (
  PmicArbCmd  cmd,
  uint8       vSlaveId,
  uint16      address,
  uint32      len
  )
{
  spmiDrv.debug.busIdx = (spmiDrv.debug.busIdx + 1) % SPMI_BUS_DBG_SIZE;

  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].state     = STARTED;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].cmd       = cmd;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].vsid      = vSlaveId;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].pid       = address;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].dataLen   = len;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].tries     = 0;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].startTime = SpmiOs_GetTimeTick ();
}

/**
  Complete the current record if it is still this transaction (else flag
  the ring as out of sync), count the result, and copy a failed
  transaction with the arbiter status into the error ring. As in stock,
  dataLen (8 bits) is compared with the full len.
  Inlined into debugExecute in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
debugTransEnd (
  PmicArbCmd   cmd,
  uint8        vSlaveId,
  uint16       address,
  uint32       len,
  uint8        *data,
  uint8        tries,
  Spmi_Result  rslt
  )
{
  if ((spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].cmd == cmd) &&
      (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].vsid == vSlaveId) &&
      (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].pid == address) &&
      (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].dataLen == len))
  {
    spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].state    = FINISHED;
    spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].result   = rslt;
    spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].tries    = tries;
    spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].duration =
      SpmiOs_GetTimeTick () - spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].startTime;

    if (data != NULL) {
      spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].data0 = *data;
    }

    if (rslt < SPMI_RESULT_MAX) {
      spmiDrv.debug.rsltCnt[rslt]++;
    }
  } else {
    spmiDrv.debug.syncFlag = TRUE;
  }

  if (rslt != SPMI_SUCCESS) {
    uint8  bid;

    bid = (vSlaveId >> 4) & 0xF;

    spmiDrv.debug.errorIdx = (spmiDrv.debug.errorIdx + 1) % SPMI_ERROR_DBG_SIZE;
    memcpy (
      &spmiDrv.debug.errorTrans[spmiDrv.debug.errorIdx].info,
      &spmiDrv.debug.busTrans[spmiDrv.debug.busIdx],
      sizeof (BusDbgInfo)
      );
    PmicArb_GetHwStatus (
      &spmiDrv.pSpmiInfo->devices[bid],
      &spmiDrv.debug.errorTrans[spmiDrv.debug.errorIdx].hwStatus
      );
  }
}

/**
  Run an arbiter command on a virtual slave, retrying for as long as
  SpmiOs_HandleTransactionError asks to. A failure with a clock off is
  reported as that clock being off.

  Original: 0x8572eee8
**/
static Spmi_Result
debugExecute (
  PmicArbCmd           cmd,
  Spmi_AccessPriority  priority,
  uint8                vSlaveId,
  uint16               address,
  uint8                *data,
  uint32               len,
  uint32               *bytesTransacted
  )
{
  uint8        tries;
  SpmiDevInfo  *pDev;
  Spmi_Result  rslt;
  uint16       channel;
  boolean      retry;
  uint8        slaveId;
  uint8        busId;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  spmiDecodeVSid (vSlaveId, &busId, &slaveId);

  if (busId >= spmiDrv.pSpmiInfo->uNumDevices) {
    return SPMI_FAILURE_INVALID_BUS_ID;
  }

  debugTransStart (cmd, vSlaveId, address, len);

  pDev  = &spmiDrv.pSpmiInfo->devices[busId];
  tries = 0;

  do {
    tries++;
    retry = FALSE;

    rslt = PmicArb_FindChannel (pDev, slaveId, (uint8)(address >> 8), spmiDrv.pSpmiInfo->owner, &channel);
    if (rslt == SPMI_SUCCESS) {
      rslt = PmicArb_ExecuteCommand (
               pDev,
               cmd,
               priority,
               spmiDrv.pSpmiInfo->owner,
               channel,
               address & 0xFF,
               data,
               len,
               bytesTransacted
               );
    }

    if (rslt != SPMI_SUCCESS) {
      if (SpmiOs_GetAhbClkState (pDev) == SPMI_CLK_OFF) {
        rslt = SPMI_FAILURE_AHB_CLK_IS_OFF;
      } else if (SpmiOs_GetSerialClkState (pDev) == SPMI_CLK_OFF) {
        rslt = SPMI_FAILURE_SERIAL_CLK_IS_OFF;
      }

      retry = SpmiOs_HandleTransactionError (pDev, &rslt, cmd, slaveId, address, tries);
    }
  } while (retry);

  debugTransEnd (cmd, vSlaveId, address, len, data, tries, rslt);

  return rslt;
}

/**
  Record a channel interrupt in the ISR ring and call the handlers whose
  mask overlaps it. As in stock, isrTable[busId] is not checked for NULL.
  Inlined into SpmiPic_HandleIrq in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
channelIstDispatch (
  SpmiDevInfo  *pDev,
  uint16       channel,
  uint8        mask
  )
{
  uint64            tick;
  SpmiBusIsrConfig  *userIsr;
  uint8             busId;

  busId = pDev->uDevIdx;
  tick  = SpmiOs_GetTimeTick ();

  spmiDrv.debug.isrIdx = (spmiDrv.debug.isrIdx + 1) % SPMI_ISR_DBG_SIZE;

  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].busId     = busId;
  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].channel   = channel;
  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].mask      = mask;
  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].startTime = tick;
  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].duration  = 0;

  if (channel >= pDev->pGenerics->mNumChannels) {
    return;
  }

  userIsr = spmiDrv.isrTable[busId][channel];

  while (userIsr != NULL) {
    if (userIsr->isr != NULL) {
      uint8  userMask;

      userMask = userIsr->mask & mask;
      if (userMask != 0) {
        uint64  usertick;

        usertick = SpmiOs_GetTimeTick ();
        (void)usertick;

        userIsr->isr ((void *)userIsr->ctx, userMask);
      }
    }

    userIsr = userIsr->next;
  }

  spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].duration = SpmiOs_GetTimeTick () - tick;
}

/**
  TRUE if owner owns the interrupt of channel.
  Inlined into SpmiPic_SetInterruptEnabled in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) boolean
isInterruptOwner (
  SpmiDevInfo  *pDev,
  uint8        owner,
  uint16       channel
  )
{
  ChannelMapEntry  *entry;

  entry = &pDev->channelMap[channel];

  return entry->irqOwnerFlag && (entry->owner == owner);
}

/**
  Enable or disable the accumulated interrupt of a channel owned by owner.

  Original: 0x8572ea70
**/
Spmi_Result
SpmiPic_SetInterruptEnabled (
  SpmiDevInfo  *pDev,
  uint8        owner,
  uint16       channel,
  boolean      enabled
  )
{
  uint8  *base_addr;

  base_addr = pDev->baseAddrs;

  if (!isInterruptOwner (pDev, owner, channel)) {
    return SPMI_FAILURE_COMMAND_NOT_ALLOWED;
  }

  if (channel >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  SPMI_HWIO_OUT (
    HWIO_SPMI_PIC_ACC_ENABLEn_ADDR (base_addr, channel),
    (SPMI_HWIO_IN (HWIO_SPMI_PIC_ACC_ENABLEn_ADDR (base_addr, channel)) & ~SPMI_PIC_ACC_ENABLE_BMSK) |
    (enabled & SPMI_PIC_ACC_ENABLE_BMSK)
    );

  return SPMI_SUCCESS;
}

/**
  Dispatch the pending interrupts of owner: for each enabled channel with
  a pending bit in the accumulated status, clear its interrupts, wait for
  them to drop and call its handlers.

  Original: 0x8572eadc
**/
Spmi_Result
SpmiPic_HandleIrq (
  SpmiDevInfo  *pDev,
  uint8        owner
  )
{
  uint32  i;
  uint8   *base_addr;
  uint32  k;

  base_addr = pDev->baseAddrs;

  for (i = 0; i < pDev->pGenerics->mNumPicAccStatusRegs; i++) {
    uint32  accStatus;

    accStatus = SPMI_HWIO_IN (HWIO_SPMI_PIC_OWNERm_ACC_STATUSn_ADDR (base_addr, owner, i));
    if (accStatus == 0) {
      continue;
    }

    for (k = 0; k < SPMI_BITS_PER_ACC_STATUS_REG; k++) {
      if (accStatus & (1u << k)) {
        uint16  channel;
        uint32  accEnableStatus;

        channel         = (uint16)((i * SPMI_BITS_PER_ACC_STATUS_REG) + k);
        accEnableStatus = SPMI_HWIO_IN (HWIO_SPMI_PIC_ACC_ENABLEn_ADDR (base_addr, channel));

        if (accEnableStatus & SPMI_PIC_ACC_ENABLE_BMSK) {
          uint8  mask;

          mask = (uint8)SPMI_HWIO_IN (HWIO_SPMI_PIC_IRQ_STATUSn_ADDR (base_addr, channel));

          SPMI_HWIO_OUT (
            HWIO_SPMI_PIC_IRQ_CLEARn_ADDR (base_addr, channel),
            (SPMI_HWIO_IN (HWIO_SPMI_PIC_IRQ_CLEARn_ADDR (base_addr, channel)) & ~SPMI_PIC_IRQ_BMSK) | mask
            );

          while (SPMI_HWIO_IN (HWIO_SPMI_PIC_IRQ_STATUSn_ADDR (base_addr, channel)) & mask) {
          }

          channelIstDispatch (pDev, channel, mask);
        }
      }
    }
  }

  return SPMI_SUCCESS;
}

/**
  Interrupt handler registered for each bus; ctx is its SpmiDevInfo.

  Original: 0x8572edac
**/
static void *
SpmiBus_Isr (
  void  *ctx
  )
{
  SpmiDevInfo  *pDev;

  pDev = (SpmiDevInfo *)ctx;

  if (pDev != NULL) {
    SpmiPic_HandleIrq (pDev, spmiDrv.pSpmiInfo->owner);
  }

  return NULL;
}

/**
  Initialise the bus driver: OS layer, arbiter, and the interrupt handler
  of each bus. Interrupts are supported if one bus could register it.

  Original: 0x8572ecdc
**/
Spmi_Result
SpmiBus_Init (
  void
  )
{
  Spmi_Result  rslt;
  uint32       bid;
  SpmiDevInfo  *pDev;

  if (spmiDrv.initialized) {
    return SPMI_SUCCESS;
  }

  rslt = SpmiOs_Init (&spmiDrv.pSpmiInfo);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  rslt = PmicArb_Init (spmiDrv.pSpmiInfo);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  spmiDrv.pSpmiInfo->hasInterruptSupport = FALSE;

  for (bid = 0; bid < spmiDrv.pSpmiInfo->uNumDevices; bid++) {
    pDev = &spmiDrv.pSpmiInfo->devices[bid];
    if (SpmiOs_RegisterISR (pDev, SpmiBus_Isr) == SPMI_SUCCESS) {
      spmiDrv.pSpmiInfo->hasInterruptSupport = TRUE;
    }
  }

  if (spmiDrv.pSpmiInfo->hasInterruptSupport) {
    rslt = SpmiOs_Malloc (
             sizeof (SpmiBusIsrConfig **) * spmiDrv.pSpmiInfo->uNumDevices,
             (void **)&spmiDrv.isrTable
             );
    if (rslt != SPMI_SUCCESS) {
      return rslt;
    }
  }

  spmiDrv.initialized = TRUE;

  return SPMI_SUCCESS;
}

/**
  Free the interrupt handler tables.

  Original: 0x8572edd8
**/
Spmi_Result
SpmiBus_DeInit (
  void
  )
{
  SpmiDevInfo  *pDev;

  if (spmiDrv.isrTable != NULL) {
    uint32  i;
    uint32  k;

    for (i = 0; i < spmiDrv.pSpmiInfo->uNumDevices; i++) {
      SpmiBusIsrConfig  **busISRs;

      busISRs = spmiDrv.isrTable[i];
      if (busISRs != NULL) {
        pDev = &spmiDrv.pSpmiInfo->devices[i];

        for (k = 0; k < pDev->pGenerics->mNumChannels; k++) {
          SpmiBusIsrConfig  *curr;

          curr = busISRs[k];
          while (curr != NULL) {
            SpmiBusIsrConfig  *t;

            t = curr->next;
            SpmiOs_Free (curr);
            curr = t;
          }
        }

        SpmiOs_Free (busISRs);
      }
    }

    SpmiOs_Free (spmiDrv.isrTable);
    spmiDrv.isrTable = NULL;
  }

  spmiDrv.initialized = FALSE;

  return SPMI_SUCCESS;
}

/**
  Also inlined into SpmiBus_ReadModifyWriteLongByte in stock.

  Original: 0x8572eeb8
**/
__attribute__ ((always_inline)) Spmi_Result
SpmiBus_ReadLong (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  uint32               address,
  uint8                *data,
  uint32               len,
  uint32               *bytesRead
  )
{
  return debugExecute (PMIC_ARB_CMD_EXTENDED_REG_READ_LONG, priority, vSlaveId, address, data, len, bytesRead);
}

/**
  Also inlined into SpmiBus_ReadModifyWriteLongByte in stock.

  Original: 0x8572f21c
**/
__attribute__ ((always_inline)) Spmi_Result
SpmiBus_WriteLong (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  uint32               address,
  uint8                *data,
  uint32               len
  )
{
  return debugExecute (PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG, priority, vSlaveId, address, data, len, NULL);
}

/**
  Send a reset, sleep, shutdown or wakeup command to a slave.

  Original: 0x8572f248
**/
Spmi_Result
SpmiBus_Command (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  Spmi_Command         cmd
  )
{
  PmicArbCmd  pmicArbCmd;

  switch (cmd) {
    case SPMI_COMMAND_RESET:
      pmicArbCmd = PMIC_ARB_CMD_RESET;
      break;

    case SPMI_COMMAND_SLEEP:
      pmicArbCmd = PMIC_ARB_CMD_SLEEP;
      break;

    case SPMI_COMMAND_SHUTDOWN:
      pmicArbCmd = PMIC_ARB_CMD_SHUTDOWN;
      break;

    case SPMI_COMMAND_WAKEUP:
      pmicArbCmd = PMIC_ARB_CMD_WAKEUP;
      break;

    default:
      return SPMI_FAILURE_COMMAND_NOT_SUPPORTED;
  }

  return debugExecute (pmicArbCmd, priority, vSlaveId, 0, NULL, 0, NULL);
}

/**
  Register isr for the mask interrupts of peripheral periph on a virtual
  slave, and enable the channel interrupt. A node left by an unregistered
  handler (isr NULL) is reused. token receives the handle.

  Original: 0x8572f278
**/
Spmi_Result
SpmiBus_RegisterIsr (
  uint8          vSlaveId,
  uint8          periph,
  uint8          mask,
  const SpmiIsr  isr,
  const void     *ctx,
  SpmiToken      *token
  )
{
  uint16            channel;
  SpmiDevInfo       *pDev;
  Spmi_Result       rslt;
  SpmiBusIsrConfig  ***busISRs;
  SpmiBusIsrConfig  **curr;
  uint8             slaveId;
  uint8             busId;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (!spmiDrv.pSpmiInfo->hasInterruptSupport) {
    return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
  }

  if ((mask == 0) || (isr == NULL) || (token == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  spmiDecodeVSid (vSlaveId, &busId, &slaveId);

  if (busId >= spmiDrv.pSpmiInfo->uNumDevices) {
    return SPMI_FAILURE_INVALID_BUS_ID;
  }

  pDev = &spmiDrv.pSpmiInfo->devices[busId];

  rslt = PmicArb_FindChannel (pDev, slaveId, periph, spmiDrv.pSpmiInfo->owner, &channel);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  if (channel >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_CHANNEL_NOT_FOUND;
  }

  busISRs = &spmiDrv.isrTable[busId];

  if (*busISRs == NULL) {
    rslt = SpmiOs_Malloc (sizeof (SpmiBusIsrConfig *) * pDev->pGenerics->mNumChannels, (void **)busISRs);
    if (rslt != SPMI_SUCCESS) {
      return rslt;
    }
  }

  curr = &(*busISRs)[channel];

  while ((*curr != NULL) && ((*curr)->isr != NULL)) {
    curr = &(*curr)->next;
  }

  if (*curr == NULL) {
    rslt = SpmiOs_Malloc (sizeof (SpmiBusIsrConfig), (void **)curr);
    if (rslt != SPMI_SUCCESS) {
      return rslt;
    }
  }

  (*curr)->isr  = isr;
  (*curr)->ctx  = ctx;
  (*curr)->bid  = busId;
  (*curr)->chan = channel;
  (*curr)->mask = mask;
  (*curr)->id   = ++spmiDrv.uid;

  token->id   = (*curr)->id;
  token->bid  = busId;
  token->chan = channel;

  return SpmiPic_SetInterruptEnabled (pDev, spmiDrv.pSpmiInfo->owner, channel, TRUE);
}

/**
  Remove mask from the handler of token. A handler left without interrupts
  is cleared, and freed if freeIsrNodes is set. The channel interrupt is
  disabled when no handler of the channel remains.

  Original: 0x8572f468
**/
Spmi_Result
SpmiBus_UnregisterIsr (
  SpmiToken  *token,
  uint8      mask
  )
{
  Spmi_Result       rslt;
  boolean           keepEnabled;
  SpmiBusIsrConfig  *curr;
  SpmiBusIsrConfig  *prev;
  SpmiDevInfo       *pDev;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (!spmiDrv.pSpmiInfo->hasInterruptSupport) {
    return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
  }

  if (token == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (token->bid >= spmiDrv.pSpmiInfo->uNumDevices) {
    return SPMI_FAILURE_INVALID_BUS_ID;
  }

  pDev = &spmiDrv.pSpmiInfo->devices[token->bid];

  if (token->chan >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_CHANNEL_NOT_FOUND;
  }

  rslt        = SPMI_FAILURE_INVALID_TOKEN;
  keepEnabled = FALSE;
  prev        = NULL;
  curr        = spmiDrv.isrTable[token->bid][token->chan];

  while (curr != NULL) {
    if (curr->id == token->id) {
      curr->mask &= ~mask;

      if (curr->mask == 0) {
        curr->isr = NULL;
        curr->ctx = NULL;
        curr->id  = 0;

        if (freeIsrNodes) {
          if (prev != NULL) {
            prev->next = curr->next;
            SpmiOs_Free (curr);
            curr = prev->next;
          } else {
            spmiDrv.isrTable[token->bid][token->chan] = curr->next;
            SpmiOs_Free (curr);
            curr = spmiDrv.isrTable[token->bid][token->chan];
          }

          rslt = SPMI_SUCCESS;
          continue;
        }
      }

      rslt = SPMI_SUCCESS;
    }

    if ((curr->bid == token->bid) &&
        (curr->chan == token->chan) &&
        (curr->isr != NULL))
    {
      keepEnabled = TRUE;
    }

    prev = curr;
    curr = curr->next;
  }

  if (!keepEnabled) {
    return SpmiPic_SetInterruptEnabled (pDev, spmiDrv.pSpmiInfo->owner, token->chan, FALSE);
  }

  return rslt;
}

/**
  Read a register, replace the mask bits with data, write it back.
  byteWritten receives the value written.

  Original: 0x8572f640
**/
Spmi_Result
SpmiBus_ReadModifyWriteLongByte (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  uint32               address,
  uint32               data,
  uint32               mask,
  uint8                *byteWritten
  )
{
  Spmi_Result  rslt;
  uint8        readData;

  rslt = SpmiBus_ReadLong (vSlaveId, priority, address, &readData, 1, NULL);
  if (rslt == SPMI_SUCCESS) {
    readData &= ~mask;
    readData |= (data & mask);

    rslt = SpmiBus_WriteLong (vSlaveId, priority, address, &readData, 1);
    if (rslt == SPMI_SUCCESS) {
      *byteWritten = readData;
    }
  }

  return rslt;
}

/**
  Decode an access fault in the arbiter of bus 0.

  Original: 0x8572f708
**/
Spmi_Result
SpmiBus_LogAccessViolation (
  uint64  faultAddress
  )
{
  uint8        busId;
  Spmi_Result  rslt;
  SpmiDevInfo  *pDev;

  busId = 0;

  if (spmiDrv.initialized) {
    pDev = &spmiDrv.pSpmiInfo->devices[busId];
    rslt = PmicArb_LogAccessViolation (pDev, faultAddress);

    return rslt;
  }

  return SPMI_FAILURE_NOT_INITIALIZED;
}

/**
  Device of the bus of a virtual slave ID, or NULL.

  Original: 0x8572f738
**/
SpmiDevInfo *
_SpmiBus_GetDevInfo (
  uint8  vSlaveId
  )
{
  uint8  busId;

  if (spmiDrv.initialized) {
    spmiDecodeVSid (vSlaveId, &busId, NULL);

    if (busId < spmiDrv.pSpmiInfo->uNumDevices) {
      return &spmiDrv.pSpmiInfo->devices[busId];
    }
  }

  return NULL;
}
