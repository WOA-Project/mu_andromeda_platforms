/** @file
  QHYP port of core/pmic/spmi/src/core/SpmiBus.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void *
SpmiBus_Isr (
  void  *ctx
  );

static Spmi_Result
debugExecute (
  PmicArbCmd           cmd,
  Spmi_AccessPriority  priority,
  uint8                vSlaveId,
  uint16               address,
  uint8                *data,
  uint32               len,
  uint32               *bytesTransacted
  );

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

// Original: 0x8572ea70
Spmi_Result
SpmiPic_SetInterruptEnabled (
  SpmiDevInfo  *pDev,
  uint8        owner,
  uint16       channel,
  boolean      enabled
  )
{
  ChannelMapEntry  *channelMap;
  Spmi_Result      result;
  char             byteValue;

  channelMap = pDev->channelMap;
  result     = SPMI_FAILURE_COMMAND_NOT_ALLOWED;
  byteValue  = *((_BYTE *)&channelMap[channel] + 1);
  if (((byteValue & 0x20) != 0) && ((byteValue & 0x1F) == owner)) {
    if (pDev->pGenerics->mNumChannels <= (uint32)channel) {
      return SPMI_FAILURE_INVALID_CHAN_NUM;
    } else {
      result                                                            = SPMI_SUCCESS;
      *(_DWORD *)&pDev->baseAddrs[0x10000 * (uint64)channel + 23068928] = *(_DWORD *)&pDev->baseAddrs[0x10000 * (uint64)channel + 23068928]
                                                                          & 0xFFFFFFFE
                                                                          | enabled & 1;
    }
  }

  return result;
}

//
// PMIC arbiter interrupt controller (PIC) registers, relative to baseAddrs.
//
#define SPMI_PIC_OWNER_ACC_STATUS(owner, reg)  (0x3700000u + 0x10000u * (owner) + 4u * (reg))
#define SPMI_PIC_CHNL_ACC_ENABLE(chan)         (0x1600100u + 0x10000u * (chan))
#define SPMI_PIC_CHNL_IRQ_STATUS(chan)         (0x1600104u + 0x10000u * (chan))
#define SPMI_PIC_CHNL_IRQ_CLEAR(chan)          (0x1600108u + 0x10000u * (chan))

#define SPMI_PIC_REG32(pDev, offset)  (*(volatile uint32 *)((pDev)->baseAddrs + (offset)))

/**
  Dispatch every pending peripheral interrupt owned by this execution
  environment.

  Each accumulated status register covers 32 channels. For each enabled
  channel with a pending bit, the pending mask is cleared, the hardware is
  polled until it drops, the event is recorded in the ISR debug ring and
  every registered handler whose mask overlaps the event is called.

  Original: 0x8572eadc
**/
Spmi_Result
SpmiPic_HandleIrq (
  SpmiDevInfo  *pDev,
  uint8        owner
  )
{
  uint32            reg;
  uint32            bit;
  uint32            acc_status;
  uint32            chan;
  uint8             irq_mask;
  uint8             busId;
  uint64            start_time;
  IsrDbgInfo        *isr_dbg;
  SpmiBusIsrConfig  *isr_cfg;
  uint8             handler_mask;

  for (reg = 0; reg < pDev->pGenerics->mNumPicAccStatusRegs; reg++) {
    acc_status = SPMI_PIC_REG32 (pDev, SPMI_PIC_OWNER_ACC_STATUS ((uint64)owner, reg));
    if (acc_status == 0) {
      continue;
    }

    for (bit = 0; bit < 32; bit++) {
      chan = reg * 32 + bit;
      if ((acc_status & (1u << bit)) == 0) {
        continue;
      }

      if ((SPMI_PIC_REG32 (pDev, SPMI_PIC_CHNL_ACC_ENABLE (chan)) & 1) == 0) {
        continue;
      }

      //
      // Acknowledge the pending bits and wait for the arbiter to drop them.
      //
      irq_mask                                              = (uint8)SPMI_PIC_REG32 (pDev, SPMI_PIC_CHNL_IRQ_STATUS (chan));
      SPMI_PIC_REG32 (pDev, SPMI_PIC_CHNL_IRQ_CLEAR (chan)) =
        (SPMI_PIC_REG32 (pDev, SPMI_PIC_CHNL_IRQ_CLEAR (chan)) & 0xFFFFFF00u) | irq_mask;
      while ((irq_mask & SPMI_PIC_REG32 (pDev, SPMI_PIC_CHNL_IRQ_STATUS (chan))) != 0) {
      }

      //
      // Record the interrupt in the ISR debug ring (10 entries).
      //
      busId                = pDev->uDevIdx;
      start_time           = SpmiOs_GetTimeTick ();
      spmiDrv.debug.isrIdx = ((uint32)spmiDrv.debug.isrIdx + 1) % 10;
      isr_dbg              = &spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx];
      isr_dbg->busId       = busId;
      isr_dbg->channel     = (uint16)chan;
      isr_dbg->mask        = irq_mask;
      isr_dbg->startTime   = start_time;
      isr_dbg->duration    = 0;

      if ((uint16)chan >= pDev->pGenerics->mNumChannels) {
        continue;
      }

      for (isr_cfg = spmiDrv.isrTable[busId][(uint16)chan]; isr_cfg != NULL; isr_cfg = isr_cfg->next) {
        if (isr_cfg->isr == NULL) {
          continue;
        }

        handler_mask = isr_cfg->mask & irq_mask;
        if (handler_mask != 0) {
          SpmiOs_GetTimeTick ();
          isr_cfg->isr (isr_cfg->ctx, handler_mask);
        }
      }

      spmiDrv.debug.isrTrans[spmiDrv.debug.isrIdx].duration = (uint32)(SpmiOs_GetTimeTick () - start_time);
    }
  }

  return SPMI_SUCCESS;
}

