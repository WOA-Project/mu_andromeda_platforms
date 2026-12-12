/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/SpmiBusCfg.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x858becb0 HYP_ZI (function-scope static of SpmiBusCfg_Init) */
static uint8  initialized;

/* 0x858becb8 HYP_ZI */
static SpmiInfo  *pSpmiInfo;

//
// Code
//

// Original: 0x8573045c
Spmi_Result
SpmiBusCfg_Init (
  boolean  initHw
  )
{
  Spmi_Result  result;
  SpmiInfo     *pSpmiInfo2;
  uint32       value;
  SpmiDevInfo  *devices;
  SpmiDevInfo  *pDev;
  uint8        *baseAddrs;
  uint32       mNumPortPriorities;
  uint32       value2;
  _DWORD       *ptr;

  if ((initialized & 1) == 0) {
    result = SpmiOs_Init (&pSpmiInfo);
    if (result) {
      return result;
    }

    initialized = 1;
  }

  pSpmiInfo2 = pSpmiInfo;
  if (pSpmiInfo->uNumDevices) {
    value = 0;
    do {
      if (initHw) {
        devices   = pSpmiInfo2->devices;
        pDev      = &devices[value];
        baseAddrs = pDev->baseAddrs;
        result    = SpmiMaster_ConfigHW (pDev, 0, SPMI_CFG_FULL);
        if (result) {
          return result;
        }

        mNumPortPriorities = devices[value].pGenerics->mNumPortPriorities;
        if (devices[value].pGenerics->mNumPortPriorities) {
          value2 = 0;
          ptr    = baseAddrs + 21233920;
          do {
            *ptr++ = value2++;
          } while (value2 < mNumPortPriorities);
        }
      }

      pSpmiInfo2 = pSpmiInfo;
      ++value;
    } while (value < pSpmiInfo->uNumDevices);
  }

  return SPMI_SUCCESS;
}

// Original: 0x8573053c
Spmi_Result
SpmiBusCfg_DeInit (
  void
  )
{
  initialized = 0;
  return SPMI_SUCCESS;
}

// Original: 0x8573054c
Spmi_Result
SpmiBusCfg_GetChannelInfo (
  uint8                  busId,
  uint16                 channel,
  SpmiBusCfg_ChannelCfg  *chanCfg,
  SpmiBusCfg_RGConfig    *rgCfg
  )
{
  int                   endIdx2;
  SpmiDevInfo           *pDev;
  uint8                 *baseAddrs;
  Spmi_Result           result;
  uint8                 periphId2;
  uint16                periphOwnerMask2;
  uint16                irqOwnerMask2;
  SpmiBusCfg_OwnerMask  ownerMask2;
  uint8                 periphId[4];
  uint8                 slaveId[4];
  uint16                periphOwnerMask[2];
  uint16                irqOwnerMask;

  endIdx2            = channel;
  irqOwnerMask       = 0;
  periphOwnerMask[0] = 0;
  slaveId[0]         = 0;
  periphId[0]        = 0;
  if (initialized != 1) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  pDev      = &pSpmiInfo->devices[busId];
  baseAddrs = pDev->baseAddrs;
  if (!chanCfg && !rgCfg) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  result = PmicArb_GetChannelInfo (pDev, channel, slaveId, periphId, &irqOwnerMask, periphOwnerMask);
  if (result == SPMI_SUCCESS) {
    if (chanCfg) {
      periphId2                = periphId[0];
      periphOwnerMask2         = periphOwnerMask[0];
      irqOwnerMask2            = irqOwnerMask;
      chanCfg->slaveId         = slaveId[0];
      chanCfg->periphId        = periphId2;
      chanCfg->periphOwnerMask = periphOwnerMask2;
      chanCfg->irqOwnerMask    = irqOwnerMask2;
    }

    if (rgCfg) {
      ownerMask2       = periphOwnerMask[0];
      rgCfg->startIdx  = endIdx2;
      rgCfg->endIdx    = endIdx2;
      rgCfg->ownerMask = ownerMask2;
      rgCfg->startAddr = (_DWORD)baseAddrs + (endIdx2 << 16) + 23068672;
      rgCfg->size      = 0x10000;
    }

    return SPMI_SUCCESS;
  }

  return result;
}

