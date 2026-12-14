/** @file
  QHYP port of core/pmic/spmi/src/platform/config/hoya/1000/SpmiBlock.c (SC8180X hyp.elf, TZ.XF.5.7): data only.

  SPMI bus configuration: the PMIC arbiter instance, channel, peripheral and
  owner maps.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static uint16              ownerMaskMap[7];
static SpmiDeviceGenerics  generics;
static SpmiTargetConfig    spmiTgt;
static uint16              periphMap[256];
static ChannelMapEntry     channelMap[512];

/* 0x85774a40 HYP_RW */
static uint16  ownerMaskMap[7] = { 1, 2, 4, 8, 0x10, 0x20, 0x40 };

/* 0x85774a4e HYP_RW */
static SpmiDeviceGenerics  generics = {
  .mNumChannels         = 0x200,
  .mNumPortPriorities   = 0xa,
  .mNumPvcPorts         = 7,
  .mNumPvcPortPPIDs     = 8,
  .mNumMasters          = 7,
  .mNumProgRamRegs      = 0x100,
  .mNumPicAccStatusRegs = 0x10,
  .mNumVrmIds           = 0x100,
  .mNumMgpiPorts        = 8
};

/* 0x85774a60 HYP_RW */
static SpmiTargetConfig  spmiTgt = { .hwioAddrStr = "AOSS" };

/* 0x85774a70 HYP_RW */
SpmiDevInfo  spmiDevices[1] = {
  {
    .baseAddrs      = (void *)0xb000000ULL,
    .reservedChan   = 0x1ff,
    .reservedChanEn = 1,
    .periphMap      = &periphMap,
    .channelMap     = &channelMap,
    .ownerMaskMap   = &ownerMaskMap,
    .pGenerics      = &generics,
    .target         = &spmiTgt
  }
};

/* 0x85774aa8 HYP_RW */
SpmiInfo  spmiInfo = { .owner = 1, .rgOwnerMask = 6, .uNumDevices = 1, .devices = &spmiDevices };

/* 0x85774ac8 HYP_RW */
SpmiInfo  *pSpmiBlockInfo = &spmiInfo;

/* 0x858bf238 HYP_ZI */
static uint16  periphMap[256];

/* 0x858bf438 HYP_ZI */
static ChannelMapEntry  channelMap[512];