// Original: 0x8572ecdc
Spmi_Result
SpmiBus_Init (
  void
  )
{
  Spmi_Result  result;
  SpmiInfo     *pSpmiInfo;
  int          uNumDevices;
  uint32       i;
  Spmi_Result  rslt;
  uint32       bid;

  if (spmiDrv.initialized) {
    return SPMI_SUCCESS;
  }

  result = SpmiOs_Init (&spmiDrv.pSpmiInfo);
  if (result == SPMI_SUCCESS) {
    result = PmicArb_Init (spmiDrv.pSpmiInfo);
    if (result == SPMI_SUCCESS) {
      pSpmiInfo                              = spmiDrv.pSpmiInfo;
      uNumDevices                            = spmiDrv.pSpmiInfo->uNumDevices;
      spmiDrv.pSpmiInfo->hasInterruptSupport = 0;
      if (!uNumDevices) {
        goto LABEL_12;
      }

      bid = uNumDevices;
      for (i = 0; i < bid; ++i) {
        rslt      = SpmiOs_RegisterISR (&pSpmiInfo->devices[i], SpmiBus_Isr);
        pSpmiInfo = spmiDrv.pSpmiInfo;
        if (rslt == SPMI_SUCCESS) {
          spmiDrv.pSpmiInfo->hasInterruptSupport = 1;
        }

        bid = pSpmiInfo->uNumDevices;
      }

      if (  !pSpmiInfo->hasInterruptSupport
         || ((result = SpmiOs_Malloc (8 * bid, (void **)&spmiDrv.isrTable)) == SPMI_SUCCESS))
      {
LABEL_12:
        spmiDrv.initialized = 1;
        return SPMI_SUCCESS;
      }
    }
  }

  return result;
}

