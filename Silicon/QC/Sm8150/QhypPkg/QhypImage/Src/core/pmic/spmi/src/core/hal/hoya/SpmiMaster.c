/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/SpmiMaster.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static Spmi_Result
loadMin (
  SpmiDevInfo  *pDev,
  uint8        masterId
  );

//
// Code
//

// Original: 0x85730b48
Spmi_Result
SpmiMaster_ConfigHW (
  SpmiDevInfo            *pDev,
  uint8                  masterId,
  SpmiBusCfg_ConfigType  cfgType
  )
{
  SpmiDeviceGenerics  *pGenerics;
  uint8               *baseAddrs;
  int64               mNumChannels;
  uint8               *ptr;
  int64               value;
  _DWORD              *ptr2;
  uint8               *ptr3;
  int64               mNumMasters;
  int64               mNumPicAccStatusRegs;
  int64               value2;
  uint8               *ptr4;
  int64               value3;
  uint8               *ptr5;

  if (masterId > 3u) {
    return SPMI_FAILURE_INVALID_MASTER_ID;
  }

  pGenerics    = pDev->pGenerics;
  baseAddrs    = pDev->baseAddrs;
  mNumChannels = pGenerics->mNumChannels;
  if (pGenerics->mNumChannels) {
    ptr   = baseAddrs + 21014272;
    value = 0;
    ptr2  = baseAddrs + 23068936;
    ptr3  = baseAddrs + 21014272;
    do {
      *ptr2 = 255;
      ++value;
      *(ptr2 - 2)              = 0;
      ptr2                    += 0x4000;
      *(_DWORD *)ptr3          = 0;
      ptr3                    += 4;
      *((_DWORD *)ptr + 55424) = 0;
      ptr                      = ptr3;
    } while (value != mNumChannels);
  }

  mNumMasters = pGenerics->mNumMasters;
  if (pGenerics->mNumMasters) {
    mNumPicAccStatusRegs = pGenerics->mNumPicAccStatusRegs;
    value2               = 0;
    ptr4                 = baseAddrs + 57671680;
    do {
      if ((_DWORD)mNumPicAccStatusRegs) {
        value3 = 0;
        ptr5   = ptr4;
        do {
          ptr5 += 4;
          ++value3;
        } while (value3 != mNumPicAccStatusRegs);
      }

      ++value2;
      ptr4 += 0x10000;
    } while (value2 != mNumMasters);
  }

  if (cfgType == SPMI_CFG_FULL) {
    if ((*((_DWORD *)baseAddrs + 5253131) & 1) != 0) {
      return SPMI_FAILURE_BUS_BUSY;
    } else {
      loadMin (pDev, masterId);
      *((_DWORD *)baseAddrs + 5253138) &= ~1u;
      *((_DWORD *)baseAddrs + 5253126) &= ~0x200u;
      *((_DWORD *)baseAddrs + 5253126) |= 0x17Fu;
      return SPMI_SUCCESS;
    }
  } else if (cfgType == SPMI_CFG_MINIMAL) {
    loadMin (pDev, masterId);
    return SPMI_SUCCESS;
  } else {
    return SPMI_FAILURE_INIT_FAILED;
  }
}

// Original: 0x85730c94
Spmi_Result
loadMin (
  SpmiDevInfo  *pDev,
  uint8        masterId
  )
{
  uint8  *baseAddrs;

  baseAddrs                        = pDev->baseAddrs;
  *((_DWORD *)baseAddrs + 5253120) = *((_DWORD *)pDev->baseAddrs + 5253120) & 0xFFFFFFFE;
  SpmiHal_LoadFirmware (baseAddrs, pDev->pGenerics->mNumProgRamRegs);
  *((_DWORD *)baseAddrs + 5253124) |= 1u;
  *((_DWORD *)baseAddrs + 5253120) |= 1u;
  *((_DWORD *)baseAddrs + 5254082) |= 1u;
  *((_DWORD *)baseAddrs + 5253125) |= 3u;
  *((_DWORD *)baseAddrs + 5254080)  = *((_DWORD *)baseAddrs + 5254080) & 0xFFFFFFFC | masterId & 3;
  *((_DWORD *)baseAddrs + 5254081) |= 0x800u;
  *((_DWORD *)baseAddrs + 5254081) |= 0x200u;
  *((_DWORD *)baseAddrs + 5254081) |= 0x100u;
  *((_DWORD *)baseAddrs + 5254081) |= 0x80u;
  *((_DWORD *)baseAddrs + 5254081) |= 0x20u;
  *((_DWORD *)baseAddrs + 5254081) |= 8u;
  *((_DWORD *)baseAddrs + 5254081) |= 1u;
  *((_DWORD *)baseAddrs + 5308420) |= 1u;
  *((_DWORD *)baseAddrs + 5254081) &= ~2u;
  return SPMI_SUCCESS; // stock leaves w0 unspecified; callers ignore the result
}
