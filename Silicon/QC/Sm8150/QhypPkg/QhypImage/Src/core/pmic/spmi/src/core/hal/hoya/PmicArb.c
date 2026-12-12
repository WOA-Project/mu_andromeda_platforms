/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/PmicArb.c (SC8180X hyp.elf, TZ.XF.5.7).

  PMIC arbiter v5 ("hoya") HAL: the channel cache, built from the arbiter
  channel/VRM tables, and register reads/writes through the channel
  (write) and observer (read) command spaces.

  Channel cache: periphMap[periph] is the first channel of a chain of the
  channels of that peripheral ID (one per slave); each entry's nextIdx
  links to the next. The last entry's nextIdx is PMIC_ARB_INVALID_IDX |
  periph.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define PMIC_ARB_INVALID_IDX      0x200
#define PMIC_ARB_INVALID_SID      0x10
#define PMIC_ARB_INVALID_OWNER    0x10
#define PMIC_ARB_INVALID_VRM_ID   0x100
#define PMIC_ARB_MAX_PERIPHS      256

#define SPMI_MAX_SLAVE_ID         15
#define SPMI_MAX_TRANSACTION_LEN  8
#define SPMI_TIMEOUT_USEC         400

//
// Registers, as offsets from the SPMI base address. Write commands use the
// channel space (64 KB per channel), reads the observer space of an owner
// (64 KB per owner, 128 bytes per channel).
//
#define SPMI_HWIO_IN(Addr)        (*(volatile uint32 *)(Addr))
#define SPMI_HWIO_OUT(Addr, Val)  (*(volatile uint32 *)(Addr) = (Val))

#define HWIO_PMIC_ARB_SPMI_PIC_IRQ_STATUS0_ADDR(b)      ((b) + 0x01410000)
#define HWIO_SPMI_GENI_CTRL_ADDR(b)                     ((b) + 0x0140A028)
#define HWIO_SPMI_GENI_STATUS_ADDR(b)                   ((b) + 0x0140A02C)
#define HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR(b, n)   ((b) + 0x0140A700 + (4u * (n)))
#define HWIO_PMIC_ARB_REG_CHNLn_ADDR(b, n)              ((b) + 0x01440900 + (4u * (n)))
#define HWIO_PMIC_ARB_REG_VRMn_ADDR(b, n)               ((b) + 0x01442300 + (4u * (n)))

#define HWIO_PMIC_ARB_CHNLn_ADDR(b, n)                  ((b) + 0x01600000 + (0x10000u * (n)))
#define HWIO_PMIC_ARB_OBSq_CHNLn_ADDR(b, q, n)          ((b) + 0x03600000 + (0x10000u * (q)) + (0x80u * (n)))

#define PMIC_ARB_CMD_OFFSET     0x00
#define PMIC_ARB_STATUS_OFFSET  0x08
#define PMIC_ARB_WDATA0_OFFSET  0x10
#define PMIC_ARB_WDATA1_OFFSET  0x14
#define PMIC_ARB_RDATA0_OFFSET  0x18
#define PMIC_ARB_RDATA1_OFFSET  0x1C

#define PMIC_ARB_REG_CHNL_IRQ_OWNER_SHFT  24
#define PMIC_ARB_REG_CHNL_SID(r)          (((r) >> 16) & 0xF)
#define PMIC_ARB_REG_CHNL_ADDRESS(r)      (((r) >> 8) & 0xFF)
#define PMIC_ARB_PERIPH_2OWNER_BMSK       0xF

#define PMIC_ARB_STATUS_DONE_BMSK         0x1
#define PMIC_ARB_STATUS_FAILURE_BMSK      0x2
#define PMIC_ARB_STATUS_DENIED_BMSK       0x4
#define PMIC_ARB_STATUS_DROPPED_BMSK      0x8

#define PMIC_ARB_CMD_OPCODE_SHFT          27
#define PMIC_ARB_CMD_PRIORITY_SHFT        26
#define PMIC_ARB_CMD_ADDRESS_SHFT         4