// Original: 0x8572edac
void *
SpmiBus_Isr (
  void  *ctx
  )
{
  if (ctx) {
    SpmiPic_HandleIrq ((SpmiDevInfo *)ctx, spmiDrv.pSpmiInfo->owner);
  }

  return 0;
}

// Original: 0x8572edd8
Spmi_Result
SpmiBus_DeInit (
  void
  )
{
  SpmiBusIsrConfig  ***isrTable;
  SpmiInfo          *pSpmiInfo;
  int               value;
  SpmiBusIsrConfig  **busISRs;
  int               value2;
  int64             value3;
  uint16            *ptr;
  uint16            **ptr2;
  uint16            *ptr3;
  uint32            value4;
  SpmiBusIsrConfig  *buf;
  SpmiBusIsrConfig  *next;

  isrTable = spmiDrv.isrTable;
  if (spmiDrv.isrTable) {
    pSpmiInfo = spmiDrv.pSpmiInfo;
    if (spmiDrv.pSpmiInfo->uNumDevices) {
      value = 0;
      while (1) {
        busISRs = isrTable[value];
        value2  = value;
        if (busISRs) {
          value3 = (int64)&pSpmiInfo->devices[value];
          ptr3   = *(uint16 **)(value3 + 40);
          ptr2   = (uint16 **)(value3 + 40);
          ptr    = ptr3;
          if (*ptr3) {
            value4 = 0;
            do {
              buf = busISRs[value4];
              if (buf) {
                do {
                  next = buf->next;
                  SpmiOs_Free (buf);
                  buf = next;
                } while (next);

                ptr = *ptr2;
              }

              ++value4;
            } while (value4 < *ptr);
          }

          SpmiOs_Free (busISRs);
          pSpmiInfo = spmiDrv.pSpmiInfo;
        }

        value = value2 + 1;
        if (value2 + 1 >= (uint32)pSpmiInfo->uNumDevices) {
          break;
        }

        isrTable = spmiDrv.isrTable;
      }

      isrTable = spmiDrv.isrTable;
    }

    SpmiOs_Free (isrTable);
    spmiDrv.isrTable = 0;
  }

  spmiDrv.initialized = 0;
  return SPMI_SUCCESS;
}

// Original: 0x8572eeb8
Spmi_Result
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

// Original: 0x8572eee8
Spmi_Result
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
  uint32         value;
  uint8          slaveId;
  BusDbgInfo     *busDbgInfo;
  uint64         TimeTick;
  SpmiInfo       *pSpmiInfo;
  uint8          tries2;
  SpmiDevInfo    *pDev;
  Spmi_Result    value2;
  Spmi_Result    result2;
  int64          busIdx;
  BusDbgInfo     *busDbgInfo2;
  int            spmiOsGetTimeTick;
  BusErrDbgInfo  *errDbgInfo;
  int64          value3;
  uint16         channel[2];
  Spmi_Result    rslt;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  value = vSlaveId >> 4;
  if (value >= spmiDrv.pSpmiInfo->uNumDevices) {
    return SPMI_FAILURE_INVALID_BUS_ID;
  }

  slaveId                                                = vSlaveId & 0xF;
  busDbgInfo                                             = &spmiDrv.debug.busTrans[((uint32)spmiDrv.debug.busIdx + 1) % 0xA];
  spmiDrv.debug.busIdx                                   = ((uint32)spmiDrv.debug.busIdx + 1) % 0xA;
  busDbgInfo->state                                      = STARTED;
  busDbgInfo->cmd                                        = cmd;
  busDbgInfo->vsid                                       = vSlaveId;
  busDbgInfo->pid                                        = address;
  busDbgInfo->dataLen                                    = len;
  busDbgInfo->tries                                      = 0;
  TimeTick                                               = SpmiOs_GetTimeTick ();
  pSpmiInfo                                              = spmiDrv.pSpmiInfo;
  tries2                                                 = 0;
  value3                                                 = (uint8)value;
  pDev                                                   = &spmiDrv.pSpmiInfo->devices[(uint8)value];
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].startTime = TimeTick;
  while (1) {
    ++tries2;
    rslt = PmicArb_FindChannel (pDev, slaveId, HIBYTE (address), pSpmiInfo->owner, channel);
    if (rslt == SPMI_SUCCESS) {
      rslt = (uint32)PmicArb_ExecuteCommand (
                       pDev,
                       cmd,
                       priority,
                       spmiDrv.pSpmiInfo->owner,
                       channel[0],
                       (uint8)address,
                       data,
                       len,
                       bytesTransacted
                       );
      if (rslt == SPMI_SUCCESS) {
        break;
      }
    }

    if (SpmiOs_GetAhbClkState (pDev)) {
      if (SpmiOs_GetSerialClkState (pDev)) {
        goto LABEL_12;
      }

      value2 = SPMI_FAILURE_SERIAL_CLK_IS_OFF;
    } else {
      value2 = SPMI_FAILURE_AHB_CLK_IS_OFF;
    }

    rslt = value2;
LABEL_12:
    if (!SpmiOs_HandleTransactionError (pDev, &rslt, cmd, slaveId, address, tries2)) {
      result2 = rslt;
      goto LABEL_17;
    }

    pSpmiInfo = spmiDrv.pSpmiInfo;
  }

  result2 = SPMI_SUCCESS;
