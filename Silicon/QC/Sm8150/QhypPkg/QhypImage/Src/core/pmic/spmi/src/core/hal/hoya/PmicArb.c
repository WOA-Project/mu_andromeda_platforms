/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/PmicArb.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x8572f77c
Spmi_Result
PmicArb_Init (
  SpmiInfo  *pSpmiInfo
  )
{
  Spmi_Result  result;

  result = SpmiHal_Init ();
  if (result == SPMI_SUCCESS) {
    PmicArb_UpdateCache (pSpmiInfo);
    return SPMI_SUCCESS;
  }

  return result;
}

// Original: 0x8572f7ac
Spmi_Result
PmicArb_UpdateCache (
  SpmiInfo  *pSpmiInfo
  )
{
  uint32              value;
  SpmiDevInfo         *devices;
  int64               value2;
  SpmiDevInfo         *pDev;
  uint8               *baseAddrs;
  SpmiDeviceGenerics  *pGenerics;
  SpmiDeviceGenerics  **p_pGenerics;
  uint16              chan;
  int                 value3;
  int                 value4;
  SpmiDevInfo         *spmiDevInfo;
  uint16              **p_periphMap;
  ChannelMapEntry     **p_channelMap;
  uint32              value5;
  uint16              value6;
  int                 hiword;
  ChannelMapEntry     *entry;
  short               value7;

  PmicArb_InvalidateCache (pSpmiInfo);
  if (pSpmiInfo->uNumDevices) {
    value = 0;
    do {
      devices     = pSpmiInfo->devices;
      value2      = value;
      pDev        = &devices[value];
      baseAddrs   = pDev->baseAddrs;
      p_pGenerics = &pDev->pGenerics;
      pGenerics   = pDev->pGenerics;
      if (pGenerics->mNumChannels) {
        chan = 0;
        do {
          value3 = *(_DWORD *)&baseAddrs[4 * chan + 21235968];
          if (BYTE1 (value3)) {
            PmicArb_AddCacheEntry (pDev, chan, BYTE2 (value3) & 0xF, BYTE1 (value3));
            pGenerics = *p_pGenerics;
          }

          ++chan;
        } while (chan < (uint32)pGenerics->mNumChannels);
      }

      if (pGenerics->mNumVrmIds) {
        value4       = 0;
        spmiDevInfo  = &devices[value2];
        p_periphMap  = &spmiDevInfo->periphMap;
        p_channelMap = &spmiDevInfo->channelMap;
        do {
          value5 = *(_DWORD *)&baseAddrs[4 * (uint16)value4 + 21242624];
          if (BYTE1 (value5)) {
            value6 = (*p_periphMap)[BYTE1 (value5)];
            if ((value6 & 0x200) == 0) {
              hiword = HIWORD (value5) & 0xF;
              do {
                entry = *p_channelMap;
                if (hiword == (*(_BYTE *)&(*p_channelMap)[value6] & 0x1F)) {
                  *((_WORD *)&entry[value6] + 1) = *((_WORD *)&entry[value6] + 1) & 0xFC00 | value4 & 0x3FF;
                }

                value7 = *((_WORD *)&entry[value6] + 2);
                value6 = value7 & 0x7FF;
              } while ((value7 & 0x200) == 0);

              pGenerics = *p_pGenerics;
            }
          }

          ++value4;
        } while ((uint16)value4 < (uint32)pGenerics->mNumVrmIds);
      }

      value = value2 + 1;
    } while ((int)value2 + 1 < (uint32)pSpmiInfo->uNumDevices);
  }

  return SPMI_SUCCESS;
}