#define SPMI_GENI_CTRL_M_GENI_DISABLE_BMSK  0x1

//
// Code
//

/**
  Dummy read of the interrupt status before an arbiter write, when the
  target needs the status-read workaround.
  Inlined into PmicArb_ExecuteCommand in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
PmicArb_StatusReadWA (
  uint8  *base_addr
  )
{
  uint32  irqStatus;

  if (SpmiOs_UseStatusReadWA ()) {
    irqStatus = SPMI_HWIO_IN (HWIO_PMIC_ARB_SPMI_PIC_IRQ_STATUS0_ADDR (base_addr));
    (void)irqStatus;
  }
}

/**
  Load up to 8 bytes into WDATA0/WDATA1 of a channel, little-endian.
  Inlined into PmicArb_ExecuteCommand in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
writeSpmiData (
  uint8   *base_addr,
  uint16  channel,
  uint8   *data,
  uint32  bytesToWrite
  )
{
  uint32  i;
  uint32  tmp;

  tmp = 0;

  for (i = 0; (i < sizeof (uint32)) && (bytesToWrite > 0); i++, bytesToWrite--) {
    ((uint8 *)&tmp)[i] = data[i];
  }

  PmicArb_StatusReadWA (base_addr);
  SPMI_HWIO_OUT (HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) + PMIC_ARB_WDATA0_OFFSET, tmp);

  if (bytesToWrite > 0) {
    tmp = 0;

    for (i = 0; (i < sizeof (uint32)) && (bytesToWrite > 0); i++, bytesToWrite--) {
      ((uint8 *)&tmp)[i] = data[i + sizeof (uint32)];
    }

    PmicArb_StatusReadWA (base_addr);
    SPMI_HWIO_OUT (HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) + PMIC_ARB_WDATA1_OFFSET, tmp);
  }
}

/**
  Unload up to 8 bytes from RDATA0/RDATA1 of an observer channel.
  Inlined into PmicArb_ExecuteCommand in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
readSpmiData (
  uint8   *base_addr,
  uint8   owner,
  uint16  channel,
  uint8   *data,
  uint32  bytesToRead
  )
{
  uint32  i;
  uint32  spmiData;

  spmiData = SPMI_HWIO_IN (HWIO_PMIC_ARB_OBSq_CHNLn_ADDR (base_addr, owner, channel) + PMIC_ARB_RDATA0_OFFSET);

  for (i = 0; (i < sizeof (uint32)) && (bytesToRead > 0); i++, bytesToRead--) {
    data[i] = ((uint8 *)&spmiData)[i];
  }

  if (bytesToRead > 0) {
    spmiData = SPMI_HWIO_IN (HWIO_PMIC_ARB_OBSq_CHNLn_ADDR (base_addr, owner, channel) + PMIC_ARB_RDATA1_OFFSET);

    for (i = 0; (i < sizeof (uint32)) && (bytesToRead > 0); i++, bytesToRead--) {
      data[i + sizeof (uint32)] = ((uint8 *)&spmiData)[i];
    }
  }
}

/**
  Poll the channel status for up to 400 us and decode it.
  Inlined into PmicArb_ExecuteCommand in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
waitForStatusDone (
  uint8    *base_addr,
  uint8    owner,
  boolean  isObserver,
  uint16   channel
  )
{
  Spmi_Result  result;
  uint32       timeout;
  uint32       status;

  status  = 0;
  timeout = SPMI_TIMEOUT_USEC;
  result  = SPMI_SUCCESS;

  while ((status == 0) && (timeout-- > 0)) {
    SpmiOs_Wait (1);

    if (isObserver) {
      status = SPMI_HWIO_IN (HWIO_PMIC_ARB_OBSq_CHNLn_ADDR (base_addr, owner, channel) + PMIC_ARB_STATUS_OFFSET);
    } else {
      status = SPMI_HWIO_IN (HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) + PMIC_ARB_STATUS_OFFSET);
    }
  }

  if (status & PMIC_ARB_STATUS_DROPPED_BMSK) {
    result = SPMI_FAILURE_TRANSACTION_DROPPED;
  } else if (status & PMIC_ARB_STATUS_DONE_BMSK) {
    if (status & PMIC_ARB_STATUS_FAILURE_BMSK) {
      result = SPMI_FAILURE_TRANSACTION_FAILED;
    } else if (status & PMIC_ARB_STATUS_DENIED_BMSK) {
      result = SPMI_FAILURE_TRANSACTION_DENIED;
    }
  } else if (SPMI_HWIO_IN (HWIO_SPMI_GENI_CTRL_ADDR (base_addr)) & SPMI_GENI_CTRL_M_GENI_DISABLE_BMSK) {
    result = SPMI_FAILURE_BUS_DISABLED;
  } else {
    result = SPMI_FAILURE_TRANSACTION_TIMEOUT;
  }

  return result;
}

/**
  Issue a command: reads on the owner's observer channel, writes (with
  priority) on the channel.
  Inlined into PmicArb_ExecuteCommand in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
writeCommand (
  uint8                *base_addr,
  uint8                owner,
  boolean              isObserver,
  PmicArbCmd           cmd,
  uint16               channel,
  Spmi_AccessPriority  priority,
  uint8                regOffset,
  uint32               len
  )
{
  if (isObserver) {
    SPMI_HWIO_OUT (
      HWIO_PMIC_ARB_OBSq_CHNLn_ADDR (base_addr, owner, channel) + PMIC_ARB_CMD_OFFSET,
      ((uint32)cmd << PMIC_ARB_CMD_OPCODE_SHFT) |
      ((uint32)regOffset << PMIC_ARB_CMD_ADDRESS_SHFT) |
      (len - 1)
      );
  } else {
    PmicArb_StatusReadWA (base_addr);
    SPMI_HWIO_OUT (
      HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) + PMIC_ARB_CMD_OFFSET,
      ((uint32)cmd << PMIC_ARB_CMD_OPCODE_SHFT) |
      ((uint32)priority << PMIC_ARB_CMD_PRIORITY_SHFT) |
      ((uint32)regOffset << PMIC_ARB_CMD_ADDRESS_SHFT) |
      (len - 1)
      );
  }
}

/**
  Original: 0x8572f77c
**/
Spmi_Result
PmicArb_Init (
  SpmiInfo  *pSpmiInfo
  )
{
  Spmi_Result  rslt;

  rslt = SpmiHal_Init ();
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  PmicArb_UpdateCache (pSpmiInfo);

  return SPMI_SUCCESS;
}