LABEL_17:
  LODWORD (busIdx) = spmiDrv.debug.busIdx;
  if (  (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].cmd != cmd)
     || (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].vsid != vSlaveId)
     || (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].pid != address)
     || (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].dataLen != len))
  {
    spmiDrv.debug.syncFlag = 1;
    if (result2 == SPMI_SUCCESS) {
      return rslt;
    }

    goto LABEL_27;
  }

  busDbgInfo2                                           = &spmiDrv.debug.busTrans[spmiDrv.debug.busIdx];
  busDbgInfo2->state                                    = FINISHED;
  busDbgInfo2->result                                   = result2;
  busDbgInfo2->tries                                    = tries2;
  spmiOsGetTimeTick                                     = SpmiOs_GetTimeTick ();
  busIdx                                                = spmiDrv.debug.busIdx;
  spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].duration = spmiOsGetTimeTick
                                                          - LODWORD (spmiDrv.debug.busTrans[spmiDrv.debug.busIdx].startTime);
  if (data) {
    spmiDrv.debug.busTrans[busIdx].data0 = *data;
  }

  if (((uint32)result2 > SPMI_FAILURE_INVALID_TOKEN) || (++spmiDrv.debug.rsltCnt[result2], result2)) {
LABEL_27:
    //
    // Failed transaction: keep a copy of it, plus the arbiter status, in the
    // error debug ring (5 entries).
    //
    errDbgInfo             = &spmiDrv.debug.errorTrans[((uint32)spmiDrv.debug.errorIdx + 1) % 5];
    spmiDrv.debug.errorIdx = ((uint32)spmiDrv.debug.errorIdx + 1) % 5;
    memcpy (&errDbgInfo->info, &spmiDrv.debug.busTrans[(uint32)busIdx], sizeof (errDbgInfo->info));
    PmicArb_GetHwStatus (&spmiDrv.pSpmiInfo->devices[value3], &errDbgInfo->hwStatus);
  }

  return rslt;
}

// Original: 0x8572f21c
Spmi_Result
SpmiBus_WriteLong (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  uint32               address,
  uint8                *data,
  uint32               len
  )
{
  return debugExecute (PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG, priority, vSlaveId, address, data, len, 0);
}

// Original: 0x8572f248
Spmi_Result
SpmiBus_Command (
  uint32               vSlaveId,
  Spmi_AccessPriority  priority,
  Spmi_Command         cmd
  )
{
  if ((uint32)cmd > SPMI_COMMAND_WAKEUP) {
    return SPMI_FAILURE_COMMAND_NOT_SUPPORTED;
  } else {
    return debugExecute ((PmicArbCmd)(cmd + 3), priority, vSlaveId, 0, 0, 0, 0);
  }
}