// Original: 0x8572f92c
Spmi_Result
PmicArb_InvalidateCache (
  SpmiInfo  *pSpmiInfo
  )
{
  uint8               uNumDevices;
  uint32              i;
  SpmiDevInfo         *devices;
  int64               value;
  uint16              *periphMap;
  SpmiDevInfo         *pDev;
  SpmiDeviceGenerics  **p_pGenerics;
  SpmiDeviceGenerics  *pGenerics;
  uint32              value2;
  ChannelMapEntry     **p_channelMap;
  int64               value3;

  uNumDevices = pSpmiInfo->uNumDevices;
  if (uNumDevices) {
    for (i = 0; i < uNumDevices; ++i) {
      devices   = pSpmiInfo->devices;
      value     = 0;
      periphMap = devices[i].periphMap;
      do {
        ++value;
        *periphMap++ = 512;
      } while (value != 256);

      pDev        = &devices[i];
      pGenerics   = pDev->pGenerics;
      p_pGenerics = &pDev->pGenerics;
      if (pGenerics->mNumChannels) {
        value2       = 0;
        p_channelMap = &devices[i].channelMap;
        do {
          *(_BYTE *)&(*p_channelMap)[value2]        = *(_BYTE *)&(*p_channelMap)[value2] & 0xE0 | 0x10;
          *((_BYTE *)&(*p_channelMap)[value2] + 1)  = *((_BYTE *)&(*p_channelMap)[value2] + 1) & 0xE0 | 0x10;
          *((_BYTE *)&(*p_channelMap)[value2] + 1) &= ~0x20u;
          *((_WORD *)&(*p_channelMap)[value2] + 2)  = *((_WORD *)&(*p_channelMap)[value2] + 2) & 0xF800 | 0x200;
          value3                                    = (int64)&(*p_channelMap)[value2++];
          *(_WORD *)(value3 + 2)                    = *(_WORD *)(value3 + 2) & 0xFC00 | 0x100;
        } while (value2 < (*p_pGenerics)->mNumChannels);

        uNumDevices = pSpmiInfo->uNumDevices;
      }
    }
  }

  return SPMI_SUCCESS;
}

// Original: 0x8572fa30
Spmi_Result
PmicArb_AddCacheEntry (
  SpmiDevInfo  *pDev,
  uint16       chan,
  uint8        sid,
  uint8        periph
  )
{
  uint8            *baseAddrs;
  ChannelMapEntry  *channelMap;
  uint16           *periphMap;
  Spmi_Result      result;
  int              value;
  ChannelMapEntry  *newEntry;
  int64            value2;
  uint8            *ptr;
  ChannelMapEntry  *cMap;
  ChannelMapEntry  *entry;
  short            value3;
  int              value4;
  uint32           reg;
  uint8            *ptr2;
  short            value5;

  if (pDev->pGenerics->mNumChannels <= (uint32)chan) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  baseAddrs  = pDev->baseAddrs;
  periphMap  = pDev->periphMap;
  channelMap = pDev->channelMap;
  if (pDev->reservedChanEn && (pDev->reservedChan == chan)) {
    return SPMI_FAILURE_CHANNEL_RESERVED;
  }

  value    = periphMap[periph];
  newEntry = &channelMap[chan];
  if (value == 512) {
    value2            = chan;
    periphMap[periph] = chan;
LABEL_10:
    if ((*(_BYTE *)newEntry & 0x1F) != 0x10) {
      return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
    }

    ptr                   = &baseAddrs[4 * chan];
    cMap                  = &channelMap[value2];
    result                = SPMI_SUCCESS;
    entry                 = &channelMap[chan];
    *((_WORD *)cMap + 2)  = *((_WORD *)cMap + 2) & 0xF800 | chan & 0x7FF;
    value3                = *((_WORD *)entry + 2) & 0xF800 | periph | 0x200;
    *(_BYTE *)newEntry    = *(_BYTE *)newEntry & 0xE0 | sid & 0x1F;
    *((_WORD *)entry + 2) = value3;
    value4                = *((_DWORD *)ptr + 5253568);
    reg                   = *((_DWORD *)ptr + 5308992);
  } else {
    while (1) {
      value2 = (uint16)value;
      if ((uint16)value == chan) {
        break;
      }

      LOWORD (value) = *((_WORD *)&channelMap[(uint16)value] + 2) & 0x7FF;
      if ((*((_WORD *)&channelMap[(uint32)value2] + 2) & 0x200) != 0) {
        goto LABEL_10;
      }
    }

    ptr2               = &baseAddrs[4 * chan];
    entry              = &channelMap[chan];
    *(_BYTE *)newEntry = *(_BYTE *)newEntry & 0xE0 | sid & 0x1F;
    result             = SPMI_SUCCESS;
    value4             = *((_DWORD *)ptr2 + 5253568);
    reg                = *((_DWORD *)ptr2 + 5308992);
  }

  value5                = *((_WORD *)entry + 1) & 0xFC00;
  *((_BYTE *)entry + 1) = *((_BYTE *)entry + 1) & 0xE0 | value4 & 0xF | (reg >> 19) & 0x20;
  *((_WORD *)entry + 1) = value5 | 0x100;
  return result;
}