/**
  Empty the channel cache of every device.

  Original: 0x8572f92c
**/
Spmi_Result
PmicArb_InvalidateCache (
  SpmiInfo  *pSpmiInfo
  )
{
  uint32       i;
  uint32       k;
  SpmiDevInfo  *pDev;

  for (i = 0; i < pSpmiInfo->uNumDevices; i++) {
    pDev = &pSpmiInfo->devices[i];

    for (k = 0; k < PMIC_ARB_MAX_PERIPHS; k++) {
      pDev->periphMap[k] = PMIC_ARB_INVALID_IDX;
    }

    for (k = 0; k < pDev->pGenerics->mNumChannels; k++) {
      pDev->channelMap[k].sid          = PMIC_ARB_INVALID_SID;
      pDev->channelMap[k].owner        = PMIC_ARB_INVALID_OWNER;
      pDev->channelMap[k].irqOwnerFlag = FALSE;
      pDev->channelMap[k].nextIdx      = PMIC_ARB_INVALID_IDX;
      pDev->channelMap[k].vrmId        = PMIC_ARB_INVALID_VRM_ID;
    }
  }

  return SPMI_SUCCESS;
}

/**
  Rebuild the channel cache from the arbiter channel table, then record
  the VRM ID of each channel from the VRM table.

  Original: 0x8572f7ac
**/
Spmi_Result
PmicArb_UpdateCache (
  SpmiInfo  *pSpmiInfo
  )
{
  uint32       bid;
  SpmiDevInfo  *pDev;
  uint16       chan;
  uint32       reg;
  uint16       vrmIdx;
  uint8        sid;
  uint8        periph;
  uint16       idx;

  PmicArb_InvalidateCache (pSpmiInfo);

  for (bid = 0; bid < pSpmiInfo->uNumDevices; bid++) {
    uint8  *base_addr;

    pDev      = &pSpmiInfo->devices[bid];
    base_addr = pDev->baseAddrs;

    for (chan = 0; chan < pDev->pGenerics->mNumChannels; chan++) {
      reg    = SPMI_HWIO_IN (HWIO_PMIC_ARB_REG_CHNLn_ADDR (base_addr, chan));
      sid    = PMIC_ARB_REG_CHNL_SID (reg);
      periph = PMIC_ARB_REG_CHNL_ADDRESS (reg);

      if (periph != 0) {
        PmicArb_AddCacheEntry (pDev, chan, sid, periph);
      }
    }

    for (vrmIdx = 0; vrmIdx < pDev->pGenerics->mNumVrmIds; vrmIdx++) {
      reg    = SPMI_HWIO_IN (HWIO_PMIC_ARB_REG_VRMn_ADDR (base_addr, vrmIdx));
      sid    = PMIC_ARB_REG_CHNL_SID (reg);
      periph = PMIC_ARB_REG_CHNL_ADDRESS (reg);

      if (periph != 0) {
        idx = pDev->periphMap[periph];

        while (!(idx & PMIC_ARB_INVALID_IDX)) {
          ChannelMapEntry  *entry;

          entry = &pDev->channelMap[idx];
          if (entry->sid == sid) {
            entry->vrmId = vrmIdx;
          }

          idx = entry->nextIdx;
        }
      }
    }
  }

  return SPMI_SUCCESS;
}