// Original: 0x8573066c
Spmi_Result
SpmiBusCfg_GetPeripherialInfo (
  uint8                  busId,
  uint8                  slaveId,
  uint8                  periphId,
  SpmiBusCfg_ChannelCfg  *chanCfg
  )
{
  Spmi_Result  result;
  uint16       irqOwnerMask2;
  uint16       periphOwnerMask2;
  uint16       periphOwnerMask3[2];
  uint16       irqOwnerMask;

  irqOwnerMask        = 0;
  periphOwnerMask3[0] = 0;
  if (initialized != 1) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  if (!chanCfg) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (slaveId > 0xFu) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  if (!periphId) {
    return SPMI_FAILURE_INVALID_PERIPH_ID;
  }

  result = PmicArb_GetPeriphInfo (&pSpmiInfo->devices[busId], slaveId, periphId, &irqOwnerMask, periphOwnerMask3);
  if (result == SPMI_SUCCESS) {
    irqOwnerMask2            = irqOwnerMask;
    periphOwnerMask2         = periphOwnerMask3[0];
    chanCfg->slaveId         = slaveId;
    chanCfg->periphId        = periphId;
    chanCfg->irqOwnerMask    = irqOwnerMask2;
    chanCfg->periphOwnerMask = periphOwnerMask2;
  }

  return result;
}

// Original: 0x8573075c
Spmi_Result
SpmiBusCfg_SetDynamicChannelMode (
  uint8    busId,
  boolean  enabled
  )
{
  SpmiDevInfo  *devices;
  uint8        *baseAddrs;

  devices = pSpmiInfo->devices;
  if (enabled) {
    baseAddrs                         = devices[busId].baseAddrs;
    *((_DWORD *)baseAddrs + 5254082) |= 1u;
    *((_DWORD *)baseAddrs + 5254085) &= ~1u;
  }

  devices[busId].dynamicChannelMode = enabled;
  return SPMI_SUCCESS;
}

// Original: 0x857307bc
Spmi_Result
SpmiBusCfg_ConfigureChannel (
  SpmiDevInfo                 *pDev,
  SpmiBusCfg_InternalChnlCfg  *chanCfg,
  boolean                     autoAssignChan
  )
{
  uint32              slaveId;
  Spmi_Result         ret;
  SpmiDeviceGenerics  *pGenerics;
  uint32              periphOwner;
  uint8               *baseAddrs;
  uint32              mNumChannels;
  int64               nextChanIdx;
  int                 reservedChanEn;
  int                 reservedChan;
  int                 value;
  int                 value2;
  uint8               *base_addr;
  int                 value3;

  if (!chanCfg) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  slaveId = chanCfg->slaveId;
  if (slaveId > 0xF) {
    return SPMI_FAILURE_INVALID_SLAVE_ID;
  }

  pGenerics   = pDev->pGenerics;
  periphOwner = chanCfg->periphOwner;
  if (periphOwner >= pGenerics->mNumMasters) {
    return SPMI_FAILURE_INVALID_OWNER;
  }

  baseAddrs    = pDev->baseAddrs;
  mNumChannels = pGenerics->mNumChannels;
  ret          = SPMI_FAILURE_INVALID_CHAN_NUM;
  while (1) {
    if (autoAssignChan) {
      nextChanIdx      = pDev->nextChanIdx;
      chanCfg->channel = nextChanIdx;
    } else {
      nextChanIdx = chanCfg->channel;
    }

    if (mNumChannels <= (uint32)nextChanIdx) {
      if (!autoAssignChan || !pDev->dynamicChannelMode) {
        return ret;
      }

      nextChanIdx      = 0;
      chanCfg->channel = 0;
    }

    reservedChanEn    = pDev->reservedChanEn;
    pDev->nextChanIdx = nextChanIdx + 1;
    if (!reservedChanEn) {
      break;
    }

    reservedChan = pDev->reservedChan;
    if (((_DWORD)nextChanIdx != reservedChan) || (autoAssignChan == 0)) {
      if ((_DWORD)nextChanIdx == reservedChan) {
        return SPMI_FAILURE_CHANNEL_RESERVED;
      }

      break;
    }
  }

  *(_DWORD *)&baseAddrs[4 * (uint32)nextChanIdx + 21014272] = periphOwner & 0xF;
  if (pDev->dynamicChannelMode || (chanCfg->irqOwnerFlag != 1)) {
    value = 0;
  } else {
    value = 0x1000000;
  }

  value2                           = ((slaveId & 0xF) << 16) | value;
  base_addr                        = &baseAddrs[4 * nextChanIdx];
  value3                           = value2 | (chanCfg->periphId << 8);
  ret                              = SPMI_SUCCESS;
  *((_DWORD *)base_addr + 5308992) = value3;
  return ret;
}