// Original: 0x8572fb8c
Spmi_Result
PmicArb_RemoveCacheEntry (
  SpmiDevInfo  *pDev,
  uint16       chan
  )
{
  ChannelMapEntry  *channelMap;
  ChannelMapEntry  *entry;
  char             byteValue;
  uint16           *periphMap;
  uint16           value;
  short            value2;
  int64            value3;
  int              value4;
  uint16           value5;
  ChannelMapEntry  *channelMapEntry;
  _WORD            *pMap;
  short            value6;
  uint16           value7;
  ChannelMapEntry  *channelMapEntry2;
  char             byteValue2;
  ChannelMapEntry  *cMap;
  short            value8;

  if (pDev->pGenerics->mNumChannels <= (uint32)chan) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  channelMap = pDev->channelMap;
  entry      = &channelMap[chan];
  byteValue  = *(_BYTE *)entry;
  if ((*(_BYTE *)entry & 0x1F) == 0x10) {
    return SPMI_SUCCESS;
  }

  periphMap = pDev->periphMap;
  value     = chan;
  do {
    value2 = *((_WORD *)&channelMap[value] + 2);
    value  = value2 & 0x7FF;
  } while ((value2 & 0x200) == 0);

  value3 = (uint8)value2;
  value4 = periphMap[(uint8)value2]; // stock: ldrh (zero-extends)
  while (1) {
    value5 = value4;
    if (((uint16)value4 == chan) || ((value4 & 0x200) != 0)) {
      break;
    }

    value4 = *((_WORD *)&channelMap[(uint16)value4] + 2) & 0x7FF;
    if (value4 == chan) {
      channelMapEntry = &channelMap[chan];
      value6          = *((_WORD *)channelMapEntry + 2);
      pMap            = (_WORD *)((char *)channelMapEntry + 4);
      value7          = value6 & 0x7FF;
      goto LABEL_12;
    }
  }

  if ((value4 & 0x200) == 0) {
    cMap   = &channelMap[chan];
    value8 = *((_WORD *)cMap + 2);
    pMap   = (_WORD *)((char *)cMap + 4);
    value7 = value8 & 0x7FF;
    if (value5 == chan) {
      periphMap[value3] = value7;
      byteValue         = *(_BYTE *)entry;
    } else {
LABEL_12:
      *((_WORD *)&channelMap[value5] + 2) = *((_WORD *)&channelMap[value5] + 2) & 0xF800 | value7;
    }

    channelMapEntry2                 = &channelMap[chan];
    byteValue2                       = *((_BYTE *)channelMapEntry2 + 1);
    *(_BYTE *)entry                  = byteValue & 0xE0 | 0x10;
    *((_BYTE *)channelMapEntry2 + 1) = byteValue2 & 0xC0 | 0x10;
    *pMap                            = *pMap & 0xF800 | 0x200;
    *((_WORD *)channelMapEntry2 + 1) = *((_WORD *)channelMapEntry2 + 1) & 0xFC00 | 0x100;
    return SPMI_SUCCESS;
  }

  return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
}

// Original: 0x8572fccc
void
PmicArb_GetHwStatus (
  SpmiDevInfo      *pDev,
  PmicArbHwStatus  *status
  )
{
  uint8  *baseAddrs;

  if (status) {
    baseAddrs          = pDev->baseAddrs;
    status->irqStatus  = *((_DWORD *)pDev->baseAddrs + 5259264);
    status->geniStatus = *((_DWORD *)baseAddrs + 5253131);
    status->geniCtrl   = *((_DWORD *)baseAddrs + 5253130);
  }
}

