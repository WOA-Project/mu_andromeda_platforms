/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/SpmiBusCfg.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI bus configuration on the PMIC arbiter: channel assignment, owner
  tables and the range groups (RGs) of channels sharing one owner.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define SPMI_MAX_SLAVE_ID  15

#define SPMI_HWIO_IN(Addr)        (*(volatile uint32 *)(Addr))
#define SPMI_HWIO_OUT(Addr, Val)  (*(volatile uint32 *)(Addr) = (Val))

#define HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR(b, n)  ((b) + 0x0140A700 + (4u * (n)))
#define HWIO_PMIC_ARB_PRIORITIESn_ADDR(b, n)           ((b) + 0x01440100 + (4u * (n)))
#define HWIO_PMIC_ARB_REG_CHNLn_ADDR(b, n)             ((b) + 0x01440900 + (4u * (n)))
#define HWIO_PMIC_ARB_CHNLn_ADDR(b, n)                 ((b) + 0x01600000 + (0x10000u * (n)))

//
// SPMI_CFG registers toggled by SpmiBusCfg_SetDynamicChannelMode (names are
// not in the DWARF).
//
#define HWIO_SPMI_CFG_REG_F08_ADDR(b)  ((b) + 0x0140AF08)
#define HWIO_SPMI_CFG_REG_F14_ADDR(b)  ((b) + 0x0140AF14)

#define PMIC_ARB_PERIPH_2OWNER_BMSK       0xF
#define PMIC_ARB_REG_CHNL_IRQ_OWNER_SHFT  24
#define PMIC_ARB_REG_CHNL_SID_SHFT        16
#define PMIC_ARB_REG_CHNL_SID_BMSK        0xF
#define PMIC_ARB_REG_CHNL_ADDRESS_SHFT    8

//
// Size of one channel's register window.
//
#define PMIC_ARB_CHNL_SIZE  0x10000

//
// Data
//

/* 0x858becb8 HYP_ZI */
static SpmiInfo  *pSpmiInfo;

/* 0x858becb0 HYP_ZI */
static boolean  initialized;

//
// Code
//

/**
  Bring up the SPMI OS layer once, then (if initHw) fully configure each bus
  master and program the arbiter port priorities in port order.

  Original: 0x8573045c
**/
Spmi_Result
SpmiBusCfg_Init (
  boolean  initHw
  )
{
  Spmi_Result  rslt;
  uint32       i;
  SpmiDevInfo  *pDev;
  uint8        *base_addr;
  uint32       k;

  if (!initialized) {
    rslt = SpmiOs_Init (&pSpmiInfo);
    if (rslt != SPMI_SUCCESS) {
      return rslt;
    }

    initialized = TRUE;
  }

  for (i = 0; i < pSpmiInfo->uNumDevices; i++) {
    if (initHw) {
      pDev      = &pSpmiInfo->devices[i];
      base_addr = pDev->baseAddrs;

      rslt = SpmiMaster_ConfigHW (pDev, 0, SPMI_CFG_FULL);
      if (rslt != SPMI_SUCCESS) {
        return rslt;
      }

      for (k = 0; k < pDev->pGenerics->mNumPortPriorities; k++) {
        SPMI_HWIO_OUT (HWIO_PMIC_ARB_PRIORITIESn_ADDR (base_addr, k), k);
      }
    }
  }

  return SPMI_SUCCESS;
}

/**
  Original: 0x8573053c
**/
Spmi_Result
SpmiBusCfg_DeInit (
  void
  )
{
  initialized = FALSE;
  return SPMI_SUCCESS;
}

