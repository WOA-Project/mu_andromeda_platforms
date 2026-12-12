/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/hw/v5/GeniImage.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static const uint32  GENI_CFG_RAM_VALUES[101];

/* 0x85746860 HYP_CODE1 */
static const uint32  GENI_CFG_RAM_VALUES[101] = {
  0xffff,
  1,
  0x48a0c,
  0x19c470,
  0x5921c,
  0x19c470,
  0x6ea00,
  0x16c000,
  0x76608,
  0x100000,
  0x76688,
  0x100000,
  0x76648,
  0x100000,
  0x766c8,
  0x100000,
  0x7ba28,
  0x100840,
  0x8d2a8,
  0x108810,
  0x94a68,
  0x108810,
  0x9d258,
  0,
  0xa72d8,
  0x1008a0,
  0xaf238,
  0x1008a0,
  0xb3204,
  0x16c000,
  0xb8a02,
  0x108810,
  0xbf206,
  0x108810,
  0xc4e01,
  0x100000,
  0x41618,
  0x44612,
  0x4500f,
  0x4500f,
  0x5000,
  0x48d48,
  0x86252,
  0x150088,
  0x41618,
  0x44612,
  0x4500f,
  0x4500f,
  0x46080,
  0x51051,
  0x2bc00,
  0x8f26c,
  0xd000,
  0x18e800,
  0x8c064,
  0x41623,
  0x42628,
  0x1e00,
  0x85052,
  0x41627,
  0x105000,
  0x41627,
  0x45147,
  0x45000,
  0x4a25f,
  0x5313e,
  0x8527f,
  0x40051,
  0x4be68,
  0x18e800,
  0x43209,
  0x44051,
  0x4800,
  0x8505f,
  0x43209,
  0x44051,
  0x4800,
  0x8504f,
  0x4a627,
  0x45000,
  0x4a25e,
  0x55090,
  0x116000,
  0x43209,
  0x44051,
  0x44828,
  0x80063,
  0x41627,
  0x850ac,
  0x41623,
  0x2600,
  0x8505f,
  0x4161a,
  0x2800,
  0x85052,
  0x4161a,
  0x2800,
  0x86061,
  0x416a0,
  0x147c28
};

//
// Code
//

// Original: 0x85730dbc
void
SpmiHal_LoadFirmware (
  uint8   *spmi_base_addr,
  uint16  uNumRamRegs
  )
{
  uint8         *ptr;
  uint64        value;
  const uint32  *ptr2;
  int           value2;

  *(volatile uint32 *)(spmi_base_addr + 0x140A100) = 33691775;
  *(volatile uint32 *)(spmi_base_addr + 0x140A104) = 163707;
  *(volatile uint32 *)(spmi_base_addr + 0x140A108) = 30399;
  *(volatile uint32 *)(spmi_base_addr + 0x140A10C) = 522494;
  *(volatile uint32 *)(spmi_base_addr + 0x140A110) = 1048318;
  *(volatile uint32 *)(spmi_base_addr + 0x140A114) = 545784491;
  *(volatile uint32 *)(spmi_base_addr + 0x140A118) = 21778;
  *(volatile uint32 *)(spmi_base_addr + 0x140A11C) = 59244545;
  *(volatile uint32 *)(spmi_base_addr + 0x140A120) = 543;
  *(volatile uint32 *)(spmi_base_addr + 0x140A124) = 522494;
  *(volatile uint32 *)(spmi_base_addr + 0x140A128) = 1048318;
  *(volatile uint32 *)(spmi_base_addr + 0x140A12C) = 266240;
  *(volatile uint32 *)(spmi_base_addr + 0x140A130) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A134) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A138) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A13C) = 3000470;
  *(volatile uint32 *)(spmi_base_addr + 0x140A140) = 9;
  *(volatile uint32 *)(spmi_base_addr + 0x140A144) = 2081789;
  *(volatile uint32 *)(spmi_base_addr + 0x140A148) = 524546;
  *(volatile uint32 *)(spmi_base_addr + 0x140A14C) = 0x100000;
  *(volatile uint32 *)(spmi_base_addr + 0x140A150) = 8;
  *(volatile uint32 *)(spmi_base_addr + 0x140A154) = 2131968;
  *(volatile uint32 *)(spmi_base_addr + 0x140A158) = 6862848;
  *(volatile uint32 *)(spmi_base_addr + 0x140A15C) = 2048;
  *(volatile uint32 *)(spmi_base_addr + 0x140A160) = 4730880;
  *(volatile uint32 *)(spmi_base_addr + 0x140A164) = 5592405;
  *(volatile uint32 *)(spmi_base_addr + 0x140A168) = 3766849;
  *(volatile uint32 *)(spmi_base_addr + 0x140A16C) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A170) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A174) = 0;
  *(volatile uint32 *)(spmi_base_addr + 0x140A178) = 0;
  if (uNumRamRegs) {
    ptr   = spmi_base_addr + 21012992;
    value = 1;
    ptr2  = GENI_CFG_RAM_VALUES;
    do {
      value2                  = *ptr2++;
      *(volatile uint32 *)ptr = value2;
      ptr                    += 4;
      if (value > 0x64) {
        break;
      }
    } while (value++ < uNumRamRegs);
  }
}