// Original: 0x8572fd04
Spmi_Result
PmicArb_FindChannel (
  SpmiDevInfo  *pDev,
  uint8        slaveId,
  uint8        periph,
  uint8        owner,
  uint16       *channel
  )
{
  uint16           idx;
  ChannelMapEntry  *channelMap;
  Spmi_Result      result;
  short            value;

  idx = pDev->periphMap[periph];
  if ((idx & 0x200) != 0) {
    return SPMI_FAILURE_CHANNEL_NOT_FOUND;
  }

  channelMap = pDev->channelMap;
  result     = SPMI_FAILURE_CHANNEL_NOT_FOUND;
  do {
    if ((*(_BYTE *)&channelMap[idx] & 0x1F) == slaveId) {
      *channel = idx;
      result   = SPMI_SUCCESS;
      if ((*((_BYTE *)&channelMap[idx] + 1) & 0x1F) == owner) {
        break;
      }
    }

    value = *((_WORD *)&channelMap[idx] + 2);
    idx   = value & 0x7FF;
  } while ((value & 0x200) == 0);

  return result;
}

// Original: 0x8572fd78
Spmi_Result
PmicArb_FindPeriph (
  SpmiDevInfo  *pDev,
  uint16       channel,
  uint8        *slaveId,
  uint8        *periph
  )
{
  Spmi_Result      result;
  ChannelMapEntry  *channelMap;
  int              value;
  short            lastIdx;

  result = SPMI_FAILURE_INVALID_PARAMETER;
  if (pDev && slaveId && periph) {
    if (pDev->pGenerics->mNumChannels <= (uint32)channel) {
      return SPMI_FAILURE_INVALID_CHAN_NUM;
    } else {
      channelMap = pDev->channelMap;
      value      = *(_BYTE *)&channelMap[channel] & 0x1F;
      if (value == 16) {
        return SPMI_FAILURE_INVALID_SLAVE_ID;
      } else {
        *slaveId = value;
        do {
          lastIdx = *((_WORD *)&channelMap[(short)channel] + 2);
          channel = lastIdx & 0x7FF;
        } while ((lastIdx & 0x200) == 0);

        *periph = lastIdx;
        return SPMI_SUCCESS;
      }
    }
  }

  return result;
}

//
// PMIC arbiter v5 ("hoya") register map used by PmicArb_ExecuteCommand.
//
// Writes go through the channel ("core") space, one 64 KB page per channel.
// Reads go through the observer space, one 64 KB page per owner (EE) and
// 128 bytes per channel inside it. Both use the same register layout.
//
#define PMIC_ARB_CHNL_BASE        0x1600000u
#define PMIC_ARB_CHNL_SHIFT       16
#define PMIC_ARB_OBSRVR_BASE      0x3600000u
#define PMIC_ARB_OBSRVR_EE_SHIFT  16
#define PMIC_ARB_OBSRVR_CH_SHIFT  7

#define PMIC_ARB_CMD_OFFSET     0x00u
#define PMIC_ARB_STATUS_OFFSET  0x08u
#define PMIC_ARB_WDATA0_OFFSET  0x10u
#define PMIC_ARB_WDATA1_OFFSET  0x14u
#define PMIC_ARB_RDATA0_OFFSET  0x18u
#define PMIC_ARB_RDATA1_OFFSET  0x1Cu

//
// SPMI GENI control register: bit 0 is set when the bus is disabled.
//
#define PMIC_ARB_GENI_CTRL_OFFSET  0x140A028u

#define PMIC_ARB_STATUS_DONE     (1u << 0)
#define PMIC_ARB_STATUS_FAILURE  (1u << 1)
#define PMIC_ARB_STATUS_DENIED   (1u << 2)
#define PMIC_ARB_STATUS_DROPPED  (1u << 3)

//
// Read before each data or command write when SpmiOs_UseStatusReadWA asks
// for the status-read workaround; the value is discarded.
//
#define PMIC_ARB_WA_DUMMY_READ_OFFSET  0x1410000u

#define PMIC_ARB_MAX_BYTES_PER_CMD  8
#define PMIC_ARB_STATUS_POLL_COUNT  400

#define PMIC_ARB_REG(Addr)  (*(volatile uint32 *)(Addr))

