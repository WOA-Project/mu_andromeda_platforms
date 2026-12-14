/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/1000/AccessControlHypTarget.c (SC8180X hyp.elf, TZ.XF.5.7).

  Access control target layer: per-VM SMMU aperture groups and mappings (V1,
  V2, automotive and debug), aperture updates and CPZ VM remapping.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// TCSR_SOC_HW_VERSION: platform (family) [31:28], chip id [27:16], major
// [15:8], minor [7:0]. Major version 2 and later use the _V2 apertures.
//
#define HWIO_TCSR_SOC_HW_VERSION_ADDR                0x01FC8000ULL
#define HWIO_TCSR_SOC_HW_VERSION_IN                  (*(volatile uint32 *)HWIO_TCSR_SOC_HW_VERSION_ADDR)
#define HWIO_TCSR_SOC_HW_VERSION_MAJOR_VERSION_BMSK  0xFE00u
#define AC_TARGET_V2_MAJOR_VERSION                   0x200u

#define TZ_DUMP_SECURITY_ALLOWS_MEM_DUMP_ID        0x02000310u
#define TZ_DUMP_SECURITY_ALLOWS_MEM_DUMP_PARAM_ID  0x80000000u

#define HYP_SMC_AVMID_ANY  0x7FFFFFFFu
#define HYP_SMC_AARCH64    1u
#define HYP_SMC_SYSCALL    1u

//
// Data
//
static const ACApertureGroup      aperture_groups[7];
static const ACApertureGroup      aperture_groups_V2[7];
static const ACMapAttributesType  video_fw[4];
static const ACMapAttributesType  adsp_q6_elf[83];
static const ACMapAttributesType  spss_sp[23];
static const ACMapAttributesType  hlos[463];
static const ACMapAttributesType  npu_fw[54];
static const ACMapAttributesType  cdsp_q6_elf[75];
static const ACMapAttributesType  ssc_q6_elf[70];
static const ACMapAttributesType  video_fw_v2[4];
static const ACMapAttributesType  adsp_q6_elf_v2[83];
static const ACMapAttributesType  spss_sp_v2[23];
static const ACMapAttributesType  hlos_v2[469];
static const ACMapAttributesType  npu_fw_v2[54];
static const ACMapAttributesType  cdsp_q6_elf_v2[75];
static const ACMapAttributesType  ssc_q6_elf_v2[70];
static const ACMapAttributesType  hlos_auto[6];
static ACApertureGroup            aperture_groups_debug[7];
static aperture                   aperture_groups_auto[1];

/* 0x857474c8 HYP_CODE1 */
static const ACApertureGroup  aperture_groups[7] = {
  { .aperture_size = 4,     .aperture = &video_fw,    .eVM = AC_VM_VIDEO_FW    },
  { .aperture_size = 0x53,  .aperture = &adsp_q6_elf, .eVM = AC_VM_ADSP_Q6_ELF },
  { .aperture_size = 0x17,  .aperture = &spss_sp,     .eVM = AC_VM_SPSS_SP     },
  { .aperture_size = 0x1cf, .aperture = &hlos,        .eVM = AC_VM_HLOS        },
  { .aperture_size = 0x36,  .aperture = &npu_fw,      .eVM = AC_VM_NPU_FW      },
  { .aperture_size = 0x4b,  .aperture = &cdsp_q6_elf, .eVM = AC_VM_CDSP_Q6_ELF },
  { .aperture_size = 0x46,  .aperture = &ssc_q6_elf,  .eVM = AC_VM_SSC_Q6_ELF  }
};

/* 0x85747570 HYP_CODE1 */
static const ACApertureGroup  aperture_groups_V2[7] = {
  { .aperture_size = 4,     .aperture = &video_fw_v2,    .eVM = AC_VM_VIDEO_FW    },
  { .aperture_size = 0x53,  .aperture = &adsp_q6_elf_v2, .eVM = AC_VM_ADSP_Q6_ELF },
  { .aperture_size = 0x17,  .aperture = &spss_sp_v2,     .eVM = AC_VM_SPSS_SP     },
  { .aperture_size = 0x1d5, .aperture = &hlos_v2,        .eVM = AC_VM_HLOS        },
  { .aperture_size = 0x36,  .aperture = &npu_fw_v2,      .eVM = AC_VM_NPU_FW      },
  { .aperture_size = 0x4b,  .aperture = &cdsp_q6_elf_v2, .eVM = AC_VM_CDSP_Q6_ELF },
  { .aperture_size = 0x46,  .aperture = &ssc_q6_elf_v2,  .eVM = AC_VM_SSC_Q6_ELF  }
};

/* 0x85747618 HYP_CODE1 */
static const ACMapAttributesType  video_fw[4] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x799000,
    .uOutputAddr    = 0x799000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x857476b8 HYP_CODE1 */
static const ACMapAttributesType  adsp_q6_elf[83] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x118000,
    .uOutputAddr    = 0x118000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x15000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x134000,
    .uOutputAddr    = 0x134000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x135000,
    .uOutputAddr    = 0x135000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x147000,
    .uOutputAddr    = 0x147000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xd000,
    .uInputAddr     = 0x148000,
    .uOutputAddr    = 0x148000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x155000,
    .uOutputAddr    = 0x155000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x156000,
    .uOutputAddr    = 0x156000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18d000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x795000,
    .uOutputAddr    = 0x795000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x171d000,
    .uOutputAddr    = 0x171d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc8000,
    .uOutputAddr    = 0x1dc8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfa000,
    .uOutputAddr    = 0x1dfa000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfd000,
    .uOutputAddr    = 0x1dfd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x29000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fe9000,
    .uOutputAddr    = 0x1fe9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fea000,
    .uOutputAddr    = 0x1fea000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1feb000,
    .uOutputAddr    = 0x1feb000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa400000,
    .uOutputAddr    = 0xa400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa600000,
    .uOutputAddr    = 0xa600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa800000,
    .uOutputAddr    = 0xa800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc0000,
    .uInputAddr     = 0xae00000,
    .uOutputAddr    = 0xae00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb240000,
    .uOutputAddr    = 0xb240000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb440000,
    .uOutputAddr    = 0xb440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc340000,
    .uOutputAddr    = 0xc340000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bb000,
    .uOutputAddr    = 0x146bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bd000,
    .uOutputAddr    = 0x146bd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x857483b0 HYP_CODE1 */
static const ACMapAttributesType  spss_sp[23] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x172000,
    .uOutputAddr    = 0x172000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x186000,
    .uOutputAddr    = 0x186000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x2f0000,
    .uOutputAddr    = 0x2f0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170a000,
    .uOutputAddr    = 0x170a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb230000,
    .uOutputAddr    = 0xb230000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb430000,
    .uOutputAddr    = 0xb430000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc320000,
    .uOutputAddr    = 0xc320000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2800000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x14404000,
    .uOutputAddr    = 0x14404000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85748748 HYP_CODE1 */