/**
  Report the slave/peripheral and owners of a channel, as a channel config
  and/or as a one channel range group.

  Original: 0x8573054c
**/
Spmi_Result
SpmiBusCfg_GetChannelInfo (
  uint8                  busId,
  uint16                 channel,
  SpmiBusCfg_ChannelCfg  *chanCfg,
  SpmiBusCfg_RGConfig    *rgCfg
  )
{
  uint16       irqOwnerMask;
  Spmi_Result  rslt;
  uint16       periphOwnerMask;
  uint8        slaveId;
  uint8        periphId;
  SpmiDevInfo  *pDev;
  uint8        *base_addr;

  irqOwnerMask    = 0;
  periphOwnerMask = 0;
  slaveId         = 0;
  periphId        = 0;

  if (initialized != TRUE) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  pDev      = &pSpmiInfo->devices[busId];
  base_addr = pDev->baseAddrs;

  if ((chanCfg == NULL) && (rgCfg == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  rslt = PmicArb_GetChannelInfo (pDev, channel, &slaveId, &periphId, &irqOwnerMask, &periphOwnerMask);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  if (chanCfg != NULL) {
    chanCfg->slaveId         = slaveId;
    chanCfg->periphId        = periphId;
    chanCfg->periphOwnerMask = periphOwnerMask;
    chanCfg->irqOwnerMask    = irqOwnerMask;
  }

  if (rgCfg != NULL) {
    rgCfg->ownerMask = periphOwnerMask;
    rgCfg->startAddr = (uint32)(uintptr_t)HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel);
    rgCfg->size      = PMIC_ARB_CHNL_SIZE;
    rgCfg->startIdx  = channel;
    rgCfg->endIdx    = channel;
  }

  return SPMI_SUCCESS;
}

/**
  Report the owners of the peripheral slaveId/periphId.

  Original: 0x8573066c
**/
Spmi_Result
SpmiBusCfg_GetPeripherialInfo (
  uint8                  busId,
  uint8                  slaveId,
  uint8                  periphId,
  SpmiBusCfg_ChannelCfg  *chanCfg
  )
{
  uint16       irqOwnerMask;
  Spmi_Result  rslt;
  uint16       periphOwnerMask;
  SpmiDevInfo  *pDev;

  irqOwnerMask    = 0;
  periphOwnerMask = 0;

  if (initialized != TRUE) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  pDev = &pSpmiInfo->devices[busId];

  if (chanCfg == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (slaveId > SPMI_MAX_SLAVE_ID) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  if (periphId == 0) {
    return SPMI_FAILURE_INVALID_PERIPH_ID;
  }

  rslt = PmicArb_GetPeriphInfo (pDev, slaveId, periphId, &irqOwnerMask, &periphOwnerMask);
  if (rslt == SPMI_SUCCESS) {
    chanCfg->slaveId         = slaveId;
    chanCfg->periphId        = periphId;
    chanCfg->irqOwnerMask    = irqOwnerMask;
    chanCfg->periphOwnerMask = periphOwnerMask;
  }

  return rslt;
}

/**
  Enable or disable dynamic channel mode (channel numbers wrap around when
  auto assigned).

  Original: 0x8573075c
**/
Spmi_Result
SpmiBusCfg_SetDynamicChannelMode (
  uint8    busId,
  boolean  enabled
  )
{
  uint8        *base_addr;
  SpmiDevInfo  *pDev;

  pDev      = &pSpmiInfo->devices[busId];
  base_addr = pDev->baseAddrs;

  if (enabled) {
    SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_F08_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_F08_ADDR (base_addr)) | 0x1);
    SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_F14_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_F14_ADDR (base_addr)) & ~0x1u);
  }

  pDev->dynamicChannelMode = enabled;

  return SPMI_SUCCESS;
}