/**
  Remove a channel from the cache.

  Original: 0x8572fb8c
**/
Spmi_Result
PmicArb_RemoveCacheEntry (
  SpmiDevInfo  *pDev,
  uint16       chan
  )
{
  uint16           *pMap;
  ChannelMapEntry  *cMap;
  ChannelMapEntry  *entry;

  pMap = pDev->periphMap;
  cMap = pDev->channelMap;

  if (chan >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  entry = &cMap[chan];

  if (entry->sid == PMIC_ARB_INVALID_SID) {
    return SPMI_SUCCESS;
  }

  {
    uint16  prevIdx;
    uint8   periph;

    //
    // The end of the chain holds the peripheral ID.
    //
    prevIdx = chan;
    while (!(cMap[prevIdx].nextIdx & PMIC_ARB_INVALID_IDX)) {
      prevIdx = cMap[prevIdx].nextIdx;
    }

    periph = (uint8)cMap[prevIdx].nextIdx;

    //
    // Find the entry linking to chan.
    //
    prevIdx = pMap[periph];
    while ((prevIdx != chan) &&
           !(prevIdx & PMIC_ARB_INVALID_IDX) &&
           (cMap[prevIdx].nextIdx != chan))
    {
      prevIdx = cMap[prevIdx].nextIdx;
    }

    if (prevIdx & PMIC_ARB_INVALID_IDX) {
      return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
    }

    if (prevIdx != chan) {
      cMap[prevIdx].nextIdx = entry->nextIdx;
    } else {
      pMap[periph] = entry->nextIdx;
    }
  }

  entry->sid          = PMIC_ARB_INVALID_SID;
  entry->owner        = PMIC_ARB_INVALID_OWNER;
  entry->irqOwnerFlag = FALSE;
  entry->nextIdx      = PMIC_ARB_INVALID_IDX;
  entry->vrmId        = PMIC_ARB_INVALID_VRM_ID;

  return SPMI_SUCCESS;
}

/**
  Add channel chan (slave sid, peripheral ID periph) to the cache, with
  its owner from the arbiter tables. A channel already in the chain only
  has its SID and owner refreshed. As in stock, periphMap is updated
  before the entry is found to be in use, and the interrupt owner flag is
  never cleared.

  Original: 0x8572fa30
**/
Spmi_Result
PmicArb_AddCacheEntry (
  SpmiDevInfo  *pDev,
  uint16       chan,
  uint8        sid,
  uint8        periph
  )
{
  uint8            *base_addr;
  uint16           *pMap;
  ChannelMapEntry  *cMap;
  ChannelMapEntry  *newEntry;
  uint32           reg;
  uint8            owner;
  uint8            irqOwner;
  uint16           chanIdx;
  ChannelMapEntry  *entry;

  base_addr = pDev->baseAddrs;
  pMap      = pDev->periphMap;
  cMap      = pDev->channelMap;

  if (chan >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  if (pDev->reservedChanEn && (pDev->reservedChan == chan)) {
    return SPMI_FAILURE_CHANNEL_RESERVED;
  }

  newEntry = &cMap[chan];

  if (pMap[periph] == PMIC_ARB_INVALID_IDX) {
    //
    // First channel of this peripheral: it heads the chain. The link
    // written below is overwritten by the end marker.
    //
    pMap[periph] = chan;
    entry        = newEntry;
  } else {
    chanIdx = pMap[periph];

    while (1) {
      uint16  nextIdx;

      entry   = &cMap[chanIdx];
      nextIdx = entry->nextIdx;

      if (chanIdx == chan) {
        newEntry->sid = sid;
        goto update_owner;
      }

      if (nextIdx & PMIC_ARB_INVALID_IDX) {
        break;
      }

      chanIdx = nextIdx;
    }
  }

  if (newEntry->sid != PMIC_ARB_INVALID_SID) {
    return SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED;
  }

  entry->nextIdx    = chan;
  newEntry->sid     = sid;
  newEntry->nextIdx = PMIC_ARB_INVALID_IDX | periph;

update_owner:
  owner    = SPMI_HWIO_IN (HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR (base_addr, chan)) & PMIC_ARB_PERIPH_2OWNER_BMSK;
  reg      = SPMI_HWIO_IN (HWIO_PMIC_ARB_REG_CHNLn_ADDR (base_addr, chan));
  irqOwner = (reg >> PMIC_ARB_REG_CHNL_IRQ_OWNER_SHFT) & 1;

  newEntry->owner = owner;

  //
  // As in stock, the interrupt owner flag is only ever set here, never
  // cleared (a refreshed entry keeps it).
  //
  if (irqOwner) {
    newEntry->irqOwnerFlag = TRUE;
  }

  newEntry->vrmId = PMIC_ARB_INVALID_VRM_ID;

  return SPMI_SUCCESS;
}

/**
  Original: 0x8572fccc
**/
void
PmicArb_GetHwStatus (
  SpmiDevInfo      *pDev,
  PmicArbHwStatus  *status
  )
{
  uint8  *base_addr;

  base_addr = pDev->baseAddrs;

  if (status != NULL) {
    status->irqStatus  = SPMI_HWIO_IN (HWIO_PMIC_ARB_SPMI_PIC_IRQ_STATUS0_ADDR (base_addr));
    status->geniStatus = SPMI_HWIO_IN (HWIO_SPMI_GENI_STATUS_ADDR (base_addr));
    status->geniCtrl   = SPMI_HWIO_IN (HWIO_SPMI_GENI_CTRL_ADDR (base_addr));
  }
}

/**
  Channel of peripheral slaveId/periph, preferably the one of owner;
  otherwise the last one found for the slave.

  Original: 0x8572fd04
**/
Spmi_Result
PmicArb_FindChannel (
  SpmiDevInfo  *pDev,
  uint8        slaveId,
  uint8        periph,
  uint8        owner,
  uint16       *channel
  )
{
  Spmi_Result  rslt;
  uint16       idx;

  rslt = SPMI_FAILURE_CHANNEL_NOT_FOUND;
  idx  = pDev->periphMap[periph];

  while (!(idx & PMIC_ARB_INVALID_IDX)) {
    ChannelMapEntry  *entry;

    entry = &pDev->channelMap[idx];
    if (entry->sid == slaveId) {
      *channel = idx;
      rslt     = SPMI_SUCCESS;

      if (entry->owner == owner) {
        break;
      }
    }

    idx = entry->nextIdx;
  }

  return rslt;
}

/**
  Slave and peripheral ID of a channel.

  Original: 0x8572fd78
**/
Spmi_Result
PmicArb_FindPeriph (
  SpmiDevInfo  *pDev,
  uint16       channel,
  uint8        *slaveId,
  uint8        *periph
  )
{
  int16            lastIdx;
  ChannelMapEntry  *cMap;

  if ((pDev == NULL) || (slaveId == NULL) || (periph == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (channel >= pDev->pGenerics->mNumChannels) {
    return SPMI_FAILURE_INVALID_CHAN_NUM;
  }

  cMap = pDev->channelMap;

  if (cMap[channel].sid == PMIC_ARB_INVALID_SID) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  *slaveId = cMap[channel].sid;

  lastIdx = channel;
  while (!(cMap[lastIdx].nextIdx & PMIC_ARB_INVALID_IDX)) {
    lastIdx = cMap[lastIdx].nextIdx;
  }

  *periph = (uint8)cMap[lastIdx].nextIdx;

  return SPMI_SUCCESS;
}

/**
  Run an extended-register read or write in commands of up to 8 bytes.
  Each command needs the channel idle (status DONE) first. Reads go
  through the observer channel of owner, writes through the channel.

  @param[in]      pDev             SPMI device.
  @param[in]      cmd              PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG or
                                   PMIC_ARB_CMD_EXTENDED_REG_READ_LONG.
  @param[in]      priority         Arbitration priority (writes).
  @param[in]      owner            Owner (EE) of the observer channel (reads).
  @param[in]      channel          Arbiter channel of the peripheral.
  @param[in]      offset           Register offset in the peripheral.
  @param[in,out]  data             Data to write, or buffer to read into.
  @param[in]      dataLen          Number of bytes.
  @param[out]     bytesTransacted  Optional: number of bytes transferred.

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
  uint32   tmp;
  boolean  doRead;
  boolean  doWrite;
  uint8    *base_addr;

  doRead    = FALSE;
  doWrite   = FALSE;
  base_addr = pDev->baseAddrs;

  if ((data == NULL) || (dataLen == 0)) {
    return SPMI_FAILURE_INVALID_BUFFER;
  }

  if (bytesTransacted == NULL) {
    bytesTransacted = &tmp;
  }

  *bytesTransacted = 0;

  switch (cmd) {
    case PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG:
      doWrite = TRUE;
      break;

    case PMIC_ARB_CMD_EXTENDED_REG_READ_LONG:
      doRead = TRUE;
      break;

    default:
      return SPMI_FAILURE_COMMAND_NOT_SUPPORTED;
  }

  while (dataLen > 0) {
    uint32       len;
    Spmi_Result  result;

    if (!((doRead ?
           SPMI_HWIO_IN (HWIO_PMIC_ARB_OBSq_CHNLn_ADDR (base_addr, owner, channel) + PMIC_ARB_STATUS_OFFSET) :
           SPMI_HWIO_IN (HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) + PMIC_ARB_STATUS_OFFSET)) &
          PMIC_ARB_STATUS_DONE_BMSK))
    {
      return SPMI_FAILURE_BUS_BUSY;
    }

    len = (dataLen < SPMI_MAX_TRANSACTION_LEN) ? dataLen : SPMI_MAX_TRANSACTION_LEN;

    if (doWrite) {
      writeSpmiData (base_addr, channel, data + *bytesTransacted, len);
    }

    writeCommand (base_addr, owner, doRead, cmd, channel, priority, (uint8)(offset + *bytesTransacted), len);

    result = waitForStatusDone (base_addr, owner, doRead, channel);
    if (result != SPMI_SUCCESS) {
      return result;
    }

    if (doRead) {
      readSpmiData (base_addr, owner, channel, data + *bytesTransacted, len);
    }

    dataLen          -= len;
    *bytesTransacted += len;
  }

  return SPMI_SUCCESS;
}

/**
  Decode an access fault in the channel command space. The result of the
  lookup is only returned (no logging in this build).

  Original: 0x85730230
**/
Spmi_Result
PmicArb_LogAccessViolation (
  SpmiDevInfo  *pDev,
  uint64       faultAddress
  )
{
  Spmi_Result  rslt;
  uint64       pmicArbCmdBaseAddr;
  uint8        slaveId;
  uint16       channel;
  uint64       pmicArbCmdOffset;
  uint8        periph;
  uint64       pmicArbCmdMaxAddr;
  uint16       numChannels;

  rslt               = SPMI_SUCCESS;
  numChannels        = pDev->pGenerics->mNumChannels;
  pmicArbCmdBaseAddr = (uint64)HWIO_PMIC_ARB_CHNLn_ADDR (pDev->baseAddrs, 0);
  pmicArbCmdMaxAddr  = pmicArbCmdBaseAddr + ((uint64)numChannels << 16);
  slaveId            = 0;
  periph             = 0;

  if ((faultAddress >= pmicArbCmdBaseAddr) && (faultAddress < pmicArbCmdMaxAddr)) {
    pmicArbCmdOffset = (faultAddress - pmicArbCmdBaseAddr) >> 16;
    channel          = (uint16)(pmicArbCmdOffset & (numChannels - 1));

    rslt = PmicArb_FindPeriph (pDev, channel, &slaveId, &periph);
  }

  return rslt;
}

/**
  Owner masks of peripheral slaveId/periphId: periphOwnerMask gets the
  owners of all its channels ORed in, irqOwnerMask the interrupt owner.

  Original: 0x857302d0
**/
Spmi_Result
PmicArb_GetPeriphInfo (
  SpmiDevInfo  *pDev,
  uint8        slaveId,
  uint8        periphId,
  uint16       *irqOwnerMask,
  uint16       *periphOwnerMask
  )
{
  Spmi_Result  rslt;
  uint16       idx;

  if ((pDev == NULL) || (irqOwnerMask == NULL) || (periphOwnerMask == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (slaveId > SPMI_MAX_SLAVE_ID) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  if (periphId == 0) {
    return SPMI_FAILURE_INVALID_PERIPH_ID;
  }

  rslt = SPMI_FAILURE_CHANNEL_NOT_FOUND;
  idx  = pDev->periphMap[periphId];

  while (!(idx & PMIC_ARB_INVALID_IDX)) {
    ChannelMapEntry  *entry;

    entry = &pDev->channelMap[idx];
    if (entry->sid == slaveId) {
      if (entry->owner >= pDev->pGenerics->mNumMasters) {
        return SPMI_FAILURE_INVALID_OWNER;
      }

      *periphOwnerMask |= pDev->ownerMaskMap[entry->owner];

      if (entry->irqOwnerFlag) {
        *irqOwnerMask = pDev->ownerMaskMap[entry->owner];
      }

      rslt = SPMI_SUCCESS;
    }

    idx = entry->nextIdx;
  }

  return rslt;
}

/**
  Slave, peripheral ID and owner masks of a channel. irqOwnerMask is the
  channel owner's mask if it owns the interrupt, else 0.

  Original: 0x857303b0
**/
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
  Spmi_Result      rslt;
  ChannelMapEntry  *cMap;

  if (pDev == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if ((irqOwnerMask == NULL) || (periphOwnerMask == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  rslt = PmicArb_FindPeriph (pDev, channel, slaveId, periphId);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  cMap = &pDev->channelMap[channel];

  if (cMap->owner >= pDev->pGenerics->mNumMasters) {
    return SPMI_FAILURE_INVALID_OWNER;
  }

  *periphOwnerMask = pDev->ownerMaskMap[cMap->owner];
  *irqOwnerMask    = 0;

  if (cMap->irqOwnerFlag) {
    *irqOwnerMask = *periphOwnerMask;
  }

  return rslt;
}
