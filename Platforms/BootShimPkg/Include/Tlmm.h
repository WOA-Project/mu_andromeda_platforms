/** @file
  Qualcomm TLMM (Top Level Mode Multiplexer) GPIO registers.

  The TLMM is split in tiles, whose base addresses are SoC specific (each
  DualBootLib<Soc> defines its own). Within a tile, every GPIO has a 4 KiB
  register block at GPIO number * 0x1000, holding GPIO_CFG and GPIO_IN_OUT.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef TLMM_H_
#define TLMM_H_

#define TLMM_GPIO_BLOCK_SIZE  0x1000

//
// Register offsets in a GPIO's block.
//
#define TLMM_GPIO_CFG     0x0
#define TLMM_GPIO_IN_OUT  0x4

//
// GPIO_IN_OUT fields.
//
#define TLMM_GPIO_IN   BIT0       // input level
#define TLMM_GPIO_OUT  BIT1       // output value

//
// Offset of register Reg (TLMM_GPIO_CFG, TLMM_GPIO_IN_OUT) of GPIO Gpio from
// the base of its tile.
//
#define TLMM_GPIO_OFFSET(Gpio, Reg)  ((UINTN)(Gpio) * TLMM_GPIO_BLOCK_SIZE + (Reg))

#endif // TLMM_H_