// Original: 0x8572f278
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
  Spmi_Result  result;
  uint32       bid2;
  SpmiDevInfo  *devices;
  int64        value;
  SpmiDevInfo  *pDev;
  int          channel2;
  uint32       mNumChannels;
  void         **buf;
  char         *str;
  void         **ptr;
  _QWORD       *ptr2;
  void         **buf2;
  uint16       uid;
  uint16       id2;
  _BYTE        *ptr3;
  SpmiInfo     *pSpmiInfo;
  uint8        owner;
  uint16       channel;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (!spmiDrv.pSpmiInfo->hasInterruptSupport) {
    return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
  }

  result = SPMI_FAILURE_INVALID_PARAMETER;
  if (mask && isr && token) {
    bid2 = vSlaveId >> 4;
    if (bid2 >= spmiDrv.pSpmiInfo->uNumDevices) {
      return SPMI_FAILURE_INVALID_BUS_ID;
    }

    devices = spmiDrv.pSpmiInfo->devices;
    value   = vSlaveId >> 4;
    pDev    = &devices[value];
    result  = PmicArb_FindChannel (pDev, vSlaveId & 0xF, periph, spmiDrv.pSpmiInfo->owner, &channel);
    if (result) {
      return result;
    }

    channel2     = channel;
    mNumChannels = devices[value].pGenerics->mNumChannels;
    if (channel >= mNumChannels) {
      return SPMI_FAILURE_CHANNEL_NOT_FOUND;
    }

    buf = (void **)&spmiDrv.isrTable[value];
    str = (char *)*buf;
    if (!*buf) {
      result = SpmiOs_Malloc (8 * mNumChannels, buf);
      if (result) {
        return result;
      }

      str      = (char *)*buf;
      channel2 = channel;
    }

    ptr  = (void **)&str[8 * channel2];
    ptr2 = *ptr;
    if (*ptr) {
      while (1) {
        buf2 = (void **)(ptr2 + 3);
        if (!*ptr2) {
          break;
        }

        ptr2 = *buf2;
        ptr  = buf2;
        if (!*buf2) {
          goto LABEL_22;
        }
      }

      buf2 = ptr;
      goto LABEL_25;
    }

    buf2 = ptr;
LABEL_22:
    result = SpmiOs_Malloc (0x20u, buf2);
    if (result == SPMI_SUCCESS) {
      ptr2              = *buf2;
      LOWORD (channel2) = channel;
LABEL_25:
      *ptr2                  = isr;
      uid                    = spmiDrv.uid;
      *((_QWORD *)*buf2 + 1) = ctx;
      id2                    = uid + 1;
      ptr3                   = *buf2;
      pSpmiInfo              = spmiDrv.pSpmiInfo;
      spmiDrv.uid            = id2;
      ptr3[16]               = bid2;
      *((_WORD *)ptr3 + 9)   = channel2;
      ptr3[20]               = mask;
      *((_WORD *)ptr3 + 11)  = id2;
      owner                  = pSpmiInfo->owner;
      token->id              = id2;
      token->bid             = bid2;
      token->chan            = channel2;
      return SpmiPic_SetInterruptEnabled (pDev, owner, channel2, 1u);
    }
  }

  return result;
}

