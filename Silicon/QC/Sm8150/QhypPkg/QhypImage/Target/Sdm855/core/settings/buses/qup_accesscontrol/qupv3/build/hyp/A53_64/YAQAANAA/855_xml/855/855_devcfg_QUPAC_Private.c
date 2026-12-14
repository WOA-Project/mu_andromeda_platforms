/** @file
  QHYP port of core/settings/buses/qup_accesscontrol/qupv3/build/hyp/A53_64/YAQAANAA/855_xml/855/855_devcfg_QUPAC_Private.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  QUP v3 access control hardware description: serial engines, common blocks
  and clocks.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* 0x8574dc9c HYP_CODE1 */
const QUPv3_se_resource_type  qupv3_se_hw_855_hyp[20] = {
  { .periph = PERIPH_ENUM_MIN, .pBase = (void *)0x880000ULL, .sClockName = "gcc_qupv3_wrap0_s0_clk" },
  {
    .periph     = QUPV3_0_SE1,
    .pBase      = (void *)0x884000ULL,
    .uQupIdx    = 1,
    .sClockName = "gcc_qupv3_wrap0_s1_clk"
  },
  {
    .periph     = QUPV3_0_SE2,
    .pBase      = (void *)0x888000ULL,
    .uQupIdx    = 2,
    .sClockName = "gcc_qupv3_wrap0_s2_clk"
  },
  {
    .periph     = QUPV3_0_SE3,
    .pBase      = (void *)0x88c000ULL,
    .uQupIdx    = 3,
    .sClockName = "gcc_qupv3_wrap0_s3_clk"
  },
  {
    .periph     = QUPV3_0_SE4,
    .pBase      = (void *)0x890000ULL,
    .uQupIdx    = 4,
    .sClockName = "gcc_qupv3_wrap0_s4_clk"
  },
  {
    .periph     = QUPV3_0_SE5,
    .pBase      = (void *)0x894000ULL,
    .uQupIdx    = 5,
    .sClockName = "gcc_qupv3_wrap0_s5_clk"
  },
  {
    .periph     = QUPV3_0_SE6,
    .pBase      = (void *)0x898000ULL,
    .uQupIdx    = 6,
    .sClockName = "gcc_qupv3_wrap0_s6_clk"
  },
  {
    .periph     = QUPV3_0_SE7,
    .pBase      = (void *)0x89c000ULL,
    .uQupIdx    = 7,
    .sClockName = "gcc_qupv3_wrap0_s7_clk"
  },
  {
    .periph     = QUPV3_1_SE0,
    .pBase      = (void *)0xa80000ULL,
    .uQupIdx    = 8,
    .sClockName = "gcc_qupv3_wrap1_s0_clk"
  },
  {
    .periph     = QUPV3_1_SE1,
    .pBase      = (void *)0xa84000ULL,
    .uQupIdx    = 9,
    .sClockName = "gcc_qupv3_wrap1_s1_clk"
  },
  {
    .periph     = QUPV3_1_SE2,
    .pBase      = (void *)0xa88000ULL,
    .uQupIdx    = 0xa,
    .sClockName = "gcc_qupv3_wrap1_s2_clk"
  },
  {
    .periph     = QUPV3_1_SE3,
    .pBase      = (void *)0xa8c000ULL,
    .uQupIdx    = 0xb,
    .sClockName = "gcc_qupv3_wrap1_s3_clk"
  },
  {
    .periph     = QUPV3_1_SE4,
    .pBase      = (void *)0xa90000ULL,
    .uQupIdx    = 0xc,
    .sClockName = "gcc_qupv3_wrap1_s4_clk"
  },
  {
    .periph     = QUPV3_1_SE5,
    .pBase      = (void *)0xa94000ULL,
    .uQupIdx    = 0x10,
    .sClockName = "gcc_qupv3_wrap1_s5_clk"
  },
  {
    .periph     = QUPV3_2_SE0,
    .pBase      = (void *)0xc80000ULL,
    .uQupIdx    = 0x11,
    .sClockName = "gcc_qupv3_wrap2_s0_clk"
  },
  {
    .periph     = QUPV3_2_SE1,
    .pBase      = (void *)0xc84000ULL,
    .uQupIdx    = 0x12,
    .sClockName = "gcc_qupv3_wrap2_s1_clk"
  },
  {
    .periph     = QUPV3_2_SE2,
    .pBase      = (void *)0xc88000ULL,
    .uQupIdx    = 0x13,
    .sClockName = "gcc_qupv3_wrap2_s2_clk"
  },
  {
    .periph     = QUPV3_2_SE3,
    .pBase      = (void *)0xc8c000ULL,
    .uQupIdx    = 0xd,
    .sClockName = "gcc_qupv3_wrap2_s3_clk"
  },
  {
    .periph     = QUPV3_2_SE4,
    .pBase      = (void *)0xc90000ULL,
    .uQupIdx    = 0xe,
    .sClockName = "gcc_qupv3_wrap2_s4_clk"
  },
  {
    .periph     = QUPV3_2_SE5,
    .pBase      = (void *)0xc94000ULL,
    .uQupIdx    = 0xf,
    .sClockName = "gcc_qupv3_wrap2_s5_clk"
  }
};

