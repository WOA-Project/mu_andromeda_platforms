/** @file
  QHYP port of core/peripherals/src/slpi/slpi.c (SC8180X hyp.elf, TZ.XF.5.7).

  Sensor (SLPI / SSC) subsystem: bring up and tear down callbacks for PIL.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

//
// SSC QDSP6 boot vector (EVB) registers.
//
#define SSC_QDSP6SS_RST_EVB_SEL       (*(volatile uint32 *)0x02B0B000u)
#define SSC_QDSP6SS_RST_EVB           (*(volatile uint32 *)0x02B0B004u)
#define SSC_QDSP6SS_RST_EVB_ADDR_MSK  0x0FFFFFF0u

//
// TZ restore security configuration (MP service), for the SSC xPUs.
//
#define TZ_RESTORE_SEC_CFG_ID        0x02000C02u
#define TZ_RESTORE_SEC_CFG_PARAM_ID  2u
#define TZ_SEC_CFG_DEVICE_SSC        28u
#define HYP_SMC_AVMID_ANY            0x7FFFFFFFu
#define HYP_SMC_AARCH64              1u
#define HYP_SMC_STD_CALL             0u

//
// Code
//

/**
  Start the SSC (sensors) Q6 once its image is loaded: set the boot vector
  to the ELF entry point, restore the SSC xPU configuration in TZ and
  enable the processor clocks.

  @return 0 on success, 1 on failure.

  Original: 0x857209d4
**/
int
ssc_bring_up (
  PILSubsys  *subsys
  )
{
  uint64_t  entry;
  int       MemOffset;

  entry     = PILSubsys_getELF (subsys)->entry;
  MemOffset = PILSubsys_getMemOffset (subsys);

  if (Clock_SetupProcessor (CLOCK_PROCESSOR_SSC)) {
    //
    // As in stock, the address is shifted right by 4 and then masked into
    // the field at bit 4, so the field gets entry >> 8.
    //
    SSC_QDSP6SS_RST_EVB = (((uint32)(MemOffset + entry) >> 4) & SSC_QDSP6SS_RST_EVB_ADDR_MSK)
                          | (SSC_QDSP6SS_RST_EVB & ~SSC_QDSP6SS_RST_EVB_ADDR_MSK);
    SSC_QDSP6SS_RST_EVB_SEL = 1;
    __dsb (0xFu);

    if (hyp_make_smc (
          TZ_RESTORE_SEC_CFG_ID,
          TZ_RESTORE_SEC_CFG_PARAM_ID,
          HYP_SMC_AVMID_ANY,
          HYP_SMC_AARCH64,
          HYP_SMC_STD_CALL,
          TZ_SEC_CFG_DEVICE_SSC,
          0
          ) != 0)
    {
      hyp_log (HYP_LOG_ERROR, "%s SLPI xPU setup failed", "ssc_bring_up");
    } else {
      if (Clock_EnableProcessor (CLOCK_PROCESSOR_SSC)) {
        return 0;
      }

      HYP_LOGN (HYP_LOG_ERROR, "%s ClockEnable failed", "ssc_bring_up");
    }
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "%s ClockSetup failed", "ssc_bring_up");
  }

  return 1;
}

/**
  Hold the SSC Q6 in reset.

  @return 0 on success, 1 on failure.

  Original: 0x85720ab8
**/
int
ssc_tear_down (
  PILSubsys  *subsys
  )
{
  if (Clock_ResetProcessor (CLOCK_PROCESSOR_SSC)) {
    return 0;
  }

  HYP_LOGN (HYP_LOG_ERROR, "%s ClockReset failed", "ssc_tear_down");

  return 1;
}