// Original: 0x8572f468
Spmi_Result
SpmiBus_UnregisterIsr (
  SpmiToken  *token,
  uint8      mask
  )
{
  int64             bid;
  SpmiDevInfo       *pDev;
  int64             chan;
  SpmiBusIsrConfig  *next2;
  SpmiBusIsrConfig  *buf;
  char              byteValue;
  char              byteValue2;
  Spmi_Result       result;
  SpmiBusIsrConfig  *spmiBusIsrConfig;
  int               value;
  int               value2;
  SpmiBusIsrConfig  *next;

  if (!spmiDrv.initialized) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (!spmiDrv.pSpmiInfo->hasInterruptSupport) {
    return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
  }

  if (!token) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  bid = token->bid;
  if ((uint32)bid >= spmiDrv.pSpmiInfo->uNumDevices) {
    return SPMI_FAILURE_INVALID_BUS_ID;
  }

  pDev = &spmiDrv.pSpmiInfo->devices[bid];
  chan = token->chan;
  if ((uint32)chan >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_CHANNEL_NOT_FOUND;
  }

  next2 = spmiDrv.isrTable[bid][chan];
  if (!next2) {
    return SpmiPic_SetInterruptEnabled (pDev, spmiDrv.pSpmiInfo->owner, token->chan, 0);
  }

  buf        = 0;
  byteValue  = 0;
  byteValue2 = ~mask;
  result     = SPMI_FAILURE_INVALID_TOKEN;
  do {
    spmiBusIsrConfig = buf;
    buf              = next2;
    while (token->id == buf->id) {
      value      = (uint8)(buf->mask & byteValue2);
      buf->mask &= byteValue2;
      if (value || (value2 = freeIsrNodes, buf->id = 0, buf->isr = 0, buf->ctx = 0, !value2)) {
        result = SPMI_SUCCESS;
        break;
      }

      next = buf->next;
      if (spmiBusIsrConfig) {
        spmiBusIsrConfig->next = next;
        SpmiOs_Free (buf);
        buf    = spmiBusIsrConfig->next;
        result = SPMI_SUCCESS;
        if (!buf) {
          goto LABEL_23;
        }
      } else {
        spmiDrv.isrTable[token->bid][token->chan] = next;
        SpmiOs_Free (buf);
        result = SPMI_SUCCESS;
        buf    = spmiDrv.isrTable[token->bid][token->chan];
        if (!buf) {
          goto LABEL_23;
        }
      }
    }

    if ((buf->bid == token->bid) && (buf->chan == token->chan)) {
      if (buf->isr) {
        byteValue = 1;
      }
    }

    next2 = buf->next;
  } while (next2);

LABEL_23:
  if (!byteValue) {
    return SpmiPic_SetInterruptEnabled (pDev, spmiDrv.pSpmiInfo->owner, token->chan, 0);
  }

  return result;
}

// Original: 0x8572f640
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
  uint16       address2;
  uint8        readData;
  char         byteValue;
  char         byteValue2;
  Spmi_Result  result;
  uint8        data2[4];

  address2   = address;
  readData   = vSlaveId;
  byteValue  = mask;
  byteValue2 = data;
  result     = debugExecute (PMIC_ARB_CMD_EXTENDED_REG_READ_LONG, priority, vSlaveId, address, data2, 1u, 0);
  if (result == SPMI_SUCCESS) {
    data2[0] = data2[0] & ~byteValue | byteValue & byteValue2;
    result   = debugExecute (PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG, priority, readData, address2, data2, 1u, 0);
    if (result == SPMI_SUCCESS) {
      *byteWritten = data2[0];
    }
  }

  return result;
}

// Original: 0x8572f708
Spmi_Result
SpmiBus_LogAccessViolation (
  uint64  faultAddress
  )
{
  if (spmiDrv.initialized) {
    return PmicArb_LogAccessViolation (spmiDrv.pSpmiInfo->devices, faultAddress);
  } else {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }
}

// Original: 0x8572f738
SpmiDevInfo *
SpmiBus_GetDevInfo (
  uint8  vSlaveId
  )
{
  if (spmiDrv.initialized && (vSlaveId >> 4 < (uint32)spmiDrv.pSpmiInfo->uNumDevices)) {
    return &spmiDrv.pSpmiInfo->devices[vSlaveId >> 4];
  } else {
    return 0;
  }
}