/**
  Run one extended-register read or write on a PMIC arbiter channel.

  The transfer is split into commands of up to 8 bytes. Writes are issued on
  the channel space with the requested priority; reads are issued on the
  observer space of the given owner. Before each command, the channel status
  must report DONE, otherwise the bus is busy. When SpmiOs_UseStatusReadWA
  returns TRUE, a dummy register read precedes every WDATA and CMD write.

  @param[in]  pDev             SPMI device (arbiter base address).
  @param[in]  cmd              PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG or
                               PMIC_ARB_CMD_EXTENDED_REG_READ_LONG.
  @param[in]  priority         Arbitration priority (writes only).
  @param[in]  owner            Owner (EE) whose observer space reads use.
  @param[in]  channel          Arbiter channel of the peripheral.
  @param[in]  offset           Register offset inside the peripheral.
  @param[in,out] data          Data to write, or buffer to read into.
  @param[in]  dataLen          Number of bytes to transfer.
  @param[out] bytesTransacted  Optional: number of bytes transferred.

  @return An Spmi_Result code.

  Original: 0x8572fdf4
**/
Spmi_Result
PmicArb_ExecuteCommand (
  SpmiDevInfo          *pDev,
  PmicArbCmd           cmd,
  Spmi_AccessPriority  priority,
  uint8                owner,
  uint16               channel,
  uint16               offset,
  uint8                *data,
  uint32               dataLen,
  uint32               *bytesTransacted
  )
{
  uint8    *base_addr;
  uint8    *chanRegs;
  uint8    *cmdReg;
  uint32   *pDone;
  uint32   tmp;
  boolean  doWrite;
  uint32   remaining;
  uint32   len;
  uint32   left;
  uint32   done;
  uint32   cmdWord;
  uint32   status;
  uint32   pollCount;
  uint32   i;

  union {
    uint32    word;
    uint8     byte[4];
  } buf;

  if ((data == NULL) || (dataLen == 0)) {
    return SPMI_FAILURE_INVALID_BUFFER;
  }

  base_addr = pDev->baseAddrs;

  //
  // Count transferred bytes in a local when the caller does not want them.
  //
  pDone  = (bytesTransacted != NULL) ? bytesTransacted : &tmp;
  *pDone = 0;

  if (cmd == PMIC_ARB_CMD_EXTENDED_REG_READ_LONG) {
    doWrite = 0;
  } else if (cmd == PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG) {
    doWrite = 1;
  } else {
    return SPMI_FAILURE_COMMAND_NOT_SUPPORTED;
  }

  if (doWrite) {
    chanRegs = base_addr + PMIC_ARB_CHNL_BASE + ((uint64)channel << PMIC_ARB_CHNL_SHIFT);
  } else {
    chanRegs = base_addr + PMIC_ARB_OBSRVR_BASE
               + ((uint64)owner << PMIC_ARB_OBSRVR_EE_SHIFT)
               + ((uint64)channel << PMIC_ARB_OBSRVR_CH_SHIFT);
  }

  //
  // Stock indexes the command register with a 32-bit stride * channel product
  // masked to 128-byte alignment; the same address as chanRegs for every
  // 16-bit channel.
  //
  cmdReg = chanRegs;

  remaining = dataLen;
  done      = 0;
  do {
    if ((PMIC_ARB_REG (chanRegs + PMIC_ARB_STATUS_OFFSET) & PMIC_ARB_STATUS_DONE) == 0) {
      return SPMI_FAILURE_BUS_BUSY;
    }

    len = (remaining < PMIC_ARB_MAX_BYTES_PER_CMD) ? remaining : PMIC_ARB_MAX_BYTES_PER_CMD;

    //
    // Load the write data through a 4-byte stack buffer, little-endian.
    //
    if (doWrite) {
      buf.word = 0;
      left     = len;
      i        = 0;
      do {
        buf.byte[i] = data[done + i];
        left--;
        i++;
      } while ((i <= 3) && (left != 0));

      if (SpmiOs_UseStatusReadWA ()) {
        (void)PMIC_ARB_REG (base_addr + PMIC_ARB_WA_DUMMY_READ_OFFSET);
      }

      PMIC_ARB_REG (chanRegs + PMIC_ARB_WDATA0_OFFSET) = buf.word;

      if (left != 0) {
        buf.word = 0;
        i        = 0;
        do {
          buf.byte[i] = data[done + 4 + i];
          i++;
          left--;
        } while ((i <= 3) && (left != 0));

        if (SpmiOs_UseStatusReadWA ()) {
          (void)PMIC_ARB_REG (base_addr + PMIC_ARB_WA_DUMMY_READ_OFFSET);
        }

        PMIC_ARB_REG (chanRegs + PMIC_ARB_WDATA1_OFFSET) = buf.word;
      }

      done = *pDone;
    }

    //
    // CMD: opcode [31:27], priority [26] (writes only), address [11:4],
    // byte count - 1 [2:0].
    //
    if (doWrite) {
      if (SpmiOs_UseStatusReadWA ()) {
        (void)PMIC_ARB_REG (base_addr + PMIC_ARB_WA_DUMMY_READ_OFFSET);
      }

      cmdWord = ((uint32)cmd << 27) | ((uint32)priority << 26);
    } else {
      cmdWord = (uint32)cmd << 27;
    }

    cmdWord                                    |= ((uint32)(uint8)(done + offset) << 4) | (len - 1);
    PMIC_ARB_REG (cmdReg + PMIC_ARB_CMD_OFFSET) = cmdWord;

    //
    // Wait for the command to complete: up to 400 one-microsecond waits.
    //
    pollCount = PMIC_ARB_STATUS_POLL_COUNT;
    do {
      if (pollCount == 0) {
        status = 0;
        break;
      }

      pollCount--;
      SpmiOs_Wait (1u);
      status = PMIC_ARB_REG (chanRegs + PMIC_ARB_STATUS_OFFSET);
    } while (status == 0);

    if ((status & PMIC_ARB_STATUS_DROPPED) != 0) {
      return SPMI_FAILURE_TRANSACTION_DROPPED;
    }

    if ((status & PMIC_ARB_STATUS_DONE) == 0) {
      if ((PMIC_ARB_REG (base_addr + PMIC_ARB_GENI_CTRL_OFFSET) & 1) != 0) {
        return SPMI_FAILURE_BUS_DISABLED;
      }

      return SPMI_FAILURE_TRANSACTION_TIMEOUT;
    }

    if ((status & PMIC_ARB_STATUS_FAILURE) != 0) {
      return SPMI_FAILURE_TRANSACTION_FAILED;
    }

    if ((status & PMIC_ARB_STATUS_DENIED) != 0) {
      return SPMI_FAILURE_TRANSACTION_DENIED;
    }

    //
    // Unload the read data through the same buffer. RDATA1 is only read when
    // more than 4 bytes were requested.
    //
    if (!doWrite) {
      done     = *pDone;
      buf.word = PMIC_ARB_REG (chanRegs + PMIC_ARB_RDATA0_OFFSET);
      for (i = 0; (i < 4) && (i < len); i++) {
        data[done + i] = buf.byte[i];
      }

      if (len > 4) {
        buf.word = PMIC_ARB_REG (chanRegs + PMIC_ARB_RDATA1_OFFSET);
        for (i = 4; i < len; i++) {
          data[done + i] = buf.byte[i - 4];
        }
      }
    }

    remaining -= len;
    done       = *pDone + len;
    *pDone     = done;
  } while (remaining != 0);

  return SPMI_SUCCESS;
}