/**
  Pick the channel number of chanCfg: the next free one when auto assigning
  (wrapping in dynamic channel mode, skipping the reserved channel), else the
  one given.

  Inlined into SpmiBusCfg_ConfigureChannel in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
assignChannel (
  SpmiDevInfo                 *pDev,
  SpmiBusCfg_InternalChnlCfg  *chanCfg,
  boolean                     autoAssignChan
  )
{
  boolean  chanReserved;

  do {
    chanReserved = FALSE;

    if (autoAssignChan) {
      chanCfg->channel = pDev->nextChanIdx;
    }

    if (chanCfg->channel >= pDev->pGenerics->mNumChannels) {
      if (!autoAssignChan || !pDev->dynamicChannelMode) {
        return SPMI_FAILURE_INVALID_CHAN_NUM;
      }

      chanCfg->channel = 0;
    }

    pDev->nextChanIdx = chanCfg->channel + 1;

    if (pDev->reservedChanEn) {
      chanReserved = (chanCfg->channel == pDev->reservedChan);
    }
  } while (chanReserved && autoAssignChan);

  if (chanReserved) {
    return SPMI_FAILURE_CHANNEL_RESERVED;
  }

  return SPMI_SUCCESS;
}

/**
  Assign a channel to chanCfg's peripheral and program its owner and its
  slave/peripheral/IRQ owner mapping.

  Original: 0x857307bc
**/
Spmi_Result
SpmiBusCfg_ConfigureChannel (
  SpmiDevInfo                 *pDev,
  SpmiBusCfg_InternalChnlCfg  *chanCfg,
  boolean                     autoAssignChan
  )
{
  uint8        *base_addr;
  uint32       reg;
  Spmi_Result  rslt;

  base_addr = pDev->baseAddrs;

  if (chanCfg == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (chanCfg->slaveId > SPMI_MAX_SLAVE_ID) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  if (chanCfg->periphOwner >= pDev->pGenerics->mNumMasters) {
    return SPMI_FAILURE_INVALID_OWNER;
  }

  rslt = assignChannel (pDev, chanCfg, autoAssignChan);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  reg = chanCfg->periphOwner & PMIC_ARB_PERIPH_2OWNER_BMSK;
  SPMI_HWIO_OUT (HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR (base_addr, chanCfg->channel), reg);

  reg = 0;

  if (!pDev->dynamicChannelMode && (chanCfg->irqOwnerFlag == TRUE)) {
    reg = 1u << PMIC_ARB_REG_CHNL_IRQ_OWNER_SHFT;
  }

  reg |= (chanCfg->slaveId & PMIC_ARB_REG_CHNL_SID_BMSK) << PMIC_ARB_REG_CHNL_SID_SHFT;
  reg |= (uint32)chanCfg->periphId << PMIC_ARB_REG_CHNL_ADDRESS_SHFT;
  SPMI_HWIO_OUT (HWIO_PMIC_ARB_REG_CHNLn_ADDR (base_addr, chanCfg->channel), reg);

  return SPMI_SUCCESS;
}

/**
  Split the channels of a bus into range groups: runs of consecutive channels
  whose owner (restricted to rgOwnerMask) is the same and non-zero. As in
  stock, a run still open after the last channel is not emitted.

  Original: 0x857308dc
**/
Spmi_Result
SpmiBusCfg_CalculateRGConfig (
  uint8                busId,
  SpmiBusCfg_RGConfig  *rgCfg,
  uint32               *rgCount
  )
{
  uint16               irqOwnerMask;
  uint32               rgIdx;
  Spmi_Result          rslt;
  uint16               periphOwnerMask;
  uint8                slaveId;
  uint16               startChannel;
  uint16               channel;
  boolean              rgStartFlag;
  uint8                periphId;
  SpmiDevInfo          *pDev;
  SpmiBusCfg_RGConfig  channelRG;
  uint8                *base_addr;

  irqOwnerMask    = 0;
  periphOwnerMask = 0;
  slaveId         = 0;
  periphId        = 0;

  if (initialized != TRUE) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  pDev      = &pSpmiInfo->devices[busId];
  base_addr = pDev->baseAddrs;

  if ((rgCfg == NULL) || (rgCount == NULL)) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  rgIdx        = 0;
  rgStartFlag  = FALSE;
  startChannel = 0;

  for (channel = 0; channel < pDev->pGenerics->mNumChannels; channel++) {
    rslt = PmicArb_GetChannelInfo (pDev, channel, &slaveId, &periphId, &irqOwnerMask, &periphOwnerMask);
    if (rslt != SPMI_SUCCESS) {
      continue;
    }

    periphOwnerMask &= pSpmiInfo->rgOwnerMask;

    if (periphOwnerMask == 0) {
      //
      // Unowned channel: close the open range group.
      //
      if (rgStartFlag == TRUE) {
        if (rgIdx == *rgCount) {
          return SPMI_FAILURE_NOT_ENOUGH_RGS;
        }

        channelRG.endIdx   = channel - 1;
        channelRG.size     = (uint32)(uintptr_t)HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) - channelRG.startAddr;
        channelRG.startIdx = startChannel;
        rgCfg[rgIdx++]     = channelRG;
        rgStartFlag        = FALSE;
      }
    } else {
      if (rgStartFlag && (channelRG.ownerMask == periphOwnerMask)) {
        continue;
      }

      //
      // Owner changed: close the open range group and start a new one.
      //
      if (rgStartFlag == TRUE) {
        if (rgIdx == *rgCount) {
          return SPMI_FAILURE_NOT_ENOUGH_RGS;
        }

        channelRG.endIdx   = channel - 1;
        channelRG.size     = (uint32)(uintptr_t)HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel) - channelRG.startAddr;
        channelRG.startIdx = startChannel;
        rgCfg[rgIdx++]     = channelRG;
      }

      channelRG.startAddr = (uint32)(uintptr_t)HWIO_PMIC_ARB_CHNLn_ADDR (base_addr, channel);
      channelRG.ownerMask = periphOwnerMask;
      startChannel        = channel;
      rgStartFlag         = TRUE;
    }
  }

  return SPMI_SUCCESS;
}

/**
  Original: 0x85730af8
**/
Spmi_Result
SpmiBusCfg_GetNumChannels (
  uint8   busId,
  uint32  *numChan
  )
{
  SpmiDevInfo  *pDev;

  if (numChan == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (initialized != TRUE) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  pDev     = &pSpmiInfo->devices[busId];
  *numChan = pDev->pGenerics->mNumChannels;

  return SPMI_SUCCESS;
}

#if QHYP_SDM855

/**
  Find the channel of the peripheral slaveId/periphId for this bus owner.

  Original: (SM8150: 0x85732c6c, no stock symbol)
**/
Spmi_Result
SpmiBusCfg_FindChannel (
  uint8   busId,
  uint8   slaveId,
  uint8   periphId,
  uint16  *channel
  )
{
  Spmi_Result  rslt;
  uint16       chan;

  chan = 0;

  if (initialized != TRUE) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (channel == NULL) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  rslt = PmicArb_FindChannel (&pSpmiInfo->devices[busId], slaveId, periphId, pSpmiInfo->owner, &chan);
  if (rslt == SPMI_SUCCESS) {
    *channel = chan;
  }

  return rslt;
}

#endif