static const ACMapAttributesType  hlos[463] = {
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x106000,
    .uOutputAddr    = 0x106000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x107000,
    .uOutputAddr    = 0x107000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x10b000,
    .uOutputAddr    = 0x10b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x10c000,
    .uOutputAddr    = 0x10c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x110000,
    .uOutputAddr    = 0x110000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x111000,
    .uOutputAddr    = 0x111000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x112000,
    .uOutputAddr    = 0x112000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x113000,
    .uOutputAddr    = 0x113000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x114000,
    .uOutputAddr    = 0x114000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x115000,
    .uOutputAddr    = 0x115000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x116000,
    .uOutputAddr    = 0x116000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x122000,
    .uOutputAddr    = 0x122000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x124000,
    .uOutputAddr    = 0x124000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x133000,
    .uOutputAddr    = 0x133000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x134000,
    .uOutputAddr    = 0x134000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x136000,
    .uOutputAddr    = 0x136000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x137000,
    .uOutputAddr    = 0x137000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x145000,
    .uOutputAddr    = 0x145000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x148000,
    .uOutputAddr    = 0x148000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x149000,
    .uOutputAddr    = 0x149000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x14d000,
    .uOutputAddr    = 0x14d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x14e000,
    .uOutputAddr    = 0x14e000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x150000,
    .uOutputAddr    = 0x150000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151000,
    .uOutputAddr    = 0x151000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x152000,
    .uOutputAddr    = 0x152000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x153000,
    .uOutputAddr    = 0x153000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x164000,
    .uOutputAddr    = 0x164000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x169000,
    .uOutputAddr    = 0x169000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x16a000,
    .uOutputAddr    = 0x16a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x16d000,
    .uOutputAddr    = 0x16d000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x16f000,
    .uOutputAddr    = 0x16f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170000,
    .uOutputAddr    = 0x170000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171000,
    .uOutputAddr    = 0x171000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x172000,
    .uOutputAddr    = 0x172000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x174000,
    .uOutputAddr    = 0x174000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x178000,
    .uOutputAddr    = 0x178000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17a000,
    .uOutputAddr    = 0x17a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17b000,
    .uOutputAddr    = 0x17b000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17d000,
    .uOutputAddr    = 0x17d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x17f000,
    .uOutputAddr    = 0x17f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x182000,
    .uOutputAddr    = 0x182000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x183000,
    .uOutputAddr    = 0x183000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x184000,
    .uOutputAddr    = 0x184000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x185000,
    .uOutputAddr    = 0x185000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x188000,
    .uOutputAddr    = 0x188000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x189000,
    .uOutputAddr    = 0x189000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18a000,
    .uOutputAddr    = 0x18a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18b000,
    .uOutputAddr    = 0x18b000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18c000,
    .uOutputAddr    = 0x18c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18e000,
    .uOutputAddr    = 0x18e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18f000,
    .uOutputAddr    = 0x18f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x190000,
    .uOutputAddr    = 0x190000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x191000,
    .uOutputAddr    = 0x191000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x19d000,
    .uOutputAddr    = 0x19d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x147000,
    .uInputAddr     = 0x1a9000,
    .uOutputAddr    = 0x1a9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x620000,
    .uOutputAddr    = 0x620000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x630000,
    .uOutputAddr    = 0x630000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x793000,
    .uOutputAddr    = 0x793000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x7a0000,
    .uOutputAddr    = 0x7a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1000000,
    .uOutputAddr    = 0x1000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1001000,
    .uOutputAddr    = 0x1001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1002000,
    .uOutputAddr    = 0x1002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1003000,
    .uOutputAddr    = 0x1003000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1004000,
    .uOutputAddr    = 0x1004000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1506000,
    .uOutputAddr    = 0x1506000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1631000,
    .uOutputAddr    = 0x1631000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1634000,
    .uOutputAddr    = 0x1634000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x16e3000,
    .uOutputAddr    = 0x16e3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x16ef000,
    .uOutputAddr    = 0x16ef000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1707000,
    .uOutputAddr    = 0x1707000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x170d000,
    .uOutputAddr    = 0x170d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1712000,
    .uOutputAddr    = 0x1712000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1716000,
    .uOutputAddr    = 0x1716000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1718000,
    .uOutputAddr    = 0x1718000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x1749000,
    .uOutputAddr    = 0x1749000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0x1800000,
    .uOutputAddr    = 0x1800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c00000,
    .uOutputAddr    = 0x1c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c08000,
    .uOutputAddr    = 0x1c08000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c10000,
    .uOutputAddr    = 0x1c10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c18000,
    .uOutputAddr    = 0x1c18000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1d60000,
    .uOutputAddr    = 0x1d60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1d80000,
    .uOutputAddr    = 0x1d80000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1da0000,
    .uOutputAddr    = 0x1da0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc7000,
    .uOutputAddr    = 0x1dc7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfa000,
    .uOutputAddr    = 0x1dfa000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfd000,
    .uOutputAddr    = 0x1dfd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1e00000,
    .uOutputAddr    = 0x1e00000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1e0c000,
    .uOutputAddr    = 0x1e0c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1e40000,
    .uOutputAddr    = 0x1e40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1e43000,
    .uOutputAddr    = 0x1e43000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x19000,
    .uInputAddr     = 0x1e47000,
    .uOutputAddr    = 0x1e47000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x14000,
    .uInputAddr     = 0x1e60000,
    .uOutputAddr    = 0x1e60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc1000,
    .uOutputAddr    = 0x1fc1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x1fc2000,
    .uOutputAddr    = 0x1fc2000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc7000,
    .uOutputAddr    = 0x1fc7000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc8000,
    .uOutputAddr    = 0x1fc8000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1fc9000,
    .uOutputAddr    = 0x1fc9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcb000,
    .uOutputAddr    = 0x1fcb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcc000,
    .uOutputAddr    = 0x1fcc000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcd000,
    .uOutputAddr    = 0x1fcd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1a000,
    .uInputAddr     = 0x1fce000,
    .uOutputAddr    = 0x1fce000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fe8000,
    .uOutputAddr    = 0x1fe8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1fe9000,
    .uOutputAddr    = 0x1fe9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1fed000,
    .uOutputAddr    = 0x1fed000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c00000,
    .uOutputAddr    = 0x2c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c02000,
    .uOutputAddr    = 0x2c02000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c03000,
    .uOutputAddr    = 0x2c03000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c0f000,
    .uOutputAddr    = 0x2c0f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c20000,
    .uOutputAddr    = 0x2c20000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c21000,
    .uOutputAddr    = 0x2c21000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c22000,
    .uOutputAddr    = 0x2c22000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c23000,
    .uOutputAddr    = 0x2c23000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c24000,
    .uOutputAddr    = 0x2c24000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c25000,
    .uOutputAddr    = 0x2c25000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c26000,
    .uOutputAddr    = 0x2c26000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c27000,
    .uOutputAddr    = 0x2c27000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c28000,
    .uOutputAddr    = 0x2c28000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c29000,
    .uOutputAddr    = 0x2c29000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2a000,
    .uOutputAddr    = 0x2c2a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2b000,
    .uOutputAddr    = 0x2c2b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2c000,
    .uOutputAddr    = 0x2c2c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2d000,
    .uOutputAddr    = 0x2c2d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2e000,
    .uOutputAddr    = 0x2c2e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2f000,
    .uOutputAddr    = 0x2c2f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c34000,
    .uOutputAddr    = 0x2c34000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c35000,
    .uOutputAddr    = 0x2c35000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c3d000,
    .uOutputAddr    = 0x2c3d000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c3e000,
    .uOutputAddr    = 0x2c3e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c61000,
    .uOutputAddr    = 0x2c61000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c6a000,
    .uOutputAddr    = 0x2c6a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c6c000,
    .uOutputAddr    = 0x2c6c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c6d000,
    .uOutputAddr    = 0x2c6d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c71000,
    .uOutputAddr    = 0x2c71000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c7d000,
    .uOutputAddr    = 0x2c7d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c89000,
    .uOutputAddr    = 0x2c89000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c8b000,
    .uOutputAddr    = 0x2c8b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c8d000,
    .uOutputAddr    = 0x2c8d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c8f000,
    .uOutputAddr    = 0x2c8f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c90000,
    .uOutputAddr    = 0x2c90000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c95000,
    .uOutputAddr    = 0x2c95000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c99000,
    .uOutputAddr    = 0x2c99000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c9a000,
    .uOutputAddr    = 0x2c9a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c9e000,
    .uOutputAddr    = 0x2c9e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2ca2000,
    .uOutputAddr    = 0x2ca2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x2ca8000,
    .uOutputAddr    = 0x2ca8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2cc2000,
    .uOutputAddr    = 0x2cc2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc5000,
    .uOutputAddr    = 0x2cc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc7000,
    .uOutputAddr    = 0x2cc7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc9000,
    .uOutputAddr    = 0x2cc9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2ccb000,
    .uOutputAddr    = 0x2ccb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x6000000,
    .uOutputAddr    = 0x6000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x8800000,
    .uOutputAddr    = 0x8800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x8840000,
    .uOutputAddr    = 0x8840000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x8880000,
    .uOutputAddr    = 0x8880000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x88d0000,
    .uOutputAddr    = 0x88d0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x88de000,
    .uOutputAddr    = 0x88de000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x88e0000,
    .uOutputAddr    = 0x88e0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x88f0000,
    .uOutputAddr    = 0x88f0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b0000,
    .uOutputAddr    = 0x90b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b6000,
    .uOutputAddr    = 0x90b6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b7000,
    .uOutputAddr    = 0x90b7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b8000,
    .uOutputAddr    = 0x90b8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b9000,
    .uOutputAddr    = 0x90b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x90cc000,
    .uOutputAddr    = 0x90cc000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9230000,
    .uOutputAddr    = 0x9230000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9231000,
    .uOutputAddr    = 0x9231000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9232000,
    .uOutputAddr    = 0x9232000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9234000,
    .uOutputAddr    = 0x9234000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9239000,
    .uOutputAddr    = 0x9239000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x923b000,
    .uOutputAddr    = 0x923b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x923f000,
    .uOutputAddr    = 0x923f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9240000,
    .uOutputAddr    = 0x9240000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9249000,
    .uOutputAddr    = 0x9249000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x924a000,
    .uOutputAddr    = 0x924a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b0000,
    .uOutputAddr    = 0x92b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b1000,
    .uOutputAddr    = 0x92b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x92b2000,
    .uOutputAddr    = 0x92b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x92b4000,
    .uOutputAddr    = 0x92b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b9000,
    .uOutputAddr    = 0x92b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92bb000,
    .uOutputAddr    = 0x92bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92bf000,
    .uOutputAddr    = 0x92bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x92c0000,
    .uOutputAddr    = 0x92c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92c9000,
    .uOutputAddr    = 0x92c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x92ca000,
    .uOutputAddr    = 0x92ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9330000,
    .uOutputAddr    = 0x9330000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9331000,
    .uOutputAddr    = 0x9331000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9332000,
    .uOutputAddr    = 0x9332000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9334000,
    .uOutputAddr    = 0x9334000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9339000,
    .uOutputAddr    = 0x9339000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x933b000,
    .uOutputAddr    = 0x933b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x933f000,
    .uOutputAddr    = 0x933f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9340000,
    .uOutputAddr    = 0x9340000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9349000,
    .uOutputAddr    = 0x9349000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x934a000,
    .uOutputAddr    = 0x934a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b0000,
    .uOutputAddr    = 0x93b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b1000,
    .uOutputAddr    = 0x93b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x93b2000,
    .uOutputAddr    = 0x93b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x93b4000,
    .uOutputAddr    = 0x93b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b9000,
    .uOutputAddr    = 0x93b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93bb000,
    .uOutputAddr    = 0x93bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93bf000,
    .uOutputAddr    = 0x93bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x93c0000,
    .uOutputAddr    = 0x93c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93c9000,
    .uOutputAddr    = 0x93c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x93ca000,
    .uOutputAddr    = 0x93ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9430000,
    .uOutputAddr    = 0x9430000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9431000,
    .uOutputAddr    = 0x9431000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9432000,
    .uOutputAddr    = 0x9432000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9434000,
    .uOutputAddr    = 0x9434000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9439000,
    .uOutputAddr    = 0x9439000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x943b000,
    .uOutputAddr    = 0x943b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x943f000,
    .uOutputAddr    = 0x943f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9440000,
    .uOutputAddr    = 0x9440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9449000,
    .uOutputAddr    = 0x9449000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x944a000,
    .uOutputAddr    = 0x944a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b0000,
    .uOutputAddr    = 0x94b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b1000,
    .uOutputAddr    = 0x94b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x94b2000,
    .uOutputAddr    = 0x94b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x94b4000,
    .uOutputAddr    = 0x94b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b9000,
    .uOutputAddr    = 0x94b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94bb000,
    .uOutputAddr    = 0x94bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94bf000,
    .uOutputAddr    = 0x94bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x94c0000,
    .uOutputAddr    = 0x94c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94c9000,
    .uOutputAddr    = 0x94c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x94ca000,
    .uOutputAddr    = 0x94ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9530000,
    .uOutputAddr    = 0x9530000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9531000,
    .uOutputAddr    = 0x9531000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9532000,
    .uOutputAddr    = 0x9532000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9534000,
    .uOutputAddr    = 0x9534000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9539000,
    .uOutputAddr    = 0x9539000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x953b000,
    .uOutputAddr    = 0x953b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x953f000,
    .uOutputAddr    = 0x953f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9540000,
    .uOutputAddr    = 0x9540000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9549000,
    .uOutputAddr    = 0x9549000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x954a000,
    .uOutputAddr    = 0x954a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b0000,
    .uOutputAddr    = 0x95b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b1000,
    .uOutputAddr    = 0x95b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x95b2000,
    .uOutputAddr    = 0x95b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x95b4000,
    .uOutputAddr    = 0x95b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b9000,
    .uOutputAddr    = 0x95b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95bb000,
    .uOutputAddr    = 0x95bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95bf000,
    .uOutputAddr    = 0x95bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x95c0000,
    .uOutputAddr    = 0x95c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95c9000,
    .uOutputAddr    = 0x95c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x95ca000,
    .uOutputAddr    = 0x95ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9630000,
    .uOutputAddr    = 0x9630000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9631000,
    .uOutputAddr    = 0x9631000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9632000,
    .uOutputAddr    = 0x9632000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9634000,
    .uOutputAddr    = 0x9634000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9639000,
    .uOutputAddr    = 0x9639000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x963b000,
    .uOutputAddr    = 0x963b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x963f000,
    .uOutputAddr    = 0x963f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9640000,
    .uOutputAddr    = 0x9640000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9649000,
    .uOutputAddr    = 0x9649000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x964a000,
    .uOutputAddr    = 0x964a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x96b0000,
    .uOutputAddr    = 0x96b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xb000,
    .uInputAddr     = 0x96d6000,
    .uOutputAddr    = 0x96d6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9900000,
    .uOutputAddr    = 0x9900000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9904000,
    .uOutputAddr    = 0x9904000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9907000,
    .uOutputAddr    = 0x9907000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x9910000,
    .uOutputAddr    = 0x9910000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9950000,
    .uOutputAddr    = 0x9950000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9960000,
    .uOutputAddr    = 0x9960000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa400000,
    .uOutputAddr    = 0xa400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa600000,
    .uOutputAddr    = 0xa600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa800000,
    .uOutputAddr    = 0xa800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc0000,
    .uInputAddr     = 0xaa00000,
    .uOutputAddr    = 0xaa00000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x21000,
    .uInputAddr     = 0xaac0000,
    .uOutputAddr    = 0xaac0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae1000,
    .uOutputAddr    = 0xaae1000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae2000,
    .uOutputAddr    = 0xaae2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae3000,
    .uOutputAddr    = 0xaae3000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0xab00000,
    .uOutputAddr    = 0xab00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xac00000,
    .uOutputAddr    = 0xac00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xae00000,
    .uOutputAddr    = 0xae00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xb0a0000,
    .uOutputAddr    = 0xb0a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xb200000,
    .uOutputAddr    = 0xb200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb280000,
    .uOutputAddr    = 0xb280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb290000,
    .uOutputAddr    = 0xb290000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xb2e0000,
    .uOutputAddr    = 0xb2e0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb400000,
    .uOutputAddr    = 0xb400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb480000,
    .uOutputAddr    = 0xb480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb490000,
    .uOutputAddr    = 0xb490000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa000,
    .uInputAddr     = 0xc200000,
    .uOutputAddr    = 0xc200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc220000,
    .uOutputAddr    = 0xc220000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc221000,
    .uOutputAddr    = 0xc221000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc222000,
    .uOutputAddr    = 0xc222000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc223000,
    .uOutputAddr    = 0xc223000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc263000,
    .uOutputAddr    = 0xc263000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc264000,
    .uOutputAddr    = 0xc264000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc265000,
    .uOutputAddr    = 0xc265000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc300000,
    .uOutputAddr    = 0xc300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf0000,
    .uInputAddr     = 0xe610000,
    .uOutputAddr    = 0xe610000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bb000,
    .uOutputAddr    = 0x146bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bd000,
    .uOutputAddr    = 0x146bd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x15002000,
    .uOutputAddr    = 0x15002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x64000,
    .uInputAddr     = 0x15080000,
    .uOutputAddr    = 0x15080000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x15182000,
    .uOutputAddr    = 0x15182000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15185000,
    .uOutputAddr    = 0x15185000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15187000,
    .uOutputAddr    = 0x15187000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15189000,
    .uOutputAddr    = 0x15189000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518b000,
    .uOutputAddr    = 0x1518b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518d000,
    .uOutputAddr    = 0x1518d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518f000,
    .uOutputAddr    = 0x1518f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15191000,
    .uOutputAddr    = 0x15191000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15193000,
    .uOutputAddr    = 0x15193000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15195000,
    .uOutputAddr    = 0x15195000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15197000,
    .uOutputAddr    = 0x15197000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15199000,
    .uOutputAddr    = 0x15199000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519b000,
    .uOutputAddr    = 0x1519b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519d000,
    .uOutputAddr    = 0x1519d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519f000,
    .uOutputAddr    = 0x1519f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a1000,
    .uOutputAddr    = 0x151a1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a3000,
    .uOutputAddr    = 0x151a3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a5000,
    .uOutputAddr    = 0x151a5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a7000,
    .uOutputAddr    = 0x151a7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xb000,
    .uInputAddr     = 0x17000000,
    .uOutputAddr    = 0x17000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x43000,
    .uInputAddr     = 0x1700f000,
    .uOutputAddr    = 0x1700f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x17080000,
    .uOutputAddr    = 0x17080000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x1708f000,
    .uOutputAddr    = 0x1708f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x170b0000,
    .uOutputAddr    = 0x170b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170b7000,
    .uOutputAddr    = 0x170b7000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x21000,
    .uInputAddr     = 0x170c0000,
    .uOutputAddr    = 0x170c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170f6000,
    .uOutputAddr    = 0x170f6000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170f7000,
    .uOutputAddr    = 0x170f7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x170f8000,
    .uOutputAddr    = 0x170f8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170ff000,
    .uOutputAddr    = 0x170ff000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17120000,
    .uOutputAddr    = 0x17120000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x17130000,
    .uOutputAddr    = 0x17130000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x17138000,
    .uOutputAddr    = 0x17138000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x17140000,
    .uOutputAddr    = 0x17140000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17143000,
    .uOutputAddr    = 0x17143000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17184000,
    .uOutputAddr    = 0x17184000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17185000,
    .uOutputAddr    = 0x17185000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17188000,
    .uOutputAddr    = 0x17188000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1719a000,
    .uOutputAddr    = 0x1719a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x171a8000,
    .uOutputAddr    = 0x171a8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c0000,
    .uOutputAddr    = 0x171c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c1000,
    .uOutputAddr    = 0x171c1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c3000,
    .uOutputAddr    = 0x171c3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c6000,
    .uOutputAddr    = 0x171c6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x171de000,
    .uOutputAddr    = 0x171de000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17204000,
    .uOutputAddr    = 0x17204000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17205000,
    .uOutputAddr    = 0x17205000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17208000,
    .uOutputAddr    = 0x17208000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1721a000,
    .uOutputAddr    = 0x1721a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17222000,
    .uOutputAddr    = 0x17222000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17240000,
    .uOutputAddr    = 0x17240000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17241000,
    .uOutputAddr    = 0x17241000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17243000,
    .uOutputAddr    = 0x17243000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17246000,
    .uOutputAddr    = 0x17246000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17258000,
    .uOutputAddr    = 0x17258000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x17280000,
    .uOutputAddr    = 0x17280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x172c0000,
    .uOutputAddr    = 0x172c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17300000,
    .uOutputAddr    = 0x17300000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x17301000,
    .uOutputAddr    = 0x17301000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x17a00000,
    .uOutputAddr    = 0x17a00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x11000,
    .uInputAddr     = 0x17a40000,
    .uOutputAddr    = 0x17a40000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x110000,
    .uInputAddr     = 0x17a60000,
    .uOutputAddr    = 0x17a60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17c00000,
    .uOutputAddr    = 0x17c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c10000,
    .uOutputAddr    = 0x17c10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c20000,
    .uOutputAddr    = 0x17c20000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c21000,
    .uOutputAddr    = 0x17c21000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c22000,
    .uOutputAddr    = 0x17c22000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c23000,
    .uOutputAddr    = 0x17c23000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c25000,
    .uOutputAddr    = 0x17c25000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c26000,
    .uOutputAddr    = 0x17c26000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c27000,
    .uOutputAddr    = 0x17c27000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c29000,
    .uOutputAddr    = 0x17c29000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c2b000,
    .uOutputAddr    = 0x17c2b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c2d000,
    .uOutputAddr    = 0x17c2d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17e00000,
    .uOutputAddr    = 0x17e00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18000000,
    .uOutputAddr    = 0x18000000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18010000,
    .uOutputAddr    = 0x18010000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18020000,
    .uOutputAddr    = 0x18020000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18030000,
    .uOutputAddr    = 0x18030000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18040000,
    .uOutputAddr    = 0x18040000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18050000,
    .uOutputAddr    = 0x18050000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18060000,
    .uOutputAddr    = 0x18060000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18070000,
    .uOutputAddr    = 0x18070000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18080000,
    .uOutputAddr    = 0x18080000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x180c0000,
    .uOutputAddr    = 0x180c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18100000,
    .uOutputAddr    = 0x18100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18101000,
    .uOutputAddr    = 0x18101000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18200000,
    .uOutputAddr    = 0x18200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18220000,
    .uOutputAddr    = 0x18220000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18280000,
    .uOutputAddr    = 0x18280000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18282000,
    .uOutputAddr    = 0x18282000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18284000,
    .uOutputAddr    = 0x18284000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18290000,
    .uOutputAddr    = 0x18290000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18292000,
    .uOutputAddr    = 0x18292000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18294000,
    .uOutputAddr    = 0x18294000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x182a0000,
    .uOutputAddr    = 0x182a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18300000,
    .uOutputAddr    = 0x18300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18320000,
    .uOutputAddr    = 0x18320000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18321000,
    .uOutputAddr    = 0x18321000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18322000,
    .uOutputAddr    = 0x18322000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18323000,
    .uOutputAddr    = 0x18323000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18324000,
    .uOutputAddr    = 0x18324000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18325000,
    .uOutputAddr    = 0x18325000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18326000,
    .uOutputAddr    = 0x18326000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18327000,
    .uOutputAddr    = 0x18327000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x18350000,
    .uOutputAddr    = 0x18350000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x18358000,
    .uOutputAddr    = 0x18358000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x18390000,
    .uOutputAddr    = 0x18390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x183a0000,
    .uOutputAddr    = 0x183a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18400000,
    .uOutputAddr    = 0x18400000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18830000,
    .uOutputAddr    = 0x18830000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18a40000,
    .uOutputAddr    = 0x18a40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18af1000,
    .uOutputAddr    = 0x18af1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x40000000,
    .uOutputAddr    = 0x40000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000000ULL,
    .uInputAddr     = 0x400000000ULL,
    .uOutputAddr    = 0x400000000ULL,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x60000000,
    .uOutputAddr    = 0x60000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x68000000,
    .uOutputAddr    = 0x68000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x70000000,
    .uOutputAddr    = 0x70000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574cfa0 HYP_CODE1 */
static const ACMapAttributesType  npu_fw[54] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x34000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x14d000,
    .uOutputAddr    = 0x14d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x14000,
    .uInputAddr     = 0x14e000,
    .uOutputAddr    = 0x14e000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18d000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb2a0000,
    .uOutputAddr    = 0xb2a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb4a0000,
    .uOutputAddr    = 0xb4a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574d810 HYP_CODE1 */
static const ACMapAttributesType  cdsp_q6_elf[75] = {
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x104000,
    .uOutputAddr    = 0x104000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x105000,
    .uOutputAddr    = 0x105000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x24000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x145000,
    .uOutputAddr    = 0x145000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x15000,
    .uInputAddr     = 0x146000,
    .uOutputAddr    = 0x146000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15b000,
    .uOutputAddr    = 0x15b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x15c000,
    .uOutputAddr    = 0x15c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18b000,
    .uOutputAddr    = 0x18b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x164000,
    .uInputAddr     = 0x18c000,
    .uOutputAddr    = 0x18c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1714000,
    .uOutputAddr    = 0x1714000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1717000,
    .uOutputAddr    = 0x1717000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2b000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1feb000,
    .uOutputAddr    = 0x1feb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b8000,
    .uOutputAddr    = 0x90b8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9900000,
    .uOutputAddr    = 0x9900000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9904000,
    .uOutputAddr    = 0x9904000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9907000,
    .uOutputAddr    = 0x9907000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9950000,
    .uOutputAddr    = 0x9950000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb2a0000,
    .uOutputAddr    = 0xb2a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb4a0000,
    .uOutputAddr    = 0xb4a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc330000,
    .uOutputAddr    = 0xc330000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574e3c8 HYP_CODE1 */
static const ACMapAttributesType  ssc_q6_elf[70] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x118000,
    .uOutputAddr    = 0x118000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2a000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x154000,
    .uOutputAddr    = 0x154000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xd000,
    .uInputAddr     = 0x155000,
    .uOutputAddr    = 0x155000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18c000,
    .uInputAddr     = 0x164000,
    .uOutputAddr    = 0x164000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x79a000,
    .uOutputAddr    = 0x79a000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170b000,
    .uOutputAddr    = 0x170b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1711000,
    .uOutputAddr    = 0x1711000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xb000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcb000,
    .uOutputAddr    = 0x1fcb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x24000,
    .uInputAddr     = 0x1fcc000,
    .uOutputAddr    = 0x1fcc000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b08000,
    .uOutputAddr    = 0x6b08000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b09000,
    .uOutputAddr    = 0x6b09000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b0e000,
    .uOutputAddr    = 0x6b0e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x6b10000,
    .uOutputAddr    = 0x6b10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb250000,
    .uOutputAddr    = 0xb250000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb450000,
    .uOutputAddr    = 0xb450000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc350000,
    .uOutputAddr    = 0xc350000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574eeb8 HYP_CODE1 */
static const ACMapAttributesType  video_fw_v2[4] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x799000,
    .uOutputAddr    = 0x799000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574ef58 HYP_CODE1 */
static const ACMapAttributesType  adsp_q6_elf_v2[83] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x118000,
    .uOutputAddr    = 0x118000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x15000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x134000,
    .uOutputAddr    = 0x134000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x135000,
    .uOutputAddr    = 0x135000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x147000,
    .uOutputAddr    = 0x147000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xd000,
    .uInputAddr     = 0x148000,
    .uOutputAddr    = 0x148000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x155000,
    .uOutputAddr    = 0x155000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x156000,
    .uOutputAddr    = 0x156000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18d000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x795000,
    .uOutputAddr    = 0x795000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x171d000,
    .uOutputAddr    = 0x171d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc8000,
    .uOutputAddr    = 0x1dc8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfa000,
    .uOutputAddr    = 0x1dfa000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfd000,
    .uOutputAddr    = 0x1dfd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x29000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fe9000,
    .uOutputAddr    = 0x1fe9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fea000,
    .uOutputAddr    = 0x1fea000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1feb000,
    .uOutputAddr    = 0x1feb000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa400000,
    .uOutputAddr    = 0xa400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa600000,
    .uOutputAddr    = 0xa600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0xa800000,
    .uOutputAddr    = 0xa800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc0000,
    .uInputAddr     = 0xae00000,
    .uOutputAddr    = 0xae00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb250000,
    .uOutputAddr    = 0xb250000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb450000,
    .uOutputAddr    = 0xb450000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc340000,
    .uOutputAddr    = 0xc340000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bb000,
    .uOutputAddr    = 0x146bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bd000,
    .uOutputAddr    = 0x146bd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574fc50 HYP_CODE1 */
static const ACMapAttributesType  spss_sp_v2[23] = {
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x172000,
    .uOutputAddr    = 0x172000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x186000,
    .uOutputAddr    = 0x186000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x2f0000,
    .uOutputAddr    = 0x2f0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170a000,
    .uOutputAddr    = 0x170a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb240000,
    .uOutputAddr    = 0xb240000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb440000,
    .uOutputAddr    = 0xb440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc320000,
    .uOutputAddr    = 0xc320000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2800000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x14404000,
    .uOutputAddr    = 0x14404000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x8574ffe8 HYP_CODE1 */
static const ACMapAttributesType  hlos_v2[469] = {
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x20000,
    .uOutputAddr    = 0x20000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x36000,
    .uOutputAddr    = 0x36000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x106000,
    .uOutputAddr    = 0x106000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x107000,
    .uOutputAddr    = 0x107000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x10b000,
    .uOutputAddr    = 0x10b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x10c000,
    .uOutputAddr    = 0x10c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x110000,
    .uOutputAddr    = 0x110000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x111000,
    .uOutputAddr    = 0x111000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x112000,
    .uOutputAddr    = 0x112000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x113000,
    .uOutputAddr    = 0x113000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x114000,
    .uOutputAddr    = 0x114000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x115000,
    .uOutputAddr    = 0x115000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x116000,
    .uOutputAddr    = 0x116000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x122000,
    .uOutputAddr    = 0x122000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x124000,
    .uOutputAddr    = 0x124000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x133000,
    .uOutputAddr    = 0x133000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x134000,
    .uOutputAddr    = 0x134000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x136000,
    .uOutputAddr    = 0x136000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x137000,
    .uOutputAddr    = 0x137000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x145000,
    .uOutputAddr    = 0x145000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x148000,
    .uOutputAddr    = 0x148000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x149000,
    .uOutputAddr    = 0x149000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x14d000,
    .uOutputAddr    = 0x14d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x14e000,
    .uOutputAddr    = 0x14e000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x150000,
    .uOutputAddr    = 0x150000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151000,
    .uOutputAddr    = 0x151000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x152000,
    .uOutputAddr    = 0x152000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x153000,
    .uOutputAddr    = 0x153000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x164000,
    .uOutputAddr    = 0x164000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x169000,
    .uOutputAddr    = 0x169000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x16a000,
    .uOutputAddr    = 0x16a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x16d000,
    .uOutputAddr    = 0x16d000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x16f000,
    .uOutputAddr    = 0x16f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170000,
    .uOutputAddr    = 0x170000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171000,
    .uOutputAddr    = 0x171000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x172000,
    .uOutputAddr    = 0x172000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x174000,
    .uOutputAddr    = 0x174000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x178000,
    .uOutputAddr    = 0x178000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17a000,
    .uOutputAddr    = 0x17a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17b000,
    .uOutputAddr    = 0x17b000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17d000,
    .uOutputAddr    = 0x17d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x17f000,
    .uOutputAddr    = 0x17f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x182000,
    .uOutputAddr    = 0x182000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x183000,
    .uOutputAddr    = 0x183000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x184000,
    .uOutputAddr    = 0x184000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x185000,
    .uOutputAddr    = 0x185000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x188000,
    .uOutputAddr    = 0x188000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x189000,
    .uOutputAddr    = 0x189000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18a000,
    .uOutputAddr    = 0x18a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18b000,
    .uOutputAddr    = 0x18b000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18c000,
    .uOutputAddr    = 0x18c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18e000,
    .uOutputAddr    = 0x18e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18f000,
    .uOutputAddr    = 0x18f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x190000,
    .uOutputAddr    = 0x190000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x191000,
    .uOutputAddr    = 0x191000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc000,
    .uInputAddr     = 0x19d000,
    .uOutputAddr    = 0x19d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x147000,
    .uInputAddr     = 0x1a9000,
    .uOutputAddr    = 0x1a9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x620000,
    .uOutputAddr    = 0x620000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x630000,
    .uOutputAddr    = 0x630000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x793000,
    .uOutputAddr    = 0x793000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x7a0000,
    .uOutputAddr    = 0x7a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1000000,
    .uOutputAddr    = 0x1000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1001000,
    .uOutputAddr    = 0x1001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1002000,
    .uOutputAddr    = 0x1002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1003000,
    .uOutputAddr    = 0x1003000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1004000,
    .uOutputAddr    = 0x1004000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1506000,
    .uOutputAddr    = 0x1506000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1631000,
    .uOutputAddr    = 0x1631000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1634000,
    .uOutputAddr    = 0x1634000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x16e3000,
    .uOutputAddr    = 0x16e3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x16ef000,
    .uOutputAddr    = 0x16ef000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1707000,
    .uOutputAddr    = 0x1707000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x170d000,
    .uOutputAddr    = 0x170d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1712000,
    .uOutputAddr    = 0x1712000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1716000,
    .uOutputAddr    = 0x1716000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1718000,
    .uOutputAddr    = 0x1718000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x1749000,
    .uOutputAddr    = 0x1749000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0x1800000,
    .uOutputAddr    = 0x1800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c00000,
    .uOutputAddr    = 0x1c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c08000,
    .uOutputAddr    = 0x1c08000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c10000,
    .uOutputAddr    = 0x1c10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x1c18000,
    .uOutputAddr    = 0x1c18000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1d60000,
    .uOutputAddr    = 0x1d60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1d80000,
    .uOutputAddr    = 0x1d80000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc4000,
    .uOutputAddr    = 0x1dc4000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc5000,
    .uOutputAddr    = 0x1dc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dc7000,
    .uOutputAddr    = 0x1dc7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfa000,
    .uOutputAddr    = 0x1dfa000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1dfd000,
    .uOutputAddr    = 0x1dfd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1e00000,
    .uOutputAddr    = 0x1e00000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x1e0c000,
    .uOutputAddr    = 0x1e0c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1e40000,
    .uOutputAddr    = 0x1e40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1e43000,
    .uOutputAddr    = 0x1e43000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x19000,
    .uInputAddr     = 0x1e47000,
    .uOutputAddr    = 0x1e47000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x14000,
    .uInputAddr     = 0x1e60000,
    .uOutputAddr    = 0x1e60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc1000,
    .uOutputAddr    = 0x1fc1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x1fc2000,
    .uOutputAddr    = 0x1fc2000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc7000,
    .uOutputAddr    = 0x1fc7000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fc8000,
    .uOutputAddr    = 0x1fc8000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1fc9000,
    .uOutputAddr    = 0x1fc9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcb000,
    .uOutputAddr    = 0x1fcb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcc000,
    .uOutputAddr    = 0x1fcc000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcd000,
    .uOutputAddr    = 0x1fcd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1a000,
    .uInputAddr     = 0x1fce000,
    .uOutputAddr    = 0x1fce000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fe8000,
    .uOutputAddr    = 0x1fe8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1fe9000,
    .uOutputAddr    = 0x1fe9000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x1fed000,
    .uOutputAddr    = 0x1fed000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c00000,
    .uOutputAddr    = 0x2c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c02000,
    .uOutputAddr    = 0x2c02000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c03000,
    .uOutputAddr    = 0x2c03000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c0f000,
    .uOutputAddr    = 0x2c0f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c20000,
    .uOutputAddr    = 0x2c20000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c21000,
    .uOutputAddr    = 0x2c21000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c22000,
    .uOutputAddr    = 0x2c22000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c23000,
    .uOutputAddr    = 0x2c23000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c24000,
    .uOutputAddr    = 0x2c24000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c25000,
    .uOutputAddr    = 0x2c25000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c26000,
    .uOutputAddr    = 0x2c26000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c27000,
    .uOutputAddr    = 0x2c27000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c28000,
    .uOutputAddr    = 0x2c28000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c29000,
    .uOutputAddr    = 0x2c29000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2a000,
    .uOutputAddr    = 0x2c2a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2b000,
    .uOutputAddr    = 0x2c2b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2c000,
    .uOutputAddr    = 0x2c2c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2d000,
    .uOutputAddr    = 0x2c2d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2e000,
    .uOutputAddr    = 0x2c2e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c2f000,
    .uOutputAddr    = 0x2c2f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c34000,
    .uOutputAddr    = 0x2c34000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c35000,
    .uOutputAddr    = 0x2c35000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c3d000,
    .uOutputAddr    = 0x2c3d000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c3e000,
    .uOutputAddr    = 0x2c3e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c61000,
    .uOutputAddr    = 0x2c61000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c6a000,
    .uOutputAddr    = 0x2c6a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c6c000,
    .uOutputAddr    = 0x2c6c000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c6d000,
    .uOutputAddr    = 0x2c6d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c71000,
    .uOutputAddr    = 0x2c71000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c7d000,
    .uOutputAddr    = 0x2c7d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c89000,
    .uOutputAddr    = 0x2c89000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c8b000,
    .uOutputAddr    = 0x2c8b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2c8d000,
    .uOutputAddr    = 0x2c8d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c8f000,
    .uOutputAddr    = 0x2c8f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c90000,
    .uOutputAddr    = 0x2c90000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c95000,
    .uOutputAddr    = 0x2c95000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c99000,
    .uOutputAddr    = 0x2c99000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x2c9a000,
    .uOutputAddr    = 0x2c9a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2c9e000,
    .uOutputAddr    = 0x2c9e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2ca2000,
    .uOutputAddr    = 0x2ca2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x2ca8000,
    .uOutputAddr    = 0x2ca8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x2cc2000,
    .uOutputAddr    = 0x2cc2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc5000,
    .uOutputAddr    = 0x2cc5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc7000,
    .uOutputAddr    = 0x2cc7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cc9000,
    .uOutputAddr    = 0x2cc9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2ccb000,
    .uOutputAddr    = 0x2ccb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2ccd000,
    .uOutputAddr    = 0x2ccd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2ccf000,
    .uOutputAddr    = 0x2ccf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cd1000,
    .uOutputAddr    = 0x2cd1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2cd3000,
    .uOutputAddr    = 0x2cd3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x6000000,
    .uOutputAddr    = 0x6000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x8800000,
    .uOutputAddr    = 0x8800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x8840000,
    .uOutputAddr    = 0x8840000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x8880000,
    .uOutputAddr    = 0x8880000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x88d0000,
    .uOutputAddr    = 0x88d0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x88de000,
    .uOutputAddr    = 0x88de000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x88e0000,
    .uOutputAddr    = 0x88e0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x88f0000,
    .uOutputAddr    = 0x88f0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b0000,
    .uOutputAddr    = 0x90b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b6000,
    .uOutputAddr    = 0x90b6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b7000,
    .uOutputAddr    = 0x90b7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b8000,
    .uOutputAddr    = 0x90b8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b9000,
    .uOutputAddr    = 0x90b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x90cc000,
    .uOutputAddr    = 0x90cc000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9230000,
    .uOutputAddr    = 0x9230000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9231000,
    .uOutputAddr    = 0x9231000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9232000,
    .uOutputAddr    = 0x9232000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9234000,
    .uOutputAddr    = 0x9234000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9239000,
    .uOutputAddr    = 0x9239000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x923b000,
    .uOutputAddr    = 0x923b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x923f000,
    .uOutputAddr    = 0x923f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9240000,
    .uOutputAddr    = 0x9240000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9249000,
    .uOutputAddr    = 0x9249000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x924a000,
    .uOutputAddr    = 0x924a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b0000,
    .uOutputAddr    = 0x92b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b1000,
    .uOutputAddr    = 0x92b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x92b2000,
    .uOutputAddr    = 0x92b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x92b4000,
    .uOutputAddr    = 0x92b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92b9000,
    .uOutputAddr    = 0x92b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92bb000,
    .uOutputAddr    = 0x92bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92bf000,
    .uOutputAddr    = 0x92bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x92c0000,
    .uOutputAddr    = 0x92c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x92c9000,
    .uOutputAddr    = 0x92c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x92ca000,
    .uOutputAddr    = 0x92ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9330000,
    .uOutputAddr    = 0x9330000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9331000,
    .uOutputAddr    = 0x9331000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9332000,
    .uOutputAddr    = 0x9332000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9334000,
    .uOutputAddr    = 0x9334000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9339000,
    .uOutputAddr    = 0x9339000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x933b000,
    .uOutputAddr    = 0x933b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x933f000,
    .uOutputAddr    = 0x933f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9340000,
    .uOutputAddr    = 0x9340000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9349000,
    .uOutputAddr    = 0x9349000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x934a000,
    .uOutputAddr    = 0x934a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b0000,
    .uOutputAddr    = 0x93b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b1000,
    .uOutputAddr    = 0x93b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x93b2000,
    .uOutputAddr    = 0x93b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x93b4000,
    .uOutputAddr    = 0x93b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93b9000,
    .uOutputAddr    = 0x93b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93bb000,
    .uOutputAddr    = 0x93bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93bf000,
    .uOutputAddr    = 0x93bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x93c0000,
    .uOutputAddr    = 0x93c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x93c9000,
    .uOutputAddr    = 0x93c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x93ca000,
    .uOutputAddr    = 0x93ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9430000,
    .uOutputAddr    = 0x9430000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9431000,
    .uOutputAddr    = 0x9431000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9432000,
    .uOutputAddr    = 0x9432000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9434000,
    .uOutputAddr    = 0x9434000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9439000,
    .uOutputAddr    = 0x9439000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x943b000,
    .uOutputAddr    = 0x943b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x943f000,
    .uOutputAddr    = 0x943f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9440000,
    .uOutputAddr    = 0x9440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9449000,
    .uOutputAddr    = 0x9449000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x944a000,
    .uOutputAddr    = 0x944a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b0000,
    .uOutputAddr    = 0x94b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b1000,
    .uOutputAddr    = 0x94b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x94b2000,
    .uOutputAddr    = 0x94b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x94b4000,
    .uOutputAddr    = 0x94b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94b9000,
    .uOutputAddr    = 0x94b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94bb000,
    .uOutputAddr    = 0x94bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94bf000,
    .uOutputAddr    = 0x94bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x94c0000,
    .uOutputAddr    = 0x94c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x94c9000,
    .uOutputAddr    = 0x94c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x94ca000,
    .uOutputAddr    = 0x94ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9530000,
    .uOutputAddr    = 0x9530000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9531000,
    .uOutputAddr    = 0x9531000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9532000,
    .uOutputAddr    = 0x9532000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9534000,
    .uOutputAddr    = 0x9534000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9539000,
    .uOutputAddr    = 0x9539000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x953b000,
    .uOutputAddr    = 0x953b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x953f000,
    .uOutputAddr    = 0x953f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9540000,
    .uOutputAddr    = 0x9540000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9549000,
    .uOutputAddr    = 0x9549000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x954a000,
    .uOutputAddr    = 0x954a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b0000,
    .uOutputAddr    = 0x95b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b1000,
    .uOutputAddr    = 0x95b1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x95b2000,
    .uOutputAddr    = 0x95b2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x95b4000,
    .uOutputAddr    = 0x95b4000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95b9000,
    .uOutputAddr    = 0x95b9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95bb000,
    .uOutputAddr    = 0x95bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95bf000,
    .uOutputAddr    = 0x95bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x95c0000,
    .uOutputAddr    = 0x95c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x95c9000,
    .uOutputAddr    = 0x95c9000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x95ca000,
    .uOutputAddr    = 0x95ca000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9630000,
    .uOutputAddr    = 0x9630000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9631000,
    .uOutputAddr    = 0x9631000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9632000,
    .uOutputAddr    = 0x9632000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9634000,
    .uOutputAddr    = 0x9634000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9639000,
    .uOutputAddr    = 0x9639000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x963b000,
    .uOutputAddr    = 0x963b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x963f000,
    .uOutputAddr    = 0x963f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x9640000,
    .uOutputAddr    = 0x9640000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9649000,
    .uOutputAddr    = 0x9649000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x964a000,
    .uOutputAddr    = 0x964a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x96b0000,
    .uOutputAddr    = 0x96b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x96d6000,
    .uOutputAddr    = 0x96d6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x9900000,
    .uOutputAddr    = 0x9900000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9904000,
    .uOutputAddr    = 0x9904000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9907000,
    .uOutputAddr    = 0x9907000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x9910000,
    .uOutputAddr    = 0x9910000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9950000,
    .uOutputAddr    = 0x9950000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9960000,
    .uOutputAddr    = 0x9960000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa400000,
    .uOutputAddr    = 0xa400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa600000,
    .uOutputAddr    = 0xa600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xa800000,
    .uOutputAddr    = 0xa800000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xc0000,
    .uInputAddr     = 0xaa00000,
    .uOutputAddr    = 0xaa00000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x21000,
    .uInputAddr     = 0xaac0000,
    .uOutputAddr    = 0xaac0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae1000,
    .uOutputAddr    = 0xaae1000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae2000,
    .uOutputAddr    = 0xaae2000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xaae3000,
    .uOutputAddr    = 0xaae3000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0xab00000,
    .uOutputAddr    = 0xab00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xac00000,
    .uOutputAddr    = 0xac00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x200000,
    .uInputAddr     = 0xae00000,
    .uOutputAddr    = 0xae00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xb0a0000,
    .uOutputAddr    = 0xb0a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xb200000,
    .uOutputAddr    = 0xb200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb290000,
    .uOutputAddr    = 0xb290000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb2a0000,
    .uOutputAddr    = 0xb2a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xb2e0000,
    .uOutputAddr    = 0xb2e0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb400000,
    .uOutputAddr    = 0xb400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb490000,
    .uOutputAddr    = 0xb490000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb4a0000,
    .uOutputAddr    = 0xb4a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa000,
    .uInputAddr     = 0xc200000,
    .uOutputAddr    = 0xc200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc220000,
    .uOutputAddr    = 0xc220000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc221000,
    .uOutputAddr    = 0xc221000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc222000,
    .uOutputAddr    = 0xc222000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc223000,
    .uOutputAddr    = 0xc223000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc263000,
    .uOutputAddr    = 0xc263000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc264000,
    .uOutputAddr    = 0xc264000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc265000,
    .uOutputAddr    = 0xc265000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc2b0000,
    .uOutputAddr    = 0xc2b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc300000,
    .uOutputAddr    = 0xc300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf0000,
    .uInputAddr     = 0xe610000,
    .uOutputAddr    = 0xe610000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bb000,
    .uOutputAddr    = 0x146bb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x146bd000,
    .uOutputAddr    = 0x146bd000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x15002000,
    .uOutputAddr    = 0x15002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6a000,
    .uInputAddr     = 0x15080000,
    .uOutputAddr    = 0x15080000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x15182000,
    .uOutputAddr    = 0x15182000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15185000,
    .uOutputAddr    = 0x15185000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15187000,
    .uOutputAddr    = 0x15187000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15189000,
    .uOutputAddr    = 0x15189000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518b000,
    .uOutputAddr    = 0x1518b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518d000,
    .uOutputAddr    = 0x1518d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1518f000,
    .uOutputAddr    = 0x1518f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15191000,
    .uOutputAddr    = 0x15191000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15193000,
    .uOutputAddr    = 0x15193000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15195000,
    .uOutputAddr    = 0x15195000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15197000,
    .uOutputAddr    = 0x15197000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15199000,
    .uOutputAddr    = 0x15199000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519b000,
    .uOutputAddr    = 0x1519b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519d000,
    .uOutputAddr    = 0x1519d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1519f000,
    .uOutputAddr    = 0x1519f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a1000,
    .uOutputAddr    = 0x151a1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a3000,
    .uOutputAddr    = 0x151a3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a5000,
    .uOutputAddr    = 0x151a5000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x151a7000,
    .uOutputAddr    = 0x151a7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xb000,
    .uInputAddr     = 0x17000000,
    .uOutputAddr    = 0x17000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x43000,
    .uInputAddr     = 0x1700f000,
    .uOutputAddr    = 0x1700f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x17080000,
    .uOutputAddr    = 0x17080000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x1708f000,
    .uOutputAddr    = 0x1708f000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x170b0000,
    .uOutputAddr    = 0x170b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170b7000,
    .uOutputAddr    = 0x170b7000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x21000,
    .uInputAddr     = 0x170c0000,
    .uOutputAddr    = 0x170c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170f6000,
    .uOutputAddr    = 0x170f6000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170f7000,
    .uOutputAddr    = 0x170f7000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x170f8000,
    .uOutputAddr    = 0x170f8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170ff000,
    .uOutputAddr    = 0x170ff000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17120000,
    .uOutputAddr    = 0x17120000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x17130000,
    .uOutputAddr    = 0x17130000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x17138000,
    .uOutputAddr    = 0x17138000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x3000,
    .uInputAddr     = 0x17140000,
    .uOutputAddr    = 0x17140000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17143000,
    .uOutputAddr    = 0x17143000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17184000,
    .uOutputAddr    = 0x17184000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17185000,
    .uOutputAddr    = 0x17185000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17188000,
    .uOutputAddr    = 0x17188000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1719a000,
    .uOutputAddr    = 0x1719a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x171a8000,
    .uOutputAddr    = 0x171a8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c0000,
    .uOutputAddr    = 0x171c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c1000,
    .uOutputAddr    = 0x171c1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c3000,
    .uOutputAddr    = 0x171c3000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x171c6000,
    .uOutputAddr    = 0x171c6000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x171de000,
    .uOutputAddr    = 0x171de000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17204000,
    .uOutputAddr    = 0x17204000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17205000,
    .uOutputAddr    = 0x17205000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17208000,
    .uOutputAddr    = 0x17208000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1721a000,
    .uOutputAddr    = 0x1721a000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17222000,
    .uOutputAddr    = 0x17222000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17240000,
    .uOutputAddr    = 0x17240000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17241000,
    .uOutputAddr    = 0x17241000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17243000,
    .uOutputAddr    = 0x17243000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17246000,
    .uOutputAddr    = 0x17246000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x17258000,
    .uOutputAddr    = 0x17258000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x17280000,
    .uOutputAddr    = 0x17280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x172c0000,
    .uOutputAddr    = 0x172c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17300000,
    .uOutputAddr    = 0x17300000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x17301000,
    .uOutputAddr    = 0x17301000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x17a00000,
    .uOutputAddr    = 0x17a00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x11000,
    .uInputAddr     = 0x17a40000,
    .uOutputAddr    = 0x17a40000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x110000,
    .uInputAddr     = 0x17a60000,
    .uOutputAddr    = 0x17a60000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17c00000,
    .uOutputAddr    = 0x17c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c10000,
    .uOutputAddr    = 0x17c10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c20000,
    .uOutputAddr    = 0x17c20000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c21000,
    .uOutputAddr    = 0x17c21000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c22000,
    .uOutputAddr    = 0x17c22000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c23000,
    .uOutputAddr    = 0x17c23000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c25000,
    .uOutputAddr    = 0x17c25000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c26000,
    .uOutputAddr    = 0x17c26000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c27000,
    .uOutputAddr    = 0x17c27000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c29000,
    .uOutputAddr    = 0x17c29000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c2b000,
    .uOutputAddr    = 0x17c2b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x17c2d000,
    .uOutputAddr    = 0x17c2d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x17e00000,
    .uOutputAddr    = 0x17e00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18000000,
    .uOutputAddr    = 0x18000000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18010000,
    .uOutputAddr    = 0x18010000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18020000,
    .uOutputAddr    = 0x18020000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18030000,
    .uOutputAddr    = 0x18030000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18040000,
    .uOutputAddr    = 0x18040000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18050000,
    .uOutputAddr    = 0x18050000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18060000,
    .uOutputAddr    = 0x18060000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18070000,
    .uOutputAddr    = 0x18070000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18080000,
    .uOutputAddr    = 0x18080000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x180c0000,
    .uOutputAddr    = 0x180c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18100000,
    .uOutputAddr    = 0x18100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18101000,
    .uOutputAddr    = 0x18101000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18200000,
    .uOutputAddr    = 0x18200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18220000,
    .uOutputAddr    = 0x18220000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18280000,
    .uOutputAddr    = 0x18280000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18282000,
    .uOutputAddr    = 0x18282000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18284000,
    .uOutputAddr    = 0x18284000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18290000,
    .uOutputAddr    = 0x18290000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18292000,
    .uOutputAddr    = 0x18292000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18294000,
    .uOutputAddr    = 0x18294000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x182a0000,
    .uOutputAddr    = 0x182a0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18300000,
    .uOutputAddr    = 0x18300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18320000,
    .uOutputAddr    = 0x18320000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18321000,
    .uOutputAddr    = 0x18321000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18322000,
    .uOutputAddr    = 0x18322000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18323000,
    .uOutputAddr    = 0x18323000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18324000,
    .uOutputAddr    = 0x18324000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18325000,
    .uOutputAddr    = 0x18325000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18326000,
    .uOutputAddr    = 0x18326000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18327000,
    .uOutputAddr    = 0x18327000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18350000,
    .uOutputAddr    = 0x18350000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18358000,
    .uOutputAddr    = 0x18358000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x18390000,
    .uOutputAddr    = 0x18390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x183a0000,
    .uOutputAddr    = 0x183a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x18400000,
    .uOutputAddr    = 0x18400000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18830000,
    .uOutputAddr    = 0x18830000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x18a40000,
    .uOutputAddr    = 0x18a40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18af1000,
    .uOutputAddr    = 0x18af1000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x40000000,
    .uOutputAddr    = 0x40000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000000ULL,
    .uInputAddr     = 0x400000000ULL,
    .uOutputAddr    = 0x400000000ULL,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x60000000,
    .uOutputAddr    = 0x60000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x68000000,
    .uOutputAddr    = 0x68000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000000,
    .uInputAddr     = 0x70000000,
    .uOutputAddr    = 0x70000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85754930 HYP_CODE1 */
static const ACMapAttributesType  npu_fw_v2[54] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x34000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x14d000,
    .uOutputAddr    = 0x14d000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x14000,
    .uInputAddr     = 0x14e000,
    .uOutputAddr    = 0x14e000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18d000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb2b0000,
    .uOutputAddr    = 0xb2b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb4b0000,
    .uOutputAddr    = 0xb4b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x857551a0 HYP_CODE1 */
static const ACMapAttributesType  cdsp_q6_elf_v2[75] = {
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x104000,
    .uOutputAddr    = 0x104000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x9000,
    .uInputAddr     = 0x105000,
    .uOutputAddr    = 0x105000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x11e000,
    .uOutputAddr    = 0x11e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x24000,
    .uInputAddr     = 0x11f000,
    .uOutputAddr    = 0x11f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x145000,
    .uOutputAddr    = 0x145000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x15000,
    .uInputAddr     = 0x146000,
    .uOutputAddr    = 0x146000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x15b000,
    .uOutputAddr    = 0x15b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x15c000,
    .uOutputAddr    = 0x15c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x18b000,
    .uOutputAddr    = 0x18b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x164000,
    .uInputAddr     = 0x18c000,
    .uOutputAddr    = 0x18c000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x1714000,
    .uOutputAddr    = 0x1714000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1717000,
    .uOutputAddr    = 0x1717000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2b000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1feb000,
    .uOutputAddr    = 0x1feb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x4000,
    .uInputAddr     = 0x1fec000,
    .uOutputAddr    = 0x1fec000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90b8000,
    .uOutputAddr    = 0x90b8000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9900000,
    .uOutputAddr    = 0x9900000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x9904000,
    .uOutputAddr    = 0x9904000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9907000,
    .uOutputAddr    = 0x9907000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9950000,
    .uOutputAddr    = 0x9950000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb2b0000,
    .uOutputAddr    = 0xb2b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb4b0000,
    .uOutputAddr    = 0xb4b0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc330000,
    .uOutputAddr    = 0xc330000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85755d58 HYP_CODE1 */
static const ACMapAttributesType  ssc_q6_elf_v2[70] = {
  {
    .uSize          = 0xe000,
    .uInputAddr     = 0x100000,
    .uOutputAddr    = 0x100000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x10f000,
    .uOutputAddr    = 0x10f000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x117000,
    .uOutputAddr    = 0x117000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x118000,
    .uOutputAddr    = 0x118000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2a000,
    .uInputAddr     = 0x119000,
    .uOutputAddr    = 0x119000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x143000,
    .uOutputAddr    = 0x143000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0x144000,
    .uOutputAddr    = 0x144000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x154000,
    .uOutputAddr    = 0x154000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xd000,
    .uInputAddr     = 0x155000,
    .uOutputAddr    = 0x155000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x162000,
    .uOutputAddr    = 0x162000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x163000,
    .uOutputAddr    = 0x163000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x18c000,
    .uInputAddr     = 0x164000,
    .uOutputAddr    = 0x164000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x7000,
    .uInputAddr     = 0x780000,
    .uOutputAddr    = 0x780000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x790000,
    .uOutputAddr    = 0x790000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x79a000,
    .uOutputAddr    = 0x79a000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x170b000,
    .uOutputAddr    = 0x170b000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1711000,
    .uOutputAddr    = 0x1711000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x40000,
    .uInputAddr     = 0x1f40000,
    .uOutputAddr    = 0x1f40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xb000,
    .uInputAddr     = 0x1fc0000,
    .uOutputAddr    = 0x1fc0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x1fcb000,
    .uOutputAddr    = 0x1fcb000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x24000,
    .uInputAddr     = 0x1fcc000,
    .uOutputAddr    = 0x1fcc000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3000000,
    .uOutputAddr    = 0x3000000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3100000,
    .uOutputAddr    = 0x3100000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3400000,
    .uOutputAddr    = 0x3400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x700000,
    .uInputAddr     = 0x3500000,
    .uOutputAddr    = 0x3500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x8000,
    .uInputAddr     = 0x3c00000,
    .uOutputAddr    = 0x3c00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x300000,
    .uInputAddr     = 0x3d00000,
    .uOutputAddr    = 0x3d00000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6001000,
    .uOutputAddr    = 0x6001000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6002000,
    .uOutputAddr    = 0x6002000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6041000,
    .uOutputAddr    = 0x6041000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6042000,
    .uOutputAddr    = 0x6042000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6045000,
    .uOutputAddr    = 0x6045000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6046000,
    .uOutputAddr    = 0x6046000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6047000,
    .uOutputAddr    = 0x6047000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6048000,
    .uOutputAddr    = 0x6048000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b08000,
    .uOutputAddr    = 0x6b08000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b09000,
    .uOutputAddr    = 0x6b09000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x6b0e000,
    .uOutputAddr    = 0x6b0e000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xf000,
    .uInputAddr     = 0x6b10000,
    .uOutputAddr    = 0x6b10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x90c0000,
    .uOutputAddr    = 0x90c0000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9200000,
    .uOutputAddr    = 0x9200000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9280000,
    .uOutputAddr    = 0x9280000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9300000,
    .uOutputAddr    = 0x9300000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9380000,
    .uOutputAddr    = 0x9380000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9400000,
    .uOutputAddr    = 0x9400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9480000,
    .uOutputAddr    = 0x9480000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9500000,
    .uOutputAddr    = 0x9500000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9580000,
    .uOutputAddr    = 0x9580000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x28000,
    .uInputAddr     = 0x9600000,
    .uOutputAddr    = 0x9600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb260000,
    .uOutputAddr    = 0xb260000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xb460000,
    .uOutputAddr    = 0xb460000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0xbbf0000,
    .uOutputAddr    = 0xbbf0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x80000,
    .uInputAddr     = 0xc210000,
    .uOutputAddr    = 0xc210000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc350000,
    .uOutputAddr    = 0xc350000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc370000,
    .uOutputAddr    = 0xc370000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc380000,
    .uOutputAddr    = 0xc380000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc390000,
    .uOutputAddr    = 0xc390000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3a0000,
    .uOutputAddr    = 0xc3a0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3b0000,
    .uOutputAddr    = 0xc3b0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3c0000,
    .uOutputAddr    = 0xc3c0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3d0000,
    .uOutputAddr    = 0xc3d0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3e0000,
    .uOutputAddr    = 0xc3e0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0xc3f0000,
    .uOutputAddr    = 0xc3f0000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x30000,
    .uInputAddr     = 0xc400000,
    .uOutputAddr    = 0xc400000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x10000,
    .uInputAddr     = 0xc440000,
    .uOutputAddr    = 0xc440000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x81000,
    .uInputAddr     = 0xc460000,
    .uOutputAddr    = 0xc460000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x100000,
    .uInputAddr     = 0xe600000,
    .uOutputAddr    = 0xe600000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0xa0000,
    .uInputAddr     = 0xe700000,
    .uOutputAddr    = 0xe700000,
    .uPermissions   = 4,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x146bf000,
    .uOutputAddr    = 0x146bf000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000000,
    .uInputAddr     = 0x16000000,
    .uOutputAddr    = 0x16000000,
    .uPermissions   = 2,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85756848 HYP_CODE1 */
static const ACMapAttributesType  hlos_auto[6] = {
  {
    .uSize          = 0x6000,
    .uInputAddr     = 0x2b10000,
    .uOutputAddr    = 0x2b10000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x5000,
    .uInputAddr     = 0x2b19000,
    .uOutputAddr    = 0x2b19000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000,
    .uInputAddr     = 0x2b40000,
    .uOutputAddr    = 0x2b40000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x1000,
    .uInputAddr     = 0x2b31000,
    .uOutputAddr    = 0x2b31000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x20000000,
    .uInputAddr     = 0x900000000ULL,
    .uOutputAddr    = 0x900000000ULL,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  },
  {
    .uSize          = 0x2000,
    .uInputAddr     = 0x9140000,
    .uOutputAddr    = 0x9140000,
    .uPermissions   = 6,
    .eShareability  = AC_MEMORY_SHAREABLE_NONE,
    .eMemAttributes = AC_CACHE_OUTER_WB_INNER_WB
  }
};

/* 0x85772188 HYP_RW */
uint32  *p_aperture_policy_update_arr[7] = {
  &vf_decentralize_policy,
  &ad_decentralize_policy,
  &sp_decentralize_policy,
  &hl_decentralize_policy,
  &cd_decentralize_policy,
  &ss_decentralize_policy,
  &np_decentralize_policy
};

/* 0x857721c0 HYP_RW */
int  use_smmu_default_policy = 1;

/* 0x857721c8 HYP_RW */
static ACApertureGroup  aperture_groups_debug[7] = {
  { .aperture_size = 0xa,   .aperture = &vf, .eVM = AC_VM_VIDEO_FW    },
  { .aperture_size = 0x5a,  .aperture = &ad, .eVM = AC_VM_ADSP_Q6_ELF },
  { .aperture_size = 0x23,  .aperture = &sp, .eVM = AC_VM_SPSS_SP     },
  { .aperture_size = 0x1f4, .aperture = &hl, .eVM = AC_VM_HLOS        },
  { .aperture_size = 0x5f,  .aperture = &cd, .eVM = AC_VM_CDSP_Q6_ELF },
  { .aperture_size = 0x50,  .aperture = &ss, .eVM = AC_VM_SSC_Q6_ELF  },
  { .aperture_size = 0x50,  .aperture = &np, .eVM = AC_VM_NPU_FW      }
};

/* 0x85772270 HYP_RW */
static aperture  aperture_groups_auto[1] = {
  { .aperture_size = 6, .aperture = &hlos_auto, .eVM = AC_VM_HLOS }
};

/* 0x85778748 HYP_RW */
uint32  ad_decentralize_policy;

/* 0x8577874c HYP_RW */
uint32  cd_decentralize_policy;

/* 0x85778750 HYP_RW */
uint32  hl_decentralize_policy;

/* 0x85778754 HYP_RW */
uint32  np_decentralize_policy;

/* 0x85778758 HYP_RW */
uint32  sp_decentralize_policy;

/* 0x8577875c HYP_RW */
uint32  ss_decentralize_policy;

/* 0x85778760 HYP_RW */
uint32  vf_decentralize_policy;

/* 0x85778768 HYP_RW */
ACMapAttributesType  ad[90];

/* 0x85779578 HYP_RW */
ACMapAttributesType  cd[95];

/* 0x8577a450 HYP_RW */
ACMapAttributesType  hl[500];

/* 0x8577f270 HYP_RW */
ACMapAttributesType  np[80];

/* 0x8577fef0 HYP_RW */
ACMapAttributesType  sp[35];

/* 0x85780468 HYP_RW */
ACMapAttributesType  ss[80];

/* 0x857810e8 HYP_RW */
ACMapAttributesType  vf[10];

/* 0x858bedd0 HYP_ZI */
void  *aperture_to_use;

/* 0x858bedd8 HYP_ZI */
uint32  g_debug_static_aperture_size;

//
// Code
//

/**
  Pick the SMMU aperture table for this chip revision. With the default
  policy the whole table is used; otherwise the debug table is completed
  from it for every group the policy update array leaves at 0. As in
  stock, aperture_to_use is only set for the default policy.

  Original: 0x85738390
**/
void
AcSmmuTargetApertureUpdate (
  void    **p_aperture_groups,
  uint32  *uStatic_aperture_size
  )
{
  uint32                 uChipVersion;
  uint32                 uStaticApertureSizeTemp;
  const ACApertureGroup  *pApertureTemp;
  uint32                 i;
  uint32                 j;

  uChipVersion  = HWIO_TCSR_SOC_HW_VERSION_IN & HWIO_TCSR_SOC_HW_VERSION_MAJOR_VERSION_BMSK;
  pApertureTemp = (uChipVersion >= AC_TARGET_V2_MAJOR_VERSION) ? aperture_groups_V2 : aperture_groups;

  if (use_smmu_default_policy) {
    uStaticApertureSizeTemp = ARRAY_SIZE (aperture_groups);
    aperture_to_use         = (void *)pApertureTemp;
  } else {
    uStaticApertureSizeTemp = g_debug_static_aperture_size;

    for (i = 0; i < uStaticApertureSizeTemp; i++) {
      if (*p_aperture_policy_update_arr[i] != 0) {
        continue;
      }

      for (j = 0; j < ARRAY_SIZE (aperture_groups); j++) {
        if (pApertureTemp[j].eVM == aperture_groups_debug[i].eVM) {
          aperture_groups_debug[i].aperture      = pApertureTemp[j].aperture;
          aperture_groups_debug[i].aperture_size = pApertureTemp[j].aperture_size;
          break;
        }
      }
    }
  }

  *p_aperture_groups     = aperture_to_use;
  *uStatic_aperture_size = uStaticApertureSizeTemp;
}

/**
  Whether TZ allows memory dumps (secure debug).

  Inlined into ACSmmuTargetSpecificApertureConfiguration in stock (no
  symbol).
**/
static inline __attribute__ ((always_inline)) boolean
ACIsSecureDumpAllowed (
  void
  )
{
  hyp_smc_rsp_t  rsp = { 0 };
  int            iret;

  iret = hyp_make_smc (
           TZ_DUMP_SECURITY_ALLOWS_MEM_DUMP_ID,
           TZ_DUMP_SECURITY_ALLOWS_MEM_DUMP_PARAM_ID,
           HYP_SMC_AVMID_ANY,
           HYP_SMC_AARCH64,
           HYP_SMC_SYSCALL,
           &rsp
           );

  return ((iret == 0) && (rsp.data[0] == 1)) ? TRUE : FALSE;
}

/**
  Share the WLAN data buffers from HLOS. Without secure dump the last
  destination VM of every buffer is dropped.

  Inlined into ACSmmuTargetSpecificApertureConfiguration in stock (no
  symbol).
**/
static inline __attribute__ ((always_inline)) int
ACMapDataBuffersForWlan (
  void
  )
{
  uint32  rsp_idx;
  int     iret;

  rsp_idx = 0;

  if (!ACIsSecureDumpAllowed ()) {
    uint32  i;

    for (i = 0; i < ACWlanDataBuffersSize; i++) {
      ACWlanDataBuffers[i].dstVMCnt--;
    }
  }

  iret = ACSubsysChannelCreation (AC_VM_HLOS, ACWlanDataBuffers, ACWlanDataBuffersSize, &rsp_idx);
  if (iret != 0) {
    hyp_log (HYP_LOG_ERROR, "Failed to map data buffers for WLAN, ID:%x (%d)", rsp_idx, iret);
  }

  return iret;
}

/**
  Target specific access control setup.

  Original: 0x85738468
**/
int
ACSmmuTargetSpecificApertureConfiguration (
  void
  )
{
  int  iret;

  iret = ACMapDataBuffersForWlan ();

  return iret;
}

/**
  No CPZ VM remapping on this target.

  Original: 0x85738554
**/
uint32
ACRemapCPZVmList (
  uint32                         *srcVMlist,
  uint64                         srcVMlistcnt,
  hyp_memprot_dstVM_perm_info_t  *dstVMlist,
  uint64                         dstVMlistcnt
  )
{
  return 0;
}

/**
  SMMU aperture table for automotive: HLOS only.

  Original: 0x8573855c
**/
void
AcSmmuAutoTargetApertureUpdate (
  void    **p_aperture_groups_auto,
  uint32  *uStatic_aperture_size_auto
  )
{
  *p_aperture_groups_auto     = aperture_groups_auto;
  *uStatic_aperture_size_auto = ARRAY_SIZE (aperture_groups_auto);
}