#undef PMIC_ARB_REG

// Original: 0x85730230
Spmi_Result
PmicArb_LogAccessViolation (
  SpmiDevInfo  *pDev,
  uint64       faultAddress
  )
{
  Spmi_Result  ret;
  int64        mNumChannels;
  uint8        *ptr;
  uint8        periph[4];
  uint8        slaveId[4];

  ret          = SPMI_SUCCESS;
  mNumChannels = pDev->pGenerics->mNumChannels;
  ptr          = pDev->baseAddrs + 23068672;
  slaveId[0]   = 0;
  periph[0]    = 0;
  if ((uint64)ptr <= faultAddress) {
    if ((uint64)&ptr[0x10000 * mNumChannels] <= faultAddress) {
      return SPMI_SUCCESS;
    } else {
      return PmicArb_FindPeriph (
               pDev,
               (mNumChannels - 1) & ((uint32)(faultAddress - (_DWORD)ptr) >> 16),
               slaveId,
               periph
               );
    }
  }

  return ret;
}

// Original: 0x857302d0
Spmi_Result
PmicArb_GetPeriphInfo (
  SpmiDevInfo  *pDev,
  uint8        slaveId,
  uint8        periphId,
  uint16       *irqOwnerMask,
  uint16       *periphOwnerMask
  )
{
  Spmi_Result      ret;
  uint16           value;
  ChannelMapEntry  *channelMap;
  ChannelMapEntry  *entry;
  char             *str;
  char             byteValue;
  uint8            byteValue2;
  uint16           *ownerMaskMap;
  char             byteValue3;
  uint16           value2;
  short            value3;

  ret = SPMI_FAILURE_INVALID_PARAMETER;
  if (pDev && irqOwnerMask && periphOwnerMask) {
    if (slaveId <= 0xFu) {
      if (periphId) {
        value = pDev->periphMap[periphId];
        if ((value & 0x200) == 0) {
          channelMap = pDev->channelMap;
          ret        = SPMI_FAILURE_CHANNEL_NOT_FOUND;
          while (1) {
            if ((*(_BYTE *)&channelMap[value] & 0x1F) == slaveId) {
              entry      = &channelMap[value];
              byteValue  = *((_BYTE *)entry + 1);
              str        = (char *)entry + 1;
              byteValue2 = byteValue & 0x1F;
              if ((byteValue & 0x1Fu) >= pDev->pGenerics->mNumMasters) {
                return SPMI_FAILURE_INVALID_OWNER;
              }

              ownerMaskMap      = pDev->ownerMaskMap;
              *periphOwnerMask |= ownerMaskMap[byteValue2];
              byteValue3        = *str;
              if ((byteValue3 & 0x20) != 0) {
                value2        = ownerMaskMap[byteValue3 & 0x1F];
                ret           = SPMI_SUCCESS;
                *irqOwnerMask = value2;
              } else {
                ret = SPMI_SUCCESS;
              }
            }

            value3 = *((_WORD *)&channelMap[value] + 2);
            value  = value3 & 0x7FF;
            if ((value3 & 0x200) != 0) {
              return ret;
            }
          }
        }

        return SPMI_FAILURE_CHANNEL_NOT_FOUND;
      } else {
        return SPMI_FAILURE_INVALID_PERIPH_ID;
      }
    } else {
      return SPMI_FAILURE_INVALID_SLAVE_ID;
    }
  }

  return ret;
}