// Original: 0x857308dc
Spmi_Result
SpmiBusCfg_CalculateRGConfig (
  uint8                busId,
  SpmiBusCfg_RGConfig  *rgCfg,
  uint32               *rgCount
  )
{
  uint32                startAddr2 = 0; // only read once a region has been opened (v8 == 1)
  Spmi_Result           ret;
  SpmiDevInfo           *pDev;
  int                   value;
  char                  rgStartFlag;
  uint16                startChannel;
  int                   value2;
  SpmiBusCfg_OwnerMask  ownerMask2;
  SpmiBusCfg_OwnerMask  value3;
  int                   value4;
  SpmiBusCfg_RGConfig   *spmiBusCfgRGConfig;
  SpmiBusCfg_RGConfig   *spmiBusCfgRGConfig2;
  int64                 value5;
  int                   lodword;
  uint8                 periphId[4];
  uint8                 slaveId[4];
  uint16                periphOwnerMask[2];
  uint16                irqOwnerMask;

  irqOwnerMask       = 0;
  periphOwnerMask[0] = 0;
  slaveId[0]         = 0;
  periphId[0]        = 0;
  if (initialized != 1) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  ret = SPMI_FAILURE_INVALID_PARAMETER;
  if (rgCfg && rgCount) {
    pDev = &pSpmiInfo->devices[busId];
    if (pDev->pGenerics->mNumChannels) {
      value        = 0;
      rgStartFlag  = 0;
      startChannel = 0;
      value2       = 0;
      ownerMask2   = SPMI_OWNER_NONE;
      ret          = SPMI_FAILURE_NOT_ENOUGH_RGS;
      value5       = (int64)(pDev->baseAddrs + 23068672);
      lodword      = LODWORD (pDev->baseAddrs) + 23068672;
      do {
        if (PmicArb_GetChannelInfo (pDev, startChannel, slaveId, periphId, &irqOwnerMask, periphOwnerMask) == SPMI_SUCCESS) {
          periphOwnerMask[0] &= pSpmiInfo->rgOwnerMask;
          value3              = periphOwnerMask[0];
          if (periphOwnerMask[0]) {
            if (!rgStartFlag || (ownerMask2 != periphOwnerMask[0])) {
              if (rgStartFlag == 1) {
                value4 = value5;
                if (value2 == *rgCount) {
                  return ret;
                }

                spmiBusCfgRGConfig            = &rgCfg[value2];
                spmiBusCfgRGConfig->ownerMask = ownerMask2;
                spmiBusCfgRGConfig->startAddr = startAddr2;
                ++value2;
                spmiBusCfgRGConfig->size     = value5 + (value << 16) - startAddr2;
                spmiBusCfgRGConfig->endIdx   = value - 1;
                spmiBusCfgRGConfig->startIdx = lodword;
              } else {
                value4 = value5;
              }

              startAddr2       = value4 + (value << 16);
              LOWORD (lodword) = startChannel;
              rgStartFlag      = 1;
              ownerMask2       = value3;
            }
          } else if (rgStartFlag == 1) {
            if (value2 == *rgCount) {
              return ret;
            }

            spmiBusCfgRGConfig2            = &rgCfg[value2];
            spmiBusCfgRGConfig2->ownerMask = ownerMask2;
            spmiBusCfgRGConfig2->startAddr = startAddr2;
            rgStartFlag                    = 0;
            ++value2;
            spmiBusCfgRGConfig2->size     = value5 + (value << 16) - startAddr2;
            spmiBusCfgRGConfig2->endIdx   = value - 1;
            spmiBusCfgRGConfig2->startIdx = lodword;
          }
        }

        value = ++startChannel;
      } while (startChannel < (uint32)pDev->pGenerics->mNumChannels);
    }

    return SPMI_SUCCESS;
  }

  return ret;
}

// Original: 0x85730af8
Spmi_Result
SpmiBusCfg_GetNumChannels (
  uint8   busId,
  uint32  *numChan
  )
{
  if (!numChan) {
    return SPMI_FAILURE_INVALID_PARAMETER;
  }

  if (initialized != 1) {
    return SPMI_FAILURE_NOT_INITIALIZED;
  }

  *numChan = pSpmiInfo->devices[busId].pGenerics->mNumChannels;
  return SPMI_SUCCESS;
}
