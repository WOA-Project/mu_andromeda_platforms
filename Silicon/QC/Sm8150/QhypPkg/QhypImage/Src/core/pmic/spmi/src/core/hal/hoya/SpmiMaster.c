/** @file
  QHYP port of core/pmic/spmi/src/core/hal/hoya/SpmiMaster.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPMI master bring-up: clear the arbiter channel/owner state, load the SPMI
  sequencer firmware and enable the master.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define SPMI_MAX_MASTER_ID  3

#define SPMI_HWIO_IN(Addr)        (*(volatile uint32 *)(Addr))
#define SPMI_HWIO_OUT(Addr, Val)  (*(volatile uint32 *)(Addr) = (Val))

#define SPMI_HWIO_OUTM(Addr, Mask, Val) \
  SPMI_HWIO_OUT ((Addr), (SPMI_HWIO_IN (Addr) & ~(uint32)(Mask)) | ((uint32)(Val) & (uint32)(Mask)))

//
// SPMI_CFG registers. Only the names of the GENI status and MID registers are
// known; the others are named after their offset.
//
#define HWIO_SPMI_CFG_REG_A000_ADDR(b)                  ((b) + 0x0140A000)
#define HWIO_SPMI_CFG_REG_A010_ADDR(b)                  ((b) + 0x0140A010)
#define HWIO_SPMI_CFG_REG_A014_ADDR(b)                  ((b) + 0x0140A014)
#define HWIO_SPMI_CFG_REG_A018_ADDR(b)                  ((b) + 0x0140A018)
#define HWIO_SPMI_GENI_STATUS_ADDR(b)                   ((b) + 0x0140A02C)
#define HWIO_SPMI_CFG_REG_A048_ADDR(b)                  ((b) + 0x0140A048)
#define HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR(b, n)   ((b) + 0x0140A700 + (4u * (n)))
#define HWIO_SPMI_MID_REG_ADDR(b)                       ((b) + 0x0140AF00)
#define HWIO_SPMI_CFG_REG_AF04_ADDR(b)                  ((b) + 0x0140AF04)
#define HWIO_SPMI_CFG_REG_AF08_ADDR(b)                  ((b) + 0x0140AF08)
#define HWIO_PMIC_ARB_REG_0010_ADDR(b)                  ((b) + 0x01440010)
#define HWIO_PMIC_ARB_REG_CHNLn_ADDR(b, n)              ((b) + 0x01440900 + (4u * (n)))
#define HWIO_SPMI_PIC_ACC_ENABLEn_ADDR(b, n)            ((b) + 0x01600100 + (0x10000u * (n)))
#define HWIO_SPMI_PIC_IRQ_CLEARn_ADDR(b, n)             ((b) + 0x01600108 + (0x10000u * (n)))
#define HWIO_SPMI_PIC_OWNERm_ACC_STATUSn_ADDR(b, m, n)  ((b) + 0x03700000 + (0x10000u * (m)) + (4u * (n)))

#define SPMI_GENI_STATUS_M_GENI_CMD_ACTIVE_BMSK  0x1
#define SPMI_MID_REG_MID_BMSK                    0x3
#define SPMI_PIC_IRQ_CLEAR_ALL                   0xFF

//
// Code
//

/**
  Disable and clear every channel interrupt, reset the channel owner and
  channel tables, and read (to clear) every owner's accumulated interrupt
  status.

  Inlined into SpmiMaster_ConfigHW in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
clearSpmiMemory (
  SpmiDevInfo  *pDev
  )
{
  uint32  i;
  uint8   *base_addr;
  uint32  k;

  base_addr = pDev->baseAddrs;

  for (i = 0; i < pDev->pGenerics->mNumChannels; i++) {
    SPMI_HWIO_OUT (HWIO_SPMI_PIC_IRQ_CLEARn_ADDR (base_addr, i), SPMI_PIC_IRQ_CLEAR_ALL);
    SPMI_HWIO_OUT (HWIO_SPMI_PIC_ACC_ENABLEn_ADDR (base_addr, i), 0);
    SPMI_HWIO_OUT (HWIO_SPMI_PERIPHn_2OWNER_TABLE_REG_ADDR (base_addr, i), 0);
    SPMI_HWIO_OUT (HWIO_PMIC_ARB_REG_CHNLn_ADDR (base_addr, i), 0);
  }

  for (i = 0; i < pDev->pGenerics->mNumMasters; i++) {
    for (k = 0; k < pDev->pGenerics->mNumPicAccStatusRegs; k++) {
      uint32  val;

      val = SPMI_HWIO_IN (HWIO_SPMI_PIC_OWNERm_ACC_STATUSn_ADDR (base_addr, i, k));
      (void)val;
    }
  }
}

/**
  Load the SPMI sequencer firmware and enable the master as masterId.

  As in stock, the return value is SPMI_SUCCESS and unused by the callers.

  Original: 0x85730c94
**/
static Spmi_Result
loadMin (
  SpmiDevInfo  *pDev,
  uint8        masterId
  )
{
  uint8  *base_addr;

  base_addr = pDev->baseAddrs;

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A000_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A000_ADDR (base_addr)) & ~0x1u);

  SpmiHal_LoadFirmware (base_addr, pDev->pGenerics->mNumProgRamRegs);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A010_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A010_ADDR (base_addr)) | 0x1);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A000_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A000_ADDR (base_addr)) | 0x1);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF08_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF08_ADDR (base_addr)) | 0x1);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A014_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A014_ADDR (base_addr)) | 0x3);

  SPMI_HWIO_OUTM (HWIO_SPMI_MID_REG_ADDR (base_addr), SPMI_MID_REG_MID_BMSK, masterId);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x800);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x200);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x100);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x80);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x20);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x8);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) | 0x1);

  SPMI_HWIO_OUT (HWIO_PMIC_ARB_REG_0010_ADDR (base_addr), SPMI_HWIO_IN (HWIO_PMIC_ARB_REG_0010_ADDR (base_addr)) | 0x1);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_AF04_ADDR (base_addr)) & ~0x2u);

  return SPMI_SUCCESS;
}