/* 0x8574df20 HYP_CODE1 */
const uint32  qupv3_se_hw_size_855_hyp = 0x14;

/* 0x8574df28 HYP_CODE1 */
const QUPv3_se_resource_type  ssc_qupv3_se_hw_855_hyp[6] = {
  { .periph = QUPV3_SSC_SE0, .pBase = (void *)0x2680000ULL, .sClockName = "scc_qupv3_se0_clk" },
  {
    .periph     = QUPV3_SSC_SE1,
    .pBase      = (void *)0x2684000ULL,
    .uQupIdx    = 1,
    .sClockName = "scc_qupv3_se1_clk"
  },
  {
    .periph     = QUPV3_SSC_SE2,
    .pBase      = (void *)0x2688000ULL,
    .uQupIdx    = 2,
    .sClockName = "scc_qupv3_se2_clk"
  },
  {
    .periph     = QUPV3_SSC_SE3,
    .pBase      = (void *)0x268c000ULL,
    .uQupIdx    = 3,
    .sClockName = "scc_qupv3_se3_clk"
  },
  {
    .periph     = QUPV3_SSC_SE4,
    .pBase      = (void *)0x2690000ULL,
    .uQupIdx    = 4,
    .sClockName = "scc_qupv3_se4_clk"
  },
  {
    .periph     = QUPV3_SSC_SE5,
    .pBase      = (void *)0x2694000ULL,
    .uQupIdx    = 5,
    .sClockName = "scc_qupv3_se5_clk"
  }
};

/* 0x8574dfe8 HYP_CODE1 */
const uint32  ssc_qupv3_se_hw_size_855_hyp = 6;

/* 0x8574dff0 HYP_CODE1 */
const QUPv3_common_resource_type  qupv3_common_hw_855_hyp[3] = {
  { .pBase = (void *)0x8c0000ULL, .sDeviceName = "QUP_0C", .sSecDeviceName = "QUP_0CS" },
  { .pBase = (void *)0xac0000ULL, .sDeviceName = "QUP_1C", .sSecDeviceName = "QUP_1CS" },
  { .pBase = (void *)0xcc0000ULL, .sDeviceName = "QUP_2C", .sSecDeviceName = "QUP_2CS" }
};

/* 0x8574e038 HYP_CODE1 */
const uint32  qupv3_common_hw_size_855_hyp = 3;

/* 0x8574e040 HYP_CODE1 */
const QUPv3_common_resource_type  ssc_qupv3_common_hw_855_hyp[1] = {
  { .pBase = (void *)0x26c0000ULL, .sDeviceName = "QUP_SC", .sSecDeviceName = "QUP_SCS" }
};

/* 0x8574e058 HYP_CODE1 */
const uint32  ssc_qupv3_common_hw_size_855_hyp = 1;

/* 0x8574e05c HYP_CODE1 */
const uint32  qupv3_0_clocks_arr_size_855_hyp = 4;

/* 0x8574e060 HYP_CODE1 */
const uint32  qupv3_1_clocks_arr_size_855_hyp = 4;

/* 0x8574e064 HYP_CODE1 */
const uint32  qupv3_2_clocks_arr_size_855_hyp = 4;

/* 0x8574e068 HYP_CODE1 */
const uint32  ssc_qupv3_clocks_arr_size_855_hyp = 4;

/* 0x85766ba0 HYP_RW */
const char  *qupv3_0_clocks_arr_855_hyp[4] = {
  "gcc_qupv3_wrap0_core_2x_clk",
  "gcc_qupv3_wrap0_core_clk",
  "gcc_qupv3_wrap_0_m_ahb_clk",
  "gcc_qupv3_wrap_0_s_ahb_clk"
};

/* 0x85766bc0 HYP_RW */
const char  *qupv3_1_clocks_arr_855_hyp[4] = {
  "gcc_qupv3_wrap1_core_2x_clk",
  "gcc_qupv3_wrap1_core_clk",
  "gcc_qupv3_wrap_1_m_ahb_clk",
  "gcc_qupv3_wrap_1_s_ahb_clk"
};

/* 0x85766be0 HYP_RW */
const char  *qupv3_2_clocks_arr_855_hyp[4] = {
  "gcc_qupv3_wrap2_core_2x_clk",
  "gcc_qupv3_wrap2_core_clk",
  "gcc_qupv3_wrap_2_m_ahb_clk",
  "gcc_qupv3_wrap_2_s_ahb_clk"
};

/* 0x85766c00 HYP_RW */
const char  *ssc_qupv3_clocks_arr_855_hyp[4] = { "scc_qupv3_2xcore_clk", "scc_qupv3_core_clk", "scc_qupv3_m_hclk_clk", "scc_qupv3_s_hclk_clk" };
