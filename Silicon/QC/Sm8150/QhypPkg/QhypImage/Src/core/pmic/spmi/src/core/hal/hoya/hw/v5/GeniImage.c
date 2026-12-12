/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/hw/v5/GeniImage.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI GENI firmware image: the configuration registers and the
  configuration RAM program of the SPMI master serial engine.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define SPMI_GENI_CFG_REGn(base, n)  (*(volatile uint32 *)((base) + 0x0140A100u + 4u * (n)))
#define SPMI_GENI_CFG_RAMn(base, n)  (*(volatile uint32 *)((base) + 0x0140A200u + 4u * (n)))

//
// Data
//
static const uint32  GENI_CFG_RAM_COUNT;
static const uint32  GENI_CFG_RAM_VALUES[101];

/* Folded into SpmiHal_LoadFirmware in stock (no storage). */
static const uint32  GENI_CFG_RAM_COUNT = 101;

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

/**
  Loads the GENI firmware: the configuration registers, then up to
  uNumRamRegs (at most GENI_CFG_RAM_COUNT) configuration RAM words.

  Original: 0x85730dbc
**/
void
SpmiHal_LoadFirmware (
  uint8   *spmi_base_addr,
  uint16  uNumRamRegs
  )
{
  uint32  i;

  SPMI_GENI_CFG_REGn (spmi_base_addr, 0)  = 0x0202187F;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 1)  = 0x00027F7B;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 2)  = 0x000076BF;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 3)  = 0x0007F8FE;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 4)  = 0x000FFEFE;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 5)  = 0x208802AB;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 6)  = 0x00005512;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 7)  = 0x03880001;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 8)  = 0x0000021F;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 9)  = 0x0007F8FE;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 10) = 0x000FFEFE;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 11) = 0x00041000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 12) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 13) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 14) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 15) = 0x002DC896;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 16) = 0x00000009;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 17) = 0x001FC3FD;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 18) = 0x00080102;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 19) = 0x00100000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 20) = 0x00000008;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 21) = 0x00208800;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 22) = 0x0068B800;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 23) = 0x00000800;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 24) = 0x00483000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 25) = 0x00555555;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 26) = 0x00397A41;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 27) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 28) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 29) = 0x00000000;
  SPMI_GENI_CFG_REGn (spmi_base_addr, 30) = 0x00000000;

  for (i = 0; (i < uNumRamRegs) && (i < GENI_CFG_RAM_COUNT); i++) {
    SPMI_GENI_CFG_RAMn (spmi_base_addr, i) = GENI_CFG_RAM_VALUES[i];
  }
}