/**
  loadMin, refused while the GENI is busy, plus the full configuration bits.

  Inlined into SpmiMaster_ConfigHW in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) Spmi_Result
loadFull (
  SpmiDevInfo  *pDev,
  uint8        masterId
  )
{
  uint8        *base_addr;
  Spmi_Result  rslt;

  base_addr = pDev->baseAddrs;

  if (SPMI_HWIO_IN (HWIO_SPMI_GENI_STATUS_ADDR (base_addr)) & SPMI_GENI_STATUS_M_GENI_CMD_ACTIVE_BMSK) {
    return SPMI_FAILURE_BUS_BUSY;
  }

  rslt = loadMin (pDev, masterId);
  if (rslt != SPMI_SUCCESS) {
    return rslt;
  }

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A048_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A048_ADDR (base_addr)) & ~0x1u);

  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A018_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A018_ADDR (base_addr)) & ~0x200u);
  SPMI_HWIO_OUT (HWIO_SPMI_CFG_REG_A018_ADDR (base_addr), SPMI_HWIO_IN (HWIO_SPMI_CFG_REG_A018_ADDR (base_addr)) | 0x17F);

  return SPMI_SUCCESS;
}

/**
  Reset the arbiter state of a bus and configure its master as masterId,
  fully or minimally.

  Original: 0x85730b48
**/
Spmi_Result
SpmiMaster_ConfigHW (
  SpmiDevInfo            *pDev,
  uint8                  masterId,
  SpmiBusCfg_ConfigType  cfgType
  )
{
  if (masterId > SPMI_MAX_MASTER_ID) {
    return SPMI_FAILURE_INVALID_MASTER_ID;
  }

  clearSpmiMemory (pDev);

  switch (cfgType) {
    case SPMI_CFG_FULL:
      return loadFull (pDev, masterId);

    case SPMI_CFG_MINIMAL:
      return loadMin (pDev, masterId);

    default:
      return SPMI_FAILURE_INIT_FAILED;
  }
}