// Original: 0x857303b0
Spmi_Result
PmicArb_GetChannelInfo (
  SpmiDevInfo  *pDev,
  uint16       channel,
  uint8        *slaveId,
  uint8        *periphId,
  uint16       *irqOwnerMask,
  uint16       *periphOwnerMask
  )
{
  Spmi_Result      result;
  ChannelMapEntry  *cMap;
  _BYTE            *ptr;
  char             byteValue;
  uint32           value;

  result = SPMI_FAILURE_INVALID_PARAMETER;
  if (pDev) {
    if (irqOwnerMask) {
      if (periphOwnerMask) {
        result = PmicArb_FindPeriph (pDev, channel, slaveId, periphId);
        if (result == SPMI_SUCCESS) {
          cMap      = &pDev->channelMap[channel];
          byteValue = *((_BYTE *)cMap + 1);
          ptr       = (char *)cMap + 1;
          value     = byteValue & 0x1F;
          if (value >= pDev->pGenerics->mNumMasters) {
            return SPMI_FAILURE_INVALID_OWNER;
          } else {
            result           = SPMI_SUCCESS;
            *periphOwnerMask = pDev->ownerMaskMap[(uint8)value];
            *irqOwnerMask    = 0;
            if ((*ptr & 0x20) != 0) {
              *irqOwnerMask = *periphOwnerMask;
              return SPMI_SUCCESS;
            }
          }
        }
      }
    }
  }

  return result;
}
